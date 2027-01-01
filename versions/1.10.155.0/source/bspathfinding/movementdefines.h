#pragma once
#include "bssystem/bsfixedstring.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
namespace Movement { struct MaxSpeeds; }

namespace Movement {

enum SPEED_DIRECTION {
    TRANSLATION,
    LEFT = 0,
    RIGHT,
    FORWARD,
    BACK,
    ROTATIONS,
    PITCH = 4,
    ROLL,
    YAW,
    DIR_COUNT,
};

enum SPEED_TYPE {
    STAND,
    WALK,
    RUN,
    SPRINT,
    TYPE_COUNT,
};

struct MaxSpeeds {
    MaxSpeeds(const Movement::MaxSpeeds & aMaxSpeeds);
    MaxSpeeds();
    const Movement::MaxSpeeds & operator=(const Movement::MaxSpeeds & aMaxSpeeds);
    void ModifyAllSpeeds(float afMultiplier);
    void ModifyTranslationSpeeds(float afMultiplier);
    void ModifyRunTranslationSpeeds(float afMultiplier);
    void ModifyRotationSpeeds(const float afMultiplierC);
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    float Speeds[7][4];  // 0x0
};

struct TypeData {
    TypeData();
    bool QValid() const;
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    BSFixedString TypeName;  // 0x0
    Movement::MaxSpeeds DefaultData;  // 0x8
    float fFloatHeight;  // 0x78
    float fFlightAngleGain;  // 0x7c
};

}  // namespace Movement
