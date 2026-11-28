/* Dongle icon, drawn on the top-band canvas (portrait, not rotated). -- 10x16, 1 bit */

#include <lvgl.h>

#ifndef LV_ATTRIBUTE_MEM_ALIGN
#define LV_ATTRIBUTE_MEM_ALIGN
#endif

#ifndef LV_ATTRIBUTE_IMG_DONGLE_ICON
#define LV_ATTRIBUTE_IMG_DONGLE_ICON
#endif

const LV_ATTRIBUTE_MEM_ALIGN LV_ATTRIBUTE_LARGE_CONST LV_ATTRIBUTE_IMG_DONGLE_ICON uint8_t
    dongle_icon_map[] = {
#if CONFIG_NICE_VIEW_CUSTOM_INVERTED
        0x00, 0x00, 0x00, 0xff, /* index 0: background (black) */
        0xff, 0xff, 0xff, 0xff, /* index 1: foreground (white) */
#else
        0xff, 0xff, 0xff, 0xff, /* index 0: background (white) */
        0x00, 0x00, 0x00, 0xff, /* index 1: foreground (black) */
#endif

        0x3f, 0x00, 0x21, 0x00, 0x2d, 0x00, 0x21, 0x00, 0x3f, 0x00, 0x7f, 0x80, 0x40, 0x80, 0x40, 0x80,
        0x4c, 0x80, 0x4c, 0x80, 0x40, 0x80, 0x40, 0x80, 0x40, 0x80, 0x40, 0x80, 0x7f, 0x80, 0x00, 0x00,
};

const lv_image_dsc_t dongle_icon = {
    .header.magic = LV_IMAGE_HEADER_MAGIC,
    .header.cf = LV_COLOR_FORMAT_I1,
    .header.w = 10,
    .header.h = 16,
    .header.stride = 2,
    .data_size = sizeof(dongle_icon_map),
    .data = dongle_icon_map,
};
