#include "kakuhub_component.h"
#include "esphome/core/log.h"

namespace esphome {
namespace kakuhub_component {
static const char *TAG = "kakuhub_component.component";
void KakuhubComponent::setup() {}
void KakuhubComponent::loop() {}
void KakuhubComponent::dump_config() { ESP_LOGCONFIG(TAG, "Empty Kakuhub component"); }
}  // namespace kakuhub_component
}  // namespace esphome
