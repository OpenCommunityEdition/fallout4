#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x141255fb0
// TweenMenuCameraState::SetCameraPosition   tweenmenucamerastate.cpp:132
namespace f4m_141255fc0 {
// src: PC_PDB_2019 0x141255fc0

class NiMatrix3;

class NiQuaternion
{
public:
    void ToRotation(NiMatrix3& akRotation) const;

    float m_fX;
    float m_fY;
    float m_fZ;
    float m_fW;
};

class NiMatrix3
{
public:
    float m_pEntry[3][3];
};

struct NiPoint2
{
    float x;
    float y;
};

class TESCameraState
{
public:
    char m_auBase[0x28];
};

extern float DAT_143805420;
extern const float DEG_45;

class TweenMenuCameraState : public TESCameraState
{
public:
    enum TWEEN_CAMERA_POSITION
    {
        kTween_None = 0,
        kTween_Left = 1,
        kTween_Right = 2,
        kTween_Up = 3,
        kTween_Down = 4,
        kTween_Initial = 5
    };

    void SetCameraPosition(TWEEN_CAMERA_POSITION aeNewPosition);

    NiQuaternion InitialRotation;
    float fInitialFOV;
    NiPoint2 CurrentAddedRot;
    NiPoint2 TargetAddedRot;
    float fCurrentAddedFOV;
    float fTargetAddedFOV;
    bool bEndingState;
};

void TweenMenuCameraState::SetCameraPosition(TWEEN_CAMERA_POSITION aeNewPosition)
{
    switch (aeNewPosition)
    {
    case kTween_None:
        TargetAddedRot.x = 0.0f;
        TargetAddedRot.y = 0.0f;
        break;
    case kTween_Left:
        TargetAddedRot.x = -DAT_143805420;
        TargetAddedRot.y = 0.0f;
        break;
    case kTween_Down:
        TargetAddedRot.x = DAT_143805420;
        TargetAddedRot.y = 0.0f;
        break;
    case kTween_Right:
        TargetAddedRot.x = 0.0f;
        TargetAddedRot.y = -DAT_143805420;
        break;
    case kTween_Up:
        TargetAddedRot.x = 0.0f;
        TargetAddedRot.y = DAT_143805420;
        break;
    case kTween_Initial:
    {
        NiMatrix3 initialRot;
        InitialRotation.ToRotation(initialRot);

        float fValue = initialRot.m_pEntry[2][0];
        float fAngle;
        if (fValue > -1.0f)
        {
            if (fValue < 1.0f)
                fAngle = asinf(fValue);
            else
                fAngle = 1.5707964f;
        }
        else
            fAngle = -1.5707964f;

        float fLimit = DEG_45 - fAngle;
        if (fAngle < fLimit)
            TargetAddedRot.x = -fLimit;
        else
            { __m128 vcopy = _mm_load_ss(&CurrentAddedRot.x); _mm_store_ss(&TargetAddedRot.x, vcopy); }
        TargetAddedRot.y = 0.0f;
        break;
    }
    }
}
}   // namespace f4m_141255fc0

// @f4 0x141256110
// TweenMenuCameraState::UpdateInterpolation   tweenmenucamerastate.cpp:99
namespace f4m_141256120 {
struct NiPoint2 {
  float x, y;
  NiPoint2 operator-(const NiPoint2 &b) const {
    NiPoint2 r = *this;
    r.x -= b.x;
    r.y -= b.y;
    return r;
  }
  NiPoint2 operator*(float factor) const {
    NiPoint2 result(*this);
    result.x *= factor;
    result.y *= factor;
    return result;
  }
  void operator+=(const NiPoint2 &other) {
    x += other.x;
    y += other.y;
  }
  float SqrLength() const { return x * x + y * y; }
  bool operator==(const NiPoint2 &b) const { return x == b.x && y == b.y; }
};
struct NiQuaternion {
  float w, x, y, z;
};
extern float DAT_145b5b6d4, DAT_143805438, DAT_143805450, DAT_143805480;

class TESCameraState {
public:
  void *vtbl;
  char stateData[0x20];
};

class TweenMenuCameraState : public TESCameraState {
public:
  NiQuaternion InitialRotation;
  float fInitialFOV;
  NiPoint2 CurrentAddedRot;
  NiPoint2 TargetAddedRot;
  float fCurrentAddedFOV;
  float fTargetAddedFOV;
  bool bEndingState;

protected:
  void UpdateInterpolation();
};

// src: PC_PDB_2019 0x141256120
void TweenMenuCameraState::UpdateInterpolation() {
  if (!(CurrentAddedRot == TargetAddedRot)) {
    NiPoint2 deltaVec = TargetAddedRot - CurrentAddedRot;
    NiPoint2 step = deltaVec * DAT_145b5b6d4;
    float rate = bEndingState ? DAT_143805450 : DAT_143805438;
    step.x *= rate;
    step.y *= rate;
    if (step.SqrLength() > (TargetAddedRot - CurrentAddedRot).SqrLength())
      CurrentAddedRot = TargetAddedRot;
    else
      CurrentAddedRot += step;
  }
  if (fCurrentAddedFOV != fTargetAddedFOV) {
    float fovStep = DAT_143805480 * DAT_145b5b6d4;
    if (fabsf(fovStep) > fabsf(fTargetAddedFOV - fCurrentAddedFOV))
      fCurrentAddedFOV = fTargetAddedFOV;
    else if (fTargetAddedFOV < fCurrentAddedFOV)
      fCurrentAddedFOV -= fovStep;
    else
      fCurrentAddedFOV += fovStep;
  }
}
}   // namespace f4m_141256120
