# Task 1: collect device information

```sh
/opt/mellanox/doca/tools/doca_caps --list-devs
```

PCI: 0000:03:00.0
        ibdev_name                                    mlx5_0
        iface_name                                    p0
        iface_index                                   4
        pci_func_type                                 PF
        uplink_ib_port                                383
        mac_addr                                      58:a2:e1:04:a0:30
        ipv4_addr                                     0.0.0.0
        ipv6_addr                                     fe80:0000:0000:0000:5aa2:e1ff:fe04:a030
        gid_table_size                                0
PCI: 0000:03:00.1
        ibdev_name                                    mlx5_1
        iface_name                                    p1
        iface_index                                   5
        pci_func_type                                 PF
        uplink_ib_port                                383
        mac_addr                                      58:a2:e1:04:a0:31
        ipv4_addr                                     0.0.0.0
        ipv6_addr                                     fe80:0000:0000:0000:5aa2:e1ff:fe04:a031
        gid_table_size                                0
PCI: 0000:03:00.0
        ibdev_name                                    mlx5_2
        iface_name                                    enp3s0f0s0
        iface_index                                   11
        pci_func_type                                 SF
        sf_index                                      2
        uplink_ib_port                                1
        mac_addr                                      02:83:c1:21:00:00
        ipv4_addr                                     192.168.2.101
        ipv6_addr                                     fe80:0000:0000:0000:0083:c1ff:fe21:0000
        gid_table_size                                255
        gid_table[0]                                  fe80:0000:0000:0000:0083:c1ff:fe21:0000
        gid_table[1]                                  0000:0000:0000:0000:0000:ffff:c0a8:0265
PCI: 0000:03:00.1
        ibdev_name                                    mlx5_3
        iface_name                                    enp3s0f1s0
        iface_index                                   13
        pci_func_type                                 SF
        sf_index                                      3
        uplink_ib_port                                1
        mac_addr                                      02:83:c1:21:01:00
        ipv4_addr                                     192.168.3.101
        ipv6_addr                                     fe80:0000:0000:0000:0083:c1ff:fe21:0100
        gid_table_size                                255
        gid_table[0]                                  fe80:0000:0000:0000:0083:c1ff:fe21:0100
        gid_table[1]                                  0000:0000:0000:0000:0000:ffff:c0a8:0365



```sh
/opt/mellanox/doca/tools/doca_caps --list-rep-devs
```

PCI: 0000:03:00.0
PCI: 0000:03:00.1
PCI: 0000:03:00.0
PCI: 0000:03:00.1



```sh
/opt/mellanox/doca/tools/doca_caps --pci-addr 03:00.0 --lib compress
```

PCI: 0000:03:00.0
    compress
        task_compress_deflate                         supported
        task_compress_deflate_get_max_buf_size        2097152
        task_compress_deflate_get_max_buf_list_len    256
        task_decompress_deflate                       supported
        task_decompress_deflate_get_max_buf_size      2097152
        task_decompress_deflate_get_max_buf_list_len  256
        task_decompress_lz4_stream                    unsupported
        task_decompress_lz4_stream_get_max_buf_size   0
        task_decompress_lz4_stream_get_max_buf_list_len0
        task_decompress_lz4_block                     unsupported
        task_decompress_lz4_block_get_max_buf_size    0
        task_decompress_lz4_block_get_max_buf_list_len0
        max_num_tasks                                 65536
PCI: 0000:03:00.0
    compress
        task_compress_deflate                         supported
        task_compress_deflate_get_max_buf_size        2097152
        task_compress_deflate_get_max_buf_list_len    256
        task_decompress_deflate                       supported
        task_decompress_deflate_get_max_buf_size      2097152
        task_decompress_deflate_get_max_buf_list_len  256
        task_decompress_lz4_stream                    unsupported
        task_decompress_lz4_stream_get_max_buf_size   0
        task_decompress_lz4_stream_get_max_buf_list_len0
        task_decompress_lz4_block                     unsupported
        task_decompress_lz4_block_get_max_buf_size    0
        task_decompress_lz4_block_get_max_buf_list_len0
        max_num_tasks                                 65536
team1@localhost:~/hc_lab_dpu$ 




```sh
lspci -Dnn
```

0000:00:00.0 PCI bridge [0604]: Mellanox Technologies MT42822 BlueField-2 SoC Crypto enabled [15b3:a2d4] (rev 01)
0000:01:00.0 PCI bridge [0604]: Mellanox Technologies MT42822 Family [BlueField-2 SoC PCIe Bridge] [15b3:1978] (rev 01)
0000:02:00.0 PCI bridge [0604]: Mellanox Technologies MT42822 Family [BlueField-2 SoC PCIe Bridge] [15b3:1978] (rev 01)
0000:03:00.0 Ethernet controller [0200]: Mellanox Technologies MT42822 BlueField-2 integrated ConnectX-6 Dx network controller [15b3:a2d6] (rev 01)
0000:03:00.1 Ethernet controller [0200]: Mellanox Technologies MT42822 BlueField-2 integrated ConnectX-6 Dx network controller [15b3:a2d6] (rev 01)
0000:03:00.2 Ethernet controller [0200]: Mellanox Technologies BlueField DPU Family Auxiliary Communication Channel [BlueField Family] [15b3:c2d1] (rev 01)

