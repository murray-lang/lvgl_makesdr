/**
 * @file iq_radio_face_gen.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "iq_radio_face_private_gen.h"
#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif
#include "../../lvgl_makesdr.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/

void iq_radio_face_constructor_hook(lv_obj_t * obj);
void iq_radio_face_destructor_hook(lv_obj_t * obj);
void iq_radio_face_event_hook(lv_event_t * e);

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void iq_radio_face_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void iq_radio_face_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void iq_radio_face_event(const lv_obj_class_t * class_p, lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t iq_radio_face_class = {
    .base_class = &lv_obj_class,
    .constructor_cb = iq_radio_face_constructor,
    .destructor_cb = iq_radio_face_destructor,
    .event_cb = iq_radio_face_event,
    .instance_size = sizeof(iq_radio_face_t),
    .editable = 1,
    .name = "iq_radio_face"
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * iq_radio_face_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(&iq_radio_face_class, parent);
    lv_obj_class_init_obj(obj);

    return obj;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void iq_radio_face_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    iq_radio_face_t * widget = (iq_radio_face_t *)obj;

    static bool style_inited = false;

    if (!style_inited) {

        style_inited = true;
    }

    lv_obj_t * the_root = NULL;
    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_set_width(obj, lv_pct(100));
        lv_obj_set_height(obj, lv_pct(100));

        lv_obj_t * container_1 = lv_obj_create(obj);
        lv_obj_set_name(container_1, "container_1");
        static const int32_t container_1_style_grid_column_dsc_array_0[] = {LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
        lv_obj_set_style_grid_column_dsc_array(container_1, container_1_style_grid_column_dsc_array_0, 0);
        static const int32_t container_1_style_grid_row_dsc_array_0[] = {32, LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
        lv_obj_set_style_grid_row_dsc_array(container_1, container_1_style_grid_row_dsc_array_0, 0);
        lv_obj_set_style_pad_column(container_1, 4, 0);
        lv_obj_set_style_pad_row(container_1, 1, 0);
        lv_obj_set_style_layout(container_1, LV_LAYOUT_GRID, 0);
        lv_obj_set_width(container_1, lv_pct(100));
        lv_obj_set_height(container_1, lv_pct(100));
        widget->container_1 = container_1;
        lv_obj_add_style(container_1, &style_screen_dark, 0);
        lv_obj_set_style_enabled(container_1, &style_screen_dark, 0, true);
        lv_obj_t * top_bar_0 = top_bar_create(container_1);
        lv_obj_set_style_grid_cell_x_align(top_bar_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(top_bar_0, 0, 0);
        lv_obj_set_style_grid_cell_y_align(top_bar_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(top_bar_0, 0, 0);
        widget->top_bar_0 = top_bar_0;

        lv_obj_t * spectrum_display = spectrum_display_create(container_1);
        lv_obj_set_name(spectrum_display, "spectrum_display");
        lv_obj_set_style_grid_cell_x_align(spectrum_display, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(spectrum_display, 0, 0);
        lv_obj_set_style_grid_cell_y_align(spectrum_display, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(spectrum_display, 1, 0);
        widget->spectrum_display = spectrum_display;

        the_root = obj;
    }
    #endif
    iq_radio_face_constructor_hook(obj);

    LV_TRACE_OBJ_CREATE("finished");
}

static void iq_radio_face_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    iq_radio_face_destructor_hook(obj);
}

static void iq_radio_face_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;

    /* Call the ancestor's event handler */
    res = lv_obj_event_base(&iq_radio_face_class, e);
    if(res != LV_RESULT_OK) return;

    iq_radio_face_event_hook(e);
}

