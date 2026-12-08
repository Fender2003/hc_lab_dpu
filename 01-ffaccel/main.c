#include "task1.h"

// called by DOCA every time the context changes state (STARTING, RUNNING, STOPPING, IDLE)
void compress_state_changed_callback(
    union doca_data user_data,
    struct doca_ctx *ctx,
    enum doca_ctx_states prev_state,
    enum doca_ctx_states next_state
) {
    (void) prev_state;

    struct app_state *state = (struct app_state *) user_data.ptr;

    // context fully stopped -> main loop can end
    if(next_state == DOCA_CTX_STATE_IDLE) {
        state->done = true;
        return;
    }

    //tasks can only be submitted once the context is running
    if(next_state != DOCA_CTX_STATE_RUNNING) {
        return;
    }

    struct doca_buf *buf_in = NULL;
    struct doca_buf *buf_out = NULL;
    struct doca_compress_task_decompress_deflate *task;
    doca_error_t err;

    //input buffer over the compressed data, data room = all 49 bytes
    err = doca_buf_inventory_buf_get_by_addr(state->inventory, state->mmap_in, state->compressed_data, state->compressed_size, &buf_in);
    if(err != DOCA_SUCCESS) {
        LOG("could not create input buffer: %s", doca_error_get_descr(err));
        goto fail;
    }
    err = doca_buf_set_data(buf_in, state->compressed_data, state->compressed_size);
    if(err != DOCA_SUCCESS) {
        LOG("could not set input buffer data: %s", doca_error_get_descr(err));
        goto fail;
    }

    // output buffer, stays empty, the accelerator fills it
    err = doca_buf_inventory_buf_get_by_addr(state->inventory, state->mmap_out, state->decompressed_data, state->decompressed_size, &buf_out);
    if(err != DOCA_SUCCESS) {
        LOG("could not create output buffer: %s", doca_error_get_descr(err));
        goto fail;
    }

    union doca_data task_user_data = { .u64 = 12345 };
    err = doca_compress_task_decompress_deflate_alloc_init(state->compress, buf_in, buf_out, task_user_data, &task);
    if(err != DOCA_SUCCESS) {
        LOG("could not allocate decompression task: %s", doca_error_get_descr(err));
        goto fail;
    }

    // hand the task to the accelerator, result comes later in the completion callback
    err = doca_task_submit(doca_compress_task_decompress_deflate_as_task(task));
    if(err != DOCA_SUCCESS) {
        LOG("could not submit decompression task: %s", doca_error_get_descr(err));
        doca_task_free(doca_compress_task_decompress_deflate_as_task(task));
        goto fail;
    }
    return;

fail:
    if(buf_in != NULL) doca_buf_dec_refcount(buf_in, NULL);
    if(buf_out != NULL) doca_buf_dec_refcount(buf_out, NULL);
    state->failed = true;
    doca_ctx_stop(ctx);
}

// called when the accelerator finished the task successfully
void decompress_completed_callback(
    struct doca_compress_task_decompress_deflate *decompress_task,
    union doca_data task_user_data,
    union doca_data ctx_user_data
) {
    assert(task_user_data.u64 == 12345);
    struct app_state *state = (struct app_state *) ctx_user_data.ptr;
    struct doca_buf *buf_in = (struct doca_buf *) doca_compress_task_decompress_deflate_get_src(decompress_task);
    struct doca_buf *buf_out = doca_compress_task_decompress_deflate_get_dst(decompress_task);
    void *data;
    size_t data_len;

    // the accelerator set the data room of buf_out to the decompressed bytes
    if(doca_buf_get_data(buf_out, &data) == DOCA_SUCCESS && doca_buf_get_data_len(buf_out, &data_len) == DOCA_SUCCESS) {
        fwrite(data, 1, data_len, stdout);
        fputc('\n', stdout);
    } else {
        LOG("could not get decompressed data");
        state->failed = true;
    }

    // free task and buffers here, the accelerator is done with them now
    doca_task_free(doca_compress_task_decompress_deflate_as_task(decompress_task));
    doca_buf_dec_refcount(buf_in, NULL);
    doca_buf_dec_refcount(buf_out, NULL);

    // stop -> STOPPING -> IDLE, then the state callback sets done
    doca_ctx_stop(doca_compress_as_ctx(state->compress));
}

// called when the task failed
void decompress_error_callback(
    struct doca_compress_task_decompress_deflate *decompress_task,
    union doca_data task_user_data,
    union doca_data ctx_user_data
) {
    (void) task_user_data;

    struct app_state *state = (struct app_state *) ctx_user_data.ptr;
    struct doca_task *base_task = doca_compress_task_decompress_deflate_as_task(decompress_task);
    doca_error_t status = doca_task_get_status(base_task);

    LOG("Decompression task failed: %s", doca_error_get_descr(status));

    struct doca_buf const *buf_in = doca_compress_task_decompress_deflate_get_src(decompress_task);
    struct doca_buf *buf_out = doca_compress_task_decompress_deflate_get_dst(decompress_task);
    doca_buf_dec_refcount((struct doca_buf *) buf_in, NULL);
    doca_buf_dec_refcount(buf_out, NULL);
    doca_task_free(base_task);

    state->failed = true;
    doca_ctx_stop(doca_compress_as_ctx(state->compress));
}

int main(void) {
    struct doca_log_backend *sdk_log;
    int exit_code = 1;

    doca_log_backend_create_standard();
    doca_log_backend_create_with_file_sdk(stderr, &sdk_log);
    doca_log_backend_set_sdk_level(sdk_log, DOCA_LOG_LEVEL_DEBUG);

    _Alignas(64) uint8_t compressed_data[] = {
        0x05, 0x40, 0x67, 0x15, 0x80, 0x20, 0x10, 0xfe, 0x4f, 0x8a, 0x2f, 0x81, 0x69, 0x2c, 0xe0, 0x38,
        0x36, 0x1c, 0x1b, 0x30, 0xbd, 0xef, 0xd4, 0x84, 0xdc, 0xcd, 0xe3, 0x70, 0x17, 0x9e, 0x11, 0x92,
        0x17, 0x6c, 0x0f, 0xa9, 0x82, 0x07, 0x15, 0x34, 0x4d, 0xf0, 0xd7, 0xb7, 0xf1, 0xb2, 0x3a, 0xc4,
        0x0f
    };
    _Alignas(64) uint8_t decompressed_data[1024] = {0};
    doca_error_t err;

    struct doca_pe *engine;
    err = doca_pe_create(&engine);
    if(err != DOCA_SUCCESS) {
        LOG("could not obtain progress engine: %s", doca_error_get_descr(err));
        goto end;
    }

    // first device that supports deflate decompression
    struct doca_dev *compress_dev = open_compress_device();
    if(compress_dev == NULL) {
        LOG("could not obtain compression device");
        goto cleanup_pe;
    }

    // device may read the input and write the output
    struct doca_mmap *mmap_in = open_memory_map(compressed_data, sizeof compressed_data, compress_dev, DOCA_ACCESS_FLAG_LOCAL_READ_ONLY);
    if(mmap_in == NULL) {
        LOG("could not obtain input memory map");
        goto cleanup_dev;
    }

    struct doca_mmap *mmap_out = open_memory_map(decompressed_data, sizeof decompressed_data, compress_dev, DOCA_ACCESS_FLAG_LOCAL_READ_WRITE);
    if(mmap_out == NULL) {
        LOG("could not obtain output memory map");
        goto cleanup_mmap_in;
    }

    // 2 buffers: input + output
    struct doca_buf_inventory *inv;
    err = doca_buf_inventory_create(2, &inv);
    if(err != DOCA_SUCCESS) {
        LOG("could not create buffer inventory: %s", doca_error_get_descr(err));
        goto cleanup_mmap_out;
    }

    err = doca_buf_inventory_start(inv);
    if(err != DOCA_SUCCESS) {
        LOG("could not start buffer inventory: %s", doca_error_get_descr(err));
        goto cleanup_inv;
    }

    // everything the callbacks need, passed to them as ctx user data
    struct app_state state = {
        .inventory = inv,
        .mmap_in = mmap_in,
        .mmap_out = mmap_out,
        .compressed_data = compressed_data,
        .compressed_size = sizeof compressed_data,
        .decompressed_data = decompressed_data,
        .decompressed_size = sizeof decompressed_data,
        .failed = false,
        .done = false
    };

    // creates + starts the context, RUNNING arrives later in the state callback
    struct doca_compress *compress = open_decompress_context(compress_dev, engine, &state, compress_state_changed_callback, decompress_completed_callback, decompress_error_callback);
    if(compress == NULL) {
        LOG("could not obtain compression context");
        goto cleanup_inv;
    }

    // event loop: doca_pe_progress calls our callbacks, done is set when the context is IDLE again
    while(!state.done) {
        while(doca_pe_progress(engine) > 0) {
        }
    }

    exit_code = state.failed ? 1 : 0;
    doca_compress_destroy(compress);
cleanup_inv:
    doca_buf_inventory_destroy(inv);
cleanup_mmap_out:
    doca_mmap_destroy(mmap_out);
cleanup_mmap_in:
    doca_mmap_destroy(mmap_in);
cleanup_dev:
    doca_dev_close(compress_dev);
cleanup_pe:
    doca_pe_destroy(engine);
end:
    return exit_code;
}
