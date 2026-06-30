#include "i2c_scan.h"

#include <Arduino.h>
#include <Wire.h>

namespace {

static constexpr uint8_t I2C_SDA_PIN = 19;
static constexpr uint8_t I2C_SCL_PIN = 20;
static uint32_t s_last_scan_ms = 0;
static bool s_scan_done = false;

static void scan_i2c_bus_once()
{
  Serial.println("[SCAN] I2C scan start");
  uint8_t found = 0;

  for (uint8_t addr = 1; addr < 127; ++addr) {
    Wire.beginTransmission(addr);
    uint8_t err = Wire.endTransmission();
    if (err == 0) {
      Serial.printf("[SCAN] found 0x%02X\n", addr);
      ++found;
    }
    delay(1);
  }

  Serial.printf("[SCAN] I2C scan done, found=%u\n", found);
  s_scan_done = true;
}

} // namespace

void i2c_scan_begin()
{
  s_last_scan_ms = 0;
  s_scan_done = false;

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  Wire.setClock(100000);
  Serial.printf("[SCAN] shared bus SDA=%u SCL=%u\n", I2C_SDA_PIN, I2C_SCL_PIN);
  Serial.println("[SCAN] waiting a moment before scanning...");
}

void i2c_scan_update()
{
  const uint32_t now = millis();
  if (!s_scan_done && now - s_last_scan_ms >= 5000UL) {
    s_last_scan_ms = now;
    scan_i2c_bus_once();
  }
}
