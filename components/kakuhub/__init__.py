from components.radiolib import RadiolibComponent
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import CONF_ID

RADIOLIB_ID = "radiolib_radio_id"
DEPENDENCIES = ["radiolib"]

kakuhub_ns = cg.esphome_ns.namespace("kakuhub_component")
KakuhubComponent = kakuhub_ns.class_("KakuhubComponent", cg.Component)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(KakuhubComponent),
        cv.GenerateID(RADIOLIB_ID): cv.use_id(RadiolibComponent),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    radio = await cg.get_variable(config[RADIOLIB_ID])
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    cg.add(var.set_radio(radio))


cg.add_library(
    name="NewRemoteSwitch",
    repository="https://github.com/1technophile/NewRemoteSwitch",
    version=None,
)
