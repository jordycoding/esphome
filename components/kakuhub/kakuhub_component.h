#pragma once

#include "esphome/core/component.h"
#include "esphome/components/radiolib/radiolib_component.h"

namespace esphome {
namespace kakuhub_component {
class KakuhubComponent : public Component {
 public:
  void setup() override;
  void loop() override;
  void dump_config() override;
  void set_radio(radiolib_component::RadiolibComponent *radio) { this->radio_ = radio; }

 protected:
  radiolib_component::RadiolibComponent *radio_;
};
}  // namespace kakuhub_component
}  // namespace esphome
