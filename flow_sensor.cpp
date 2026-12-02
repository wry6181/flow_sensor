#include <stdio.h>

#include "pico/stdlib.h"
#include "hardware/i2c.h"

#include "flow_meter.h"
#include "front_panel.h"
#include "menu.h"
#include "ssd1306.h"

namespace {

constexpr uint PIN_I2C_SDA = 8;   // OLED SDA
constexpr uint PIN_I2C_SCL = 9;   // OLED SCL
constexpr uint PIN_ENC_A = 10;    // encoder TRA
constexpr uint PIN_ENC_B = 11;    // encoder TRB
constexpr uint PIN_ENC_SW = 12;   // encoder PSH
constexpr uint PIN_BTN_CON = 13;  // CON button
constexpr uint PIN_BTN_BAK = 14;  // BAK button
constexpr uint PIN_FLOW_SIGNAL = 15;  // VZS-005-VA pulse output

constexpr uint32_t kPulsesPerLitre = 1800;  // VZS-005-VA nominal K factor

constexpr uint32_t kLiveRefreshUs = 500000;
constexpr uint32_t kDisplayRetryMs = 500;
constexpr uint8_t kDefaultContrast = 0xCF;

int32_t g_calibration = 100;  // percent
int32_t g_contrast = kDefaultContrast;

FlowMeter g_meter({PIN_FLOW_SIGNAL, true, kPulsesPerLitre});

const char* flow_rate_text(void*) {
    static char buffer[24];
    snprintf(buffer, sizeof(buffer), "%.2f mL/m",
             static_cast<double>(g_meter.flow_lpm() * 1000.0f));
    return buffer;
}

const char* average_flow_text(void*) {
    static char buffer[24];
    snprintf(buffer, sizeof(buffer), "%.0f mL/m",
             static_cast<double>(g_meter.average_lpm() * 1000.0f));
    return buffer;
}

const char* moving_average_flow_text(void*) {
    static char buffer[24];
    snprintf(buffer, sizeof(buffer), "%.0fmL/m",
             static_cast<double>(g_meter.moving_average_lpm() * 1000.0f));
    return buffer;
}

const char* pulse_count_text(void*) {
    static char buffer[24];
    snprintf(buffer, sizeof(buffer), "%lu",
             static_cast<unsigned long>(g_meter.total_pulses()));
    return buffer;
}

const char* total_text(void*) {
    static char buffer[24];
    snprintf(buffer, sizeof(buffer), "%.0f mL",
             static_cast<double>(g_meter.total_litres() * 1000.0f));
    return buffer;
}

void reset_total(void*) {
    g_meter.reset();
}

void show_about(void*) {
    printf("flow_sensor v0.1\n");
    printf("Encoder: A=GP%u B=GP%u SW=GP%u\n",
           static_cast<unsigned>(PIN_ENC_A),
           static_cast<unsigned>(PIN_ENC_B),
           static_cast<unsigned>(PIN_ENC_SW));
    printf("Buttons: CON=GP%u BAK=GP%u\n",
           static_cast<unsigned>(PIN_BTN_CON),
           static_cast<unsigned>(PIN_BTN_BAK));
    printf("Display: SSD1306 128x64, I2C0 SDA=GP%u SCL=GP%u\n",
           static_cast<unsigned>(PIN_I2C_SDA),
           static_cast<unsigned>(PIN_I2C_SCL));
    printf("Flow meter: signal=GP%u, K=%lu imp/L\n",
           static_cast<unsigned>(PIN_FLOW_SIGNAL),
           static_cast<unsigned long>(kPulsesPerLitre));
}

MenuItem measure_items[] = {
    MenuItem::makeText("Q", flow_rate_text),
    MenuItem::makeText("QMV.AVG", moving_average_flow_text),
    MenuItem::makeText("Q AVG", average_flow_text),
    MenuItem::makeText("Q SUM", total_text),
    MenuItem::makeText("PULZUS", pulse_count_text),
    MenuItem::makeAction("NULLÁZÁS", reset_total),
};
Menu measure_menu("MÉRÉS", measure_items, count_of(measure_items));

MenuItem settings_items[] = {
    MenuItem::makeNumber("KALIBR.", &g_calibration, 50, 200, 1, "%"),
    MenuItem::makeNumber("KONTRAST", &g_contrast, 0, 255, 8),
};
Menu settings_menu("BEÁLLÍTÁS", settings_items, count_of(settings_items));

MenuItem root_items[] = {
    MenuItem::makeSubmenu("MÉRÉS", &measure_menu),
    MenuItem::makeSubmenu("BEÁLLÍTÁS", &settings_menu),
    MenuItem::makeAction("NÉVJEGY", show_about),
};
Menu root_menu("FŐMENÜ", root_items, count_of(root_items));

void i2c_scan(i2c_inst_t* i2c) {
    printf("I2C scan:");
    for (uint8_t address = 0x08; address < 0x78; ++address) {
        uint8_t dummy = 0;
        if (i2c_write_blocking(i2c, address, &dummy, 1, false) >= 0) {
            printf(" 0x%02X", address);
        }
    }
    printf("\n");
}

bool init_display(Ssd1306& display) {
    display.set_address(0x3C);
    if (display.init()) {
        return true;
    }
    display.set_address(0x3D);
    if (display.init()) {
        return true;
    }
    display.set_address(0x3C);
    return false;
}

}  // namespace

int main() {
    stdio_init_all();

#ifdef PICO_DEFAULT_LED_PIN
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
    gpio_put(PICO_DEFAULT_LED_PIN, PICO_DEFAULT_LED_PIN_INVERTED ? 1 : 0);
#endif

    g_meter.init();

    i2c_init(i2c0, 100 * 1000);
    gpio_set_function(PIN_I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(PIN_I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(PIN_I2C_SDA);
    gpio_pull_up(PIN_I2C_SCL);
    sleep_ms(150);

    Ssd1306 display(i2c0, 0x3C);
    bool display_ready = init_display(display);
    if (!display_ready) {
        printf("SSD1306 not found at 0x3C or 0x3D\n");
        i2c_scan(i2c0);
    }
    display.set_contrast(static_cast<uint8_t>(g_contrast));

    FrontPanelConfig panel_config;
    panel_config.encoder_a = PIN_ENC_A;
    panel_config.encoder_b = PIN_ENC_B;
    panel_config.encoder_switch = PIN_ENC_SW;
    panel_config.button_confirm = PIN_BTN_CON;
    panel_config.button_back = PIN_BTN_BAK;
    panel_config.encoder_reverse = false;
    panel_config.counts_per_detent = 4;
    FrontPanel panel(panel_config);
    panel.init();

    MenuController menu(root_menu, display);
    menu.invalidate();

    int32_t last_contrast = g_contrast;
    uint32_t last_refresh_us = time_us_32();
    uint32_t last_led_ms = to_ms_since_boot(get_absolute_time());
    uint32_t last_display_retry_ms = last_led_ms;
    bool led_on = false;

    while (true) {
        const PanelEvents events = panel.poll();
        if (!events.empty()) {
            menu.handle(events);
        }

        g_meter.set_calibration_percent(g_calibration);
        g_meter.update();

        const uint32_t now_ms = to_ms_since_boot(get_absolute_time());

        if (!display_ready &&
            static_cast<uint32_t>(now_ms - last_display_retry_ms) >=
                kDisplayRetryMs) {
            last_display_retry_ms = now_ms;
            display_ready = init_display(display);
            if (display_ready) {
                display.set_contrast(static_cast<uint8_t>(g_contrast));
                menu.invalidate();
                printf("SSD1306 found at 0x%02X\n",
                       static_cast<unsigned>(display.address()));
            }
        }

#ifdef PICO_DEFAULT_LED_PIN
        const uint32_t blink_ms = display_ready ? 500 : 100;
        if (static_cast<uint32_t>(now_ms - last_led_ms) >= blink_ms) {
            last_led_ms = now_ms;
            led_on = !led_on;
            gpio_put(PICO_DEFAULT_LED_PIN,
                     led_on != (PICO_DEFAULT_LED_PIN_INVERTED != 0));
        }
#endif

        if (g_contrast != last_contrast) {
            last_contrast = g_contrast;
            display.set_contrast(static_cast<uint8_t>(g_contrast));
        }

        const uint32_t now_us = time_us_32();
        if (static_cast<uint32_t>(now_us - last_refresh_us) >= kLiveRefreshUs) {
            last_refresh_us = now_us;
            menu.invalidate();
        }

        menu.update();
        sleep_ms(1);
    }
}
