#include "f4_common.h"
#include <math.h>
#include "Setting.h"
#include "BSFixedString.h"
#include <float.h>

// @f4 0x141244130
// FirstPersonState::GetCameraPitchFromNode   firstpersonstate.cpp:558
namespace f4m_141244140 {
extern float DAT_142c4b1f0;
extern float DAT_142c48d60;
extern float NI_HALF_PI;
extern unsigned char DAT_142c49190[];

struct Inner_141244140 {
    uint8_t pad0[0x80];
    float x;
    float y;
    float z;
};

struct Holder_141244140 {
    uint8_t pad0[0x50];
    Inner_141244140* p1stPersonCameraObj;
};

float FirstPersonState_GetCameraPitchFromNode(Holder_141244140* self)
{
    Inner_141244140* obj = self->p1stPersonCameraObj;
    float x = obj->x;
    float y = obj->y;
    float z = obj->z;
    float len = sqrtf(x * x + y * y + z * z);
    float ratio = z / len;
    if (ratio > DAT_142c4b1f0) {
        if (ratio < DAT_142c48d60) {
            return -asinf(ratio);
        }
        return -NI_HALF_PI;
    }
    return -(-NI_HALF_PI);
}
}   // namespace f4m_141244140

// @f4 0x141244850
// FirstPersonState::GetInitialPitchOffsetMult   firstpersonstate.cpp:260
namespace f4m_141244860 {
class NiMatrix3 {
public:
    float entry[3][4];
    bool ToEulerAnglesZXY(float& z, float& x, float& y) const;
};

class NiAVObject {
public:
    uint8_t pad00[0x70];
    NiMatrix3 rotate;
};

class IAnimationGraphManagerHolder {
public:
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual bool GetGraphVariableFloat(const BSFixedString& name, float& out) const;
};

class Actor {
public:
    uint8_t pad00[0x48];
    IAnimationGraphManagerHolder animGraphHolder;

    float GetLooking() const;
};

class FirstPersonState {
public:
    uint8_t pad00[0x50];
    NiAVObject* p1stPersonCameraObj;

protected:
    float GetInitialPitchOffsetMult();
};

extern Actor* pPlayer;
extern BSFixedString strPitchOffset;
extern const float RAD_TO_DEG;
extern float DAT_1438047f8;

// src: PC_PDB_2019 0x141244860
float FirstPersonState::GetInitialPitchOffsetMult() {
    float fpitchOffset = 0.0f;
    pPlayer->animGraphHolder.GetGraphVariableFloat(strPitchOffset, fpitchOffset);

    float funused;
    float fpitch;
    p1stPersonCameraObj->rotate.ToEulerAnglesZXY(funused, fpitch, funused);

    fpitch += pPlayer->GetLooking();
    float mult;
    if (((fpitch < 0.0f) ? -fpitch : fpitch) > FLT_EPSILON) {
        mult = -(fpitchOffset / (fpitch * RAD_TO_DEG));
    } else {
        mult = 1.0f;
    }

    float minMult = DAT_1438047f8 * 0.99f;
    if (mult > 1.01f) {
        return 1.01f;
    }
    return (mult < minMult) ? minMult : mult;
}
}   // namespace f4m_141244860

// @f4 0x141244a50
// FirstPersonState::UpdatePitchOffset   firstpersonstate.cpp:324
namespace f4m_141244a60 {
struct SceneNode141244a60 {
    char pad00[0x70];
    char localRotate[0x24];
};

struct HeadingTracker141244a60 {
    char pad00[0x50];
    SceneNode141244a60* node;
    char pad58[0xc];
    float delay;
    float scale;
    char pad6c[4];
    float value;
    float heading;
};

struct PlayerCharacter141244a60 {
    char pad00[0x48];
    char animGraphHolder[8];
};

extern PlayerCharacter141244a60* pPlayer;
extern float RAD_TO_DEG;
extern char strPitchOffset[];
void NiMatrix3_ToEulerAnglesZXY(void* rotate, float* x, float* y, float* z);
float Actor_GetLooking(PlayerCharacter141244a60* player);
void FirstPersonState_CalculatePitchOffsetChaseValue(HeadingTracker141244a60* tracker);
void IAnimationGraphManagerHolder_SetGraphVariable(void* holder, void* variable, float value);

// src: reasoned name (turns the node's heading plus the player's angle into a scaled heading and pushes the value)
void UpdateHeading_141244a60(HeadingTracker141244a60* tracker)
{
    if (tracker->node && tracker->delay == 0.0f) {
        float y = 0.0f;
        float z = 0.0f;
        float x = 0.0f;
        NiMatrix3_ToEulerAnglesZXY(tracker->node->localRotate, &x, &y, &z);
        y += Actor_GetLooking(pPlayer);
        tracker->heading = -(y * tracker->scale * RAD_TO_DEG);
        FirstPersonState_CalculatePitchOffsetChaseValue(tracker);
        IAnimationGraphManagerHolder_SetGraphVariable(pPlayer->animGraphHolder, strPitchOffset, tracker->value);
    }
}
}   // namespace f4m_141244a60
