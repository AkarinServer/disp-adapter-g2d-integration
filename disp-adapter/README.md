# DISP Adapter

Kernel module providing `/dev/disp` compatibility layer for applications expecting traditional Allwinner display interfaces.

## Building

```bash
make
sudo insmod disp_adapter.ko
```

## Device Node

If the device node is not automatically created:

```bash
sudo mknod /dev/disp c $(cat /sys/class/disp_adapter/disp/dev | cut -d: -f1) $(cat /sys/class/disp_adapter/disp/dev | cut -d: -f2)
sudo chmod 666 /dev/disp
```

## Verification

```bash
# Check module loaded
lsmod | grep disp_adapter

# Check device node
ls -l /dev/disp
```

