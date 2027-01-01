#pragma once
#include <math.h>
#include "bscore/bscoremath.h"
#include "bssystem/bsfixedstring.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;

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

// The maximum speed of a mover by direction and gait, in units or radians per second.
struct MaxSpeeds {
    MaxSpeeds() {
        for (unsigned int i = 0; i < DIR_COUNT; i++) {
            for (unsigned int j = 0; j < TYPE_COUNT; j++)
                Speeds[i][j] = 0.0f;
        }
    }

    MaxSpeeds(const MaxSpeeds &aMaxSpeeds) {
        for (unsigned int i = 0; i < DIR_COUNT; i++) {
            for (unsigned int j = 0; j < TYPE_COUNT; j++)
                Speeds[i][j] = aMaxSpeeds.Speeds[i][j];
        }
    }

    const MaxSpeeds &operator=(const MaxSpeeds &aMaxSpeeds) {
        for (unsigned int i = 0; i < DIR_COUNT; i++) {
            for (unsigned int j = 0; j < TYPE_COUNT; j++)
                Speeds[i][j] = aMaxSpeeds.Speeds[i][j];
        }
        return *this;
    }

    void ModifyAllSpeeds(float afMultiplier) {
        if (afMultiplier >= 0.0f) {
            for (unsigned int i = 0; i < DIR_COUNT; i++) {
                for (unsigned int j = 0; j < TYPE_COUNT; j++)
                    Speeds[i][j] *= afMultiplier;
            }
        }
    }

    void ModifyTranslationSpeeds(float afMultiplier) {
        if (afMultiplier >= 0.0f) {
            for (unsigned int i = TRANSLATION; i < ROTATIONS; i++) {
                for (unsigned int j = 0; j < TYPE_COUNT; j++)
                    Speeds[i][j] *= afMultiplier;
            }
        }
    }

    // A run never gets slower than the walk in the same direction.
    void ModifyRunTranslationSpeeds(float afMultiplier) {
        if (afMultiplier >= 0.0f) {
            for (unsigned int i = TRANSLATION; i < ROTATIONS; i++) {
                float fSpeed = Speeds[i][RUN] * afMultiplier;
                if (fSpeed > Speeds[i][WALK])
                    Speeds[i][RUN] = fSpeed;
                else
                    Speeds[i][RUN] = Speeds[i][WALK];
            }
        }
    }

    void ModifyRotationSpeeds(const float afMultiplierC) {
        if (afMultiplierC >= 0.0f) {
            for (unsigned int i = ROTATIONS; i < DIR_COUNT; i++) {
                for (unsigned int j = 0; j < TYPE_COUNT; j++)
                    Speeds[i][j] *= afMultiplierC;
            }
        }
    }

    void Write(BSPathingStreamWrite &arStream) const;
    void Read(BSPathingStreamRead &arStream);

    float Speeds[DIR_COUNT][TYPE_COUNT];
};

namespace Constants {

static const float fSmallAngleS = DEG_1;
static const float fSmallAngleSpeedS = DEG_1;
static const float fMaxAngleToConsiderForwardC = DEG_15;

}  // namespace Constants

struct TypeData {
    TypeData() : fFloatHeight(0.0f), fFlightAngleGain(0.1f) {}

    bool QValid() const { return TypeName.QLength() > 0; }

    void Write(BSPathingStreamWrite &arStream) const;
    void Read(BSPathingStreamRead &arStream);

    BSFixedString TypeName;
    MaxSpeeds DefaultData;
    float fFloatHeight;
    float fFlightAngleGain;
};

}  // namespace Movement

// Brings an angle into the range from -pi to pi.
inline float BSAngleWrap(float aAngle) {
    BSWrap(aAngle, -3.1415927f, 3.1415927f);
    return aAngle;
}

inline float BSAngleWrapAndAbs(float aAngle) {
    return BSAbs(BSAngleWrap(aAngle));
}
