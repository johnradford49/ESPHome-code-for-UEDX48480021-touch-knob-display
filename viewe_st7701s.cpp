#pragma once

#include "esphome/core/component.h"
#include "esphome/core/log.h"
#include "esphome/core/hal.h"
#include "esphome/components/display/display_buffer.h"

#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_rgb.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_lcd_panel_io.h"
#include "driver/spi_master.h"

namespace esphome {
namespace viewe_st7701s {

// ---------------------------------------------------------------------------
// Forward declaration of the display class
// ---------------------------------------------------------------------------
class VieweST7701S : public display::DisplayBuffer {
 public:
  // ---- pin setters called from Python codegen ----
  void set_spi_clk_pin(uint8_t pin)    { spi_clk_pin_   = pin; }
  void set_spi_mosi_pin(uint8_t pin)   { spi_mosi_pin_  = pin; }
  void set_spi_cs_pin(uint8_t pin)     { spi_cs_pin_    = pin; }
  void set_reset_pin(uint8_t pin)      { reset_pin_     = pin; }
  void set_backlight_pin(uint8_t pin)  { backlight_pin_ = pin; }
  void set_de_pin(uint8_t pin)         { de_pin_        = pin; }
  void set_vsync_pin(uint8_t pin)      { vsync_pin_     = pin; }
  void set_hsync_pin(uint8_t pin)      { hsync_pin_     = pin; }
  void set_pclk_pin(uint8_t pin)       { pclk_pin_      = pin; }

  void set_data_pins(const uint8_t r[5], const uint8_t g[6], const uint8_t b[5]) {
    for (int i = 0; i < 5; i++) r_pins_[i] = r[i];
    for (int i = 0; i < 6; i++) g_pins_[i] = g[i];
    for (int i = 0; i < 5; i++) b_pins_[i] = b[i];
  }

  // ---- content API — call these from automations / lambdas ----

  // Fill the entire screen with one colour (R, G, B each 0-255)
  void fill_color(uint8_t r, uint8_t g, uint8_t b);

  // Draw text at (x, y) in the given colour.
  // Uses the built-in 8×16 bitmap font — no external font file needed.
  void draw_text(int x, int y, const char *text, uint8_t r, uint8_t g, uint8_t b);

  // Draw a filled rectangle
  void draw_rect(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b);

  // Draw a horizontal progress bar (value 0-100)
  void draw_progress_bar(int x, int y, int w, int h,
                         uint8_t value,
                         uint8_t fg_r, uint8_t fg_g, uint8_t fg_b,
                         uint8_t bg_r, uint8_t bg_g, uint8_t bg_b);

  // Flush the software framebuffer to the display
  void flush();

  // ---- ESPHome lifecycle ----
  void setup() override;
  void loop() override {}
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::HARDWARE; }

  // DisplayBuffer overrides
  display::DisplayType get_display_type() override { return display::DisplayType::DISPLAY_TYPE_COLOR; }
  int get_width_internal()  override { return 480; }
  int get_height_internal() override { return 480; }

 protected:
  void draw_absolute_pixel_internal(int x, int y, Color color) override;

 private:
  // ---- hardware init helpers ----
  void init_spi_and_send_init_cmds_();
  void init_rgb_bus_();
  void reset_display_();
  void set_backlight_(bool on);

  // ---- inline framebuffer pixel helper (RGB565) ----
  inline void set_pixel_(int x, int y, uint8_t r, uint8_t g, uint8_t b) {
    if (x < 0 || x >= 480 || y < 0 || y >= 480) return;
    uint16_t pixel = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
    fb_[y * 480 + x] = pixel;
  }

  // ---- pin config ----
  uint8_t spi_clk_pin_{0}, spi_mosi_pin_{0}, spi_cs_pin_{0};
  uint8_t reset_pin_{0}, backlight_pin_{0};
  uint8_t de_pin_{0}, vsync_pin_{0}, hsync_pin_{0}, pclk_pin_{0};
  uint8_t r_pins_[5]{}, g_pins_[6]{}, b_pins_[5]{};

  // ---- runtime state ----
  esp_lcd_panel_handle_t panel_handle_{nullptr};
  uint16_t *fb_{nullptr};          // RGB565 framebuffer in PSRAM
  bool      initialized_{false};
};

}  // namespace viewe_st7701s
}  // namespace esphome
