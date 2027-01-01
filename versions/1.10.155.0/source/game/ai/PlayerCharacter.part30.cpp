#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "Actor.h"
#include "Setting.h"
#include "BSTArray.h"
#include <math.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x140ec7e50
// PerkUtilities::CalculateGrenadeTrajectory   playercharacter.cpp:17044
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140ec7e60 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

extern const NiPoint3 NiPoint3_UNIT_X;
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;

class BGSEquipIndex {
public:
    unsigned index;
};
class NiNode : public NiRefObject {
public:
    char pad[0x70 - 0x10];
    NiTransform m_world;
};
template <class T> class NiPointer {
public:
    T *ptr;
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
};
class TESCamera;
class BSBezierCurve;
class BGSProjectile {
public:
    bool Flag17() const { return (flags >> 17) & 1; }
    char pad[0xc0];
    unsigned flags;
    float gravity, speed;
    char pad2[0x18];
    float range;
};
// The primary table dispatches these calls. The last slot returns a point
// through the buffer passed immediately after the actor.
struct ActorViewSlots {
    void *beforeVisibility[0x8e];
    bool (*Is3rdPersonVisible)(const Actor *);
    void *beforeHeading[0xc7 - 0x8f];
    float (*GetHeading)(const Actor *);
    void *beforeLocation[0x113 - 0xc8];
    NiPoint3 *(*CalculateLOSLocation)(const Actor *, NiPoint3 *, int);
};

static inline const ActorViewSlots *ViewSlots(const Actor *actor) {
    return *reinterpret_cast<const ActorViewSlots *const *>(actor);
}
extern Actor *pPlayer;
extern TESCamera *DAT_1458ceb28;
extern BGSProjectile *PerkUtilities_pGrenadeProjectile;
extern BGSEquipIndex PerkUtilities_GrenadeEquipIndex;
extern float DEG_90, CombatUtilities_fWorldGravity;
extern SettingT<GameSettingCollection> fPerkGrenadeTrajectoryAimDistance, fPerkGrenadeTrajectoryStartOffsetX, fPerkGrenadeTrajectoryStartOffsetY, fPerkGrenadeTrajectoryStartOffsetZ, fPerkGrenadeTrajectoryStartTangentStartLength,
    fPerkGrenadeTrajectoryStartTangentEndLength, fPerkGrenadeTrajectorySplineSegmentLength, iPerkGrenadeTrajectoryStartSegmentCount;

enum SPLINE_TYPE { Hermite = 1 };
class BSSpline {
public:
    explicit BSSpline(SPLINE_TYPE type);
    template <class T> void Interpolate(const T &, const T &, const T &, const T &, float, T &, T &) const;
    struct PointArray : BSTArrayHeapAllocator, BSTArrayBase {
        ~PointArray() {
            if (data) {
                Deallocate();
                size = 0;
            }
        }
    } ControlPoints;
    unsigned eSplineType;
    float fBasisMatrix[16];
};

extern float Actor_GetLooking(Actor const *self);
extern NiPoint3 &CombatUtilities_CalculateHeadingVector(float afHeadingAngle, float afLookingAngle, NiPoint3 &arHeadingVector);
extern bool Actor_GetCurrentFireLocation(Actor const *self, BGSEquipIndex aEquipIndex, NiPoint3 &arFireLocation);
extern bool TESCamera_GetCameraRoot(TESCamera *self, NiPointer<NiNode> &aspRoot);
extern bool CombatUtilities_CalculateProjectileLOS(Actor *apActor, BGSProjectile *apProjectile, float afProjectileSpeed,
                          NiPoint3 const &arStartLocation, NiPoint3 const &arTargetedPoint, NiPoint3 *apHitLocation,
                          TESObjectREFR **apRefHit, float *apDistanceFraction);
extern void BSUtilities_RotateVector(NiPoint3 &arVector, float afAngle, unsigned auiAxis);
extern void CombatUtilities_GetAimAnglesFromVector(NiPoint3 const &arVector, float &arfHorizontalAngle, float &arfVerticalAngle);
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);

struct Sample {
    NiPoint3 position;
    float parameter;
};
class BSBezierCurve {
public:
    void AddSamplePoint(const NiPoint3 &arPoint);
    char pad[0x18];
    struct SampleArray : BSTArrayHeapAllocator, BSTArrayBase {} samples;
    float LastParameter() const {
        return static_cast<const Sample *>(samples.data)[samples.size - 1].parameter;
    }
};

namespace PerkUtilities {
// src: PC_PDB_2019 0x140ec7e60
bool CalculateGrenadeTrajectory(NiPoint3 &arStartLocation, NiPoint3 &arEndLocation, NiMatrix3 &arOrientation,
                                BSBezierCurve &arTrajectory) {
    bool result = false;
    if (PerkUtilities_pGrenadeProjectile) {
        NiPoint3 aimVec;
        Actor *player = pPlayer;
        float pitch = Actor_GetLooking(player);
        CombatUtilities_CalculateHeadingVector(ViewSlots(player)->GetHeading(player), pitch, aimVec);
        NiPoint3 fireLocation;
        if (!Actor_GetCurrentFireLocation(pPlayer, PerkUtilities_GrenadeEquipIndex, fireLocation)) {
            NiPoint3 location;
            fireLocation = *ViewSlots(pPlayer)->CalculateLOSLocation(pPlayer, &location, 2);
        }
        NiPointer<NiNode> spcameraRoot;
        spcameraRoot.ptr = 0;
        if (!ViewSlots(pPlayer)->Is3rdPersonVisible(pPlayer) &&
            TESCamera_GetCameraRoot(DAT_1458ceb28, spcameraRoot)) {
            NiPoint3 cameraOffset(spcameraRoot.ptr->m_world.m_Translate.x - pPlayer->data.Location.x,
                                  spcameraRoot.ptr->m_world.m_Translate.y - pPlayer->data.Location.y, 0.0f);
            fireLocation += cameraOffset;
        }
        BGSProjectile *projectile = PerkUtilities_pGrenadeProjectile;
        float speed = projectile->speed;
        float speedSq = speed * speed;
        float gravity = projectile->Flag17() ? 1.0f : projectile->gravity;
        gravity *= CombatUtilities_fWorldGravity;
        if (!CombatUtilities_CalculateProjectileLOS(pPlayer, projectile, speed, fireLocation,
                           aimVec * fPerkGrenadeTrajectoryAimDistance.Float() + fireLocation, &arEndLocation, 0, 0)) {
            float dx = arEndLocation.x - fireLocation.x;
            float dy = arEndLocation.y - fireLocation.y;
            float dz = arEndLocation.z - fireLocation.z;
            float distance = sqrtf(dy * dy + dx * dx);
            if (distance > 0.0f) {
                if (!ViewSlots(pPlayer)->Is3rdPersonVisible(pPlayer)) {
                    float looking = -Actor_GetLooking(pPlayer);
                    BSSpline spline(Hermite);
                    NiPoint3 aimVec2DStart = NiPoint3_UNIT_X;
                    NiPoint3 aimVec2DEnd = NiPoint3_UNIT_X;
                    NiPoint3 startOffset(fPerkGrenadeTrajectoryStartOffsetX.Float(), fPerkGrenadeTrajectoryStartOffsetY.Float(), fPerkGrenadeTrajectoryStartOffsetZ.Float());
                    BSUtilities_RotateVector(aimVec2DStart, DEG_90 + looking, 1);
                    BSUtilities_RotateVector(aimVec2DEnd, looking, 1);
                    BSUtilities_RotateVector(startOffset, looking, 1);
                    for (unsigned i = 0; i < iPerkGrenadeTrajectoryStartSegmentCount.uValue.u; ++i) {

                        NiPoint3 point, tangent;
                        spline.Interpolate(startOffset, NiPoint3::ZERO, aimVec2DStart * fPerkGrenadeTrajectoryStartTangentStartLength.Float(),
                                           aimVec2DEnd * fPerkGrenadeTrajectoryStartTangentEndLength.Float(),
                                           float(i) / float(iPerkGrenadeTrajectoryStartSegmentCount.uValue.u), point, tangent);
                        arTrajectory.AddSamplePoint(point);
                    }
                }
                arStartLocation = fireLocation;
                arTrajectory.AddSamplePoint(NiPoint3::ZERO);
                NiPoint3 trajectoryAngle = NiPoint3::ZERO;
                NiPoint3 scaled = aimVec * distance;
                float scale = 1.0f / sqrtf(aimVec.y * aimVec.y + aimVec.x * aimVec.x);
                NiPoint3 trajectoryAimVec = scaled * scale;
                CombatUtilities_GetAimAnglesFromVector(trajectoryAimVec, trajectoryAngle.z, trajectoryAngle.x);
                float cosine = cosf(-trajectoryAngle.x);
                float tangent = sinf(-trajectoryAngle.x) / cosine;
                float limit = speed * PerkUtilities_pGrenadeProjectile->range;
                float n = distance / fPerkGrenadeTrajectorySplineSegmentLength.Float();
                int whole = (int)n;
                float f = (float)whole;
                if (f - n < 0.0f)
                    f += 1.0f;
                unsigned count = (int)f;
                float step = distance / float(count);
                float firstParameter = arTrajectory.LastParameter();
                float traveled = 0.0f;
                for (unsigned i = 1; i <= count && traveled < limit; ++i) {
                    float x = float(i) * step;
                    float z =
                        i == count ? dz : x * tangent - (x * gravity * x) / (cosine * speedSq * cosine * 2.0f);
                    arTrajectory.AddSamplePoint(NiPoint3(x, 0.0f, z));
                    traveled = arTrajectory.LastParameter() - firstParameter;
                }
                float sine, cosine2;
                DirectX_XMScalarSinCos(&sine, &cosine2, -(trajectoryAngle.z - DEG_90));
                __m128 right = _mm_unpacklo_ps(_mm_set_ss(cosine2), _mm_set_ss(sine));
                __m128 rot[4];
                rot[0] = right;
                rot[1] = _mm_mul_ps(_mm_shuffle_ps(right, right, 0xe1), DirectX_g_XMNegateX);
                rot[2] = DirectX_g_XMIdentityR2;
                _mm_store_ps(arOrientation.m_pEntry[0].m_pt, rot[0]);
                _mm_store_ps(arOrientation.m_pEntry[1].m_pt, rot[1]);
                _mm_store_ps(arOrientation.m_pEntry[2].m_pt, rot[2]);
                result = true;
            }
        }
    }
    return result;
}
} // namespace PerkUtilities
}   // namespace f4m_140ec7e60
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
