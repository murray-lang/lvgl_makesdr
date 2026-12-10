/**
 * @file agc_menu_gen.h
 *
 */

#ifndef LVGL_PRO_AGC_MENU_GEN_H
#define LVGL_PRO_AGC_MENU_GEN_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif

#include "../../lvgl_makesdr_gen.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/
typedef enum {
    AGC_SPEED_OFF = 0,
    AGC_SPEED_SLOW = 1,
    AGC_SPEED_MEDIUM = 2,
    AGC_SPEED_FAST = 3
}agc_speed_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Create a agc_menu object
 * @param parent pointer to an object, it will be the parent of the new agc_menu
 * @return pointer to the created agc_menu
 */
lv_obj_t * agc_menu_create(lv_obj_t * parent);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_AGC_MENU_GEN_H*/