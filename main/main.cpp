#include <stdio.h>
#include "sdkconfig.h"
#include "driver/i2c_master.h"
#include "esp_lcd_io_i2c.h"
#include "esp_lcd_panel_ssd1306.h"

#define LCD_SDA_PIN GPIO_NUM_21
#define LCD_SCL_PIN GPIO_NUM_22
#define LCD_I2C_ADDRESS 0x3C
#define LCD_SCL_SPEED_HZ 1000
#define LCD_HEIGHT_PX 32

extern "C" {

void app_main(void)
{
  i2c_master_bus_handle_t i2c_bus = NULL;
  const i2c_master_bus_config_t bus_config = {
    .i2c_port                      = I2C_NUM_0,
    .sda_io_num                    = LCD_SDA_PIN,
    .scl_io_num                    = LCD_SCL_PIN,
    .clk_source                    = I2C_CLK_SRC_DEFAULT,
    .glitch_ignore_cnt             = 7,
    .flags {
      .enable_internal_pullup  = true,
    },
  };
  ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &i2c_bus));

  esp_lcd_panel_io_handle_t io_handle = NULL;
  const esp_lcd_panel_io_i2c_config_t io_config = {
    .dev_addr            = LCD_I2C_ADDRESS,
    .control_phase_bytes = 1,
    .dc_bit_offset       = 6,
    .lcd_cmd_bits        = 8,
    .lcd_param_bits      = 8,
    .scl_speed_hz        = LCD_SCL_SPEED_HZ,
  };
  ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(i2c_bus, &io_config, &io_handle));

  esp_lcd_panel_handle_t panel_handle = NULL;
  esp_lcd_panel_ssd1306_config_t ssd1306_config = {
    .height = LCD_HEIGHT_PX,
  };
  esp_lcd_panel_dev_config_t panel_config = {
    .reset_gpio_num  = -1,
    .bits_per_pixel  = 1,
    .vendor_config   = &ssd1306_config,
  };
  ESP_ERROR_CHECK(esp_lcd_new_panel_ssd1306(io_handle, &panel_config, &panel_handle));
}

}
