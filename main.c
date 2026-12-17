#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

int main() {
    stdio_init_all();

    const uint LED_PIN = 25;
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    adc_init();

    adc_set_temp_sensor_enabled(true);

    adc_select_input(4);

    const float conversion_factor = 3.3f / (1 << 12);
    bool led_state = false;

    while (true) {
        __uint16_t raw = adc_read();
        float voltage = raw * conversion_factor;
        float temp_c = 27.0f - (voltage - 0.706f) / 0.001721f;

        printf("raw=%4u | Vbe=%.4f | temp=%.2f C\n", raw, voltage, temp_c);

        led_state = !led_state;
        gpio_put(LED_PIN, led_state);
        sleep_ms(1000);
    }
}