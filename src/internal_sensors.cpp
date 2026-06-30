#include "internal_sensors.h"

#include <Arduino.h>
#include <driver/i2c.h>
#include <math.h>
#include "shared_i2c_lock.h"

namespace {

static constexpr uint8_t I2C_SDA_PIN = 19;
static constexpr uint8_t I2C_SCL_PIN = 20;
static constexpr uint8_t MHZ19B_RX_PIN = 18;  // ESP32 RX, подключён к TX датчика
static constexpr uint8_t MHZ19B_TX_PIN = 17;  // ESP32 TX, подключён к RX датчика

// I2C-адреса внутренних датчиков.
static constexpr uint8_t AHT20_ADDR = 0x38;
static constexpr uint8_t PRESSURE_SENSOR_ADDR_PRIMARY = 0x77;
static constexpr uint8_t PRESSURE_SENSOR_ADDR_FALLBACK = 0x76;

// Периоды опроса датчиков.
static constexpr uint32_t SENSOR_UPDATE_INTERVAL_MS = 10UL * 1000UL;
static constexpr uint32_t CO2_UPDATE_INTERVAL_MS = 30UL * 1000UL;

// Калибровка датчика давления.
// На этой плате это BMP280 по chip-id 0x58.
// Если когда-нибудь попадётся BME280, код тоже его поймёт.
struct Bmp280Cal {
  uint16_t dig_T1 = 0;
  int16_t  dig_T2 = 0;
  int16_t  dig_T3 = 0;
  uint16_t dig_P1 = 0;
  int16_t  dig_P2 = 0;
  int16_t  dig_P3 = 0;
  int16_t  dig_P4 = 0;
  int16_t  dig_P5 = 0;
  int16_t  dig_P6 = 0;
  int16_t  dig_P7 = 0;
  int16_t  dig_P8 = 0;
  int16_t  dig_P9 = 0;
  uint8_t  dig_H1 = 0;
  int16_t  dig_H2 = 0;
  uint8_t  dig_H3 = 0;
  int16_t  dig_H4 = 0;
  int16_t  dig_H5 = 0;
  int8_t   dig_H6 = 0;
  double   t_fine = 0.0;
  bool     has_humidity = false;
};

HardwareSerial s_mhz19b(2);
internal_sensors_data_t s_data{};
static constexpr i2c_port_t s_i2c_port = I2C_NUM_0;
bool s_aht20_ready = false;
bool s_pressure_ready = false;
uint8_t s_pressure_addr = 0;
Bmp280Cal s_pressure{};
uint32_t s_last_env_update_ms = 0;
uint32_t s_last_co2_update_ms = 0;
uint32_t s_last_aht20_init_ms = 0;
uint32_t s_last_pressure_init_ms = 0;
uint32_t s_last_mhz19b_init_ms = 0;
bool s_aht20_warned = false;
bool s_pressure_warned = false;
bool s_mhz19b_warned = false;
TaskHandle_t s_sensor_task_handle = nullptr;
// Флаг для быстрого обновления экрана, когда сенсоры впервые дают валидные данные.
volatile bool s_ui_refresh_pending = false;

// Низкоуровневые I2C-запросы с общим lock.
// Это нужно, потому что тач GT911 и датчики сидят на одной шине.
static bool i2c_write_bytes(uint8_t addr, const uint8_t* data, size_t len)
{
  for (int attempt = 0; attempt < 3; ++attempt) {
    if (!shared_i2c_lock_take(40)) {
      delay(2);
      continue;
    }
    esp_err_t err = i2c_master_write_to_device(s_i2c_port, addr, data, len, pdMS_TO_TICKS(30));
    shared_i2c_lock_give();
    if (err == ESP_OK) {
      return true;
    }
    delay(2);
  }
  return false;
}

static bool i2c_write_reg(uint8_t addr, uint8_t reg, uint8_t value)
{
  uint8_t data[2] = {reg, value};
  return i2c_write_bytes(addr, data, sizeof(data));
}

// Чтение регистра через общий I2C lock.
static bool i2c_read_bytes(uint8_t addr, uint8_t reg, uint8_t* out, size_t len)
{
  for (int attempt = 0; attempt < 3; ++attempt) {
    if (!shared_i2c_lock_take(40)) {
      delay(2);
      continue;
    }
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    if (cmd == nullptr) {
      shared_i2c_lock_give();
      delay(2);
      continue;
    }

    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (addr << 1) | I2C_MASTER_WRITE, true);
    i2c_master_write_byte(cmd, reg, true);
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (addr << 1) | I2C_MASTER_READ, true);

    if (len > 1) {
      i2c_master_read(cmd, out, len - 1, I2C_MASTER_ACK);
    }
    i2c_master_read_byte(cmd, out + len - 1, I2C_MASTER_NACK);
    i2c_master_stop(cmd);

    esp_err_t err = i2c_master_cmd_begin(s_i2c_port, cmd, pdMS_TO_TICKS(30));
    i2c_cmd_link_delete(cmd);
    shared_i2c_lock_give();
    if (err == ESP_OK) {
      return true;
    }
    delay(2);
  }
  return false;
}

static int16_t sign_extend_12(uint16_t raw)
{
  if (raw & 0x0800) {
    raw |= 0xF000;
  }
  return (int16_t)raw;
}

static bool init_aht20()
{
  uint8_t cmd_reset = 0xBA;
  (void)i2c_write_bytes(AHT20_ADDR, &cmd_reset, 1);
  delay(20);

  const uint8_t init_cmd[3] = {0xBE, 0x08, 0x00};
  if (!i2c_write_bytes(AHT20_ADDR, init_cmd, sizeof(init_cmd))) {
    Serial.println("[SENS] AHT20 init write failed");
    return false;
  }
  delay(10);

  uint8_t status = 0;
  if (!i2c_read_bytes(AHT20_ADDR, 0x71, &status, 1)) {
    Serial.println("[SENS] AHT20 status read failed");
    return false;
  }
  return true;
}

static bool read_aht20(float& temperature_c, float& humidity_pct)
{
  const uint8_t measure_cmd[3] = {0xAC, 0x33, 0x00};
  if (!i2c_write_bytes(AHT20_ADDR, measure_cmd, sizeof(measure_cmd))) return false;
  delay(80);

  uint8_t data[7] = {0};
  if (!i2c_read_bytes(AHT20_ADDR, 0x00, data, sizeof(data))) return false;
  if (data[0] & 0x80) return false;  // busy

  uint32_t raw_h = ((uint32_t)data[1] << 12) | ((uint32_t)data[2] << 4) | ((uint32_t)data[3] >> 4);
  uint32_t raw_t = ((uint32_t)(data[3] & 0x0F) << 16) | ((uint32_t)data[4] << 8) | (uint32_t)data[5];

  humidity_pct = (float)((double)raw_h * 100.0 / 1048576.0);
  temperature_c = (float)((double)raw_t * 200.0 / 1048576.0 - 50.0);
  return true;
}

// Инициализация датчика давления.
static bool init_pressure_sensor(uint8_t addr)
{
  uint8_t chip_id = 0;
  if (!i2c_read_bytes(addr, 0xD0, &chip_id, 1)) {
    Serial.printf("[SENS] pressure sensor 0x%02X chip id read failed\n", addr);
    return false;
  }
  if (chip_id != 0x60 && chip_id != 0x58) {
    Serial.printf("[SENS] pressure sensor 0x%02X wrong chip id: 0x%02X\n", addr, chip_id);
    return false;
  }
  // BMP280 влажность не отдаёт.
  // Если когда-нибудь попадётся BME280, влажность тоже можно будет читать.
  s_pressure.has_humidity = (chip_id == 0x60);

  uint8_t calib1[26] = {0};
  if (!i2c_read_bytes(addr, 0x88, calib1, sizeof(calib1))) {
    Serial.printf("[SENS] pressure sensor 0x%02X calibration block 1 read failed\n", addr);
    return false;
  }
  s_pressure.dig_T1 = (uint16_t)(calib1[1] << 8 | calib1[0]);
  s_pressure.dig_T2 = (int16_t)(calib1[3] << 8 | calib1[2]);
  s_pressure.dig_T3 = (int16_t)(calib1[5] << 8 | calib1[4]);
  s_pressure.dig_P1 = (uint16_t)(calib1[7] << 8 | calib1[6]);
  s_pressure.dig_P2 = (int16_t)(calib1[9] << 8 | calib1[8]);
  s_pressure.dig_P3 = (int16_t)(calib1[11] << 8 | calib1[10]);
  s_pressure.dig_P4 = (int16_t)(calib1[13] << 8 | calib1[12]);
  s_pressure.dig_P5 = (int16_t)(calib1[15] << 8 | calib1[14]);
  s_pressure.dig_P6 = (int16_t)(calib1[17] << 8 | calib1[16]);
  s_pressure.dig_P7 = (int16_t)(calib1[19] << 8 | calib1[18]);
  s_pressure.dig_P8 = (int16_t)(calib1[21] << 8 | calib1[20]);
  s_pressure.dig_P9 = (int16_t)(calib1[23] << 8 | calib1[22]);
  if (s_pressure.has_humidity) {
    s_pressure.dig_H1 = calib1[25];

    uint8_t calib2[7] = {0};
    if (!i2c_read_bytes(addr, 0xE1, calib2, sizeof(calib2))) {
      Serial.printf("[SENS] pressure sensor 0x%02X calibration block 2 read failed\n", addr);
      return false;
    }
    s_pressure.dig_H2 = (int16_t)(calib2[1] << 8 | calib2[0]);
    s_pressure.dig_H3 = calib2[2];
    s_pressure.dig_H4 = sign_extend_12((uint16_t)(calib2[3] << 4) | (calib2[4] & 0x0F));
    s_pressure.dig_H5 = sign_extend_12((uint16_t)(calib2[5] << 4) | (calib2[4] >> 4));
    s_pressure.dig_H6 = (int8_t)calib2[6];

    if (!i2c_write_reg(addr, 0xF2, 0x01)) {
      Serial.printf("[SENS] pressure sensor 0x%02X ctrl_hum write failed\n", addr);
      return false;
    }  // humidity x1
  }
  if (!i2c_write_reg(addr, 0xF5, 0xA0)) {
    Serial.printf("[SENS] pressure sensor 0x%02X config write failed\n", addr);
    return false;
  }  // standby/filter
  if (!i2c_write_reg(addr, 0xF4, 0x27)) {
    Serial.printf("[SENS] pressure sensor 0x%02X ctrl_meas write failed\n", addr);
    return false;
  }  // temp x1, press x1, normal mode
  return true;
}

// Считывание давления и служебной температуры из датчика давления.
static bool read_pressure_sensor(float& temperature_c, float& pressure_hpa, float& humidity_pct)
{
  // Температура из датчика давления нужна только для внутренней компенсации.
  uint8_t data[8] = {0};
  const size_t len = s_pressure.has_humidity ? sizeof(data) : 6;
  if (!i2c_read_bytes(s_pressure_addr, 0xF7, data, len)) return false;

  uint32_t adc_P = ((uint32_t)data[0] << 12) | ((uint32_t)data[1] << 4) | ((uint32_t)data[2] >> 4);
  uint32_t adc_T = ((uint32_t)data[3] << 12) | ((uint32_t)data[4] << 4) | ((uint32_t)data[5] >> 4);

  double var1 = (((double)adc_T) / 16384.0 - ((double)s_pressure.dig_T1) / 1024.0) * ((double)s_pressure.dig_T2);
  double var2 = ((((double)adc_T) / 131072.0 - ((double)s_pressure.dig_T1) / 8192.0) *
                 (((double)adc_T) / 131072.0 - ((double)s_pressure.dig_T1) / 8192.0)) *
                ((double)s_pressure.dig_T3);
  s_pressure.t_fine = var1 + var2;
  temperature_c = (float)((var1 + var2) / 5120.0);

  var1 = s_pressure.t_fine / 2.0 - 64000.0;
  var2 = var1 * var1 * ((double)s_pressure.dig_P6) / 32768.0;
  var2 = var2 + var1 * ((double)s_pressure.dig_P5) * 2.0;
  var2 = (var2 / 4.0) + (((double)s_pressure.dig_P4) * 65536.0);
  var1 = (((double)s_pressure.dig_P3) * var1 * var1 / 524288.0 + ((double)s_pressure.dig_P2) * var1) / 524288.0;
  var1 = (1.0 + var1 / 32768.0) * ((double)s_pressure.dig_P1);
  if (var1 == 0.0) return false;

  double p = 1048576.0 - (double)adc_P;
  p = (p - (var2 / 4096.0)) * 6250.0 / var1;
  var1 = ((double)s_pressure.dig_P9) * p * p / 2147483648.0;
  var2 = p * ((double)s_pressure.dig_P8) / 32768.0;
  p = p + (var1 + var2 + ((double)s_pressure.dig_P7)) / 16.0;
  pressure_hpa = (float)(p / 100.0);

  if (!s_pressure.has_humidity) {
    humidity_pct = NAN;
    return true;
  }

  uint32_t adc_H = ((uint32_t)data[6] << 8) | (uint32_t)data[7];
  double h = s_pressure.t_fine - 76800.0;
  h = (adc_H - (((double)s_pressure.dig_H4) * 64.0 + ((double)s_pressure.dig_H5) / 16384.0 * h)) *
      (((double)s_pressure.dig_H2) / 65536.0 *
       (1.0 + ((double)s_pressure.dig_H6) / 67108864.0 * h *
        (1.0 + ((double)s_pressure.dig_H3) / 67108864.0 * h)));
  h = h * (1.0 - ((double)s_pressure.dig_H1) * h / 524288.0);
  if (h > 100.0) h = 100.0;
  else if (h < 0.0) h = 0.0;
  humidity_pct = (float)h;

  return true;
}

static bool read_mhz19b(int& ppm)
{
  // MH-Z19B работает по обычному UART-протоколу без I2C.
  uint8_t cmd[9] = {0xFF, 0x01, 0x86, 0, 0, 0, 0, 0, 0};
  uint8_t checksum = 0;
  for (int i = 1; i < 8; ++i) checksum += cmd[i];
  cmd[8] = (uint8_t)(0xFF - checksum + 1);

  while (s_mhz19b.available() > 0) {
    (void)s_mhz19b.read();
  }

  s_mhz19b.write(cmd, sizeof(cmd));
  s_mhz19b.flush();

  uint8_t resp[9] = {0};
  size_t got = s_mhz19b.readBytes(resp, sizeof(resp));
  if (got != sizeof(resp)) {
    return false;
  }
  if (resp[0] != 0xFF || resp[1] != 0x86) {
    return false;
  }

  uint8_t sum = 0;
  for (int i = 1; i < 8; ++i) sum += resp[i];
  uint8_t expected = (uint8_t)(0xFF - sum + 1);
  if (resp[8] != expected) return false;

  ppm = (int)resp[2] * 256 + (int)resp[3];
  return true;
}

static void sensor_task(void* /*arg*/)
{
  // Фоновая задача, чтобы не блокировать UI и LVGL.
  for (;;) {
    internal_sensors_update();
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

} // namespace

void internal_sensors_begin()
{
  // Сбрасываем кэш датчиков перед первым запуском.
  s_data.temperature_c = NAN;
  s_data.humidity_pct = NAN;
  s_data.pressure_hpa = NAN;
  s_data.co2_ppm = 0;
  s_data.temperature_valid = false;
  s_data.humidity_valid = false;
  s_data.pressure_valid = false;
  s_data.co2_valid = false;
  s_data.last_update_ms = 0;
  s_last_aht20_init_ms = 0;
  s_last_pressure_init_ms = 0;
  s_last_mhz19b_init_ms = 0;
  s_aht20_warned = false;
  s_pressure_warned = false;
  s_mhz19b_warned = false;

  Serial.printf("[SENS] I2C shared bus SDA=%u SCL=%u\n", I2C_SDA_PIN, I2C_SCL_PIN);
  Serial.printf("[SENS] AHT20 addr=0x%02X, BMP280 addr=0x%02X/0x%02X, MH-Z19B RX=%u TX=%u\n",
                AHT20_ADDR, PRESSURE_SENSOR_ADDR_PRIMARY, PRESSURE_SENSOR_ADDR_FALLBACK, MHZ19B_RX_PIN, MHZ19B_TX_PIN);

  Serial.printf("[SENS] using I2C port %d (GT911 shared bus)\n", (int)s_i2c_port);

  s_mhz19b.begin(9600, SERIAL_8N1, MHZ19B_RX_PIN, MHZ19B_TX_PIN);
  s_mhz19b.setTimeout(250);
  Serial.println("[SENS] MH-Z19B UART ready");
  s_last_mhz19b_init_ms = millis();

  s_last_env_update_ms = millis();
  s_last_co2_update_ms = millis();

  if (s_sensor_task_handle == nullptr) {
    BaseType_t ok = xTaskCreatePinnedToCore(
        sensor_task,
        "sensor_task",
        4096,
        nullptr,
        1,
        &s_sensor_task_handle,
        0);
    if (ok != pdPASS) {
      s_sensor_task_handle = nullptr;
      Serial.println("[SENS] sensor task start failed");
    }
  }
}

void internal_sensors_update()
{
  const uint32_t now = millis();

  // Сначала пробуем поднять AHT20, потом датчик давления.
  if (!s_aht20_ready && now - s_last_aht20_init_ms >= 5000UL) {
    s_last_aht20_init_ms = now;
    if (init_aht20()) {
      s_aht20_ready = true;
      s_aht20_warned = false;
      Serial.println("[SENS] AHT20 OK");
      s_ui_refresh_pending = true;
    }
  }

  if (!s_pressure_ready && now - s_last_pressure_init_ms >= 5000UL) {
    s_last_pressure_init_ms = now;
    if (init_pressure_sensor(PRESSURE_SENSOR_ADDR_PRIMARY)) {
      s_pressure_ready = true;
      s_pressure_addr = PRESSURE_SENSOR_ADDR_PRIMARY;
      s_pressure_warned = false;
      Serial.println("[SENS] pressure sensor OK");
      s_ui_refresh_pending = true;
    } else if (init_pressure_sensor(PRESSURE_SENSOR_ADDR_FALLBACK)) {
      s_pressure_ready = true;
      s_pressure_addr = PRESSURE_SENSOR_ADDR_FALLBACK;
      s_pressure_warned = false;
      Serial.println("[SENS] pressure sensor OK");
      s_ui_refresh_pending = true;
    }
  }

  if (now - s_last_mhz19b_init_ms >= 30000UL && !s_mhz19b_warned) {
    s_last_mhz19b_init_ms = now;
    // UART уже поднят; здесь просто оставляем точку для редкого повторного опроса.
  }

  if (now - s_last_env_update_ms >= SENSOR_UPDATE_INTERVAL_MS) {
    s_last_env_update_ms = now;

    float aht_temp = NAN;
    float aht_hum = NAN;
    if (s_aht20_ready) {
      if (read_aht20(aht_temp, aht_hum)) {
        s_data.temperature_c = aht_temp;
        s_data.temperature_valid = true;
        s_data.humidity_pct = aht_hum;
        s_data.humidity_valid = true;
        s_ui_refresh_pending = true;
      } else if (!s_aht20_warned) {
        s_aht20_warned = true;
        Serial.println("[SENS] AHT20 read failed on shared I2C bus");
      }
    }

    float bme_pressure = NAN;
    bool bme_pressure_ok = false;
    if (s_pressure_ready) {
      float pressure_temp = NAN;
      float pressure_hum = NAN;
      if (read_pressure_sensor(pressure_temp, bme_pressure, pressure_hum)) {
        // Давление используем отдельно, без смешивания с AHT20.
        bme_pressure_ok = !isnan(bme_pressure);
        Serial.printf("[SENS] BMP280 temperature = %.1f C\n", (double)pressure_temp);
      } else if (!s_pressure_warned) {
        s_pressure_warned = true;
        Serial.printf("[SENS] pressure sensor read failed on 0x%02X\n", s_pressure_addr);
      }
    }

    if (bme_pressure_ok) {
      s_data.pressure_hpa = bme_pressure;
      s_data.pressure_valid = true;
      s_ui_refresh_pending = true;
    }
  }

  if (now - s_last_co2_update_ms >= CO2_UPDATE_INTERVAL_MS) {
    s_last_co2_update_ms = now;
    int ppm = 0;
    if (read_mhz19b(ppm)) {
      s_data.co2_ppm = ppm;
      s_data.co2_valid = true;
      s_ui_refresh_pending = true;
    } else if (!s_mhz19b_warned) {
      s_mhz19b_warned = true;
      Serial.println("[SENS] MH-Z19B read failed");
    }
  }

  s_data.last_update_ms = now;
}

const internal_sensors_data_t& internal_sensors_get()
{
  return s_data;
}

bool internal_sensors_take_ui_refresh()
{
  if (!s_ui_refresh_pending) {
    return false;
  }
  s_ui_refresh_pending = false;
  return true;
}
