#pragma once
#include <Geode/Geode.hpp>

namespace orion::config {
    inline bool enabled() {
        return geode::Mod::get()->getSettingValue<bool>("orion-enabled");
    }

    inline float speed(char const* key) {
        return geode::Mod::get()->getSettingValue<float>(key);
    }
}
