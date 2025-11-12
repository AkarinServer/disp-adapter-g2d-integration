# fbturbo Patch

Patches for fbturbo Xorg driver to work with DRM-based systems.

## Applying the Patch

```bash
cd fbturbo-source
patch -p1 < ../fbturbo-patch/sunxi_disp.patch
```

## Changes

- Makes `/dev/disp` optional (continues if not available)
- Handles `FBIOGET_LAYER_HDL` failure gracefully
- Allows G2D acceleration without traditional display framework

## Building fbturbo

After applying the patch:

```bash
./autogen.sh
./configure
make
sudo make install
sudo cp /usr/local/lib/xorg/modules/drivers/fbturbo_drv.so /usr/lib/xorg/modules/drivers/
```

