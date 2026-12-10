/**
 * @file panadapter.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "panadapter_private_gen.h"
#include "../../lvgl_makesdr.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void panadapter_constructor_hook(lv_obj_t * obj)
{
    panadapter_t * widget = (panadapter_t *)obj;
    widget->cursor_obj = NULL;
    widget->clicked_index = -1;
}

void panadapter_destructor_hook(lv_obj_t * obj)
{
    LV_UNUSED(obj);
}

void panadapter_event_hook(lv_event_t * e)
{
    LV_UNUSED(e);
}

void panadapter_set_values(lv_obj_t * panadapter, const uint8_t * values, uint32_t count)
{
    if(panadapter == NULL || values == NULL || count == 0) return;

    panadapter_t * widget = (panadapter_t *)panadapter;
    lv_obj_t * chart = widget->panadapter_chart;

    lv_chart_series_t * series = lv_chart_get_series_next(chart, NULL);
    if(series == NULL) return;

    /* Resize the chart's point count to match the number of values */
    lv_chart_set_point_count(chart, count);

    for(uint32_t i = 0; i < count; i++) {
        lv_chart_set_value_by_id(chart, series, i, (int32_t)values[i]);
    }
    lv_chart_refresh(chart);
}

void panadapter_set_bins(lv_obj_t * panadapter, const void * bins)
{
    if(lv_image_src_get_type(bins) != LV_IMAGE_SRC_VARIABLE) return;

    const lv_image_dsc_t * dsc = (const lv_image_dsc_t *)bins;
    panadapter_set_values(panadapter, dsc->data, dsc->data_size);
}

void panadapter_set_cursor(lv_obj_t * panadapter, int32_t cursor)
{
    panadapter_t * widget = (panadapter_t *)panadapter;
    lv_obj_t * chart = widget->panadapter_chart;

    if(widget->cursor_obj == NULL) {
        widget->cursor_obj = lv_chart_add_cursor(chart, lv_palette_main(LV_PALETTE_RED), LV_DIR_VER);
    }
    if(cursor >= 0) {
        lv_chart_series_t * series = lv_chart_get_series_next(chart, NULL);
        lv_chart_set_cursor_point(chart, widget->cursor_obj, series, cursor);
    }
    else {
        lv_chart_set_cursor_point(chart, widget->cursor_obj, NULL, LV_CHART_POINT_NONE);
    }
}

int32_t panadapter_get_clicked_index(const lv_obj_t * panadapter)
{
    if(panadapter == NULL || !lv_obj_check_type(panadapter, &panadapter_class)) return -1;
    return ((const panadapter_t *)panadapter)->clicked_index;
}

void on_panadapter_clicked(lv_event_t * e)
{
    lv_obj_t * chart = lv_event_get_target_obj(e);
    uint32_t pressed_id = lv_chart_get_pressed_point(chart);

    if(pressed_id == LV_CHART_POINT_NONE) {
        return;
    }

    /* Get the single series on the chart */
    lv_chart_series_t * ser = lv_chart_get_series_next(chart, NULL);
    if(ser == NULL) {
        return;
    }

    /* Account for circular update mode offset (0 in default shift mode) */
    uint32_t start = lv_chart_get_x_start_point(chart, ser);
    uint32_t count = lv_chart_get_point_count(chart);
    uint32_t series_idx = (start + pressed_id) % count;

    /* Per instance: tell whoever is listening on this panadapter */
    lv_obj_t * panadapter = lv_obj_get_parent(chart);
    if(panadapter != NULL && lv_obj_check_type(panadapter, &panadapter_class)) {
        ((panadapter_t *)panadapter)->clicked_index = (int32_t)series_idx;
        lv_obj_send_event(panadapter, LV_EVENT_VALUE_CHANGED, NULL);
    }

    /* Project-wide subject, kept for existing observers */
    lv_subject_set_int(panadapter_clicked_index, (int32_t)series_idx);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/