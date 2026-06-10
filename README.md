# VIEWESMART UEDX48480021-MD80ET — ESPHome External Component

## Why an external component?

ESPHome's built-in `st7701s` and `mipi_rgb` drivers share GPIO 12/13 between
SPI (init commands) and the RGB data bus. They never call `esp_lcd_panel_io_del()`
to release those pins after init, so the RGB bus never starts — resulting in
coloured vertical bands.

This external component does the init correctly:
1. Initialises SPI on GPIO 12/13 and sends all ST7701S register writes
2. **Calls `esp_lcd_panel_io_del()` and `spi_bus_free()`** — releasing GPIO 12/13
3. Initialises the RGB parallel bus, which now owns GPIO 12/13 cleanly

---

## File layout

```
touch-knob.yaml                  ← your ESPHome config
components/
  viewe_st7701s/
    __init__.py                  ← ESPHome Python codegen (YAML→C++)
    viewe_st7701s.h              ← C++ class declaration
    viewe_st7701s.cpp            ← Hardware init + drawing primitives
    font8x16.h                   ← Embedded 8×16 bitmap font (no .ttf needed)
```

Place this whole folder in your ESPHome config directory (next to `secrets.yaml`).

---

## Drawing API

Call these from within the `lambda:` block:

| Method | Description |
|--------|-------------|
| `fill_color(r, g, b)` | Fill entire screen with an RGB colour |
| `draw_text(x, y, "text", r, g, b)` | Draw a string using the built-in 8×16 font |
| `draw_rect(x, y, w, h, r, g, b)` | Draw a filled rectangle |
| `draw_progress_bar(x, y, w, h, value, fg_r, fg_g, fg_b, bg_r, bg_g, bg_b)` | Draw a horizontal bar (value 0–100) |
| `flush()` | **Always call this last** — pushes the framebuffer to the panel |

You can also use standard ESPHome `it.print()`, `it.line()` etc — they write
into the same framebuffer via `draw_absolute_pixel_internal`. Just call
`flush()` at the end of your lambda.

### Example lambda

```yaml
lambda: |-
  id(knob_display).fill_color(0, 0, 0);
  id(knob_display).draw_text(140, 200, "Hello!", 255, 255, 255);
  id(knob_display).flush();
```

### Showing a sensor value

```yaml
lambda: |-
  id(knob_display).fill_color(10, 10, 30);

  char buf[32];
  snprintf(buf, sizeof(buf), "%.1f C", id(my_temp_sensor).state);
  id(knob_display).draw_text(140, 220, buf, 255, 180, 0);

  // Progress bar for humidity
  int hum = (int) id(my_humidity_sensor).state;
  id(knob_display).draw_progress_bar(80, 310, 320, 24, hum,
    0, 160, 255,   // blue fill
    40, 40, 40     // dark background
  );

  id(knob_display).flush();
```

---

## Troubleshooting

| Symptom | Likely cause | Fix |
|---------|-------------|-----|
| Coloured vertical bands | SPI init not completing | Check GPIO 12/13 `allow_other_uses: true` in YAML |
| All white / backlight only | RGB bus timing wrong | Check `pclk_active_neg` flag in `.cpp` — try flipping it |
| Garbled colours | Wrong pixel format | Confirm `0x3A, 0x50` (RGB565) is in init sequence |
| Touch not responding | Wrong I2C address | Try address `0x15` or scan with `i2c: scan: true` |
| Encoder direction reversed | Swap pin_a / pin_b | Swap GPIO5 ↔ GPIO6 in YAML |
