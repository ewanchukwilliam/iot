#include "driver/gpio.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "app";

void app_main(void) {
  // --- LED (GPIO 2) and BOOT button (GPIO 0) ---
  gpio_reset_pin(GPIO_NUM_2);
  gpio_set_direction(GPIO_NUM_2, GPIO_MODE_OUTPUT);

  gpio_reset_pin(GPIO_NUM_0);
  gpio_set_direction(GPIO_NUM_0, GPIO_MODE_INPUT);
  gpio_pullup_en(GPIO_NUM_0);

  // --- ADC1 channel 0 (GPIO 36) ---
  adc_oneshot_unit_handle_t adc;
  adc_oneshot_unit_init_cfg_t unit_cfg = {.unit_id = ADC_UNIT_1};
  ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit_cfg, &adc));

  adc_oneshot_chan_cfg_t chan_cfg = {
      .atten = ADC_ATTEN_DB_12,
      .bitwidth = ADC_BITWIDTH_DEFAULT,
  };
  ESP_ERROR_CHECK(adc_oneshot_config_channel(adc, ADC_CHANNEL_0, &chan_cfg));

  adc_cali_handle_t cali;
  adc_cali_line_fitting_config_t cali_cfg = {
      .unit_id = ADC_UNIT_1,
      .atten = ADC_ATTEN_DB_12,
      .bitwidth = ADC_BITWIDTH_DEFAULT,
  };
  ESP_ERROR_CHECK(adc_cali_create_scheme_line_fitting(&cali_cfg, &cali));

  int ticks = 0;
  while (1) {
    // button -> LED, checked every 10 ms so it feels instant
    int pressed = gpio_get_level(GPIO_NUM_0) == 0;
    gpio_set_level(GPIO_NUM_2, pressed);

    // voltage, printed every 50 loops = 500 ms
    if (ticks++ % 50 == 0) {
      int raw, mv;
      ESP_ERROR_CHECK(adc_oneshot_read(adc, ADC_CHANNEL_0, &raw));
      ESP_ERROR_CHECK(adc_cali_raw_to_voltage(cali, raw, &mv));
      ESP_LOGI(TAG, "raw=%d  voltage=%d mV  button=%s", raw, mv,
               pressed ? "pressed" : "released");
    }

    vTaskDelay(pdMS_TO_TICKS(10));
  }
}
