import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import pins
from esphome.const import CONF_ID, CONF_LAMBDA

# ESPHome external components that ARE a display don't use platform:.
# Instead they register as a top-level component and expose a display handle.
# The YAML uses:
#   viewe_st7701s:
#     id: knob_display
#     ...

DEPENDENCIES = ["esp32"]
AUTO_LOAD = []

CONF_SPI_CLK_PIN   = "spi_clk_pin"
CONF_SPI_MOSI_PIN  = "spi_mosi_pin"
CONF_SPI_CS_PIN    = "spi_cs_pin"
CONF_RESET_PIN     = "reset_pin"
CONF_BACKLIGHT_PIN = "backlight_pin"
CONF_DE_PIN        = "de_pin"
CONF_VSYNC_PIN     = "vsync_pin"
CONF_HSYNC_PIN     = "hsync_pin"
CONF_PCLK_PIN      = "pclk_pin"
CONF_RED_PINS      = "red_pins"
CONF_GREEN_PINS    = "green_pins"
CONF_BLUE_PINS     = "blue_pins"

viewe_st7701s_ns = cg.esphome_ns.namespace("viewe_st7701s")
VieweST7701S = viewe_st7701s_ns.class_("VieweST7701S", cg.Component)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(VieweST7701S),
        cv.Required(CONF_SPI_CLK_PIN):   pins.gpio_output_pin_schema,
        cv.Required(CONF_SPI_MOSI_PIN):  pins.gpio_output_pin_schema,
        cv.Required(CONF_SPI_CS_PIN):    pins.gpio_output_pin_schema,
        cv.Required(CONF_RESET_PIN):     pins.gpio_output_pin_schema,
        cv.Required(CONF_BACKLIGHT_PIN): pins.gpio_output_pin_schema,
        cv.Required(CONF_DE_PIN):        pins.gpio_output_pin_schema,
        cv.Required(CONF_VSYNC_PIN):     pins.gpio_output_pin_schema,
        cv.Required(CONF_HSYNC_PIN):     pins.gpio_output_pin_schema,
        cv.Required(CONF_PCLK_PIN):      pins.gpio_output_pin_schema,
        cv.Required(CONF_RED_PINS):   cv.All(
            cv.ensure_list(pins.gpio_output_pin_schema), cv.Length(min=5, max=5)
        ),
        cv.Required(CONF_GREEN_PINS): cv.All(
            cv.ensure_list(pins.gpio_output_pin_schema), cv.Length(min=6, max=6)
        ),
        cv.Required(CONF_BLUE_PINS):  cv.All(
            cv.ensure_list(pins.gpio_output_pin_schema), cv.Length(min=5, max=5)
        ),
        cv.Optional(CONF_LAMBDA): cv.lambda_,
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)

    async def add_pin(setter, key):
        p = await cg.gpio_pin_expression(config[key])
        cg.add(getattr(var, setter)(p))

    await add_pin("set_spi_clk_pin",   CONF_SPI_CLK_PIN)
    await add_pin("set_spi_mosi_pin",  CONF_SPI_MOSI_PIN)
    await add_pin("set_spi_cs_pin",    CONF_SPI_CS_PIN)
    await add_pin("set_reset_pin",     CONF_RESET_PIN)
    await add_pin("set_backlight_pin", CONF_BACKLIGHT_PIN)
    await add_pin("set_de_pin",        CONF_DE_PIN)
    await add_pin("set_vsync_pin",     CONF_VSYNC_PIN)
    await add_pin("set_hsync_pin",     CONF_HSYNC_PIN)
    await add_pin("set_pclk_pin",      CONF_PCLK_PIN)

    r_pins = [await cg.gpio_pin_expression(p) for p in config[CONF_RED_PINS]]
    g_pins = [await cg.gpio_pin_expression(p) for p in config[CONF_GREEN_PINS]]
    b_pins = [await cg.gpio_pin_expression(p) for p in config[CONF_BLUE_PINS]]
    cg.add(var.set_data_pins(r_pins, g_pins, b_pins))

    if CONF_LAMBDA in config:
        lambda_ = await cg.process_lambda(
            config[CONF_LAMBDA], [], return_type=cg.void
        )
        cg.add(var.set_writer(lambda_))
