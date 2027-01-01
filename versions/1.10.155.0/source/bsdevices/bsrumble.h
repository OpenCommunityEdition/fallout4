#pragma once

namespace Rumble {

enum RUMBLE_PATTERN {
    RP_CONSTANT,
    RP_PERIODIC_SQUARE,
    RP_PERIODIC_TRIANGLE,
    RP_PERIODIC_SAWTOOTH,
    RP_COUNT,
};

enum RUMBLE_TYPE {
    BIG_MOTOR,
    SMALL_MOTOR,
};

struct AutoRumblePause {
    AutoRumblePause();
    ~AutoRumblePause();
};

}  // namespace Rumble
