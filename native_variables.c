#include "native_variables.h"
#include <Arduino.h>

void notifyChageValue(void)
{
  lastChangingValue = millis();
}

void prepare_room_data(roomStateOut_t* out, const roomStateIn_t* in)
{
    if (!(out && in)) return;
    out->alive = in->alive;
    // if (in->alive)
    {
        snprintf(out->aqi, sizeof(out->aqi), "%d", in->aqi);
        snprintf(out->temperature, sizeof(out->temperature), "%.1f °C", in->temperature);
        snprintf(out->humidity, sizeof(out->humidity), "%.0f %%", in->humidity);
        snprintf(out->tvoc, sizeof(out->tvoc), "%d ppb", in->tvoc);
        snprintf(out->eco2, sizeof(out->eco2), "%d ppm", in->eco2);
        snprintf(out->flow, sizeof(out->flow), "%.1f м³/ч", in->flow);
        if (in->moving_flag) out->presence = human_presence_MOVING;
        else if (in->static_flag) out->presence = human_presence_PRESENCE;
        else out->presence = human_presence_NONE;
    }
}

const char *get_var_family_room_aqi_str() {
    return var.familyroom.aqi;
}

void set_var_family_room_aqi_str(const char *value) {}

const char *get_var_family_room_temp_str() {
    return var.familyroom.temperature;
}

void set_var_family_room_temp_str(const char *value) {}

const char *get_var_family_room_humid_str() {
    return var.familyroom.humidity;
}

void set_var_family_room_humid_str(const char *value) {}

const char *get_var_family_room_tvoc_str() {
    return var.familyroom.tvoc;
}

void set_var_family_room_tvoc_str(const char *value) {
    // strncpy(family_room_tvoc_str, value, sizeof(family_room_tvoc_str) / sizeof(char));
    // family_room_tvoc_str[sizeof(family_room_tvoc_str) / sizeof(char) - 1] = 0;
}

const char *get_var_family_room_eco2_str() {
    return var.familyroom.eco2;
}

void set_var_family_room_eco2_str(const char *value) {
    // strncpy(family_room_eco2_str, value, sizeof(family_room_eco2_str) / sizeof(char));
    // family_room_eco2_str[sizeof(family_room_eco2_str) / sizeof(char) - 1] = 0;
}

const char *get_var_master_bedroom_aqi_str() {
    return var.master_bedroom.aqi;
}

void set_var_master_bedroom_aqi_str(const char *value) {
    // strncpy(master_bedroom_aqi_str, value, sizeof(master_bedroom_aqi_str) / sizeof(char));
    // master_bedroom_aqi_str[sizeof(master_bedroom_aqi_str) / sizeof(char) - 1] = 0;
}

const char *get_var_master_bedroom_temp_str() {
    return var.master_bedroom.temperature;
}

void set_var_master_bedroom_temp_str(const char *value) {
    // strncpy(master_bedroom_temp_str, value, sizeof(master_bedroom_temp_str) / sizeof(char));
    // master_bedroom_temp_str[sizeof(master_bedroom_temp_str) / sizeof(char) - 1] = 0;
}

const char *get_var_master_bedroom_humid_str() {
    return var.master_bedroom.humidity;
}

void set_var_master_bedroom_humid_str(const char *value) {
    // strncpy(master_bedroom_humid_str, value, sizeof(master_bedroom_humid_str) / sizeof(char));
    // master_bedroom_humid_str[sizeof(master_bedroom_humid_str) / sizeof(char) - 1] = 0;
}

const char *get_var_master_bedroom_tvoc_str() {
    return var.master_bedroom.tvoc;
}

void set_var_master_bedroom_tvoc_str(const char *value) {
    // strncpy(master_bedroom_tvoc_str, value, sizeof(master_bedroom_tvoc_str) / sizeof(char));
    // master_bedroom_tvoc_str[sizeof(master_bedroom_tvoc_str) / sizeof(char) - 1] = 0;
}

const char *get_var_master_bedroom_eco2_str() {
    return var.master_bedroom.eco2;
}

void set_var_master_bedroom_eco2_str(const char *value) {
    // strncpy(master_bedroom_eco2_str, value, sizeof(master_bedroom_eco2_str) / sizeof(char));
    // master_bedroom_eco2_str[sizeof(master_bedroom_eco2_str) / sizeof(char) - 1] = 0;
}

const char *get_var_childroom_aqi_str() {
    return var.childroom.aqi;
}

void set_var_childroom_aqi_str(const char *value) {
    // strncpy(childroom_aqi_str, value, sizeof(childroom_aqi_str) / sizeof(char));
    // childroom_aqi_str[sizeof(childroom_aqi_str) / sizeof(char) - 1] = 0;
}

const char *get_var_childroom_temp_str() {
    return var.childroom.temperature;
}

void set_var_childroom_temp_str(const char *value) {
    // strncpy(childroom_temp_str, value, sizeof(childroom_temp_str) / sizeof(char));
    // childroom_temp_str[sizeof(childroom_temp_str) / sizeof(char) - 1] = 0;
}

const char *get_var_childroom_humid_str() {
    return var.childroom.humidity;
}

void set_var_childroom_humid_str(const char *value) {
    // strncpy(childroom_humid_str, value, sizeof(childroom_humid_str) / sizeof(char));
    // childroom_humid_str[sizeof(childroom_humid_str) / sizeof(char) - 1] = 0;
}

const char *get_var_childroom_tvoc_str() {
    return var.childroom.tvoc;
}

void set_var_childroom_tvoc_str(const char *value) {
    // strncpy(childroom_tvoc_str, value, sizeof(childroom_tvoc_str) / sizeof(char));
    // childroom_tvoc_str[sizeof(childroom_tvoc_str) / sizeof(char) - 1] = 0;
}

const char *get_var_childroom_eco2_str() {
    return var.childroom.eco2;
}

void set_var_childroom_eco2_str(const char *value) {
    // strncpy(childroom_eco2_str, value, sizeof(childroom_eco2_str) / sizeof(char));
    // childroom_eco2_str[sizeof(childroom_eco2_str) / sizeof(char) - 1] = 0;
}

const char *get_var_family_room_flow_str() {
    return var.familyroom.flow;
}

void set_var_family_room_flow_str(const char *value) {
    // strncpy(family_room_flow_str, value, sizeof(family_room_flow_str) / sizeof(char));
    // family_room_flow_str[sizeof(family_room_flow_str) / sizeof(char) - 1] = 0;
}

const char *get_var_master_bedroom_flow_str() {
    return var.master_bedroom.flow;
}

void set_var_master_bedroom_flow_str(const char *value) {
    // strncpy(master_bedroom_flow_str, value, sizeof(master_bedroom_flow_str) / sizeof(char));
    // master_bedroom_flow_str[sizeof(master_bedroom_flow_str) / sizeof(char) - 1] = 0;
}

const char *get_var_childroom_flow_str() {
    return var.childroom.flow;
}

void set_var_childroom_flow_str(const char *value) {
    // strncpy(childroom_flow_str, value, sizeof(childroom_flow_str) / sizeof(char));
    // childroom_flow_str[sizeof(childroom_flow_str) / sizeof(char) - 1] = 0;
}

human_presence get_var_family_room_moving() {
    return var.familyroom.presence;
}

void set_var_family_room_moving(human_presence value) {
    // family_room_moving = value;
}

human_presence get_var_master_bedroom_moving() {
    return var.master_bedroom.presence;
}

void set_var_master_bedroom_moving(human_presence value) {
    // master_bedroom_moving = value;
}

human_presence get_var_childroom_moving() {
    return var.childroom.presence;
}

void set_var_childroom_moving(human_presence value) {
    // childroom_moving = value;
}

int32_t get_var_family_room_light() {
    return var.familyroom_data.light_level;
}

void set_var_family_room_light(int32_t value) {
    // family_room_light = value;
}

int32_t get_var_master_bedroom_light() {
    return var.master_bedroom_data.light_level;
}

void set_var_master_bedroom_light(int32_t value) {
    // master_bedroom_light = value;
}

int32_t get_var_childroom_light() {
    return var.childroom_data.light_level;
}

void set_var_childroom_light(int32_t value) {
    // childroom_light = value;
}



status_color get_var_can_status() {
    return var.can_status;
}

void set_var_can_status(status_color value) {
    var.can_status = value;
}

status_color get_var_wifi_status() {
    return var.wifi_status;
}

void set_var_wifi_status(status_color value) {
    var.wifi_status = value;
}
status_color get_var_bt_status() {
    return var.bt_status;
}

void set_var_bt_status(status_color value) {
    var.bt_status = value;
}

const char *get_var_ip_address() {
    return var.ip_address;
}

void set_var_ip_address(const char *value) {
    strncpy(var.ip_address, value, sizeof(var.ip_address) / sizeof(char));
    var.ip_address[sizeof(var.ip_address) / sizeof(char) - 1] = 0;
}

const char *get_var_time_str() {
    return var.time_str;
}

void set_var_time_str(const char *value) {
    strncpy(var.time_str, value, sizeof(var.time_str) / sizeof(char));
    var.time_str[sizeof(var.time_str) / sizeof(char) - 1] = 0;
}

const char *get_var_power_str() {
    return var.power_str;
}

void set_var_power_str(const char *value) {
    strncpy(var.power_str, value, sizeof(var.power_str) / sizeof(char));
    var.power_str[sizeof(var.power_str) / sizeof(char) - 1] = 0;
}

const char *get_var_temperature_str() {
    return var.temperature_str;
}

void set_var_temperature_str(const char *value) {
    strncpy(var.temperature_str, value, sizeof(var.temperature_str) / sizeof(char));
    var.temperature_str[sizeof(var.temperature_str) / sizeof(char) - 1] = 0;
}

float get_var_temperature() {
    return var.temperatureSelf;
}

void set_var_temperature(float value) {
    var.temperatureSelf = value;
}

float get_var_humidity() {
    return var.humiditySelf;
}

void set_var_humidity(float value) {
    var.humiditySelf = value;
}

float get_var_voltage() {
    return can_in.POWER_STATUS.V_12V;
}
void set_var_voltage(float value) {/*No Implemented*/}

float get_var_current() {
    return can_in.POWER_STATUS.I_12V;
}
void set_var_current(float value) {/*No Implemented*/}

float get_var_power() {
    return can_in.POWER_STATUS.P_12V;
}
void set_var_power(float value) {/*No Implemented*/}

// int32_t supply_fan_speed;

int32_t get_var_supply_fan_speed() {
    return can_out.CTRL_FAN.FAN_1_REQ;
}

void set_var_supply_fan_speed(int32_t value) {
    can_out.CTRL_FAN.FAN_1_REQ = constrain(value, 0, 255);
    if (var.scenario_id_active == MANUAL_CONTROL)
    {
      scenarios[var.scenario_id_active].supply_fan_speed = can_out.CTRL_FAN.FAN_1_REQ;
    }
    notifyChageValue();
}

// int32_t exhaust_fan_speed;

int32_t get_var_exhaust_fan_speed() {
    return can_out.CTRL_FAN.FAN_2_REQ;
}

void set_var_exhaust_fan_speed(int32_t value) {
    can_out.CTRL_FAN.FAN_2_REQ = constrain(value, 0, 255);
    if (var.scenario_id_active == MANUAL_CONTROL)
    {
      scenarios[var.scenario_id_active].exhaust_fan_speed = can_out.CTRL_FAN.FAN_2_REQ;
    }
    notifyChageValue();
}

// int32_t family_room_valve;

int32_t get_var_family_room_valve() {
    return can_out.CTRL_VALVE.VALVE_1_REQ;
}

void set_var_family_room_valve(int32_t value) {
    can_out.CTRL_VALVE.VALVE_1_REQ = constrain(value, 0, 255);
    can_out.tx_now.ctrl_valve = 1;
    if (var.scenario_id_active == MANUAL_CONTROL)
    {
      scenarios[var.scenario_id_active].family_room_valve = can_out.CTRL_VALVE.VALVE_1_REQ;
    }
    notifyChageValue();
}

// int32_t master_bedroom_valve;

int32_t get_var_master_bedroom_valve() {
    return can_out.CTRL_VALVE.VALVE_2_REQ;
}

void set_var_master_bedroom_valve(int32_t value) {
    can_out.CTRL_VALVE.VALVE_2_REQ = constrain(value, 0, 255);
    can_out.tx_now.ctrl_valve = 1;
    if (var.scenario_id_active == MANUAL_CONTROL)
    {
      scenarios[var.scenario_id_active].master_bedroom_valve = can_out.CTRL_VALVE.VALVE_2_REQ;
    }
    notifyChageValue();
}

// int32_t children_room_valve;

int32_t get_var_children_room_valve() {
    return can_out.CTRL_VALVE.VALVE_3_REQ;
}

void set_var_children_room_valve(int32_t value) {
    can_out.CTRL_VALVE.VALVE_3_REQ = constrain(value, 0, 255);
    can_out.tx_now.ctrl_valve = 1;
    if (var.scenario_id_active == MANUAL_CONTROL)
    {
      scenarios[var.scenario_id_active].children_room_valve = can_out.CTRL_VALVE.VALVE_3_REQ;
    }
    notifyChageValue();
}

// int32_t pantry_room_valve;

int32_t get_var_pantry_room_valve() {
    return can_out.CTRL_VALVE.VALVE_4_REQ;
}

void set_var_pantry_room_valve(int32_t value) {
    can_out.CTRL_VALVE.VALVE_4_REQ = constrain(value, 0, 255);
    can_out.tx_now.ctrl_valve = 1;
    if (var.scenario_id_active == MANUAL_CONTROL)
    {
      scenarios[var.scenario_id_active].pantry_room_valve = can_out.CTRL_VALVE.VALVE_4_REQ;
    }
    notifyChageValue();
}

// int32_t toilet_exhaust_valve;tc

int32_t get_var_toilet_exhaust_valve() {
    return can_out.CTRL_VALVE.VALVE_5_REQ < 50 ? 0 : 1;
}

void set_var_toilet_exhaust_valve(int32_t value) {
    can_out.CTRL_VALVE.VALVE_5_REQ = value ? 100 : 0;
    if (var.scenario_id_active == MANUAL_CONTROL)
    {
      scenarios[var.scenario_id_active].toilet_exhaust_valve = can_out.CTRL_VALVE.VALVE_5_REQ;
    }
    notifyChageValue();
}

// int32_t bathroom_exhaust_valve;

int32_t get_var_bathroom_exhaust_valve() {
    return can_out.CTRL_VALVE.VALVE_6_REQ < 50 ? 0 : 1;
}

void set_var_bathroom_exhaust_valve(int32_t value) {
    can_out.CTRL_VALVE.VALVE_6_REQ = value ? 100 : 0;
    if (var.scenario_id_active == MANUAL_CONTROL)
    {
      scenarios[var.scenario_id_active].bathroom_exhaust_valve = can_out.CTRL_VALVE.VALVE_6_REQ;
    }
    notifyChageValue();
}

int32_t get_var_brightness() {
    return var.brightness;
}

void set_var_brightness(int32_t value) {
    var.brightness = constrain(value, 0, 100);
    set_brightness(var.brightness);
    notifyChageValue();
}

int32_t get_var_brightness_idle() {
    return var.brightness_idle;
}

void set_var_brightness_idle(int32_t value) {
    var.brightness_idle = constrain(value, 0, 100);
    notifyChageValue();
}

int32_t get_var_idle_timeout() {
    return var.idle_timeout;
}

void set_var_idle_timeout(int32_t value) {
    var.idle_timeout = value;
    notifyChageValue();
}

const char *get_var_wifi_ssid() {
    return var.wifi_ssid;
}

void set_var_wifi_ssid(const char *value) {
    strncpy(var.wifi_ssid, value, sizeof(var.wifi_ssid) / sizeof(char));
    var.wifi_ssid[sizeof(var.wifi_ssid) / sizeof(char) - 1] = 0;
}

const char *get_var_wifi_password() {
    return var.wifi_password;
}

void set_var_wifi_password(const char *value) {
    strncpy(var.wifi_password, value, sizeof(var.wifi_password) / sizeof(char));
    var.wifi_password[sizeof(var.wifi_password) / sizeof(char) - 1] = 0;
}

int32_t get_var_scenario_id_active() {
    return var.scenario_id_active;
}

void set_var_scenario_id_active(int32_t value) {
  if (var.scenario_id_active != value && var.scenario_id_active >= 0 && var.scenario_id_active < scenarios_number)
  {
    var.scenario_id_active = value;
    can_out.CTRL_VALVE.VALVE_1_REQ = scenarios[var.scenario_id_active].family_room_valve;
    can_out.CTRL_VALVE.VALVE_2_REQ = scenarios[var.scenario_id_active].master_bedroom_valve;
    can_out.CTRL_VALVE.VALVE_3_REQ = scenarios[var.scenario_id_active].children_room_valve;
    can_out.CTRL_VALVE.VALVE_4_REQ = scenarios[var.scenario_id_active].pantry_room_valve;
    can_out.CTRL_VALVE.VALVE_5_REQ = scenarios[var.scenario_id_active].toilet_exhaust_valve;
    can_out.CTRL_VALVE.VALVE_6_REQ = scenarios[var.scenario_id_active].bathroom_exhaust_valve;
    can_out.CTRL_FAN.FAN_1_REQ     = scenarios[var.scenario_id_active].supply_fan_speed;
    can_out.CTRL_FAN.FAN_2_REQ     = scenarios[var.scenario_id_active].exhaust_fan_speed;

    notifyChageValue();
  }
}

void can_node_master_bedroom_a_cb(uint32_t id, uint64_t msg, uint32_t dlc)
{
  var.master_bedroom_data.alive = true;
  var.master_bedroom_data.moving_flag = can_in.MASTER_BEDROOM_A.MOVING_LONG;
  var.master_bedroom_data.static_flag = can_in.MASTER_BEDROOM_A.STATIC_LONG;
  var.master_bedroom_data.presence_flag = can_in.MASTER_BEDROOM_A.PRESENCE_LONG;
  var.master_bedroom_data.light_level = can_in.MASTER_BEDROOM_A.LIGHT_LEVEL;

  var.master_bedroom_data.temperature = can_in.MASTER_BEDROOM_A.TEMPERATURE;
  var.master_bedroom_data.humidity = can_in.MASTER_BEDROOM_A.HUMIDITY;

}
void can_node_master_bedroom_b_cb(uint32_t id, uint64_t msg, uint32_t dlc)
{
  var.master_bedroom_data.alive = true;
  var.master_bedroom_data.aqi = can_in.MASTER_BEDROOM_B.AQI;
  var.master_bedroom_data.tvoc = can_in.MASTER_BEDROOM_B.TVOC;
  var.master_bedroom_data.eco2 = can_in.MASTER_BEDROOM_B.ECO2;
}

// void can_node_power_status_cb(uint32_t id, uint64_t msg, uint32_t dlc)
// {Serial.println("Power_Status");}

// void can_node_childroom_a_cb(uint32_t id, uint64_t msg, uint32_t dlc);
// void can_node_childroom_b_cb(uint32_t id, uint64_t msg, uint32_t dlc);
