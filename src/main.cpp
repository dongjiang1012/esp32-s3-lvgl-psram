#include <lvgl.h>
#include "FT6336.h"

LV_IMAGE_DECLARE(gif_img_dsc);

#define TOUCH_SDA 10
#define TOUCH_SCL 13
#define TOUCH_INT 12
#define TOUCH_RST 9
#define TFT_HOR_RES   240
#define TFT_VER_RES   320
#define TFT_ROTATION  LV_DISPLAY_ROTATION_0

#define DRAW_BUF_SIZE (TFT_HOR_RES * TFT_VER_RES / 2 * (LV_COLOR_DEPTH / 8))
uint32_t draw_buf[DRAW_BUF_SIZE / 4];

FT6336 ft(TOUCH_SDA, TOUCH_SCL, TOUCH_INT, TOUCH_RST, TFT_HOR_RES, TFT_VER_RES);

void my_touchpad_read(lv_indev_t *indev, lv_indev_data_t *data)
{
    ft.read();
    if (!ft.isTouched) {
        data->state = LV_INDEV_STATE_RELEASED;
    } else {
        data->state = LV_INDEV_STATE_PRESSED;
        data->point.x = ft.points[0].x;
        data->point.y = ft.points[0].y;
    }
}

static uint32_t my_tick(void)
{
    return millis();
}

void setup()
{
    Serial.begin(115200);

    lv_init();
    ft.begin();

    lv_tick_set_cb(my_tick);

    lv_display_t *disp = lv_tft_espi_create(TFT_HOR_RES, TFT_VER_RES, draw_buf, sizeof(draw_buf));
    lv_display_set_rotation(disp, TFT_ROTATION);

    lv_indev_t *indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, my_touchpad_read);

    /* ---- UI ---- */
    lv_obj_t *scr = lv_screen_active();

    /* GIF 动画 */
    Serial.printf("GIF data size: %u bytes\n", gif_img_dsc.data_size);
    Serial.printf("GIF data addr: %p\n", gif_img_dsc.data);

    lv_obj_t *gif = lv_gif_create(scr);
    lv_gif_set_src(gif, &gif_img_dsc);

    if(lv_gif_is_loaded(gif)) {
        Serial.println("GIF loaded OK!");
    } else {
        Serial.println("GIF load FAILED!");
    }
    lv_obj_center(gif);
}

void loop()
{
    lv_timer_handler();
    delay(5);
}
