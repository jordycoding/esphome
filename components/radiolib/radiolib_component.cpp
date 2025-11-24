#include "RadioLib.h"
using RadioLibModule = Module;

#include "radiolib_component.h"
#include "esphome/core/log.h"
#include "esphome/components/spi/spi.h"
#include "SPI.h"

#if CONFIG_IDF_TARGET_ESP32S2 || CONFIG_IDF_TARGET_ESP32S3
#define VSPI FSPI
#endif

SPIClass *vspi = NULL;

namespace esphome {
namespace radiolib_component {
static const char *TAG = "radiolib_spi_component.component";
void RadiolibComponent::setup() {
  vspi = new SPIClass(VSPI);
  int clk_num = spi::Utility::get_pin_no(clk_);
  int mosi_num = spi::Utility::get_pin_no(mosi_);
  int miso_mum = spi::Utility::get_pin_no(miso_);
  int cs_num = spi::Utility::get_pin_no(cs_);
  gdo0_num = spi::Utility::get_pin_no(gdo0_);
  gdo2_num = spi::Utility::get_pin_no(gdo2_);
  vspi->begin(clk_num, miso_mum, mosi_num, cs_num);
  mod_ = new RadioLibModule(cs_num, gdo0_num, RADIOLIB_NC, gdo2_num, *vspi);
  radio_ = new CC1101(mod_);
  radio_state = radio_->begin();
  if (radio_state != RADIOLIB_ERR_NONE) {
    ESP_LOGCONFIG(TAG, "Error initializing radio");
  } else {
    ESP_LOGCONFIG(TAG, "Initialized radio");
  }
}
void RadiolibComponent::loop() {}
void RadiolibComponent::dump_config() { ESP_LOGCONFIG(TAG, "Empty SPI component"); }
CC1101 *RadiolibComponent::get_radio() { return radio_; }
}  // namespace radiolib_component
}  // namespace esphome
