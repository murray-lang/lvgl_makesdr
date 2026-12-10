/**
 * @file agc_menu_private_gen.h
 *
 */

#ifndef LVGL_PRO_AGC_MENU_PRIVATE_GEN_H
#define LVGL_PRO_AGC_MENU_PRIVATE_GEN_H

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
#include "agc_menu.h"

/*********************
 *      DEFINES
 *********************/

#ifndef AGC_MENU_USER_DATA
#define AGC_MENU_USER_DATA
#endif

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    lv_obj_t obj;  /* Base widget to extend */
    lv_obj_t * agc_list;
    lv_obj_t * list_item_0;
    lv_obj_t * list_item_1;
    lv_obj_t * list_item_2;
    lv_obj_t * list_item_3;
    AGC_MENU_USER_DATA
} agc_menu_t;

extern const lv_obj_class_t agc_menu_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

#if defined(LV_USE_XML) && LV_USE_XML
    void agc_menu_register(void);
#endif

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_AGC_MENU_PRIVATE_GEN_H*/