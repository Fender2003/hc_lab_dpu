# Task 1: packet filter

Build and run (needs sudo, otherwise the ingress port can't be opened):

```sh
cmake -B build -G Ninja && ninja -C build && sudo build/02-packetfilter
```

Splitter pipe matches IPv4 + UDP with destination port 12345. Hits go to RSS queue 0,
misses go to the kernel.

d) What do you need to remember between callback invocations?

The counter of the payload packet we are waiting for (`next` in `app_state`). It starts at 0,
a packet is only printed if its counter byte equals `next`, then `next` is incremented. So if
packet 1 arrives first it is ignored until packet 0 was printed.

e) When do you close the flow port?

In the callback, right after the second payload was printed, before calling `doca_ctx_stop`
on the rxq (the rxq won't stop while the port can still send packets to it). The callback sets
`ingress_stopped` so main knows it is already done.

In main the port only has to be stopped if the callback didn't do it, i.e. when we end up in
the cleanup because of an error (pipe creation failed, loop aborted, ...).
