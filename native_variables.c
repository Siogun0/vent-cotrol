#include "native_variables.h"

void notifyChageValue(void)
{
  lastChangingValue = millis();
}

const char *get_var_family_room_aqi_str() {
    return "3";
}

void set_var_family_room_aqi_str(const char *value) {}

const char *get_var_family_room_temp_str() {
    return "20.0°C";
}

void set_var_family_room_temp_str(const char *value) {}

const char *get_var_family_room_humid_str() {
    return "68%";
}

void set_var_family_room_humid_str(const char *value) {}

const char *get_var_family_room_tvoc_str() {
    return "12345 ppm";
}

void set_var_family_room_tvoc_str(const char *value) {
    // strncpy(family_room_tvoc_str, value, sizeof(family_room_tvoc_str) / sizeof(char));
    // family_room_tvoc_str[sizeof(family_room_tvoc_str) / sizeof(char) - 1] = 0;
}

const char *get_var_family_room_eco2_str() {
    return "450 ppm";
}

void set_var_family_room_eco2_str(const char *value) {
    // strncpy(family_room_eco2_str, value, sizeof(family_room_eco2_str) / sizeof(char));
    // family_room_eco2_str[sizeof(family_room_eco2_str) / sizeof(char) - 1] = 0;
}

const char *get_var_master_bedroom_aqi_str() {
    return "1";
}

void set_var_master_bedroom_aqi_str(const char *value) {
    // strncpy(master_bedroom_aqi_str, value, sizeof(master_bedroom_aqi_str) / sizeof(char));
    // master_bedroom_aqi_str[sizeof(master_bedroom_aqi_str) / sizeof(char) - 1] = 0;
}

const char *get_var_master_bedroom_temp_str() {
    return "21.2°C";
}

void set_var_master_bedroom_temp_str(const char *value) {
    // strncpy(master_bedroom_temp_str, value, sizeof(master_bedroom_temp_str) / sizeof(char));
    // master_bedroom_temp_str[sizeof(master_bedroom_temp_str) / sizeof(char) - 1] = 0;
}

const char *get_var_master_bedroom_humid_str() {
    return "51%";
}

void set_var_master_bedroom_humid_str(const char *value) {
    // strncpy(master_bedroom_humid_str, value, sizeof(master_bedroom_humid_str) / sizeof(char));
    // master_bedroom_humid_str[sizeof(master_bedroom_humid_str) / sizeof(char) - 1] = 0;
}

const char *get_var_master_bedroom_tvoc_str() {
    return "666";
}

void set_var_master_bedroom_tvoc_str(const char *value) {
    // strncpy(master_bedroom_tvoc_str, value, sizeof(master_bedroom_tvoc_str) / sizeof(char));
    // master_bedroom_tvoc_str[sizeof(master_bedroom_tvoc_str) / sizeof(char) - 1] = 0;
}

const char *get_var_master_bedroom_eco2_str() {
    return "555";
}

void set_var_master_bedroom_eco2_str(const char *value) {
    // strncpy(master_bedroom_eco2_str, value, sizeof(master_bedroom_eco2_str) / sizeof(char));
    // master_bedroom_eco2_str[sizeof(master_bedroom_eco2_str) / sizeof(char) - 1] = 0;
}

const char *get_var_childroom_aqi_str() {
    return "2";
}

void set_var_childroom_aqi_str(const char *value) {
    // strncpy(childroom_aqi_str, value, sizeof(childroom_aqi_str) / sizeof(char));
    // childroom_aqi_str[sizeof(childroom_aqi_str) / sizeof(char) - 1] = 0;
}

const char *get_var_childroom_temp_str() {
    return "-30.0°C";
}

void set_var_childroom_temp_str(const char *value) {
    // strncpy(childroom_temp_str, value, sizeof(childroom_temp_str) / sizeof(char));
    // childroom_temp_str[sizeof(childroom_temp_str) / sizeof(char) - 1] = 0;
}

const char *get_var_childroom_humid_str() {
    return "100%";
}

void set_var_childroom_humid_str(const char *value) {
    // strncpy(childroom_humid_str, value, sizeof(childroom_humid_str) / sizeof(char));
    // childroom_humid_str[sizeof(childroom_humid_str) / sizeof(char) - 1] = 0;
}

const char *get_var_childroom_tvoc_str() {
    return "65500";
}

void set_var_childroom_tvoc_str(const char *value) {
    // strncpy(childroom_tvoc_str, value, sizeof(childroom_tvoc_str) / sizeof(char));
    // childroom_tvoc_str[sizeof(childroom_tvoc_str) / sizeof(char) - 1] = 0;
}

const char *get_var_childroom_eco2_str() {
    return "10";
}

void set_var_childroom_eco2_str(const char *value) {
    // strncpy(childroom_eco2_str, value, sizeof(childroom_eco2_str) / sizeof(char));
    // childroom_eco2_str[sizeof(childroom_eco2_str) / sizeof(char) - 1] = 0;
}

const char *get_var_family_room_flow_str() {
    return "25 м³/ч";
}

void set_var_family_room_flow_str(const char *value) {
    // strncpy(family_room_flow_str, value, sizeof(family_room_flow_str) / sizeof(char));
    // family_room_flow_str[sizeof(family_room_flow_str) / sizeof(char) - 1] = 0;
}

const char *get_var_master_bedroom_flow_str() {
    return "5 м³/ч";
}

void set_var_master_bedroom_flow_str(const char *value) {
    // strncpy(master_bedroom_flow_str, value, sizeof(master_bedroom_flow_str) / sizeof(char));
    // master_bedroom_flow_str[sizeof(master_bedroom_flow_str) / sizeof(char) - 1] = 0;
}

const char *get_var_childroom_flow_str() {
    return "15 м³/ч";
}

void set_var_childroom_flow_str(const char *value) {
    // strncpy(childroom_flow_str, value, sizeof(childroom_flow_str) / sizeof(char));
    // childroom_flow_str[sizeof(childroom_flow_str) / sizeof(char) - 1] = 0;
}

human_presence get_var_family_room_moving() {
    return human_presence_MOVING;
}

void set_var_family_room_moving(human_presence value) {
    // family_room_moving = value;
}

human_presence get_var_master_bedroom_moving() {
    return human_presence_NONE;
}

void set_var_master_bedroom_moving(human_presence value) {
    // master_bedroom_moving = value;
}

human_presence get_var_childroom_moving() {
    return human_presence_PRESENCE;
}

void set_var_childroom_moving(human_presence value) {
    // childroom_moving = value;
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

