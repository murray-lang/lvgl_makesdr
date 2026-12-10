/**
 * @file iq_radio_face_private_gen.h
 *
 */

#ifndef LVGL_PRO_IQ_RADIO_FACE_PRIVATE_GEN_H
#define LVGL_PRO_IQ_RADIO_FACE_PRIVATE_GEN_H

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
#include "iq_radio_face.h"

/*********************
 *      DEFINES
 *********************/

#ifndef IQ_RADIO_FACE_USER_DATA
#define IQ_RADIO_FACE_USER_DATA
#endif

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    lv_obj_t obj;  /* Base widget to extend */
    lv_obj_t * container_1;
    lv_obj_t * top_bar_0;
    lv_obj_t * spectrum_display;
    lv_obj_t * centre_frequency;
    IQ_RADIO_FACE_USER_DATA
} iq_radio_face_t;

extern const lv_obj_class_t iq_radio_face_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

#if defined(LV_USE_XML) && LV_USE_XML
    void iq_radio_face_register(void);
#endif

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_IQ_RADIO_FACE_PRIVATE_GEN_H*/