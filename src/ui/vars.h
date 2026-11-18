#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations

typedef enum {
    status_color_GREY = 0,
    status_color_GREEN = 1,
    status_color_YELLOW = 2,
    status_color_RED = 3,
    status_color_BLUE = 4,
    status_color_WHITE = 5,
    status_color_CLEAR = 6
} status_color;

typedef enum {
    human_presence_NO_DATA = 0,
    human_presence_NONE = 1,
    human_presence_PRESENCE = 2,
    human_presence_MOVING = 3
} human_presence;

// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_POWER_IS_VISIBLE = 0,
    FLOW_GLOBAL_VARIABLE_SCREENS_ARRAY = 1,
    FLOW_GLOBAL_VARIABLE_SCREEN_INDEX = 2,
    FLOW_GLOBAL_VARIABLE_SCENARIOS_NAME_ARRAY = 3
};

// Native global variables

extern status_color get_var_can_status();
extern void set_var_can_status(status_color value);
extern status_color get_var_wifi_status();
extern void set_var_wifi_status(status_color value);
extern status_color get_var_bt_status();
extern void set_var_bt_status(status_color value);
extern const char *get_var_ip_address();
extern void set_var_ip_address(const char *value);
extern const char *get_var_temperature_str();
extern void set_var_temperature_str(const char *value);
extern const char *get_var_power_str();
extern void set_var_power_str(const char *value);
extern const char *get_var_time_str();
extern void set_var_time_str(const char *value);
extern int32_t get_var_exhaust_fan_speed();
extern void set_var_exhaust_fan_speed(int32_t value);
extern int32_t get_var_supply_fan_speed();
extern void set_var_supply_fan_speed(int32_t value);
extern int32_t get_var_family_room_valve();
extern void set_var_family_room_valve(int32_t value);
extern int32_t get_var_master_bedroom_valve();
extern void set_var_master_bedroom_valve(int32_t value);
extern int32_t get_var_children_room_valve();
extern void set_var_children_room_valve(int32_t value);
extern int32_t get_var_pantry_room_valve();
extern void set_var_pantry_room_valve(int32_t value);
extern int32_t get_var_toilet_exhaust_valve();
extern void set_var_toilet_exhaust_valve(int32_t value);
extern int32_t get_var_bathroom_exhaust_valve();
extern void set_var_bathroom_exhaust_valve(int32_t value);
extern int32_t get_var_brightness();
extern void set_var_brightness(int32_t value);
extern int32_t get_var_brightness_idle();
extern void set_var_brightness_idle(int32_t value);
extern int32_t get_var_idle_timeout();
extern void set_var_idle_timeout(int32_t value);
extern bool get_var_idle_is_active();
extern void set_var_idle_is_active(bool value);
extern const char *get_var_wifi_ssid();
extern void set_var_wifi_ssid(const char *value);
extern const char *get_var_wifi_password();
extern void set_var_wifi_password(const char *value);
extern int32_t get_var_scenario_id_active();
extern void set_var_scenario_id_active(int32_t value);
extern float get_var_temperature();
extern void set_var_temperature(float value);
extern float get_var_humidity();
extern void set_var_humidity(float value);
extern float get_var_voltage();
extern void set_var_voltage(float value);
extern float get_var_current();
extern void set_var_current(float value);
extern float get_var_power();
extern void set_var_power(float value);
extern const char *get_var_family_room_aqi_str();
extern void set_var_family_room_aqi_str(const char *value);
extern const char *get_var_family_room_temp_str();
extern void set_var_family_room_temp_str(const char *value);
extern const char *get_var_family_room_humid_str();
extern void set_var_family_room_humid_str(const char *value);
extern const char *get_var_family_room_tvoc_str();
extern void set_var_family_room_tvoc_str(const char *value);
extern const char *get_var_family_room_eco2_str();
extern void set_var_family_room_eco2_str(const char *value);
extern const char *get_var_master_bedroom_aqi_str();
extern void set_var_master_bedroom_aqi_str(const char *value);
extern const char *get_var_master_bedroom_temp_str();
extern void set_var_master_bedroom_temp_str(const char *value);
extern const char *get_var_master_bedroom_humid_str();
extern void set_var_master_bedroom_humid_str(const char *value);
extern const char *get_var_master_bedroom_tvoc_str();
extern void set_var_master_bedroom_tvoc_str(const char *value);
extern const char *get_var_master_bedroom_eco2_str();
extern void set_var_master_bedroom_eco2_str(const char *value);
extern const char *get_var_childroom_aqi_str();
extern void set_var_childroom_aqi_str(const char *value);
extern const char *get_var_childroom_temp_str();
extern void set_var_childroom_temp_str(const char *value);
extern const char *get_var_childroom_humid_str();
extern void set_var_childroom_humid_str(const char *value);
extern const char *get_var_childroom_tvoc_str();
extern void set_var_childroom_tvoc_str(const char *value);
extern const char *get_var_childroom_eco2_str();
extern void set_var_childroom_eco2_str(const char *value);
extern const char *get_var_family_room_flow_str();
extern void set_var_family_room_flow_str(const char *value);
extern const char *get_var_master_bedroom_flow_str();
extern void set_var_master_bedroom_flow_str(const char *value);
extern const char *get_var_childroom_flow_str();
extern void set_var_childroom_flow_str(const char *value);
extern human_presence get_var_family_room_moving();
extern void set_var_family_room_moving(human_presence value);
extern human_presence get_var_master_bedroom_moving();
extern void set_var_master_bedroom_moving(human_presence value);
extern human_presence get_var_childroom_moving();
extern void set_var_childroom_moving(human_presence value);
extern int32_t get_var_family_room_light();
extern void set_var_family_room_light(int32_t value);
extern int32_t get_var_master_bedroom_light();
extern void set_var_master_bedroom_light(int32_t value);
extern int32_t get_var_childroom_light();
extern void set_var_childroom_light(int32_t value);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/