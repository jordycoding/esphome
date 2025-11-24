#pragma once

#include <cstdint>
#include "RadioLib.h"
#include "esphome/core/component.h"
#include "esphome/core/gpio.h"

namespace esphome {
namespace radiolib_component {
class RadiolibComponent : public Component {
 public:
  void setup() override;
  void loop() override;
  void dump_config() override;
  void set_clk(GPIOPin *pin) { this->clk_ = pin; };
  void set_mosi(GPIOPin *pin) { this->mosi_ = pin; }
  void set_miso(GPIOPin *pin) { this->miso_ = pin; };
  void set_cs(GPIOPin *pin) { this->cs_ = pin; };
  void set_gdo0(GPIOPin *pin) { this->gdo0_ = pin; };
  void set_gdo2(GPIOPin *pin) { this->gdo2_ = pin; };
  int16_t radio_state;
  CC1101 *get_radio();
  int gdo0_num;
  int gdo2_num;

 protected:
  GPIOPin *clk_;
  GPIOPin *mosi_;
  GPIOPin *miso_;
  GPIOPin *cs_;
  GPIOPin *gdo0_;
  GPIOPin *gdo2_;
  CC1101 *radio_;
  Module *mod_;
};
}  // namespace radiolib_component
}  // namespace esphome
