# G2D Driver for Allwinner D1

Kernel module providing G2D (Graphics 2D) hardware acceleration for Allwinner D1 SoC.

## Building

### On Target System

```bash
make
sudo insmod g2d_23.ko
```

### Cross-compilation

```bash
./build_d1.sh
```

## Device Tree

Add the G2D node to your device tree. See `dts/g2d-d1-active.dtsi` for reference.

The device tree node should be added to your main device tree file (e.g., `sun20i-d1-lichee-rv-dock.dts`):

```dts
&soc {
    g2d: g2d@01480000 {
        compatible = "allwinner,sunxi-g2d";
        reg = <0x0 0x01480000 0x0 0xbffff>;
        interrupts = <0x5 0x4>;
        clocks = <&ccu CLK_BUS_G2D>, <&ccu CLK_G2D>;
        clock-names = "bus", "mod";
        resets = <&ccu RST_BUS_G2D>;
        status = "okay";
    };
};
```

After modifying the device tree, compile and install:

```bash
dtc -I dts -O dtb -o sun20i-d1-lichee-rv-dock.dtb sun20i-d1-lichee-rv-dock.dts
sudo cp sun20i-d1-lichee-rv-dock.dtb /boot/dtbs/$(uname -r)/allwinner/
```

Then reboot.

## Verification

```bash
# Check module loaded
lsmod | grep g2d

# Check device node
ls -l /dev/g2d

# Check kernel logs
dmesg | grep g2d
```

