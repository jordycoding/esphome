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
  CC1101 *cc1101_radio_;

 private:
  void init_radio_();
  static void show_code(unsigned int period, unsigned long address, unsigned long group_bit, unsigned long unit,
                        unsigned long switch_type, boolean dim_level_present, byte dim_level);
};
}  // namespace kakuhub_component
}  // namespace esphome
