#ifndef NATIVE_VARIABLES_H
#define NATIVE_VARIABLES_H

#include <Arduino.h>
#ifdef __cplusplus
extern "C" {
#endif
#include "src/ui/vars.h"
#include "can_node_panel_bus0.h"
#include "scenarios.h"

struct RoomState
{
  bool alive;
  char aqi[4];
  char temperature[10];
  char humidity[10];
  char tvoc[10];
  char eco2[10];
  char flow[10];
  human_presence presence;
};

struct Var
{
  float temperatureSelf;
  float humiditySelf;

  char ip_address[16];
  char temperature_str[20];
  char power_str[20];
  char time_str[10];
  status_color can_status;
  status_color wifi_status;
  status_color bt_status ;

  char wifi_ssid[32];
  char wifi_password[64];

  int32_t brightness;
  int32_t brightness_idle;
  int32_t idle_timeout;
  bool idle_is_active;

  int32_t scenario_id_active;

  struct RoomState familyroom;
  struct RoomState master_bedroom;
  struct RoomState childroom;
};

extern struct Var var;
extern volatile t_can_node_panel_bus0_input can_in;
extern volatile t_can_node_panel_bus0_output can_out;

extern uint32_t lastChangingValue;
void notifyChageValue(void);
void set_brightness(int value);

const char *get_var_family_room_aqi_str();
void set_var_family_room_aqi_str(const char *value);
const char *get_var_family_room_temp_str();
void set_var_family_room_temp_str(const char *value);
const char *get_var_family_room_humid_str();
void set_var_family_room_humid_str(const char *value);
const char *get_var_family_room_tvoc_str();
void set_var_family_room_tvoc_str(const char *value);
const char *get_var_family_room_eco2_str();
void set_var_family_room_eco2_str(const char *value);
const char *get_var_master_bedroom_aqi_str();
void set_var_master_bedroom_aqi_str(const char *value);
const char *get_var_master_bedroom_temp_str();
void set_var_master_bedroom_temp_str(const char *value);
const char *get_var_master_bedroom_humid_str();
void set_var_master_bedroom_humid_str(const char *value);
const char *get_var_master_bedroom_tvoc_str();
void set_var_master_bedroom_tvoc_str(const char *value);
const char *get_var_master_bedroom_eco2_str();
void set_var_master_bedroom_eco2_str(const char *value);
const char *get_var_childroom_aqi_str();
void set_var_childroom_aqi_str(const char *value);
const char *get_var_childroom_temp_str();
void set_var_childroom_temp_str(const char *value);
const char *get_var_childroom_humid_str();
void set_var_childroom_humid_str(const char *value);
const char *get_var_childroom_tvoc_str();
void set_var_childroom_tvoc_str(const char *value);
const char *get_var_childroom_eco2_str();
void set_var_childroom_eco2_str(const char *value);
const char *get_var_family_room_flow_str();
void set_var_family_room_flow_str(const char *value);
const char *get_var_master_bedroom_flow_str();
void set_var_master_bedroom_flow_str(const char *value);
const char *get_var_childroom_flow_str();
void set_var_childroom_flow_str(const char *value);
human_presence get_var_family_room_moving();
void set_var_family_room_moving(human_presence value);
human_presence get_var_master_bedroom_moving();
void set_var_master_bedroom_moving(human_presence value);
human_presence get_var_childroom_moving();
void set_var_childroom_moving(human_presence value);

#ifdef __cplusplus
}
#endif
#endif //NATIVE_VARIABLES_H