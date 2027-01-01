#include "f4_common.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include "Actor.h"
#include "Setting.h"
#include <math.h>

// @f4 0x140dc82c0
// `anonymous namespace'::AdjustPosition   actor.cpp:16650
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140dc82d0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


void DirectX_XMScalarSinCos(float* sine, float* cosine, float angle);

extern const __m128 DirectX_g_XMIdentityR2;
extern const __m128 DirectX_g_XMNegateX;

namespace MovementUtils
{
    void ComputeRotationFromEulerAngles(float heading, float pitch, float roll, NiMatrix3& rotation);
}

namespace
{
    // src: PC_PDB_2019 0x140dc82d0
    void AdjustPosition(NiPoint3* __restrict apPosition, float afHeading, NiPoint3* __restrict apDelta, float aPitch)
    {
        NiMatrix3 rot;
        if (aPitch == 0.0f)
        {
            // Q14: Fill the perpendicular and vertical axes before the heading axis.
            float fSin;
            float fCos;
            DirectX_XMScalarSinCos(&fSin, &fCos, -afHeading);
            __m128 v = _mm_unpacklo_ps(_mm_set_ss(fCos), _mm_set_ss(fSin));
            _mm_store_ps(rot.m_pEntry[1].m_pt, _mm_mul_ps(DirectX_g_XMNegateX, _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 2, 0, 1))));
            _mm_store_ps(rot.m_pEntry[2].m_pt, DirectX_g_XMIdentityR2);
            _mm_store_ps(rot.m_pEntry[0].m_pt, v);
        }
        else
            MovementUtils::ComputeRotationFromEulerAngles(afHeading, aPitch, 0.0f, rot);

        const NiPoint3 result = rot * *apDelta;
        *apDelta = result;
        *apPosition += *apDelta;
    }
}


}   // namespace f4m_140dc82d0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x140dcc820
// <lambda_efdc14287c8bf08b2b51cbb05a886515>::operator()   actor.cpp:29921
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("V10")
#pragma push_macro("V5")
namespace f4m_140dcc830 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiAVObject;

class BGSProjectile {
public:
    int GetSoundLevelValue() const;
};

class Projectile : public TESObjectREFR {
public:
    unsigned char pad_0110[0x1a8 - 0x110];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hShooter;   // 0x1a8
    BGSProjectile *GetProjectileBase() const;
};

template <class T>
class NiPointer {
public:
    T *m_pObject;
};

struct DetectionFormulaData {
    int eLOSLocation;
    float fTimeStamp;
    int iAmbush;
    int iTargetRaceSize;
    int iTargetActionSound;
    float fLightLevel;
    float fModifiedLightLevel;
    float fVisualDetectionDistance;
    float fSoundDetectionDistance;
    float fPerception;
    float fBasePerception;
    float fBlindness;
    float fDeafness;
    float fTargetDistance;
    float fTargetAngle;
    float fTargetVerticalAngle;
    float fTargetAgility;
    float fTargetSneakSkill;
    float fTargetBaseStealth;
    float fTargetEquippedWeight;
    float fTargetMovementNoiseMult;
    float fTargetStealth;
    float fTargetVisibility;
    float fVisualDetectionLevel;
    float fSoundDetectionLevel;
    bool bLOS;
    bool b360LOS;
    bool bExterior;
    bool bAlert;
    bool bSleeping;
    bool bNightEye;
    bool bTargetMoving;
    bool bTargetRunning;
    bool bTargetSneaking;
    bool bTargetInvisible;
    bool bTargetInCover;
    bool bTargetObserved;
    bool bCombatTarget;
    bool bFlying;
};

class DetectionLevels {
public:
    short sVisualLevel;
    short sSoundLevel;
    void SetLevels(int aiVisual, int aiSound) { sVisualLevel = (short)aiVisual; sSoundLevel = (short)aiSound; }
    short GetHighestLevel() const { return sVisualLevel > sSoundLevel ? sVisualLevel : sSoundLevel; }
};

struct DetectionData : DetectionFormulaData {
    NiPoint3 LastLocation;      // 0x74
    DetectionLevels Levels;     // 0x80
    int eSource;                // 0x84
};

class AiFormulas {
public:
    static void CalculateDetectionEventFormula(DetectionFormulaData &arDetectionData);
};

class CombatUtilities {
public:
    static void CalculateClosestProjectileLocation(const Projectile &arProjectile, const NiPoint3 &arLocation,
                                                   float afTime, NiPoint3 &arProjectileLocation);
};

// Slots 74..228 are not in the shared Actor header yet; only GetEyeHeading (slot 229) is called here.
#define V5(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); virtual void v##n##4();
#define V10(n) V5(n) virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7(); virtual void v##n##8(); virtual void v##n##9();
class ActorVirtuals : public Actor {
public:
    V10(08) V10(09) V10(10) V10(11) V10(12) V10(13) V10(14) V10(15)
    V10(16) V10(17) V10(18) V10(19) V10(20) V10(21) V10(22) V5(23)
    virtual float GetEyeHeading() const;
};

struct FindProjectile {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &htarget;
    NiPoint3 &actorHeadLocation;
    DetectionData &projectileDetectionData;
    ActorVirtuals *pObserver;
    Actor &arTarget;
    DetectionData &arDetectionData;
};

extern SettingT<GameSettingCollection> fDetectProjectileTime;
extern SettingT<GameSettingCollection> fDetectionViewCone;
extern SettingT<GameSettingCollection> iDetectEventLightLevelInterior;
extern SettingT<GameSettingCollection> iDetectEventLightLevelExterior;
extern float DEG_360;
extern float DEG_1;
extern float DEG_180;

extern NiAVObject *Actor_CalculateLOS(Actor *, const NiPoint3 &, NiPoint3 &, float);
extern TESObjectREFR *TESObjectREFR_FindReferenceFor3D(NiAVObject *);
extern float NiPoint3_GetZAngleFromVector(const NiPoint3 *);
extern float GetAngleDelta(float, float);
extern float Actor_CalculateViewDelta(const Actor *, const NiPoint3 &);

static __forceinline bool CalculateLOS(Actor *apActor, TESObjectREFR *apTarget, const NiPoint3 &arLOSLocation, float afFOV)
{
    bool bresult = false;
    if (apTarget) {
        NiPoint3 hitLocation;
        NiAVObject *pobject = Actor_CalculateLOS(apActor, arLOSLocation, hitLocation, afFOV);
        if (!pobject || TESObjectREFR_FindReferenceFor3D(pobject) == apTarget)
            bresult = true;
    }
    return bresult;
}

static __forceinline float CalculateViewDelta(ActorVirtuals *apActor, const NiPoint3 &arPoint)
{
    NiPoint3 vec = arPoint - apActor->data.Location;
    if (vec.x == 0.0f && vec.y == 0.0f)
        return 0.0f;
    return fabsf(GetAngleDelta(apActor->GetEyeHeading(), NiPoint3_GetZAngleFromVector(&vec)));
}

static __forceinline bool IsInViewCone(ActorVirtuals *apActor, const NiPoint3 &arPoint)
{
    float fviewCone = fDetectionViewCone.uValue.f * DEG_1;
    return CalculateViewDelta(apActor, arPoint) < fviewCone * 0.5f;
}

template <class T> static __forceinline T BSMax(T a, T b) { return a > b ? a : b; }

static inline float SqrDistance(const NiPoint3 &a, const NiPoint3 &b)
{
    NiPoint3 d = a - b;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

// <lambda_efdc14287c8bf08b2b51cbb05a886515>::operator()
// src: PC_PDB_2019 0x140dcc830
int lambda_efdc1428_op_call(FindProjectile *self, const NiPointer<Projectile> &aspProjectile)
{
    if (aspProjectile.m_pObject && aspProjectile.m_pObject->hShooter.iBits == self->htarget.iBits) {
        NiPoint3 projectileLocation;
        CombatUtilities::CalculateClosestProjectileLocation(*aspProjectile.m_pObject, self->actorHeadLocation,
                                                            fDetectProjectileTime.uValue.f, projectileLocation);
        float fdistanceSq = SqrDistance(self->actorHeadLocation, projectileLocation);
        if (fdistanceSq < self->projectileDetectionData.fVisualDetectionDistance *
                          self->projectileDetectionData.fVisualDetectionDistance) {
            self->projectileDetectionData.b360LOS =
                CalculateLOS(self->pObserver, aspProjectile.m_pObject, projectileLocation, DEG_360);
            self->projectileDetectionData.bLOS = self->projectileDetectionData.b360LOS &&
                IsInViewCone(self->pObserver, projectileLocation);
            self->projectileDetectionData.fTargetDistance = sqrtf(fdistanceSq);
            self->projectileDetectionData.fModifiedLightLevel =
                (float)(self->projectileDetectionData.bExterior ? iDetectEventLightLevelExterior.uValue.i
                                                                : iDetectEventLightLevelInterior.uValue.i);
            self->projectileDetectionData.iTargetActionSound =
                aspProjectile.m_pObject->GetProjectileBase()->GetSoundLevelValue();
            AiFormulas::CalculateDetectionEventFormula(self->projectileDetectionData);
            if (self->projectileDetectionData.fVisualDetectionLevel > 0.0f ||
                self->projectileDetectionData.fSoundDetectionLevel > 0.0f) {
                if (self->projectileDetectionData.fVisualDetectionLevel > 0.0f) {
                    float fviewCone = DEG_180;
                    if (Actor_CalculateViewDelta(self->pObserver, self->arTarget.data.Location) >= fviewCone * 0.5f) {
                        self->projectileDetectionData.fSoundDetectionLevel =
                            BSMax(self->projectileDetectionData.fSoundDetectionLevel,
                                  self->projectileDetectionData.fVisualDetectionLevel);
                        self->projectileDetectionData.fVisualDetectionLevel = 0.0f;
                    }
                }
                self->arDetectionData.Levels.SetLevels(
                    self->projectileDetectionData.fVisualDetectionLevel > 0.0f ? 0 : -1000,
                    self->projectileDetectionData.fSoundDetectionLevel > 0.0f ? 0 : -1000);
                self->arDetectionData.eSource = 1;
                self->arDetectionData.LastLocation = self->arTarget.data.Location;
            }
        }
    }
    return self->arDetectionData.Levels.GetHighestLevel() >= 0;
}
}   // namespace f4m_140dcc830
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("V10")
#pragma pop_macro("V5")
