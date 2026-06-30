# Weather station for ESP32 smart displays

## Русский

Метеостанция для плат `JC8048W550C` и `ESP32-8048S070C`.
Проект работает с двумя источниками погоды:

- OpenWeatherMap
- Open-Meteo

Лицензия: MIT.

## Что умеет

- отображает текущую погоду и прогноз
- хранит настройки Wi-Fi, города, координат, таймзоны и API-ключа
- поддерживает ночную и дневную тему
- умеет работать с обоими дисплеями из `platformio.ini`

## Сборка

Проект собирается через PlatformIO.

```bash
pio run -e JC8048W550C
pio run -e esp32-8048S070C
```

## Загрузка

Для первой загрузки:

```bash
pio run -e JC8048W550C -t upload
```

или выберите нужное окружение в PlatformIO IDE.

## Важные замечания

- Репозиторий использует submodule `boards`, поэтому после клонирования нужно инициализировать подмодули.
- Настройки Wi-Fi и API-ключи сохраняются в EEPROM на устройстве, в Git их хранить не нужно.
- Если меняете UI в EEZ Studio, пересобирайте `src/ui/*` и `esp32-smartdisplay-demo.eez-project`.

## Структура

- `src/` - основная прошивка
- `src/ui/` - сгенерированный интерфейс LVGL/EEZ
- `boards/` - submodule с описаниями плат
- `img/`, `fonts/` - ресурсы интерфейса
- `factory_only_16MB.csv` - таблица разделов для 16 MB flash

## English

Weather station firmware for the `JC8048W550C` and `ESP32-8048S070C` boards.
The project supports two weather providers:

- OpenWeatherMap
- Open-Meteo

License: MIT.

## Features

- shows current weather and forecast
- stores Wi-Fi, city, coordinates, timezone, and API key settings
- supports day and night themes
- works with both displays defined in `platformio.ini`

## Build

The project is built with PlatformIO.

```bash
pio run -e JC8048W550C
pio run -e esp32-8048S070C
```

## Upload

For the first upload:

```bash
pio run -e JC8048W550C -t upload
```

Or select the target environment in PlatformIO IDE.

## Notes

- The repository uses the `boards` submodule, so initialize submodules after cloning.
- Wi-Fi settings and API keys are stored in EEPROM on the device, not in Git.
- If you change the UI in EEZ Studio, regenerate `src/ui/*` and `esp32-smartdisplay-demo.eez-project`.

## Благодарности и используемые проекты

В этом проекте используются наработки и библиотеки из проекта [esp32-smartdisplay](https://github.com/rzeldent/esp32-smartdisplay), а также board definitions из [platformio-espressif32-sunton](https://github.com/rzeldent/platformio-espressif32-sunton).

Основная логика метеостанции, интерфейс, работа с погодными серверами и адаптация под платы JC8048W550C и ESP32-8048S070C выполнены в рамках этого проекта.
