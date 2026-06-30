// Этот модуль централизует ВСЕ "мои переменные": хранение + C-интерфейс.
// Все строки имеют компактные буферы, как было согласовано.
// Важно: значения длиннее буфера будут аккуратно обрезаны (в конце всегда '\0').

#include <cstring>                      // std::strncpy
extern "C" {                            // C-интерфейс для EEZ / C-кода

// ===== РАЗМЕРЫ БУФЕРОВ =====
static constexpr size_t SSID_LEN         = 16;  // SSID (макс. 15 символов + '\0')
static constexpr size_t PASS_LEN         = 16;  // пароль (макс. 15 символов + '\0')
static constexpr size_t COORD_LEN        = 16;  // широта/долгота как строки
static constexpr size_t APIKEY_LEN       = 40;  // ключ OWM (~32-36), с запасом
static constexpr size_t SERVER_LEN       = 24;  // "api.openweathermap.org" (22) + '\0' + небольшой запас
static constexpr size_t NTP_LEN          = 24;  // "pool.ntp.org" и аналоги
static constexpr size_t CITY_LEN         = 24;  // названия городов средние/короткие
static constexpr size_t COUNTRY_LEN      = 8;   // "KZ", "RU", "USA", с запасом
static constexpr size_t TZ_LEN           = 8;   // "+5", "UTC+3", "GMT+05"
static constexpr size_t API_VER_LEN      = 16;  // "2.5", "3.0", "open_meteo"
static constexpr size_t FORCE_NIGHT_LEN  = 4;   // "0" / "1"
static constexpr size_t NIGHT_BKL_LEN    = 4;   // "0" .. "100"

// ===== Wi-Fi =====
static char ssid[SSID_LEN] = "ssid";         // первый SSID (видно в UI)
static char ssid2[SSID_LEN] = "";              // второй SSID (скрыт, только в памяти)

static char password[PASS_LEN] = "password"; // пароль для первого SSID (видно в UI)
static char password2[PASS_LEN] = "";           // пароль для второго SSID (скрыт, только в памяти)

// Многострочные буферы больше не нужны — убираем парсинг
const char *get_var_ssid() { return ssid; }
void set_var_ssid(const char *value) {
    std::strncpy(ssid, value ? value : "", SSID_LEN - 1);
    ssid[SSID_LEN - 1] = '\0';
}

const char *get_var_ssid_first(void) { return ssid; }
const char *get_var_ssid_second(void) { return ssid2; }
const char *get_var_ssid2(void) { return ssid2; }
void set_var_ssid2(const char *value) {
    std::strncpy(ssid2, value ? value : "", SSID_LEN - 1);
    ssid2[SSID_LEN - 1] = '\0';
}

const char *get_var_password() { return password; }
void set_var_password(const char *value) {
    std::strncpy(password, value ? value : "", PASS_LEN - 1);
    password[PASS_LEN - 1] = '\0';
}

const char *get_var_password_first(void) { return password; }
const char *get_var_password_second(void) { return password2; }
const char *get_var_password2(void) { return password2; }
void set_var_password2(const char *value) {
    std::strncpy(password2, value ? value : "", PASS_LEN - 1);
    password2[PASS_LEN - 1] = '\0';
}

// ===== Гео / API =====
static char lat[COORD_LEN] = "43.23";          // широта строкой
const char *get_var_lat() { return lat; }      // геттер широты
void set_var_lat(const char *value) {          // сеттер широты
    std::strncpy(lat, value ? value : "", COORD_LEN - 1);
    lat[COORD_LEN - 1] = '\0';
}

static char lon[COORD_LEN] = "76.88";          // долгота строкой
const char *get_var_lon() { return lon; }      // геттер долготы
void set_var_lon(const char *value) {          // сеттер долготы
    std::strncpy(lon, value ? value : "", COORD_LEN - 1);
    lon[COORD_LEN - 1] = '\0';
}

static char apikey[APIKEY_LEN] = "API KEY openweathermap.org"; // ключ OWM
const char *get_var_apikey() { return apikey; } // геттер API ключа
void set_var_apikey(const char *value) {        // сеттер API ключа
    std::strncpy(apikey, value ? value : "", APIKEY_LEN - 1);
    apikey[APIKEY_LEN - 1] = '\0';
}

static char server[SERVER_LEN] = "api.openweathermap.org"; // адрес OWM
const char *get_var_server() { return server; } // геттер сервера
void set_var_server(const char *value) {        // сеттер сервера
    std::strncpy(server, value ? value : "", SERVER_LEN - 1);
    server[SERVER_LEN - 1] = '\0';
}

// ===== Время / Локация =====
static char ntp_server[NTP_LEN] = "pool.ntp.org"; // NTP сервер
const char *get_var_ntp_server() { return ntp_server; } // геттер NTP
void set_var_ntp_server(const char *value) {      // сеттер NTP
    std::strncpy(ntp_server, value ? value : "", NTP_LEN - 1);
    ntp_server[NTP_LEN - 1] = '\0';
}

static char city[CITY_LEN] = "Almaty";       // город
const char *get_var_city() { return city; }  // геттер города
void set_var_city(const char *value) {       // сеттер города
    std::strncpy(city, value ? value : "", CITY_LEN - 1);
    city[CITY_LEN - 1] = '\0';
}

static char country[COUNTRY_LEN] = "KZ";     // код страны
const char *get_var_country() { return country; } // геттер страны
void set_var_country(const char *value) {    // сеттер страны
    std::strncpy(country, value ? value : "", COUNTRY_LEN - 1);
    country[COUNTRY_LEN - 1] = '\0';
}

static char timezone_[TZ_LEN] = "+5";        // часовой пояс
const char *get_var_timezone() { return timezone_; } // геттер пояса
void set_var_timezone(const char *value) {   // сеттер пояса
    std::strncpy(timezone_, value ? value : "", TZ_LEN - 1);
    timezone_[TZ_LEN - 1] = '\0';
}

// ===== Версия API OWM =====
static char owm_api_version[API_VER_LEN] = "2.5";  // версия API: 2.5, 3.0 или open_meteo
const char *get_var_owm_api_version() { return owm_api_version; } // геттер версии API
void set_var_owm_api_version(const char *value) {  // сеттер версии API
    std::strncpy(owm_api_version, value ? value : "", API_VER_LEN - 1);
    owm_api_version[API_VER_LEN - 1] = '\0';
}

// ===== Временный принудительный ночной режим =====
static char force_night_theme[FORCE_NIGHT_LEN] = "0";
const char *get_var_force_night_theme() { return force_night_theme; }
void set_var_force_night_theme(const char *value) {
    std::strncpy(force_night_theme, value ? value : "", FORCE_NIGHT_LEN - 1);
    force_night_theme[FORCE_NIGHT_LEN - 1] = '\0';
}

// ===== Яркость ночной подсветки =====
static char night_backlight[NIGHT_BKL_LEN] = "22";
const char *get_var_night_backlight() { return night_backlight; }
void set_var_night_backlight(const char *value) {
    std::strncpy(night_backlight, value ? value : "", NIGHT_BKL_LEN - 1);
    night_backlight[NIGHT_BKL_LEN - 1] = '\0';
}









} // extern "C"
