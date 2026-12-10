/**
 * @file bottom_bar_gen.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "bottom_bar_private_gen.h"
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

void bottom_bar_constructor_hook(lv_obj_t * obj);
void bottom_bar_destructor_hook(lv_obj_t * obj);
void bottom_bar_event_hook(lv_event_t * e);

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void bottom_bar_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void bottom_bar_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void bottom_bar_event(const lv_obj_class_t * class_p, lv_event_t * e);
static void bottom_bar_band_button_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void bottom_bar_set_subject_cb(lv_event_t * e);
static void bottom_bar_set_subject_cb_2(lv_event_t * e);
static void bottom_bar_mode_button_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void bottom_bar_set_subject_cb_3(lv_event_t * e);
static void bottom_bar_set_subject_cb_4(lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t bottom_bar_class = {
    .base_class = &lv_obj_class,
    .constructor_cb = bottom_bar_constructor,
    .destructor_cb = bottom_bar_destructor,
    .event_cb = bottom_bar_event,
    .instance_size = sizeof(bottom_bar_t),
    .editable = 1,
    .name = "bottom_bar"
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * bottom_bar_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(&bottom_bar_class, parent);
    lv_obj_class_init_obj(obj);

    return obj;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void bottom_bar_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    bottom_bar_t * widget = (bottom_bar_t *)obj;
    static lv_style_t style_button;
    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_button);

        lv_style_set_height(&style_button, 30);
        lv_style_set_width(&style_button, LV_SIZE_CONTENT);
        lv_style_set_pad_hor(&style_button, 11);

        style_inited = true;
    }

    lv_obj_t * the_root = NULL;
    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_set_width(obj, lv_pct(100));
        lv_obj_set_height(obj, 38);

        lv_obj_add_style(obj, &style_screen_dark, 0);
        lv_obj_set_style_enabled(obj, &style_screen_dark, 0, true);
        lv_obj_t * lv_obj_0 = lv_obj_create(obj);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, lv_pct(100));
        lv_obj_set_style_pad_all(lv_obj_0, SPACE_SM, 0);
        widget->lv_obj_0 = lv_obj_0;
        lv_obj_add_style(lv_obj_0, &style_screen_dark, 0);
        lv_obj_set_style_enabled(lv_obj_0, &style_screen_dark, 0, true);
        lv_obj_t * settings_button = button_create(lv_obj_0, "", icon_settings, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(settings_button, "settings_button");
        lv_obj_set_x(settings_button, MENU_SETTINGS_X);
        widget->settings_button = settings_button;
        lv_obj_add_style(settings_button, &style_button, 0);

        lv_obj_t * band_button = button_create(lv_obj_0, lv_subject_get_string(subject_band), NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(band_button, "band_button");
        lv_obj_set_x(band_button, lv_pct(9));
        lv_subject_add_observer_obj(subject_band, bottom_bar_band_button_text_binding_cb, band_button, NULL);
        widget->band_button = band_button;
        lv_obj_add_style(band_button, &style_button, 0);
        lv_obj_add_event_cb(band_button, bottom_bar_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * agc_button = button_create(lv_obj_0, "", NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(agc_button, "agc_button");
        lv_obj_set_x(agc_button, MENU_AGC_X);
        widget->agc_button = agc_button;
        lv_obj_add_style(agc_button, &style_button, 0);
        lv_obj_add_event_cb(agc_button, bottom_bar_set_subject_cb_2, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(agc_button);
        lv_label_set_text(lv_label_0, "Off");
        widget->lv_label_0 = lv_label_0;
        lv_obj_bind_flag_if_not_eq(lv_label_0, subject_agc_speed, LV_OBJ_FLAG_HIDDEN, 0);

        lv_obj_t * lv_label_1 = lv_label_create(agc_button);
        lv_label_set_text(lv_label_1, "Slow");
        widget->lv_label_1 = lv_label_1;
        lv_obj_bind_flag_if_not_eq(lv_label_1, subject_agc_speed, LV_OBJ_FLAG_HIDDEN, 1);

        lv_obj_t * lv_label_2 = lv_label_create(agc_button);
        lv_label_set_text(lv_label_2, "Med");
        widget->lv_label_2 = lv_label_2;
        lv_obj_bind_flag_if_not_eq(lv_label_2, subject_agc_speed, LV_OBJ_FLAG_HIDDEN, 2);

        lv_obj_t * lv_label_3 = lv_label_create(agc_button);
        lv_label_set_text(lv_label_3, "Fast");
        widget->lv_label_3 = lv_label_3;
        lv_obj_bind_flag_if_not_eq(lv_label_3, subject_agc_speed, LV_OBJ_FLAG_HIDDEN, 3);

        lv_obj_t * mode_button = button_create(lv_obj_0, lv_subject_get_string(subject_mode), NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(mode_button, "mode_button");
        lv_obj_set_x(mode_button, MENU_MODE_X);
        lv_subject_add_observer_obj(subject_mode, bottom_bar_mode_button_text_binding_cb, mode_button, NULL);
        widget->mode_button = mode_button;
        lv_obj_add_style(mode_button, &style_button, 0);
        lv_obj_add_event_cb(mode_button, bottom_bar_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * volume_button = button_create(lv_obj_0, "", icon_volume, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(volume_button, "volume_button");
        lv_obj_set_x(volume_button, MENU_VOLUME_X);
        widget->volume_button = volume_button;
        lv_obj_add_style(volume_button, &style_button, 0);
        lv_obj_add_event_cb(volume_button, bottom_bar_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        the_root = obj;
    }
    #endif
    bottom_bar_constructor_hook(obj);

    LV_TRACE_OBJ_CREATE("finished");
}

static void bottom_bar_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    bottom_bar_destructor_hook(obj);
}

static void bottom_bar_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;

    /* Call the ancestor's event handler */
    res = lv_obj_event_base(&bottom_bar_class, e);
    if(res != LV_RESULT_OK) return;

    bottom_bar_event_hook(e);
}

static void bottom_bar_band_button_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    button_set_text(obj, lv_subject_get_string(subject_band));
}

static void bottom_bar_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(active_menu_id, lv_subject_get_int(menu_band_id));
}

static void bottom_bar_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(active_menu_id, lv_subject_get_int(menu_agc_id));
}

static void bottom_bar_mode_button_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    button_set_text(obj, lv_subject_get_string(subject_mode));
}

static void bottom_bar_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(active_menu_id, lv_subject_get_int(menu_mode_id));
}

static void bottom_bar_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(active_menu_id, lv_subject_get_int(menu_volume_id));
}
