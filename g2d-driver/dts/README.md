# Device Tree Files

This directory contains device tree configuration files for G2D on Allwinner D1.

## g2d-d1-active.dtsi

Main device tree include file for G2D on D1. This should be included in your main device tree file.

**Usage**:
1. Include this file in your main device tree (e.g., `sun20i-d1-lichee-rv-dock.dts`)
2. Or manually add the G2D node to your device tree

**Example**:
```dts
/include/ "g2d-d1-active.dtsi"
```

Or manually:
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

## Other Files

- `g2d-d1.dtsi`: Alternative configuration
- `sun20i-d1.dtsi`: D1 base device tree reference
- `sun20i-d1s.dtsi`: D1S variant reference
- `sunxi-d1-t113.dtsi`: T113 variant reference

