/**
 * @file main.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#ifndef _DEFAULT_SOURCE
  #define _DEFAULT_SOURCE /* needed for usleep() */
#endif

#include <stdlib.h>
#include <stdio.h>
#ifdef _MSC_VER
  #include <Windows.h>
#else
  #include <unistd.h>
  #include <pthread.h>
#endif
#include "lvgl/lvgl.h"
#include "lvgl/examples/lv_examples.h"
#include "lvgl/demos/lv_demos.h"
#include <SDL.h>

#include "hal/hal.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void create_menu_screen(void);
static void create_sub_screen(const char * title_text);

static void menu_btn_event_cb(lv_event_t * e);
static void back_btn_event_cb(lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/
static lv_obj_t * menu_screen;
static lv_obj_t * sub_screen;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

#if LV_USE_OS != LV_OS_FREERTOS

int main(int argc, char **argv)
{
  (void)argc; /*Unused*/
  (void)argv; /*Unused*/

  /*Initialize LVGL*/
  lv_init();

  /*Initialize the HAL (display, input devices, tick) for LVGL*/
  sdl_hal_init(320, 480);

  /* Build the menu and show it */
  create_menu_screen();
  lv_screen_load(menu_screen);

  while(1) {
    /* Periodically call the lv_task handler.
     * It could be done in a timer interrupt or an OS task too.*/
    uint32_t sleep_time_ms = lv_timer_handler();
    if(sleep_time_ms == LV_NO_TIMER_READY){
	sleep_time_ms =  LV_DEF_REFR_PERIOD;
    }
#ifdef _MSC_VER
    Sleep(sleep_time_ms);
#else
    usleep(sleep_time_ms * 1000);
#endif
  }

  return 0;
}


#endif

/**********************
 *   STATIC FUNCTIONS
 **********************/

/* Δημιουργεί την οθόνη του βασικού μενού με 3 κουμπιά */
static void create_menu_screen(void)
{
  menu_screen = lv_obj_create(NULL);

  /* Τίτλος πάνω-πάνω */
  lv_obj_t * title = lv_label_create(menu_screen);
  lv_label_set_text(title, "DAR OS");
  lv_obj_set_style_text_font(title, &lv_font_montserrat_28, 0);
  lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 20);

  /* Container για να στοιχίσουμε τα κουμπιά κάθετα */
  lv_obj_t * list = lv_obj_create(menu_screen);
  lv_obj_set_size(list, 260, 300);
  lv_obj_align(list, LV_ALIGN_CENTER, 0, 20);
  lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(list, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

  const char * options[] = { "Clock", "Snake", "Settings" };

  for(int i = 0; i < 3; i++) {
    lv_obj_t * btn = lv_button_create(list);
    lv_obj_set_size(btn, 200, 60);
    lv_obj_add_event_cb(btn, menu_btn_event_cb, LV_EVENT_CLICKED, (void *)options[i]);

    lv_obj_t * label = lv_label_create(btn);
    lv_label_set_text(label, options[i]);
    lv_obj_center(label);
  }
}

/* Δημιουργεί μια απλή υπο-οθόνη με τίτλο + κουμπί Back */
static void create_sub_screen(const char * title_text)
{
  sub_screen = lv_obj_create(NULL);

  lv_obj_t * title = lv_label_create(sub_screen);
  lv_label_set_text(title, title_text);
  lv_obj_set_style_text_font(title, &lv_font_montserrat_28, 0);
  lv_obj_center(title);

  lv_obj_t * back_btn = lv_button_create(sub_screen);
  lv_obj_set_size(back_btn, 120, 50);
  lv_obj_align(back_btn, LV_ALIGN_BOTTOM_MID, 0, -20);
  lv_obj_add_event_cb(back_btn, back_btn_event_cb, LV_EVENT_CLICKED, NULL);

  lv_obj_t * back_label = lv_label_create(back_btn);
  lv_label_set_text(back_label, "Back");
  lv_obj_center(back_label);
}

/* Καλείται όταν πατηθεί κάποιο από τα 3 κουμπιά του μενού */
static void menu_btn_event_cb(lv_event_t * e)
{
  const char * option_name = (const char *)lv_event_get_user_data(e);

  create_sub_screen(option_name);
  lv_screen_load_anim(sub_screen, LV_SCR_LOAD_ANIM_MOVE_LEFT, 200, 0, false);
}

/* Καλείται όταν πατηθεί το κουμπί Back μέσα σε μια υπο-οθόνη */
static void back_btn_event_cb(lv_event_t * e)
{
  LV_UNUSED(e);
  lv_screen_load_anim(menu_screen, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, true);
}