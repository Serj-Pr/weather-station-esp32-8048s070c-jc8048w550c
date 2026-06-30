#include "shared_i2c_lock.h"

#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

namespace {

SemaphoreHandle_t s_shared_i2c_mutex = nullptr;

} // namespace

extern "C" void shared_i2c_lock_init()
{
  if (s_shared_i2c_mutex == nullptr) {
    s_shared_i2c_mutex = xSemaphoreCreateMutex();
  }
}

extern "C" bool shared_i2c_lock_take(uint32_t timeout_ms)
{
  if (s_shared_i2c_mutex == nullptr) {
    shared_i2c_lock_init();
  }
  if (s_shared_i2c_mutex == nullptr) {
    return false;
  }
  return xSemaphoreTake(s_shared_i2c_mutex, pdMS_TO_TICKS(timeout_ms)) == pdTRUE;
}

extern "C" void shared_i2c_lock_give()
{
  if (s_shared_i2c_mutex != nullptr) {
    xSemaphoreGive(s_shared_i2c_mutex);
  }
}
