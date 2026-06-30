#pragma once

#include <Arduino.h>

#ifdef __cplusplus
extern "C" {
#endif

void shared_i2c_lock_init();
bool shared_i2c_lock_take(uint32_t timeout_ms);
void shared_i2c_lock_give();

#ifdef __cplusplus
}
#endif
