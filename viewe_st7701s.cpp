#pragma once

#include "esphome/core/component.h"
#include "esphome/core/log.h"
#include "esphome/core/hal.h"
#include <functional>

#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_rgb.h"
#include "esp_lcd_panel_io.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"

namespace esphome {
namespace viewe_st7701s {

static const uint16_t DISPLAY_W = 480;
static const uint16_t DISPLAY_H = 480;

class VieweST7701S : public Component {
 public:
  // ── Pin setters (called from generated code) ──────────────
  void set_spi_clk_pin(uint8_t p)    { spi_clk_pin_   = p; }
  void set_spi_mosi_pin(uint8_t p)   { spi_mosi_pin_  = p; }
  void set_spi_cs_pin(uint8_t p)     { spi_cs_pin_    = p; }
  void set_reset_pin(uint8_t p)      { reset_pin_     = p; }
  void set_backlight_pin(uint8_t p)  { backlight_pin_ = p; }
  void set_de_pin(uint8_t p)         { de_pin_        = p; }
  void set_vsync_pin(uint8_t p)      { vsync_pin_     = p; }
  void set_hsync_pin(uint8_t p)      { hsync_pin_     = p; }
  void set_pclk_pin(uint8_t p)       { pclk_pin_      = p; }

  void set_data_pins(const std::vector<uint8_t> &r,
                     const std::vector<uint8_t> &g,
                     const std::vector<uint8_t> &b) {
    for (int i = 0; i < 5; i++) r_pins_[i] = r[i];
    for (int i = 0; i < 6; i++) g_pins_[i] = g[i];
    for (int i = 0; i < 5; i++) b_pins_[i] = b[i];
  }

  void set_writer(std::function<void()> &&writer) { writer_ = writer; }

  // ── Public drawing API ────────────────────────────────────
  void fill_color(uint8_t r, uint8_t g, uint8_t b);
  void draw_text(int x, int y, const char *text, uint8_t r, uint8_t g, uint8_t b);
  void draw_rect(int x, int y, int w, int h, uint8_t r, uint8_t g, uint8_t b);
  void draw_progress_bar(int x, int y, int w, int h, uint8_t value,
                         uint8_t fg_r, uint8_t fg_g, uint8_t fg_b,
                         uint8_t bg_r, uint8_t bg_g, uint8_t bg_b);

  // ── Must be called at the end of every draw cycle ─────────
  void flush();

  // ── ESPHome lifecycle ─────────────────────────────────────
  void setup() override;
  void loop() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::HARDWARE; }

 private:
  void reset_display_();
  void init_spi_and_send_init_cmds_();
  void init_rgb_bus_();
  void set_backlight_(bool on);

  inline void set_pixel_(int x, int y, uint8_t r, uint8_t g, uint8_t b) {
    if ((unsigned)x >= DISPLAY_W || (unsigned)y >= DISPLAY_H) return;
    uint16_t px = ((uint16_t)(r & 0xF8) << 8)
                | ((uint16_t)(g & 0xFC) << 3)
                | (b >> 3);
    fb_[y * DISPLAY_W + x] = px;
  }

  // Pins
  uint8_t spi_clk_pin_{0}, spi_mosi_pin_{0}, spi_cs_pin_{0};
  uint8_t reset_pin_{0}, backlight_pin_{0};
  uint8_t de_pin_{0}, vsync_pin_{0}, hsync_pin_{0}, pclk_pin_{0};
  uint8_t r_pins_[5]{}, g_pins_[6]{}, b_pins_[5]{};

  // Runtime
  esp_lcd_panel_handle_t panel_{nullptr};
  uint16_t *fb_{nullptr};
  bool initialized_{false};

  std::function<void()> writer_;
};

}  // namespace viewe_st7701s
}  // namespace esphome
