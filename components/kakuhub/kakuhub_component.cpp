#include "Arduino.h"
#define RADIOLIB_LOW_LEVEL (1)
#include "RadioLib.h"

#include "kakuhub_component.h"
#include "esphome/core/log.h"
#include "NewRemoteReceiver.h"

namespace esphome {
namespace kakuhub_component {
static const char *TAG = "kakuhub_component.component";
void KakuhubComponent::setup() {
  cc1101_radio_ = radio_->get_radio();
  init_radio_();
  int interrupt = digitalPinToInterrupt(radio_->gdo0_num);
  NewRemoteReceiver::init(interrupt, 2, show_code);
}
void KakuhubComponent::loop() {}
void KakuhubComponent::dump_config() { ESP_LOGCONFIG(TAG, "Empty Kakuhub component"); }
void KakuhubComponent::init_radio_() {
  ESP_LOGCONFIG(TAG, "Setting up radio for Kaku RX");
  radio_->radio_state = cc1101_radio_->setFrequency(433.92e6);
  radio_->radio_state = cc1101_radio_->setOOK(true);
  radio_->radio_state = cc1101_radio_->SPIsetRegValue(RADIOLIB_CC1101_REG_PKTLEN, 0);

  radio_->radio_state = cc1101_radio_->SPIsetRegValue(RADIOLIB_CC1101_REG_AGCCTRL2, 0xc7);

  radio_->radio_state = cc1101_radio_->SPIsetRegValue(RADIOLIB_CC1101_REG_MDMCFG3, 0x93);  // Datarate

  radio_->radio_state = cc1101_radio_->SPIsetRegValue(RADIOLIB_CC1101_REG_MDMCFG4,
                                                      0x07);  // Bandwidth

  radio_->radio_state = cc1101_radio_->disableSyncWordFiltering(false);

  if (radio_->radio_state != RADIOLIB_ERR_NONE) {
    ESP_LOGE(TAG, "KaKu RX mode failed");
  } else {
    ESP_LOGCONFIG(TAG, "Radio in KaKu RX mode");
  }
  radio_->radio_state = cc1101_radio_->receiveDirectAsync();
}
void KakuhubComponent::show_code(unsigned int period, unsigned long address, unsigned long group_bit,
                                 unsigned long unit, unsigned long switch_type, boolean dim_level_present,
                                 byte dim_level) {
  ESP_LOGCONFIG(TAG, "Code: %lu", address);
  ESP_LOGCONFIG(TAG, " Period: %d", period);
  ESP_LOGCONFIG(TAG, " unit: %lu", unit);
  ESP_LOGCONFIG(TAG, " groupBit: %lu", group_bit);
  ESP_LOGCONFIG(TAG, " switchType: %lu", switch_type);

  if (dim_level_present) {
    ESP_LOGCONFIG(TAG, " dimLevel: %u", dim_level);
  }
}
}  // namespace kakuhub_component
}  // namespace esphome
