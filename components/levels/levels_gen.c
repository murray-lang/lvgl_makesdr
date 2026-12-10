/**
 * @file levels_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "levels_gen.h"
#include "../../lvgl_makesdr.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * levels_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "levels_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 50);

        lv_obj_add_style(lv_obj_0, &style_screen_dark, 0);
        lv_obj_set_style_enabled(lv_obj_0, &style_screen_dark, 0, true);
        lv_obj_t * panel_0 = panel_create(lv_obj_0, SPACE_LG, SPACE_LG, LV_FLEX_FLOW_COLUMN, 0);
        lv_obj_set_width(panel_0, lv_pct(100));
        lv_obj_add_style(panel_0, &style_screen_dark, 0);
        lv_obj_set_style_enabled(panel_0, &style_screen_dark, 0, true);
        lv_obj_t * slider_0 = slider_create(panel_0, subject_volume, 0, 100, COLOR_ACCENT);
        lv_obj_set_width(slider_0, lv_pct(100));
        lv_obj_set_height(slider_0, LV_SIZE_CONTENT);
        lv_obj_t * lv_label_0 = lv_label_create(slider_0);
        lv_label_set_text(lv_label_0, "Volume");
        lv_obj_set_style_pad_left(lv_label_0, 10, 0);

        lv_obj_t * lv_label_1 = lv_label_create(slider_0);
        lv_label_bind_text(lv_label_1, subject_volume, "%d%%");
        lv_obj_set_style_align(lv_label_1, LV_ALIGN_CENTER, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

