/**
 * @file radio_menus_private_gen.h
 *
 */

#ifndef LVGL_PRO_RADIO_MENUS_PRIVATE_GEN_H
#define LVGL_PRO_RADIO_MENUS_PRIVATE_GEN_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl_private.h"
#else
    #include "lvgl_private/lvgl_private.h"
#endif
#include "radio_menus.h"

/*********************
 *      DEFINES
 *********************/

#ifndef RADIO_MENUS_USER_DATA
#define RADIO_MENUS_USER_DATA
#endif

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    lv_obj_t obj;  /* Base widget to extend */
    lv_obj_t * dismiss_backdrop;
    lv_obj_t * band_menu;
    lv_obj_t * mode_menu;
    lv_obj_t * agc_menu;
    lv_obj_t * levels;
    RADIO_MENUS_USER_DATA
} radio_menus_t;

extern const lv_obj_class_t radio_menus_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

#if defined(LV_USE_XML) && LV_USE_XML
    void radio_menus_register(void);
#endif

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_RADIO_MENUS_PRIVATE_GEN_H*/