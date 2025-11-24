#include "radiolib_component.h"
#include "esphome/core/log.h"
#include "esphome/components/spi/spi.h"
#include "RadioLib.h"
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
  int clk_num = spi::Utility::get_pin_no(cs_);
  int mosi_num = spi::Utility::get_pin_no(mosi_);
  int miso_mum = spi::Utility::get_pin_no(miso_);
  int cs_num = spi::Utility::get_pin_no(cs_);
  vspi->begin(clk_num, miso_mum, mosi_num, cs_num);
}
void RadiolibComponent::loop() {}
void RadiolibComponent::dump_config() { ESP_LOGCONFIG(TAG, "Empty SPI component"); }
}  // namespace radiolib_component
}  // namespace esphome
