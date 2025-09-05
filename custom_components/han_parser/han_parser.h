#pragma once
#include "esphome/components/uart/uart.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/core/component.h"
#include <vector>
#include <string>

namespace esphome
{
  namespace han_parser
  {

    class HANParser : public Component, public uart::UARTDevice
    {
    public:
      HANParser() = default;
      explicit HANParser(uart::UARTComponent *parent) : uart::UARTDevice(parent) {}

      void loop() override;

      // setters...
      void set_power_sensor(sensor::Sensor *s) { power_w_ = s; }
      void set_net_power_sensor(sensor::Sensor *s) { net_power_w_ = s; }
      void set_import_energy_sensor(sensor::Sensor *s) { imp_kwh_ = s; }
      void set_export_energy_sensor(sensor::Sensor *s) { exp_kwh_ = s; }

      void set_energy_import_kwh(sensor::Sensor *s) { e_imp_kwh_ = s; }
      void set_energy_export_kwh(sensor::Sensor *s) { e_exp_kwh_ = s; }

      void set_voltage_l1_sensor(sensor::Sensor *s) { v_l1_ = s; }
      void set_voltage_l2_sensor(sensor::Sensor *s) { v_l2_ = s; }
      void set_voltage_l3_sensor(sensor::Sensor *s) { v_l3_ = s; }
      void set_current_l1_sensor(sensor::Sensor *s) { i_l1_ = s; }
      void set_current_l2_sensor(sensor::Sensor *s) { i_l2_ = s; }
      void set_current_l3_sensor(sensor::Sensor *s) { i_l3_ = s; }

    protected:
      void process_ascii_frame_();
      static bool extract_(const std::string &s, const char *key, std::string &out);
      static float to_num_(std::string v);

      std::vector<uint8_t> buf_;
      bool in_ascii_{false};

      sensor::Sensor *power_w_{nullptr};
      sensor::Sensor *net_power_w_{nullptr};
      sensor::Sensor *e_imp_kwh_{nullptr};
      sensor::Sensor *e_exp_kwh_{nullptr};
      sensor::Sensor *imp_kwh_{nullptr};
      sensor::Sensor *exp_kwh_{nullptr};
      sensor::Sensor *v_l1_{nullptr};
      sensor::Sensor *v_l2_{nullptr};
      sensor::Sensor *v_l3_{nullptr};
      sensor::Sensor *i_l1_{nullptr};
      sensor::Sensor *i_l2_{nullptr};
      sensor::Sensor *i_l3_{nullptr};
    };

  } // namespace han_parser
} // namespace esphome
