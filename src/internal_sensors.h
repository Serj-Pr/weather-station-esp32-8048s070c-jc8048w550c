#pragma once

#include <stdint.h>

struct internal_sensors_data_t {
  float temperature_c;
  float humidity_pct;
  float pressure_hpa;
  int   co2_ppm;
  bool  temperature_valid;
  bool  humidity_valid;
  bool  pressure_valid;
  bool  co2_valid;
  uint32_t last_update_ms;
};

void internal_sensors_begin();
void internal_sensors_update();
const internal_sensors_data_t& internal_sensors_get();
bool internal_sensors_take_ui_refresh();
