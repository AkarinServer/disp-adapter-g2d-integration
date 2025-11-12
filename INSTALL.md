# Installation Guide

## Quick Start

### 1. Build and Install G2D Driver

```bash
cd g2d-driver
make
sudo insmod g2d_23.ko
```

### 2. Configure Device Tree

Add G2D node to your device tree (see `g2d-driver/dts/g2d-d1-active.dtsi`), compile, install, and reboot.

### 3. Build and Install DISP Adapter

```bash
cd ../disp-adapter
make
sudo insmod disp_adapter.ko
sudo mknod /dev/disp c $(cat /sys/class/disp_adapter/disp/dev | cut -d: -f1) $(cat /sys/class/disp_adapter/disp/dev | cut -d: -f2)
sudo chmod 666 /dev/disp
```

### 4. Patch and Build fbturbo

```bash
cd fbturbo-source
patch -p1 < ../fbturbo-patch/sunxi_disp.patch
./autogen.sh && ./configure && make
sudo make install
sudo cp /usr/local/lib/xorg/modules/drivers/fbturbo_drv.so /usr/lib/xorg/modules/drivers/
```

### 5. Configure X Server

Create `/etc/X11/xorg.conf.d/10-d1.conf`:

```
Section "Device"
    Identifier "Allwinner D1"
    Driver "fbturbo"
    Option "fbdev" "/dev/fb0"
    Option "ShadowFB" "false"
EndSection
```

Restart X server and verify:

```bash
tail /var/log/Xorg.0.log | grep "G2D acceleration"
```

