#pragma once
#include "esphome/components/light/addressable_light.h"

namespace esphome {
namespace virtual_addressable_light {

class VirtualAddressableLight : public light::AddressableLight {
 public:
  void set_num_leds(int num_leds) {
    num_leds_ = num_leds;
    // the color data of the LEDs, followed by one byte of effect data per LED
    buf_ = new uint8_t[light::BufferColorAccessor::buffer_bytes(
        num_leds, this->internal_accessor_.channel_colors.bytes_per_led())]();
    this->internal_accessor_.set_buffer(buf_, num_leds);
    this->accessor_ = &this->internal_accessor_;
  }

  int32_t size() const override { return num_leds_; }

  light::LightTraits get_traits() override {
    auto traits = light::LightTraits();
    traits.set_supported_color_modes({light::ColorMode::RGB});
    return traits;
  }

  void write_state(light::LightState* state) override { this->mark_shown_(); }

  void clear_effect_data() override { this->internal_accessor_.clear_effect_data(num_leds_); }

 protected:
  int num_leds_ = 0;
  uint8_t* buf_ = nullptr;
  // RGB, with the color correction of the light (ESPHome 2026.12 and newer)
  light::CorrectedBufferColorAccessor internal_accessor_{nullptr, nullptr, {0, 1, 2}, &this->correction_};
};

}  // namespace virtual_addressable_light
}  // namespace esphome
