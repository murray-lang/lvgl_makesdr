/**
 * @file agc_menu_gen.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "agc_menu_private_gen.h"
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

void agc_menu_constructor_hook(lv_obj_t * obj);
void agc_menu_destructor_hook(lv_obj_t * obj);
void agc_menu_event_hook(lv_event_t * e);

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void agc_menu_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void agc_menu_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void agc_menu_event(const lv_obj_class_t * class_p, lv_event_t * e);
static void agc_menu_set_subject_cb(lv_event_t * e);
static void agc_menu_set_subject_cb_2(lv_event_t * e);
static void agc_menu_set_subject_cb_3(lv_event_t * e);
static void agc_menu_set_subject_cb_4(lv_event_t * e);
static void agc_menu_set_subject_cb_5(lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t agc_menu_class = {
    .base_class = &lv_obj_class,
    .constructor_cb = agc_menu_constructor,
    .destructor_cb = agc_menu_destructor,
    .event_cb = agc_menu_event,
    .instance_size = sizeof(agc_menu_t),
    .editable = 1,
    .name = "agc_menu"
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * agc_menu_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(&agc_menu_class, parent);
    lv_obj_class_init_obj(obj);

    return obj;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void agc_menu_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    agc_menu_t * widget = (agc_menu_t *)obj;

    static bool style_inited = false;

    if (!style_inited) {

        style_inited = true;
    }

    lv_obj_t * the_root = NULL;
    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_set_width(obj, lv_pct(100));
        lv_obj_set_height(obj, lv_pct(100));

        lv_obj_t * agc_list = list_create(obj, 0, 0, LV_FLEX_FLOW_COLUMN_WRAP);
        lv_obj_set_name(agc_list, "agc_list");
        lv_obj_set_width(agc_list, lv_pct(100));
        lv_obj_set_height(agc_list, LV_SIZE_CONTENT);
        lv_obj_set_align(agc_list, LV_ALIGN_BOTTOM_LEFT);
        widget->agc_list = agc_list;
        lv_obj_add_style(agc_list, &style_screen_dark, 0);
        lv_obj_set_style_enabled(agc_list, &style_screen_dark, 0, true);
        lv_obj_add_event_cb(agc_list, agc_menu_set_subject_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_t * list_item_0 = list_item_create(agc_list, "Off", "", NULL);
        lv_obj_set_event_bubble(list_item_0, true);
        widget->list_item_0 = list_item_0;
        lv_obj_bind_state_if_eq(list_item_0, subject_agc_speed, LV_STATE_CHECKED, 0);
        lv_obj_add_event_cb(list_item_0, agc_menu_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * list_item_1 = list_item_create(agc_list, "Slow", "", NULL);
        lv_obj_set_event_bubble(list_item_1, true);
        widget->list_item_1 = list_item_1;
        lv_obj_bind_state_if_eq(list_item_1, subject_agc_speed, LV_STATE_CHECKED, 1);
        lv_obj_add_event_cb(list_item_1, agc_menu_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * list_item_2 = list_item_create(agc_list, "Medium", "", NULL);
        lv_obj_set_event_bubble(list_item_2, true);
        widget->list_item_2 = list_item_2;
        lv_obj_bind_state_if_eq(list_item_2, subject_agc_speed, LV_STATE_CHECKED, 2);
        lv_obj_add_event_cb(list_item_2, agc_menu_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        lv_obj_t * list_item_3 = list_item_create(agc_list, "Fast", "", NULL);
        lv_obj_set_event_bubble(list_item_3, true);
        widget->list_item_3 = list_item_3;
        lv_obj_bind_state_if_eq(list_item_3, subject_agc_speed, LV_STATE_CHECKED, 3);
        lv_obj_add_event_cb(list_item_3, agc_menu_set_subject_cb_5, LV_EVENT_CLICKED, NULL);

        the_root = obj;
    }
    #endif
    agc_menu_constructor_hook(obj);

    LV_TRACE_OBJ_CREATE("finished");
}

static void agc_menu_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    agc_menu_destructor_hook(obj);
}

static void agc_menu_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;

    /* Call the ancestor's event handler */
    res = lv_obj_event_base(&agc_menu_class, e);
    if(res != LV_RESULT_OK) return;

    agc_menu_event_hook(e);
}

static void agc_menu_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(active_menu_id, -1);
}

static void agc_menu_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_agc_speed, 0);
}

static void agc_menu_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_agc_speed, 1);
}

static void agc_menu_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_agc_speed, 2);
}

static void agc_menu_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_agc_speed, 3);
}
