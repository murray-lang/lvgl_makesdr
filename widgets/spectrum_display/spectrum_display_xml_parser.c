/**
 * @file spectrum_display_xml_parser.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "spectrum_display_private_gen.h"

#if defined(LV_USE_XML) && LV_USE_XML

#include "lv_xml_private/lv_xml_private.h"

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

void * spectrum_display_xml_create(lv_xml_parser_state_t * state, const char ** attrs)
{
    LV_UNUSED(attrs);
    void * item = spectrum_display_create(lv_xml_state_get_parent(state));

    if(item == NULL) {
        LV_LOG_ERROR("Failed to create spectrum_display");
        return NULL;
    }

    return item;
}

void spectrum_display_xml_apply(lv_xml_parser_state_t * state, const char ** attrs)
{
    lv_xml_obj_apply(state, attrs);
}

void spectrum_display_register(void)
{
    lv_xml_register_widget("spectrum_display", spectrum_display_xml_create, spectrum_display_xml_apply);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

#endif /* LV_USE_XML */
