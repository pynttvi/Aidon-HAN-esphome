import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import uart, sensor
from esphome.const import (
    CONF_ID,
    UNIT_WATT,
    UNIT_VOLT,
    UNIT_AMPERE,
    ICON_POWER,
    ICON_FLASH,
    ICON_CURRENT_AC,
)

AUTO_LOAD = ["uart"]
# MULTI_CONF = True  # uncomment if you want to allow multiple han_parser blocks
han_ns = cg.esphome_ns.namespace("han_parser")
HANParser = han_ns.class_("HANParser", cg.Component, uart.UARTDevice)

CONF_POWER = "power"
CONF_NET_POWER = "net_power"
CONF_IMPORT_ENERGY = "import_energy"
CONF_EXPORT_ENERGY = "export_energy"
CONF_V_L1 = "voltage_l1"
CONF_V_L2 = "voltage_l2"
CONF_V_L3 = "voltage_l3"
CONF_I_L1 = "current_l1"
CONF_I_L2 = "current_l2"
CONF_I_L3 = "current_l3"

SENSOR_SCHEMA_W = sensor.sensor_schema(
    unit_of_measurement=UNIT_WATT,
    icon=ICON_POWER,
    accuracy_decimals=0,
    device_class="power",
    state_class="measurement",
)

SENSOR_SCHEMA_W = sensor.sensor_schema(
    unit_of_measurement=UNIT_WATT,
    icon=ICON_POWER,
    accuracy_decimals=0,
    device_class="power",
    state_class="measurement",
)

SENSOR_SCHEMA_V = sensor.sensor_schema(
    unit_of_measurement=UNIT_VOLT,
    icon=ICON_FLASH,
    accuracy_decimals=1,
    device_class="voltage",
    state_class="measurement",
)

SENSOR_SCHEMA_A = sensor.sensor_schema(
    unit_of_measurement=UNIT_AMPERE,
    icon=ICON_CURRENT_AC,
    accuracy_decimals=1,
    device_class="current",
    state_class="measurement",
)

SENSOR_SCHEMA_KWH = sensor.sensor_schema(
    unit_of_measurement="kWh",
    icon=ICON_FLASH,
    accuracy_decimals=3,
    device_class="energy",
    state_class="total_increasing",
)

CONFIG_SCHEMA = uart.UART_DEVICE_SCHEMA.extend(
    {
        cv.GenerateID(): cv.declare_id(HANParser),
        cv.Optional(CONF_POWER): SENSOR_SCHEMA_W,
        cv.Optional(CONF_NET_POWER): SENSOR_SCHEMA_W,
        cv.Optional(CONF_IMPORT_ENERGY): SENSOR_SCHEMA_KWH,
        cv.Optional(CONF_EXPORT_ENERGY): SENSOR_SCHEMA_KWH,
        cv.Optional(CONF_V_L1): SENSOR_SCHEMA_V,
        cv.Optional(CONF_V_L2): SENSOR_SCHEMA_V,
        cv.Optional(CONF_V_L3): SENSOR_SCHEMA_V,
        cv.Optional(CONF_I_L1): SENSOR_SCHEMA_A,
        cv.Optional(CONF_I_L2): SENSOR_SCHEMA_A,
        cv.Optional(CONF_I_L3): SENSOR_SCHEMA_A,
    }
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await uart.register_uart_device(var, config)

    if CONF_POWER in config:
        s = await sensor.new_sensor(config[CONF_POWER])
        cg.add(var.set_power_sensor(s))

    if CONF_NET_POWER in config:
        s = await sensor.new_sensor(config[CONF_NET_POWER])
        cg.add(var.set_net_power_sensor(s))

    if CONF_IMPORT_ENERGY in config:
        s = await sensor.new_sensor(config[CONF_IMPORT_ENERGY])
        cg.add(var.set_import_energy_sensor(s))

    if CONF_EXPORT_ENERGY in config:
        s = await sensor.new_sensor(config[CONF_EXPORT_ENERGY])
        cg.add(var.set_export_energy_sensor(s))

    if CONF_V_L1 in config:
        s = await sensor.new_sensor(config[CONF_V_L1])
        cg.add(var.set_voltage_l1_sensor(s))
    if CONF_V_L2 in config:
        s = await sensor.new_sensor(config[CONF_V_L2])
        cg.add(var.set_voltage_l2_sensor(s))
    if CONF_V_L3 in config:
        s = await sensor.new_sensor(config[CONF_V_L3])
        cg.add(var.set_voltage_l3_sensor(s))

    if CONF_I_L1 in config:
        s = await sensor.new_sensor(config[CONF_I_L1])
        cg.add(var.set_current_l1_sensor(s))
    if CONF_I_L2 in config:
        s = await sensor.new_sensor(config[CONF_I_L2])
        cg.add(var.set_current_l2_sensor(s))
    if CONF_I_L3 in config:
        s = await sensor.new_sensor(config[CONF_I_L3])
        cg.add(var.set_current_l3_sensor(s))
