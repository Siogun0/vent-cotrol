#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Screens

enum ScreensEnum {
    _SCREEN_ID_FIRST = 1,
    SCREEN_ID_MAIN = 1,
    SCREEN_ID_MANUAL = 2,
    SCREEN_ID_SETTINGS = 3,
    SCREEN_ID_IDLE = 4,
    SCREEN_ID_SCENARIOS = 5,
    _SCREEN_ID_LAST = 5
};

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *manual;
    lv_obj_t *settings;
    lv_obj_t *idle;
    lv_obj_t *scenarios;
    lv_obj_t *status_bar;
    lv_obj_t *status_bar__obj0;
    lv_obj_t *status_bar__time;
    lv_obj_t *status_bar__can;
    lv_obj_t *status_bar__wi_fi;
    lv_obj_t *status_bar__bluetooth;
    lv_obj_t *status_bar__temperature;
    lv_obj_t *status_bar__power_param;
    lv_obj_t *family_room_state_3;
    lv_obj_t *family_room_state;
    lv_obj_t *obj0;
    lv_obj_t *family_room_temperature;
    lv_obj_t *family_room_humidity;
    lv_obj_t *family_room_eco2;
    lv_obj_t *family_room_tvoc;
    lv_obj_t *family_room_air_quality;
    lv_obj_t *family_room_air_flow;
    lv_obj_t *family_room_state_1;
    lv_obj_t *obj1;
    lv_obj_t *family_room_temperature_1;
    lv_obj_t *family_room_humidity_1;
    lv_obj_t *family_room_eco2_1;
    lv_obj_t *family_room_tvoc_1;
    lv_obj_t *family_room_air_quality_1;
    lv_obj_t *family_room_air_flow_1;
    lv_obj_t *family_room_state_2;
    lv_obj_t *obj2;
    lv_obj_t *family_room_temperature_2;
    lv_obj_t *family_room_humidity_2;
    lv_obj_t *family_room_eco2_2;
    lv_obj_t *family_room_tvoc_2;
    lv_obj_t *family_room_air_quality_2;
    lv_obj_t *family_room_air_flow_2;
    lv_obj_t *obj3;
    lv_obj_t *obj4;
    lv_obj_t *obj5;
    lv_obj_t *obj6;
    lv_obj_t *obj7;
    lv_obj_t *obj8;
    lv_obj_t *obj9;
    lv_obj_t *obj10;
    lv_obj_t *obj11;
    lv_obj_t *obj12;
    lv_obj_t *obj13;
    lv_obj_t *obj14;
    lv_obj_t *obj15;
    lv_obj_t *background_image;
    lv_obj_t *input_flow;
    lv_obj_t *valve1;
    lv_obj_t *obj16;
    lv_obj_t *valve2;
    lv_obj_t *obj17;
    lv_obj_t *valve3;
    lv_obj_t *obj18;
    lv_obj_t *valve4;
    lv_obj_t *obj19;
    lv_obj_t *output_flow;
    lv_obj_t *obj20;
    lv_obj_t *obj21;
    lv_obj_t *valve5;
    lv_obj_t *valve6;
    lv_obj_t *fans;
    lv_obj_t *fans_common_speed;
    lv_obj_t *obj22;
    lv_obj_t *fans_common_speed_1;
    lv_obj_t *obj23;
    lv_obj_t *obj24;
    lv_obj_t *ssid_text;
    lv_obj_t *obj25;
    lv_obj_t *password_text;
    lv_obj_t *obj26;
    lv_obj_t *conect_wifi;
    lv_obj_t *ip_address;
    lv_obj_t *power_data_hiden;
    lv_obj_t *brightnes_slider;
    lv_obj_t *brightnes_idle_slider;
    lv_obj_t *idle_timeout;
    lv_obj_t *reset_button;
    lv_obj_t *keyboard;
    lv_obj_t *numboard;
    lv_obj_t *modal_reset_overlay;
    lv_obj_t *obj27;
    lv_obj_t *obj28;
    lv_obj_t *obj29;
    lv_obj_t *idle_time;
    lv_obj_t *idle_temperature;
    lv_obj_t *obj30;
    lv_obj_t *scenario_button_1;
    lv_obj_t *scenario_1;
    lv_obj_t *obj31;
    lv_obj_t *obj32;
    lv_obj_t *obj33;
    lv_obj_t *obj34;
    lv_obj_t *obj35;
    lv_obj_t *obj36;
    lv_obj_t *obj37;
    lv_obj_t *obj38;
    lv_obj_t *obj39;
    lv_obj_t *obj40;
    lv_obj_t *obj41;
    lv_obj_t *obj42;
    lv_obj_t *obj43;
    lv_obj_t *obj44;
    lv_obj_t *obj45;
    lv_obj_t *obj46;
} objects_t;

extern objects_t objects;

void create_screen_main();
void tick_screen_main();

void create_screen_manual();
void tick_screen_manual();

void create_screen_settings();
void tick_screen_settings();

void create_screen_idle();
void tick_screen_idle();

void create_screen_scenarios();
void tick_screen_scenarios();

void create_user_widget_status_bar(lv_obj_t *parent_obj, void *flowState, int startWidgetIndex);
void tick_user_widget_status_bar(void *flowState, int startWidgetIndex);

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/