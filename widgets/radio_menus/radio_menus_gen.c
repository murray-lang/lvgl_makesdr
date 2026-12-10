/**
 * @file radio_menus_gen.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "radio_menus_private_gen.h"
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

void radio_menus_constructor_hook(lv_obj_t * obj);
void radio_menus_destructor_hook(lv_obj_t * obj);
void radio_menus_event_hook(lv_event_t * e);

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void radio_menus_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void radio_menus_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void radio_menus_event(const lv_obj_class_t * class_p, lv_event_t * e);
static void radio_menus_dismiss_backdrop_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void radio_menus_set_subject_cb(lv_event_t * e);
static void radio_menus_band_menu_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void radio_menus_mode_menu_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void radio_menus_agc_menu_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void radio_menus_levels_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t radio_menus_class = {
    .base_class = &lv_obj_class,
    .constructor_cb = radio_menus_constructor,
    .destructor_cb = radio_menus_destructor,
    .event_cb = radio_menus_event,
    .instance_size = sizeof(radio_menus_t),
    .editable = 1,
    .name = "radio_menus"
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * radio_menus_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(&radio_menus_class, parent);
    lv_obj_class_init_obj(obj);

    return obj;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void radio_menus_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    radio_menus_t * widget = (radio_menus_t *)obj;
    static lv_style_t style_transparent;
    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_transparent);

        lv_style_set_bg_opa(&style_transparent, 0);
        lv_style_set_border_width(&style_transparent, 0);
        lv_style_set_pad_all(&style_transparent, 0);

        style_inited = true;
    }

    lv_obj_t * the_root = NULL;
    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_set_width(obj, lv_pct(100));
        lv_obj_set_height(obj, lv_pct(100));
        lv_obj_set_clickable(obj, false);

        lv_obj_add_style(obj, &style_transparent, 0);
        lv_obj_t * dismiss_backdrop = lv_obj_create(obj);
        lv_obj_set_name(dismiss_backdrop, "dismiss_backdrop");
        lv_obj_set_width(dismiss_backdrop, lv_pct(100));
        lv_obj_set_height(dismiss_backdrop, lv_pct(100));
        lv_obj_set_clickable(dismiss_backdrop, true);
        lv_subject_add_observer_obj(active_menu_id, radio_menus_dismiss_backdrop_hidden_binding_cb, dismiss_backdrop, NULL);
        lv_obj_set_style_bg_opa(dismiss_backdrop, 0, 0);
        widget->dismiss_backdrop = dismiss_backdrop;
        lv_obj_add_event_cb(dismiss_backdrop, radio_menus_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * band_menu = band_menu_create(obj);
        lv_obj_set_name(band_menu, "band_menu");
        lv_obj_set_x(band_menu, MENU_BAND_X);
        lv_obj_set_width(band_menu, 100);
        lv_obj_set_align(band_menu, LV_ALIGN_BOTTOM_LEFT);
        lv_subject_add_observer_obj(active_menu_id, radio_menus_band_menu_hidden_binding_cb, band_menu, NULL);
        lv_subject_add_observer_obj(menu_band_id, radio_menus_band_menu_hidden_binding_cb, band_menu, NULL);
        widget->band_menu = band_menu;

        lv_obj_t * mode_menu = mode_menu_create(obj);
        lv_obj_set_name(mode_menu, "mode_menu");
        lv_obj_set_x(mode_menu, MENU_MODE_X);
        lv_obj_set_width(mode_menu, 100);
        lv_obj_set_align(mode_menu, LV_ALIGN_BOTTOM_LEFT);
        lv_subject_add_observer_obj(active_menu_id, radio_menus_mode_menu_hidden_binding_cb, mode_menu, NULL);
        lv_subject_add_observer_obj(menu_mode_id, radio_menus_mode_menu_hidden_binding_cb, mode_menu, NULL);
        widget->mode_menu = mode_menu;

        lv_obj_t * agc_menu = agc_menu_create(obj);
        lv_obj_set_name(agc_menu, "agc_menu");
        lv_obj_set_x(agc_menu, MENU_AGC_X);
        lv_obj_set_width(agc_menu, 110);
        lv_obj_set_align(agc_menu, LV_ALIGN_BOTTOM_LEFT);
        lv_subject_add_observer_obj(active_menu_id, radio_menus_agc_menu_hidden_binding_cb, agc_menu, NULL);
        lv_subject_add_observer_obj(menu_agc_id, radio_menus_agc_menu_hidden_binding_cb, agc_menu, NULL);
        widget->agc_menu = agc_menu;

        lv_obj_t * levels = levels_create(obj);
        lv_obj_set_name(levels, "levels");
        lv_obj_set_width(levels, lv_pct(60));
        lv_obj_set_align(levels, LV_ALIGN_BOTTOM_RIGHT);
        lv_subject_add_observer_obj(active_menu_id, radio_menus_levels_hidden_binding_cb, levels, NULL);
        lv_subject_add_observer_obj(menu_volume_id, radio_menus_levels_hidden_binding_cb, levels, NULL);
        widget->levels = levels;

        the_root = obj;
    }
    #endif
    radio_menus_constructor_hook(obj);

    LV_TRACE_OBJ_CREATE("finished");
}

static void radio_menus_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    radio_menus_destructor_hook(obj);
}

static void radio_menus_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;

    /* Call the ancestor's event handler */
    res = lv_obj_event_base(&radio_menus_class, e);
    if(res != LV_RESULT_OK) return;

    radio_menus_event_hook(e);
}

static void radio_menus_dismiss_backdrop_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(active_menu_id) == -1);
}

static void radio_menus_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(active_menu_id, -1);
}

static void radio_menus_band_menu_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(active_menu_id) != lv_subject_get_int(menu_band_id));
}

static void radio_menus_mode_menu_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(active_menu_id) != lv_subject_get_int(menu_mode_id));
}

static void radio_menus_agc_menu_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(active_menu_id) != lv_subject_get_int(menu_agc_id));
}

static void radio_menus_levels_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(active_menu_id) != lv_subject_get_int(menu_volume_id));
}
