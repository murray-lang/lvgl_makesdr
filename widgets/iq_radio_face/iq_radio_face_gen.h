/**
 * @file iq_radio_face_gen.h
 *
 */

#ifndef LVGL_PRO_IQ_RADIO_FACE_GEN_H
#define LVGL_PRO_IQ_RADIO_FACE_GEN_H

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

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Create a iq_radio_face object
 * @param parent pointer to an object, it will be the parent of the new iq_radio_face
 * @return pointer to the created iq_radio_face
 */
lv_obj_t * iq_radio_face_create(lv_obj_t * parent);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_IQ_RADIO_FACE_GEN_H*/