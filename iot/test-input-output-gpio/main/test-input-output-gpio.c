#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void app_main(void) {
  gpio_reset_pin(GPIO_NUM_2);
  gpio_set_direction(GPIO_NUM_2, GPIO_MODE_OUTPUT);

  gpio_reset_pin(GPIO_NUM_0);
  gpio_set_direction(GPIO_NUM_0, GPIO_MODE_INPUT);
  gpio_pullup_en(GPIO_NUM_0);

  while (1) {
    int pressed = gpio_get_level(GPIO_NUM_0) == 0;
    gpio_set_level(GPIO_NUM_2, pressed);
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}
