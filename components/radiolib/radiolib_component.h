#pragma once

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

 protected:
  GPIOPin *clk_;
  GPIOPin *mosi_;
  GPIOPin *miso_;
  GPIOPin *cs_;
  GPIOPin *gdo0_;
  GPIOPin *gdo2_;
  CC1101 *radio_;
};
}  // namespace radiolib_component
}  // namespace esphome
