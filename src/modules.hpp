#pragma once
#include <Geode/Geode.hpp>

namespace orion::modules {
    struct SpeedOption {
        char const* key;
        char const* label;
    };

    inline constexpr SpeedOption speedOptions[] = {
        {"entry-speed", "Velocidad de entrada al nivel"},
        {"play-speed", "Velocidad de PLAY al nivel"},
        {"message-speed", "Velocidad de aceptar mensajes"},
        {"exit-speed", "Velocidad de salida del nivel"},
        {"page-speed", "Velocidad de cambio de página"},
        {"list-return-speed", "Velocidad de salida a la lista"}
    };
}
