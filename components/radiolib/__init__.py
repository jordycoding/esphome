from esphome import pins
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import (
    CONF_CLK_PIN,
    CONF_CS_PIN,
    CONF_ID,
    CONF_MISO_PIN,
    CONF_MOSI_PIN,
)

DEPENDENCIES = ["spi"]
CONF_GDO0_PIN = "GDO0_PIN"
CONF_GDO2_PIN = "GDO2_PIN"

radiolib_component_ns = cg.esphome_ns.namespace("radiolib_component")
RadiolibComponent = radiolib_component_ns.class_("RadiolibComponent", cg.Component)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(RadiolibComponent),
        cv.Required(CONF_CLK_PIN): pins.gpio_output_pin_schema,
        cv.Required(CONF_MOSI_PIN): pins.gpio_output_pin_schema,
        cv.Required(CONF_MISO_PIN): pins.gpio_input_pin_schema,
        cv.Required(CONF_CS_PIN): pins.gpio_output_pin_schema,
        cv.Required(CONF_GDO0_PIN): pins.gpio_input_pin_schema,
        cv.Required(CONF_GDO2_PIN): pins.gpio_input_pin_schema,
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    clk_pin = await cg.gpio_pin_expression(config[CONF_CLK_PIN])
    mosi_pin = await cg.gpio_pin_expression(config[CONF_MOSI_PIN])
    miso_pin = await cg.gpio_pin_expression(config[CONF_MISO_PIN])
    cs_pin = await cg.gpio_pin_expression(config[CONF_CS_PIN])
    gdo0_pin = await cg.gpio_pin_expression(config[CONF_GDO0_PIN])
    gdo2_pin = await cg.gpio_pin_expression(config[CONF_GDO2_PIN])
    cg.add(var.set_clk(clk_pin))
    cg.add(var.set_mosi(mosi_pin))
    cg.add(var.set_miso(miso_pin))
    cg.add(var.set_cs(cs_pin))
    cg.add(var.set_gdo0(gdo0_pin))
    cg.add(var.set_gdo2(gdo2_pin))


cg.add_library(
    name="RadioLib", repository="https://github.com/jgromes/RadioLib", version="7.4.0"
)
