#ifndef NATIVE_VARIABLES_H
#define NATIVE_VARIABLES_H

#include <Arduino.h>
#include <stdbool.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#include "src/ui/vars.h"
#include "can_node_panel_bus0.h"
#include "scenarios.h"

typedef struct RoomStateIn
{
  bool alive;
  uint8_t aqi;
  float temperature;
  float humidity;
  uint16_t tvoc;
  uint16_t eco2;
  float flow;
  bool presence_flag;
  bool static_flag;
  bool moving_flag;
  uint8_t light_level;
} RoomStateIn;

typedef struct RoomStateOut
{
  bool alive;
  char aqi[4];
  char temperature[10];
  char humidity[10];
  char tvoc[10];
  char eco2[10];
  char flow[20];
  human_presence presence;
} RoomStateOut;

typedef struct ControlTargets
{
  uint8_t supply_fan_speed;
  uint8_t exhaust_fan_speed;

  uint8_t family_room_valve;
  uint8_t master_bedroom_valve;
  uint8_t children_room_valve;
  uint8_t pantry_room_valve;
  uint8_t toilet_exhaust_valve;
  uint8_t bathroom_exhaust_valve;
} ControlTargets;

typedef struct NativePersistentState
{
  ControlTargets control_targets;
  int32_t scenario_id_active;
  ControlTargets manual_control_targets;
} NativePersistentState;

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

  char wifi_ssid[33];
  char wifi_password[65];

  int32_t brightness;
  int32_t brightness_idle;
  int32_t idle_timeout;
  bool idle_is_active;

  int32_t scenario_id_active;

  ControlTargets controlTargets;
  bool valve_update_requested;

  RoomStateIn familyroom_data;
  RoomStateIn master_bedroom_data;
  RoomStateIn childroom_data;

  RoomStateOut familyroom;
  RoomStateOut master_bedroom;
  RoomStateOut childroom;
};

extern struct Var var;
extern volatile t_can_node_panel_bus0_input can_in;
extern volatile t_can_node_panel_bus0_output can_out;

extern uint32_t lastChangingValue;

bool native_variables_init(void);
void notifyChageValue(void);
void set_brightness(int value);
void prepare_room_data(RoomStateOut* out, const RoomStateIn* in);

// API для работы с заданиями исполнительных механизмов.
void native_variables_get_control_targets(ControlTargets *out);
void native_variables_set_control_targets(const ControlTargets *targets);
bool native_variables_take_valve_update_request(void);
bool native_variables_get_persistent_state(NativePersistentState *out);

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
int32_t get_var_family_room_light();
void set_var_family_room_light(int32_t value);
int32_t get_var_master_bedroom_light();
void set_var_master_bedroom_light(int32_t value);
int32_t get_var_childroom_light();
void set_var_childroom_light(int32_t value);

#ifdef __cplusplus
}
#endif
#endif //NATIVE_VARIABLES_H