/*
 * DISP type definitions (from sunxi_display2.h)
 * These definitions must match those used by fbturbo
 */

#ifndef DISP_TYPES_H
#define DISP_TYPES_H

#include <linux/types.h>

/* DISP pixel formats */
enum disp_pixel_format {
    DISP_FORMAT_ARGB_8888 = 0x00,
    DISP_FORMAT_ABGR_8888 = 0x01,
    DISP_FORMAT_RGBA_8888 = 0x02,
    DISP_FORMAT_BGRA_8888 = 0x03,
    DISP_FORMAT_XRGB_8888 = 0x04,
    DISP_FORMAT_XBGR_8888 = 0x05,
    DISP_FORMAT_RGBX_8888 = 0x06,
    DISP_FORMAT_BGRX_8888 = 0x07,
    DISP_FORMAT_RGB_888 = 0x08,
    DISP_FORMAT_BGR_888 = 0x09,
    DISP_FORMAT_RGB_565 = 0x0a,
    DISP_FORMAT_BGR_565 = 0x0b,
};

/* DISP buffer flags */
#define DISP_BF_NORMAL 0
#define DISP_SCAN_PROGRESSIVE 0

/* Rectangle structure */
struct disp_rect {
    int x;
    int y;
    unsigned int width;
    unsigned int height;
};

/* Rectangle size */
struct disp_rectsz {
    unsigned int width;
    unsigned int height;
};

/* Framebuffer information */
struct disp_fb {
    unsigned long long addr[3];  /* 物理地址 */
    struct disp_rectsz size[3];
    unsigned int align[3];
    enum disp_pixel_format format;
    unsigned int seq;
    unsigned int flags;
    unsigned int scan;
};

/* Layer mode */
enum disp_layer_mode {
    LAYER_MODE_BUFFER = 0,
    LAYER_MODE_COLOR = 1,
};

/* Layer information */
struct disp_layer_info {
    enum disp_layer_mode mode;
    unsigned int id;
    struct disp_rect screen_win;
    struct disp_fb fb;
    int zorder;
    unsigned char alpha_mode;
    unsigned char alpha_value;
};

/* Layer configuration */
struct disp_layer_config {
    unsigned int channel;  /* 混合通道 */
    unsigned int layer_id; /* 层索引 */
    unsigned int enable;
    struct disp_layer_info info;
};

#endif /* DISP_TYPES_H */

