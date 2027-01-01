#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <float.h>

// @f4 0x1424e9a10
// MovementUtils::ComputeRotationFromDelta   movementutils.cpp:37
namespace f4m_1424e9a20 {
// MovementUtils_ComputeRotationFromDelta: 152 bytes.
// Real name (PC_PDB_2019): MovementUtils::ComputeRotationFromDelta
// Declaration: float MovementUtils::ComputeRotationFromDelta(float afCurrentAngle, float afTargetAngle, float afTimeDelta)
// Decorated: ?ComputeRotationFromDelta@MovementUtils@@YAMMMM@Z
// Original source file: BSPathfinding/MovementUtils.cpp
// Tag it: // src: PC_PDB_2019 0x1424e9a20
// Read it with `python3 f4check.py --disasm 0x1424e9a20` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace MovementUtils {

// src: PC_PDB_2019 0x1424e9a20
// Turn speed needed to go from the current angle to the target angle (wrapped to [-PI, PI]) within afTimeDelta.
float ComputeRotationFromDelta(float afCurrentAngle, float afTargetAngle, float afTimeDelta)
{
    if (afTimeDelta > 0.0f) {
        float fDelta = afTargetAngle - afCurrentAngle;
        if (fDelta > 3.1415927f) {
            fDelta = fmodf(fDelta - -3.1415927f, 6.2831855f) - 3.1415927f;
        } else if (fDelta < -3.1415927f) {
            fDelta = fmodf(fDelta - -3.1415927f, 6.2831855f) + 3.1415927f;
        }
        return fDelta / afTimeDelta;
    }
    return 0.0f;
}

}  // namespace MovementUtils
}   // namespace f4m_1424e9a20

// @f4 0x1424e9fb0
// MovementUtils::ComputePitchFromVector   movementutils.cpp:151
namespace f4m_1424e9fc0 {
// Returns the elevation angle of a direction: atan2 of its z against the length of its x/y part.
float MovementUtils_ComputePitchFromVector(const float* direction)
{
    return atan2f(direction[2], sqrtf(direction[0] * direction[0] + direction[1] * direction[1]));
}
}   // namespace f4m_1424e9fc0

// @f4 0x1424e9fe0
// MovementUtils::ComputeHeadingOffsetBetweenVectors   movementutils.cpp:160
namespace f4m_1424e9ff0 {
extern "C" float atan2f_f(float y, float x);
extern "C" float DAT_142c49ddc;
extern "C" float DAT_142c54430;
extern "C" float DAT_142c49dd8;
extern "C" float DAT_142eac494;

struct Vec2_1424e9ff0 {
    float x;
    float y;
};

extern "C" float MovementUtils_ComputeHeadingOffsetBetweenVectors(const Vec2_1424e9ff0* a, const Vec2_1424e9ff0* b)
{
    float angle = atan2f_f(b->x, b->y);
    float result = angle - atan2f_f(a->x, a->y);
    if (result < DAT_142c49ddc) {
        result += DAT_142c54430;
    }
    if (result > DAT_142c49dd8) {
        result += DAT_142eac494;
    }
    return result;
}
}   // namespace f4m_1424e9ff0

// @f4 0x1424ea170
// MovementUtils::ComputeCurrentSpeedForNormalizedDirection   movementutils.cpp:211
namespace f4m_1424ea180 {
namespace Movement {
// src: PC_PDB_2019 0x1424ea180
struct MaxSpeeds {
    float Speeds[7][4];
};
}

extern const __m128 DAT_142c48f30;
extern const float DAT_142c49180;
extern const float DAT_142c48d60;

// src: reasoned name for the absolute directional component
static inline float DirectionMagnitude(float component)
{
    return _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(component), DAT_142c48f30));
}

namespace MovementUtils {
// src: PC_PDB_2019 0x1424ea180
float ComputeCurrentSpeedForNormalizedDirection(
    const NiPoint3& arSpeedVector, const Movement::MaxSpeeds& arCurrentMaxSpeeds,
    float& arRetMinSpeed, float& arRetMaxSpeed)
{
    const float lengthSquared = arSpeedVector.x * arSpeedVector.x +
                                arSpeedVector.y * arSpeedVector.y +
                                arSpeedVector.z * arSpeedVector.z;
    float length = sqrtf(lengthSquared);
    float result = 0.0f;
    if (length > 0.0f) {
        float inverseLength = DAT_142c48d60 / length;
        float x = arSpeedVector.x * inverseLength;
        float y = arSpeedVector.y * inverseLength;
        float walkWeight, runWeight;
        if (length >= DAT_142c49180) {
            walkWeight = 0.0f;
            runWeight = DAT_142c48d60;
        } else if (!(length > DAT_142c48d60)) {
            walkWeight = length;
            runWeight = 0.0f;
        } else {
            runWeight = length - DAT_142c48d60;
            walkWeight = DAT_142c48d60 - runWeight;
        }
        int xDirection = (x >= 0.0f) ? 1 : 0;
        int yDirectionOffset = (y >= 0.0f) ? 0 : 1;
        float xWeight = DirectionMagnitude(x);
        float yWeight = DirectionMagnitude(y);
        int yDirection = 2 + yDirectionOffset;
        float inverseWeight = DAT_142c48d60 / (yWeight + xWeight);
        result = ((arCurrentMaxSpeeds.Speeds[xDirection][1] * walkWeight +
                   runWeight * arCurrentMaxSpeeds.Speeds[xDirection][2]) * xWeight +
                  (arCurrentMaxSpeeds.Speeds[yDirection][1] * walkWeight +
                   runWeight * arCurrentMaxSpeeds.Speeds[yDirection][2]) * yWeight) * inverseWeight;
        arRetMinSpeed = (arCurrentMaxSpeeds.Speeds[xDirection][1] * xWeight +
                         arCurrentMaxSpeeds.Speeds[yDirection][1] * yWeight) * inverseWeight;
        arRetMaxSpeed = (yWeight * arCurrentMaxSpeeds.Speeds[yDirection][2] +
                         xWeight * arCurrentMaxSpeeds.Speeds[xDirection][2]) * inverseWeight;
    } else {
        arRetMinSpeed = arCurrentMaxSpeeds.Speeds[2][1];
        arRetMaxSpeed = arCurrentMaxSpeeds.Speeds[2][2];
    }
    return result;
}
}
}   // namespace f4m_1424ea180

// @f4 0x1424ea590
// MovementUtils::CanStrafe   movementutils.cpp:338
namespace f4m_1424ea5a0 {
extern const float DAT_142c4b1b8;  // a float threshold

// Answers whether both values of the first pair (+0x4, +0x8) or both values of the second pair (+0x14, +0x18) reach
// the threshold DAT_142c4b1b8.
bool MovementUtils_CanStrafe(const float* object)
{
    float limit = DAT_142c4b1b8;
    return (!(limit > object[1]) && !(limit > object[2])) || (!(limit > object[5]) && !(limit > object[6]));
}
}   // namespace f4m_1424ea5a0

// @f4 0x1424ea5c0
// MovementUtils::CanReachGoalAtCurrentSpeed   movementutils.cpp:355
namespace f4m_1424ea5d0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3 operator-(const NiPoint3 &v) const { return NiPoint3(x - v.x, y - v.y, z - v.z); }
    NiPoint3 operator+(const NiPoint3 &v) const { return NiPoint3(x + v.x, y + v.y, z + v.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    NiPoint3 Cross(const NiPoint3 &v) const {
        return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
    }
    float Dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
    float SqrLength() const { return Dot(*this); }
};
struct MovementBand {
    float idle, walk, run, sprint;
};
struct MovementRates {
    MovementBand directions[6];
    MovementBand turning;
};
extern float fSmallAngleSpeedS_f;
extern float TWOPI;
extern const NiPoint3 NiPoint3_UNIT_Z;

// src: reasoned from the planar destination test and speed-dependent turning circle.
bool CanReachDestinationByTurning(const NiPoint3 &origin, const NiPoint3 &target, float heading,
                                  float speed, const MovementRates &rates) {
    NiPoint3 forward(sinf(heading), cosf(heading), 0.0f);
    float lateral = (target - origin).Cross(forward).z;
    bool reachable = true;
    if (fabsf(lateral) > 0.1f) {
        const MovementBand &ratesForward = rates.directions[2];
        float gait;
        float walk = ratesForward.walk;
        float run = ratesForward.run;
        if (speed <= walk) {
            gait = walk > 0.0f ? speed / walk : 0.0f;
        } else if (speed >= run) {
            gait = run > 0.0f ? 1.0f + speed / run : 0.0f;
        } else {
            float range = run - walk;
            gait = range > 0.0f ? 1.0f + (speed - walk) / range : walk;
        }

        float turnRate;
        if (gait <= 1.0f)
            turnRate = rates.turning.walk;
        else if (gait <= 2.0f)
            turnRate = (2.0f - gait) * rates.turning.walk + (gait - 1.0f) * rates.turning.run;
        else
            turnRate = rates.turning.run;

        if (turnRate >= fSmallAngleSpeedS_f) {
            const float radiusSquared = (TWOPI / turnRate) * speed * 0.318309886f;
            const float radius = sqrtf(radiusSquared);
            float sign = lateral < 0.0f ? -1.0f : 1.0f;
            NiPoint3 offset = forward.Cross(NiPoint3_UNIT_Z) * radius * sign;
            NiPoint3 center = origin + offset;
            NiPoint3 delta(target.x - center.x, target.y - center.y, 0.0f);
            reachable = delta.SqrLength() >= radiusSquared;
        } else {
            reachable = false;
        }
    }
    return reachable;
}
}   // namespace f4m_1424ea5d0

// @f4 0x1424eaa60
// MovementUtils::EstimateTransitionDistance   movementutils.cpp:443
namespace f4m_1424eaa70 {
namespace MovementUtils
{
// src: PC_PDB_2019 0x1424eaa70
bool EstimateTransitionDistance(float afCurrentSpeed, float afTargetSpeed, float afAcceleration,
    float afDeceleration, float& arOutDistance, float& arOutTime)
{
    const float delta = afTargetSpeed - afCurrentSpeed;
    const float rate = delta >= 0.0f ? afAcceleration : afDeceleration;
    bool valid = false;
    if (rate > 0.0f)
    {
        const float time = fabsf(delta) / rate;
        const float distance = (afCurrentSpeed + delta * 0.5f) * time;
        arOutTime = time;
        arOutDistance = distance;
        valid = true;
    }
    else
    {
        arOutTime = FLT_MAX;
        arOutDistance = FLT_MAX;
    }
    return valid;
}
}
}   // namespace f4m_1424eaa70

// @f4 0x1424eaad0
// MovementUtils::ComputeSpeedForSlowDownDistance   movementutils.cpp:479
namespace f4m_1424eaae0 {
// Solves a constant-acceleration move for its duration and final speed:
//   distance = initialSpeed * t + acceleration * t^2 / 2
// so t = (sqrt(initialSpeed^2 + 2 * acceleration * distance) - initialSpeed)
//     / acceleration, and the final speed is initialSpeed + acceleration * t.
// The move is only solved when the acceleration is at least 5.0 and the
// radicand is not negative.  src: reasoned name (movement module; the
// neighbouring helpers in this unit are the MovementAgent/MovementArbiter
// solvers)
bool SolveAcceleratedMove(float acceleration, float distance, float initialSpeed,
                          float* outDuration, float* outSpeed)
{
    bool solved = acceleration >= 5.0f;
    if (solved) {
        float radicand = 2.0f * acceleration * distance + initialSpeed * initialSpeed;
        solved = radicand >= 0.0f;
        if (solved) {
            float duration = (sqrtf(radicand) - initialSpeed) / acceleration;
            *outDuration = duration;
            *outSpeed = duration * acceleration + initialSpeed;
        }
    }
    return solved;
}
}   // namespace f4m_1424eaae0

// @f4 0x1424eab40
// MovementUtils::ComputeSpeedForDistanceAndTargetSpeed   movementutils.cpp:508
namespace f4m_1424eab50 {
// src: PC_PDB_2019 0x1424eab50

extern "C" const float DAT_142c4b1b8;

namespace MovementUtils {

bool ComputeSpeedForDistanceAndTargetSpeed(
    float afAcceleration,
    float afDeceleration,
    float afCurrentSpeed,
    float afTargetSpeed,
    float afDistance,
    float& arfOutTime,
    float& arfOutSpeed,
    bool abValidateAcceleration)
{
    float accel = (afCurrentSpeed > afTargetSpeed) ? -afDeceleration : afAcceleration;
    if (abValidateAcceleration && fabsf(accel) < DAT_142c4b1b8) {
        return false;
    }

    float disc = (afTargetSpeed * afTargetSpeed) - (accel * 2.0f * afDistance);
    bool valid = (disc >= 0.0f);
    if (valid) {
        float speed = sqrtf(disc);
        arfOutSpeed = speed;
        arfOutTime = (afTargetSpeed - speed) / accel;
    }
    return valid;
}

} // namespace MovementUtils
}   // namespace f4m_1424eab50

// @f4 0x1424eb0d0
// MovementUtils::NormalizeSpeed   movementutils.cpp:570
namespace f4m_1424eb0e0 {
namespace Movement {
    struct MaxSpeeds {
        enum Direction { kForward = 2, kDirectionCount = 7 };
        enum Gait { kWalk = 1, kRun = 2, kGaitCount = 4 };
        float speed[kDirectionCount][kGaitCount];
    };
}

namespace MovementUtils {
    // src: PC_PDB_2019 0x1424eb0e0
    float NormalizeSpeed(float speed, const Movement::MaxSpeeds& maxSpeeds)
    {
        const float walkSpeed = maxSpeeds.speed[Movement::MaxSpeeds::kForward][Movement::MaxSpeeds::kWalk];
        float runSpeed = maxSpeeds.speed[Movement::MaxSpeeds::kForward][Movement::MaxSpeeds::kRun];
        float normalizedSpeed;
        if (!(speed > walkSpeed)) {
            normalizedSpeed = walkSpeed > 0.0f ? speed / walkSpeed : 0.0f;
        } else if (!(speed < runSpeed)) {
            normalizedSpeed = runSpeed > 0.0f ? 1.0f + speed / runSpeed : 0.0f;
        } else {
            runSpeed -= walkSpeed;
            normalizedSpeed = runSpeed > 0.0f ? 1.0f + (speed - walkSpeed) / runSpeed : walkSpeed;
        }
        return normalizedSpeed;
    }
}
}   // namespace f4m_1424eb0e0

// @f4 0x1424eb200
// MovementUtils::GetMaxRotationSpeedFromSpeed   movementutils.cpp:642
namespace f4m_1424eb210 {
class NiPoint3;
namespace Movement
{
    struct MaxSpeeds { float Speeds[7][4]; };
}

namespace MovementUtils
{
    inline float NormalizeSpeed(float speed, const Movement::MaxSpeeds& maxSpeeds)
    {
        const float walk = maxSpeeds.Speeds[2][1];
        const float run = maxSpeeds.Speeds[2][2];
        float result = 0.0f;
        if (speed <= walk)
        {
            result = walk > 0.0f ? speed / walk : 0.0f;
        }
        else if (speed >= run)
        {
            result = run > 0.0f ? speed / run + 1.0f : 0.0f;
        }
        else
        {
            const float range = run - walk;
            result = range > 0.0f ? (speed - walk) / range + 1.0f : walk;
        }
        return result;
    }

    void GetMaxRotationSpeedFromNormalizedSpeed(float, const Movement::MaxSpeeds&, NiPoint3&);

    // src: PC_PDB_2019 0x1424eb210
    void GetMaxRotationSpeedFromSpeed(float afSpeedC, const Movement::MaxSpeeds& arCurrentMaxSpeedsC,
        NiPoint3& arOutMaxRotationSpeed)
    {
        GetMaxRotationSpeedFromNormalizedSpeed(NormalizeSpeed(afSpeedC, arCurrentMaxSpeedsC),
            arCurrentMaxSpeedsC, arOutMaxRotationSpeed);
    }
}
}   // namespace f4m_1424eb210

// @f4 0x1424eb480
// MovementUtils::DampenMovementVector   movementutils.cpp:764
namespace f4m_1424eb490 {
struct NiPoint3 {
  float x, y, z;

  NiPoint3 operator*(float scale) const {
    NiPoint3 v = {x * scale, y * scale, z * scale};
    return v;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    NiPoint3 v = {x - p.x, y - p.y, z - p.z};
    return v;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  float dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
  float length() const { return sqrtf(dot(*this)); }
};

struct MovementAxis {
  union {
    __m128 packed;
    struct {
      float x, y, z, w;
    };
  };
};
struct __declspec(align(16)) BasisRow : NiPoint3 {};
struct MovementBasis {
  BasisRow right, forward, up;
};
void MovementUtils_ComputeRotationFromEulerAngles(float yaw, float pitch, float roll, MovementBasis &basis);
extern const NiPoint3 NiPoint3_ZERO;

struct Movement {
  MovementAxis angles;
  float speed;

  NiPoint3 velocity() const {
    if (speed > 0) {
      MovementBasis basis;
      MovementUtils_ComputeRotationFromEulerAngles(angles.z, angles.x, angles.y, basis);
      NiPoint3 forward = basis.forward;
      return forward * speed;
    }
    return NiPoint3_ZERO;
  }
};

void MovementUtils_DampenMovementVector(const Movement &current, const Movement &desired,
                   float acceleration, float deceleration, float dt,
                   Movement &result) {
  NiPoint3 from = current.velocity();
  NiPoint3 to = desired.velocity();
  NiPoint3 change = to - from;
  bool speedingUp =
      (current.speed == 0 || (desired.speed > 0 && from.dot(to) > 0)) &&
      desired.speed > current.speed;
  float limit = (speedingUp ? acceleration : deceleration) * dt;
  float length = change.length();
  if (length > limit) {
    change *= 1.0f / length;
    change *= limit;
    change += from;
    // The limited velocity determines the output angles and speed.
    result.angles.x =
        -atan2f(change.z, sqrtf(change.x * change.x + change.y * change.y));
    result.angles.y = 0;
    result.angles.z = atan2f(change.x, change.y);
    result.speed = change.length();
  } else {
    result.angles.packed = desired.angles.packed;
    result.speed = desired.speed;
  }
}
}   // namespace f4m_1424eb490

// @f4 0x1424ebfe0
// MovementUtils::QuadraticSmoothing   movementutils.cpp:984
namespace f4m_1424ebff0 {
float MovementUtils_QuadraticSmoothing(float position, float velocity, float targetPosition,
                    float targetVelocity, float dt, float acceleration,
                    float maxSpeed, float positionTolerance, float velocityTolerance)
{
    float distance = targetPosition - position;
    float velocityChange = targetVelocity - velocity;
    float newVelocity = targetVelocity;
    if (fabsf(distance) >= positionTolerance || fabsf(velocityChange) >= velocityTolerance) {
        float travel = distance * acceleration;
        float kinetic = velocityChange * velocityChange * 0.5f;
        float signedAcceleration = acceleration;
        float limit = dt * acceleration;
        if (travel < -kinetic) {
            travel *= -1.0f;
            signedAcceleration = -acceleration;
        }
        float radicand = kinetic + travel;
        if (radicand > velocityTolerance * velocityTolerance * velocityTolerance) {
            float brakeTime = sqrtf(radicand) / acceleration;
            float switchTime = velocityChange / signedAcceleration + brakeTime;
            float change;
            if (dt > switchTime) {
                if (dt > switchTime + brakeTime)
                    change = distance / dt + velocityChange;
                else
                    change = (2.0f * switchTime - switchTime * switchTime / dt - 0.5f * dt) * signedAcceleration;
            } else {
                float targetTravel = (switchTime + brakeTime) * targetVelocity + distance;
                float predictedSpeed = signedAcceleration * dt + velocity;
                float step = predictedSpeed * dt;
                float fraction = 1.0f;
                if (fabsf(step / dt) > velocityTolerance) {
                    float inverseStep = 1.0f / step;
                    float switchFraction = (switchTime * signedAcceleration * switchTime * 0.5f + switchTime * velocity) * inverseStep;
                    if (switchFraction >= 0.0f && switchFraction < fraction)
                        fraction = switchFraction;
                    float targetFraction = inverseStep * targetTravel;
                    if (targetFraction >= 0.0f && targetFraction < fraction)
                        fraction = targetFraction;
                }
                change = (fraction * (velocity + signedAcceleration * dt)) - velocity;
            }
            float lowerLimit = -limit;
            if (change > limit)
                change = limit;
            else if (change < lowerLimit)
                change = lowerLimit;
            newVelocity = change + velocity;
        }
    }
    float minSpeed = -maxSpeed;
    if (newVelocity > maxSpeed)
        newVelocity = maxSpeed;
    else if (newVelocity < minSpeed)
        newVelocity = minSpeed;
    return newVelocity * dt + position;
}
}   // namespace f4m_1424ebff0

// @f4 0x1424ec300
// `anonymous namespace'::CheckIntersectionParameter   movementutils.cpp:815
namespace f4m_1424ec310 {
// src: REASONED lowers the stored value only for a nonnegative candidate.
void LowerValueIfNonnegative(float candidate, float* value) {
    if (candidate >= 0.0f) {
        if (candidate >= *value) {
            candidate = *value;
        }
        *value = candidate;
    }
}
}   // namespace f4m_1424ec310

// @f4 0x1424ec320
// MovementUtils::ClampEulerAngleVector   movementutils.h:167
namespace f4m_1424ec330 {
struct Vec3_1424ec330
{
	float x, y, z;
};

static inline float Clamp_1424ec330(float a, float l)
{
	float nl = -l;
	if (a > l)
		return l;
	if (!(a >= nl))
		return nl;
	return a;
}

void MovementUtils_ClampEulerAngleVector(const Vec3_1424ec330* v, const Vec3_1424ec330* limit, Vec3_1424ec330* out)
{
	out->x = Clamp_1424ec330(v->x, limit->x);
	out->y = Clamp_1424ec330(v->y, limit->y);
	out->z = Clamp_1424ec330(v->z, limit->z);
}
}   // namespace f4m_1424ec330

// @f4 0x1424ec3b0
// MovementVector::SetDirectionAndSpeed   movementtypes.h:165
namespace f4m_1424ec3c0 {
extern "C" float atan2f(float, float);

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

class MovementVector {
public:
    void SetDirectionAndSpeed(const NiPoint3& arDirection, float afSpeed);
    NiPoint3A EulerAngles;
    float fSpeed;
};

// src: PC_PDB_2019 0x1424ec3c0
void MovementVector::SetDirectionAndSpeed(const NiPoint3& arDirection, float afSpeed) {
    // Q14: The two independent horizontal components are read in y, x order.
    const __m128 y = _mm_load_ss(&arDirection.y);
    const __m128 x = _mm_load_ss(&arDirection.x);
    const float z = arDirection.z;
    const __m128 horizontalSquared = _mm_add_ss(_mm_mul_ss(x, x), _mm_mul_ss(y, y));
    const float horizontal = _mm_cvtss_f32(_mm_sqrt_ps(horizontalSquared));
    EulerAngles.x = -atan2f(z, horizontal);
    EulerAngles.y = 0.0f;
    EulerAngles.z = atan2f(_mm_cvtss_f32(x), _mm_cvtss_f32(y));
    fSpeed = afSpeed;
}
}   // namespace f4m_1424ec3c0
