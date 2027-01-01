#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include <emmintrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cfloat>
#include <intrin.h>
#include <cmath>
#include "Actor.h"

// @f4 0x1410aebc0
// CombatUtilities::GetAngleToTarget   combatutilities.cpp:864
namespace f4m_1410aebd0 {
struct Actor;
struct CombatController;

// The Actor vtable, of which only the heading accessor is used: it sits at 0x638. // src: reasoned
struct ActorVtbl
{
    char pad000[0x638];
    float (*GetHeading)(Actor* apSelf);
};

// Only the part of Actor this function reads. // src: PDB 1.10.155
struct Actor
{
    ActorVtbl* vtbl;                        // 0x000
    char pad008[0xc8];                      // 0x008
    __m128 location;                        // 0x0d0  position in the world, the first REFR_DATA field
    char pad0e0[0x248];                     // 0x0e0
    CombatController* pCombatController;    // 0x328
};

extern const float DAT_142c48d60;   // 1.0f
extern const float DAT_142c49dd8;   // pi
extern const float DAT_142c49ddc;   // -pi
extern const float DAT_142c4b190;   // 1.0e-6f
extern float TWOPI;         // two pi

struct CombatUtilities
{
    static float GetAngleToTarget(Actor* apAttacker, Actor* apTarget, float& afDeltaX);
};

// Angle from the attacker's heading to the target's position, wrapped into -pi..pi. // src: PC_PDB_2019 0x1410aebd0
float CombatUtilities::GetAngleToTarget(Actor* apAttacker, Actor* apTarget, float& afDeltaX)
{
    afDeltaX = 0.0f;
    if (apAttacker == nullptr || apTarget == nullptr || apAttacker->pCombatController == nullptr)
        return 0.0f;

    // The heading of the line of sight, with the position read as the 16-byte value it is stored as.
    __m128 vDelta = _mm_sub_ps(apTarget->location, apAttacker->location);
    float dx = vDelta.m128_f32[0];
    float dy = vDelta.m128_f32[1];
    float dz = vDelta.m128_f32[2];
    float dy2 = dy * dy;
    float dz2 = dz * dz;
    float dx2 = dx * dx;
    float fLength = sqrtf(dy2 + dx2 + dz2);

    NiPoint3 movedir;
    if (fLength > DAT_142c4b190)
    {
        float fInvLength = DAT_142c48d60 / fLength;
        movedir.x = dx * fInvLength;
        movedir.y = dy * fInvLength;
        movedir.z = dz * fInvLength;
    }
    else
    {
        movedir.x = 0.0f;
        movedir.y = 0.0f;
        movedir.z = 0.0f;
    }

    float fAngleDelta = movedir.GetUnclampedZAngleFromVector() - apAttacker->vtbl->GetHeading(apAttacker);
    if (fAngleDelta == 0.0f)
        return fAngleDelta;
    if (fAngleDelta < 0.0f)
    {
        if (fAngleDelta <= DAT_142c49ddc)
            fAngleDelta += TWOPI;
    }
    else if (fAngleDelta > DAT_142c49dd8)
    {
        fAngleDelta = TWOPI - fAngleDelta;
    }
    return fAngleDelta;
}
}   // namespace f4m_1410aebd0

// @f4 0x1410afa40
// CombatUtilities::FindAngleOfProjectile   combatutilities.cpp:940
namespace f4m_1410afa50 {
extern const float DEG_45_f;

// addr: 0x1410afa50
// src: public symbol PC_PDB_2019 0x1410afa50
// CombatUtilities::FindAngleOfProjectile
float CombatUtilities_FindAngleOfProjectile(float afDeltaXY, float afDeltaZ, float afSpeed, float afGravity, bool abLargeRoot)
{
    float speedSq = afSpeed * afSpeed;
    float gx = afDeltaXY * afGravity;
    float discriminant = speedSq * speedSq - (afDeltaZ * 2.0f * (afSpeed * afSpeed) + gx * afDeltaXY) * afGravity;
    if (discriminant > 0.0f)
    {
        float root = sqrtf(discriminant);
        float inv = 1.0f / gx;
        float lowSlope = (speedSq - root) * inv;
        float highSlope = (root + speedSq) * inv;
        float slope;
        if (abLargeRoot)
            slope = lowSlope > highSlope ? lowSlope : highSlope;
        else
            slope = lowSlope < highSlope ? lowSlope : highSlope;
        return atanf(slope);
    }
    return DEG_45_f;
}
}   // namespace f4m_1410afa50

// @f4 0x1410afb00
// CombatUtilities::FindAngleOfProjectile   combatutilities.cpp:959
namespace f4m_1410afb10 {
extern "C" {
extern float CombatUtilities_fWorldGravity;
float CombatUtilities_FindAngleOfProjectile(float length, float height, float angle, float scale, bool flag);
}

struct FloatVector3 {
    float x;
    float y;
    float z;
};

void CombatUtilities_FindAngleOfProjectile_2(FloatVector3* vec, float angle, float scale, bool flag)
{
    float y = vec->y;
    float x = vec->x;
    float z = vec->z;
    vec->z = 0.0f;
    float length = sqrtf(x * x + y * y);
    CombatUtilities_FindAngleOfProjectile(length, z, angle, CombatUtilities_fWorldGravity * scale, flag);
}
}   // namespace f4m_1410afb10

// @f4 0x1410afc40
// CombatUtilities::ComputeProjectileTime   combatutilities.cpp:997
namespace f4m_1410afc50 {
class NiPoint3
{
public:
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    NiPoint3 operator-(const NiPoint3& arPoint) const
    {
        return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z);
    }

    float Length() const { return sqrtf(x * x + y * y + z * z); }

    float x;
    float y;
    float z;
};

// Projectile record data; field names are guesses.
class BGSProjectileData
{
public:
    uint32_t uiFlags;  // 0x00
    float fGravity;    // 0x04
};

// Base classes from the pdb layout; only their sizes matter here.
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;      // 0x08 SourceFiles (TESFileContainer), not used here
    uint32_t iFormFlags;       // 0x10
    uint32_t iFormID;          // 0x14
    uint16_t sInGameFormFlags; // 0x18
    uint8_t cFormType;         // 0x1A
};

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
public:
    uint64_t uiUnknown20;  // 0x20 BoundData, layout not needed here
    uint64_t uiUnknown28;  // 0x28 BoundData, layout not needed here
    uint64_t uiUnknown30;  // 0x30 ObjectTemplate, layout not needed here
    uint64_t uiUnknown38;  // 0x38 ObjectTemplate, layout not needed here
    uint64_t uiUnknown40;  // 0x40 ObjectTemplate, layout not needed here
    uint64_t uiUnknown48;  // 0x48 ObjectTemplate, layout not needed here
    uint64_t uiUnknown50;  // 0x50 PreviewTransform, layout not needed here
    uint64_t uiUnknown58;  // 0x58 PreviewTransform, layout not needed here
    uint64_t uiUnknown60;  // 0x60 SoundTagComponent, layout not needed here
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;  // 0x08 a BSFixedString in the game; name is a guess
};

class TESModel : public BaseFormComponent
{
public:
    const char* cModel;             // 0x08 a BSFixedString in the game
    void* pTexturesA;               // 0x10
    void* pMaterialsA;              // 0x18
    uint32_t* pAddonsA;             // 0x20
    uint8_t uiNumTextures;          // 0x28
    uint8_t uiNumTexturesSRGB;      // 0x29
    uint8_t uiNumAddons;            // 0x2A
    uint8_t NumMaterials;           // 0x2B
    uint8_t cFlags;                 // 0x2C
};

class BGSPreloadable : public BaseFormComponent
{
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    void* pData;  // 0x08 DestructibleObjectData*
};

class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable,
                      public BGSDestructibleObjectForm
{
public:
    // Bit 17 forces a gravity of 1 (flag meaning unknown).
    bool IsFlag17Set() const { return (Data.uiFlags >> 17) & 1; }
    float GetGravity() const { return IsFlag17Set() ? 1.0f : Data.fGravity; }

    BGSProjectileData Data;  // 0xC0
};

extern SettingT<GameSettingCollection> fGrenadeHighArcSpeedMult;
extern float CombatUtilities_fWorldGravity;  // gravity scale (meaning guessed)
extern const float DEG_45_f;  // DEG_45 (45 degrees in radians), not bound in the symbol map

class CombatUtilities
{
public:
    static float FindAngleOfProjectile(float afDistance, float afHeight, float afSpeed, float afGravity, bool abHighArc)
    {
        float fAngle = DEG_45_f;
        float fSpeedSqr = afSpeed * afSpeed;
        float fRoot = fSpeedSqr * fSpeedSqr - afGravity * (afGravity * afDistance * afDistance + 2.0f * afHeight * fSpeedSqr);
        if (fRoot > 0.0f)
        {
            fRoot = sqrtf(fRoot);
            float fInverse = 1.0f / (afGravity * afDistance);
            float fLow = (fSpeedSqr - fRoot) * fInverse;
            float fHigh = (fSpeedSqr + fRoot) * fInverse;
            float fTangent;
            if (abHighArc)
                fTangent = fLow > fHigh ? fLow : fHigh;
            else
                fTangent = fLow < fHigh ? fLow : fHigh;
            fAngle = atanf(fTangent);
        }
        return fAngle;
    }

    static float ComputeProjectileTime(BGSProjectile* apProjectile, NiPoint3 aStartPoint, NiPoint3 aTargetedPoint,
                                       bool abHighArc, float afSpeed);
};

// src: PC_PDB_2019 0x1410afc50
float CombatUtilities::ComputeProjectileTime(BGSProjectile* apProjectile, NiPoint3 aStartPoint,
                                             NiPoint3 aTargetedPoint, bool abHighArc, float afSpeed)
{
    NiPoint3 delta = aStartPoint - aTargetedPoint;
    if (apProjectile->GetGravity() == 0.0f)
        return delta.Length() / afSpeed;

    if (abHighArc && afSpeed == 0.0f)
        afSpeed *= fGrenadeHighArcSpeedMult.uValue.f;

    float fHeight = delta.z;
    float fDistance = sqrtf(delta.x * delta.x + delta.y * delta.y);
    float fAngle = FindAngleOfProjectile(fDistance, fHeight, afSpeed, apProjectile->GetGravity() * CombatUtilities_fWorldGravity, false);
    return fDistance / (cosf(fAngle) * afSpeed);
}
}   // namespace f4m_1410afc50

// @f4 0x1410afdd0
// CombatUtilities::GetProjectileMaximumRange   combatutilities.cpp:1020
namespace f4m_1410afde0 {
// src: PC_PDB_2019 (BGSProjectileData, reduced). Flag and type bits from the PRJ record layout (modding community):
// bit 0 = hitscan; the projectile type sits in bits 16-22 (lobber = 0x20000, flamethrower = 0x80000).
struct BGSProjectileData
{
    bool IsHitscan() const { return (uiFlags & 1) != 0; }
    unsigned int GetType() const { return uiFlags & 0x7f0000; }
    bool IsLobber() const { return (uiFlags >> 17) & 1; }

    unsigned int uiFlags;   // 00
    float fGravity;         // 04
    float fSpeed;           // 08
    float fRange;           // 0c
};

class BGSProjectile
{
public:
    char unk00[0xc0];
    BGSProjectileData Data;  // c0
};

extern float DAT_142c48d60;
extern float CombatUtilities_fWorldGravity;

class CombatUtilities
{
public:
    static float GetProjectileMaximumRange(BGSProjectile* apProjectile, float afProjectileSpeed);
};

// src: PC_PDB_2019 0x1410afde0
float CombatUtilities::GetProjectileMaximumRange(BGSProjectile* apProjectile, float afProjectileSpeed)
{
    float fRange = apProjectile->Data.fRange;
    if (!apProjectile->Data.IsHitscan() && apProjectile->Data.GetType() != 0x80000)
    {
        float fGravity;
        if (apProjectile->Data.IsLobber())
            fGravity = DAT_142c48d60;
        else
        {
            fGravity = apProjectile->Data.fGravity;
            if (fGravity <= 0.0f)
                return fRange;
        }
        fGravity *= CombatUtilities_fWorldGravity;
        if (afProjectileSpeed == 0.0f)
            afProjectileSpeed = apProjectile->Data.fSpeed;
        return afProjectileSpeed * afProjectileSpeed / fGravity;
    }
    return fRange;
}
}   // namespace f4m_1410afde0

// @f4 0x1410b02d0
// CombatUtilities::CalculateClosestProjectileLocation   combatutilities.cpp:1109
namespace f4m_1410b02e0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3& v) const { return NiPoint3(x - v.x, y - v.y, z - v.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    NiPoint3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    float SqrLength() const { return x * x + y * y + z * z; }
};
extern const NiPoint3 NiPoint3_ZERO;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : NiPoint3(p) {}
    NiPoint3A operator+(const NiPoint3A& o) const {
        NiPoint3A r;
        _mm_store_ps(&r.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&o.x)));
        return r;
    }
};

namespace CombatMathUtilities {
class LineSegment {
public:
    NiPoint3 start, direction;
    float lengthSquared;
    LineSegment(const NiPoint3& from, const NiPoint3& to)
        : start(from), direction(to - from), lengthSquared(direction.SqrLength()) {}
};
void CalculateClosestPoint(const LineSegment& arSegment, const NiPoint3& arPoint, NiPoint3& arClosestPoint);
}

class BSUtilities {
public:
    static void RotateVector(NiPoint3& arVector, float afAngle, unsigned auiAxis);
};

class BGSProjectile {
public:
    char pad[0xc0];
    unsigned flags;
};

class Projectile {
public:
    virtual ~Projectile();
    BGSProjectile* GetProjectileBase() const;
    char pad08[0xc0 - 8];
    NiPoint3 angle;
    char padcc[4];
    NiPoint3A location;
    char pade0[0x18c - 0xe0];
    NiPoint3 velocity;
    char pad198[0x220 - 0x198];
    float fRange;
    float fLifetime;
};

class CombatUtilities {
public:
    static void CalculateClosestProjectileLocation(const Projectile& arProjectile, const NiPoint3& arLocation, float afTime, NiPoint3& arProjectileLocation);
};

static inline void RotateByAngles(NiPoint3& arVector, NiPoint3 aAngle) {
    arVector = NiPoint3(0.0f, 1.0f, 0.0f);
    BSUtilities::RotateVector(arVector, -aAngle.x, 0);
    BSUtilities::RotateVector(arVector, -aAngle.z, 2);
}

// src: PC_PDB_2019 0x1410b02e0
void CombatUtilities::CalculateClosestProjectileLocation(const Projectile& arProjectile, const NiPoint3& arLocation, float afTime, NiPoint3& arProjectileLocation) {
    NiPoint3 projectileVector = NiPoint3_ZERO;
    unsigned type = arProjectile.GetProjectileBase()->flags & 0x7f0000;
    if (type != 0x40000 && type != 0x80000) {
        float fTime = arProjectile.fLifetime < afTime ? arProjectile.fLifetime : afTime;
        projectileVector = arProjectile.velocity * -fTime;
    } else {
        RotateByAngles(projectileVector, arProjectile.angle);
        projectileVector *= arProjectile.fRange;
    }
    CombatMathUtilities::CalculateClosestPoint(CombatMathUtilities::LineSegment(arProjectile.location, arProjectile.location + projectileVector), arLocation, arProjectileLocation);
}
}   // namespace f4m_1410b02e0

// @f4 0x1410b07f0
// CombatUtilities::IsTargetWithinFiringArc   combatutilities.cpp:422
namespace f4m_1410b0800 {
class Actor {
public:
    float GetAimHeading() const;
    float GetAimLooking() const;
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

extern const float TWOPI, DAT_142c49ddc, DAT_142c49dd8;
extern float DEG_360;

class CombatUtilities {
public:
    static NiPoint3 GetAngleToProjectedPoint(NiPoint3 aStartLocation, NiPoint3 aProjectedPoint);
    static bool IsTargetWithinFiringArc(Actor* apAttacker, const NiPoint3& arReleaseLocation, const NiPoint3& arTargetLocation, float afArcAngle, float afLookingAngle);
};

static __forceinline float NormalizeAngle(float afAngle) {
    float value = fmodf(afAngle, DEG_360);
    if (value < 0.0f) {
        value += DEG_360;
    }
    return value;
}

static __forceinline float AngleDifference(float afDifference) {
    if (afDifference != 0.0f) {
        if (afDifference < 0.0f) {
            if (afDifference > DAT_142c49ddc) {
                afDifference = -afDifference;
            } else {
                afDifference += TWOPI;
            }
        } else if (afDifference > DAT_142c49dd8) {
            afDifference = TWOPI - afDifference;
        }
    }
    return fabsf(afDifference);
}

// src: PC_PDB_2019 0x1410b0800
bool CombatUtilities::IsTargetWithinFiringArc(Actor* apAttacker, const NiPoint3& arReleaseLocation, const NiPoint3& arTargetLocation, float afArcAngle, float afLookingAngle) {
    NiPoint3 rot = GetAngleToProjectedPoint(arReleaseLocation, arTargetLocation);
    if (afArcAngle < TWOPI) {
        float heading = apAttacker->GetAimHeading();
        if (AngleDifference(NormalizeAngle(rot.z) - heading) > afArcAngle * 0.5f) {
            return false;
        }
    }
    if (afLookingAngle < TWOPI) {
        float looking = apAttacker->GetAimLooking();
        if (AngleDifference(NormalizeAngle(rot.x) - looking) > afLookingAngle * 0.5f) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1410b0800

// @f4 0x1410b2440
// CombatUtilities::CalculateAnticipatedLocationSimple   combatutilities.cpp:1660
namespace f4m_1410b2450 {
extern __m128 DirectX_g_XMInfinity;
extern __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMOne;

struct PackedFloat4 {
  __m128 value;
  PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
  operator __m128() const { return value; }
};

template <int order> static __m128 permute(PackedFloat4 v) {
  return _mm_shuffle_ps(v, v, order);
}

struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A() {}
  NiPoint3A &operator=(const NiPoint3A &p) {
    put(p.get());
    return *this;
  }
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
  NiPoint3A(__m128 p) { put(p); }
  NiPoint3 point() const { return *this; }
  __m128 get() const { return _mm_load_ps(&x); }
  void put(__m128 v) { _mm_store_ps(&x, v); }
  float squaredLength() const {
    PackedFloat4 squares = _mm_mul_ps(get(), get());
    PackedFloat4 yz = permute<0x99>(squares);
    PackedFloat4 sum = _mm_add_ss(squares, yz);
    sum = _mm_add_ss(sum, permute<0x55>(yz));
    return _mm_cvtss_f32(sum);
  }
  NiPoint3A operator*(float f) const {
    return _mm_mul_ps(get(), _mm_set1_ps(f));
  }
  NiPoint3A operator/(float f) const {
    return _mm_mul_ps(get(), _mm_div_ps(DirectX_g_XMOne, _mm_set1_ps(f)));
  }
  NiPoint3A operator-(const NiPoint3A &p) const {
    return _mm_sub_ps(get(), p.get());
  }
  NiPoint3A &normalize() {
    __m128 direction = get();
    PackedFloat4 squares = _mm_mul_ps(direction, direction);
    PackedFloat4 yz = permute<0x99>(squares);
    PackedFloat4 sum = _mm_add_ss(squares, yz);
    sum = _mm_add_ss(sum, permute<0x55>(yz));
    __m128 length = _mm_sqrt_ps(permute<0>(sum));
    __m128 unit = _mm_div_ps(direction, length);
    __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
    __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
    unit = _mm_and_ps(unit, nonzero);
    put(_mm_and_ps(unit, finite));
    return *this;
  }
  NiPoint3A crossFrom(const NiPoint3A &other) const {
    PackedFloat4 azxy = permute<0xd2>(get());
    PackedFloat4 byzx = permute<0xc9>(other.get());
    __m128 ayzx = permute<0xd2>(azxy);
    __m128 bzxy = permute<0xc9>(byzx);
    __m128 positive = _mm_mul_ps(azxy, byzx);
    __m128 negative = _mm_mul_ps(ayzx, bzxy);
    NiPoint3A result;
    result.put(_mm_and_ps(_mm_sub_ps(positive, negative), DirectX_g_XMMask3));
    return result;
  }
};

extern const NiPoint3 NiPoint3_ZERO, NiPoint3_UNIT_Z;
extern float DAT_14371cec8, fSmallAngleS, fMinMoveSpeedSqrS, DAT_14371cee0;
struct ActorProcess {
  float AIProcess_GetHeadingRotationSpeed() const;
};
struct TESObjectREFR;
struct ReferenceMethods {
  void *preceding[172];
  void (*GetLinearVelocity)(const TESObjectREFR *, NiPoint3 &);
};
struct TESObjectREFR {
  const ReferenceMethods *methods;
  char formData[0x1a - 8];
  unsigned char formType;
  char refData[0xd0 - 0x1b];
  NiPoint3 position;
};
struct Actor : TESObjectREFR {
  char actorData[0x300 - sizeof(TESObjectREFR)];
  ActorProcess *process;
};
void BSUtilities_RotateVector(const NiPoint3 &, float, NiPoint3 &, int);
bool CombatUtilities_CheckStraightPathNavmeshFast(const TESObjectREFR *, const NiPoint3 &, NiPoint3 &, float);
void CombatUtilities_CalculateAnticipatedLocationSimple(const TESObjectREFR *ref, float time, NiPoint3 &predicted) {
  predicted = ref->position;
  if (time > DAT_14371cec8) {
    NiPoint3A displacement(NiPoint3_ZERO);
    NiPoint3A velocity;
    ref->methods->GetLinearVelocity(ref, velocity);
    const Actor *actor =
        ref->formType == 0x41 ? static_cast<const Actor *>(ref) : 0;
    float turnRate =
        actor && actor->process ? -actor->process->AIProcess_GetHeadingRotationSpeed() : 0.0f;
    float speedSquared = velocity.squaredLength();
    if (fabsf(turnRate) >= fSmallAngleS && speedSquared >= fMinMoveSpeedSqrS) {
      NiPoint3A normal = NiPoint3A(NiPoint3_UNIT_Z).crossFrom(velocity);
      normal.normalize();
      NiPoint3 radial = ((normal * sqrtf(speedSquared)) / turnRate).point();
      BSUtilities_RotateVector(radial, turnRate * time, displacement, 2);
      displacement = displacement - NiPoint3A(radial);
    } else {
      displacement = velocity * time;
    }
    predicted += displacement.point();
    if (displacement.squaredLength() > DAT_14371cee0 * DAT_14371cee0 &&
        !CombatUtilities_CheckStraightPathNavmeshFast(ref, ref->position, predicted, 0.0f))
      predicted = ref->position;
  }
}
}   // namespace f4m_1410b2450

// @f4 0x1410b2700
// CombatUtilities::CalculateAnticipatedLocation   combatutilities.cpp:1702
namespace f4m_1410b2710 {
extern "C" bool CalculateAnticipatedPathLocation_f(void* self, float a);
extern "C" void CombatUtilities_CalculateAnticipatedLocationSimple(void* self, float a, void* out);
extern "C" float DAT_14371cec8;

struct Cls_1410b2710 {
    uint8_t unk00[0xd0];
    float unk_d0;
    float unk_d4;
    float unk_d8;
};

extern "C" void CombatUtilities_CalculateAnticipatedLocation(Cls_1410b2710* self, float a, float* out)
{
    if (a < DAT_14371cec8) {
        out[0] = self->unk_d0;
        out[1] = self->unk_d4;
        out[2] = self->unk_d8;
        return;
    }
    void* rcx = nullptr;
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 0x1a) == 0x41) {
        rcx = self;
    }
    if (!CalculateAnticipatedPathLocation_f(rcx, a)) {
        CombatUtilities_CalculateAnticipatedLocationSimple(self, a, out);
    }
}
}   // namespace f4m_1410b2710

// @f4 0x1410b2790
// CombatUtilities::CalculateAnticipatedLocationAndHeading   combatutilities.cpp:1720
namespace f4m_1410b27a0 {
// src: PC_PDB_2019 0x1410b27a0

extern float DAT_14371cec8;
extern float DAT_142c48d60;
extern float DAT_142c4b1f0;
extern float DAT_142c49ddc;
extern float DAT_142c49dd8;
extern float TWOPI;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& rhs) const {
        NiPoint3 out;
        out.x = x - rhs.x;
        out.y = y - rhs.y;
        out.z = z - rhs.z;
        return out;
    }
    float GetZAngleFromVector() const;
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3A operator-(const NiPoint3A& rhs) const {
        NiPoint3A res;
        _mm_store_ps(&res.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
        return res;
    }
    float pad;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void Unk_8C();
    virtual void Unk_8D();
    virtual void Unk_8E();
    virtual void Unk_8F();
    virtual void Unk_90();
    virtual void Unk_91();
    virtual void Unk_92();
    virtual void Unk_93();
    virtual void Unk_94();
    virtual void Unk_95();
    virtual void Unk_96();
    virtual void Unk_97();
    virtual void Unk_98();
    virtual void Unk_99();
    virtual void Unk_9A();
    virtual void Unk_9B();
    virtual void Unk_9C();
    virtual void Unk_9D();
    virtual void Unk_9E();
    virtual void Unk_9F();
    virtual void Unk_A0();
    virtual void Unk_A1();
    virtual void Unk_A2();
    virtual void Unk_A3();
    virtual void Unk_A4();
    virtual void Unk_A5();
    virtual void Unk_A6();
    virtual void Unk_A7();
    virtual void Unk_A8();
    virtual void Unk_A9();
    virtual void Unk_AA();
    virtual void Unk_AB();
    virtual void Unk_AC();
    virtual void Unk_AD();
    virtual void Unk_AE();
    virtual void Unk_AF();
    virtual void Unk_B0();
    virtual void Unk_B1();
    virtual void Unk_B2();
    virtual void Unk_B3();
    virtual void Unk_B4();
    virtual void Unk_B5();
    virtual void Unk_B6();
    virtual void Unk_B7();
    virtual void Unk_B8();
    virtual void Unk_B9();
    virtual void Unk_BA();
    virtual void Unk_BB();
    virtual void Unk_BC();
    virtual void Unk_BD();
    virtual void Unk_BE();
    virtual void Unk_BF();
    virtual void Unk_C0();
    virtual void Unk_C1();
    virtual void Unk_C2();
    virtual void Unk_C3();
    virtual void Unk_C4();
    virtual void Unk_C5();
    virtual float Unk_C7();

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    NiPoint3 location; // +0xd0
};

class Actor : public TESObjectREFR {
public:
    bool GetLookAtTarget(NiPoint3& arTarget) const;
    bool CanLookAtTarget() const;
    float GetTurningSpeed() const;
};

bool CalculateAnticipatedPathLocationAndDirection(Actor* apActor, float afTime, NiPoint3& arLocation, NiPoint3* apOut);

class CombatUtilities {
public:
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static void CalculateAnticipatedLocationSimple(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static float CalculateAnticipatedLocationAndHeading(Actor* apActor, float afTime, NiPoint3& arLocation);
};

// src: PC_PDB_2019 0x1410b27a0
float CombatUtilities::CalculateAnticipatedLocationAndHeading(Actor* apActor, float afTime, NiPoint3& arLocation)
{
    if (afTime < DAT_14371cec8) {
        arLocation = apActor->location;
        return apActor->Unk_C7();
    }

    NiPoint3A lookAtTarget;
    if (apActor->GetLookAtTarget(lookAtTarget) && apActor->CanLookAtTarget()) {
        CalculateAnticipatedLocation(apActor, afTime, arLocation);
        NiPoint3A direction = lookAtTarget - arLocation;
        float heading = apActor->Unk_C7();
        float target;
        if (direction.x == 0.0f && direction.y == 0.0f) {
            target = heading;
        } else {
            target = direction.GetZAngleFromVector();
        }
        float diff = target - heading;
        float sign = 0.0f;
        if (diff != 0.0f) {
            sign = DAT_142c48d60;
            if (diff < 0.0f) {
                if (diff > DAT_142c49ddc) {
                    diff = -diff;
                    sign = DAT_142c4b1f0;
                } else {
                    diff += TWOPI;
                }
            } else if (diff > DAT_142c49dd8) {
                diff = TWOPI - diff;
                sign = DAT_142c4b1f0;
            }
        }
        float absDiff = diff < 0.0f ? -diff : diff;
        float maxTurn = apActor->GetTurningSpeed() * afTime;
        if (absDiff >= maxTurn) {
            absDiff = maxTurn;
        }
        return absDiff * sign + heading;
    }

    {
    NiPoint3 lookatVec;
    if (CalculateAnticipatedPathLocationAndDirection(apActor, afTime, arLocation, &lookatVec)) {
        if (lookatVec.x != 0.0f || lookatVec.y != 0.0f) {
            return lookatVec.GetZAngleFromVector();
        }
    } else {
        CalculateAnticipatedLocationSimple(apActor, afTime, arLocation);
    }
    }
    return apActor->Unk_C7();
}
}   // namespace f4m_1410b27a0

// @f4 0x1410b29b0
// CombatUtilities::CalculateAnticipatedLocationAndAim   combatutilities.cpp:1773
namespace f4m_1410b29c0 {
class NiPoint2 { public: float x,y; };
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  void Set(const NiPoint3 &p) {x=p.x;y=p.y;z=p.z;}
};
struct ActorState {
  void **methods;
  float EyeHeight() { typedef float (*GetHeight)(ActorState *); return reinterpret_cast<GetHeight>(methods[16])(this); }
};
struct TESRace {char raceForm[0x1a0]; unsigned flags;bool HasFlag(unsigned bit) {return ((flags>>bit)&1)!=0;} };
class TESObjectREFR {
public:
  void **methods; char refState[0xd0-8]; NiPoint3 location;
};
class Actor : public TESObjectREFR {
public:
  char actorBases[0x128-0xe0]; ActorState state;
  char actorData[0x418-0x130]; TESRace *pRace;
  float Heading() {typedef float (*GetHeading)(Actor*);return reinterpret_cast<GetHeading>(methods[199])(this);}
};
extern NiPoint3 NiPoint3_ZERO;
extern NiPoint2 NiPoint2_ZERO;
extern float DAT_14371cec8,DAT_142c49ddc,DAT_142c49dd8,TWOPI;
extern class NiPoint3 & Actor_GetActorRotation(Actor const *self, class NiPoint3 & arRotation);
extern bool Actor_GetCurrentAimAngles(Actor const *self, float & arfHeading, float & arfLooking);
extern bool Actor_GetLookAtTarget(Actor const *self, class NiPoint3 & arPoint);
extern bool Actor_CanLookAtTarget(Actor const *self);
extern void CombatUtilities_CalculateAnticipatedLocation(class TESObjectREFR * apRef, float afTime, class NiPoint3 & arLocation);
extern void CombatUtilities_GetAimAnglesFromVector(class NiPoint3 const & arVector, float & arfHorizontalAngle, float & arfVerticalAngle);
extern void CombatUtilities_CalculateAnticipatedLocationSimple(class TESObjectREFR * apRef, float afTime, class NiPoint3 & arLocation);
extern bool Actor_GetMaximumAimAngles(Actor const *self, float & arfHeadingMaxLeft, float & arfHeadingMaxRight, float & arfLookingMaxDown, float & arfLookingMaxUp);
extern float NiPoint3_GetZAngleFromVector(NiPoint3 const *self);
extern bool Actor_IsPathing(Actor const *self);
extern float Actor_GetTurningSpeed(Actor const *self);
extern void ActorUtils_ApplyActorRotationInverse(class NiPoint3 const & arActorRotation, class NiPoint3 & arVector);
extern bool CalculateAnticipatedPathLocationAndDirection(Actor *,float,NiPoint3 &,NiPoint3 &);
class CombatUtilities {
public:
  static void CalculateAnticipatedLocationAndAim(Actor *,float,NiPoint3 &,NiPoint3 &,NiPoint2 &);
};
// src: PC_PDB_2019 0x1410b29c0
void CombatUtilities::CalculateAnticipatedLocationAndAim(Actor *apActor,float afTime,NiPoint3 &arLocation,NiPoint3 &arRotation,NiPoint2 &arAimAngles) {
  arRotation.x=NiPoint3_ZERO.x;arRotation.y=NiPoint3_ZERO.y;arRotation.z=NiPoint3_ZERO.z;
  arAimAngles=NiPoint2_ZERO;
  if(afTime<DAT_14371cec8) {
    arLocation.x=apActor->location.x;arLocation.y=apActor->location.y;arLocation.z=apActor->location.z;
    Actor_GetActorRotation(apActor,arRotation);
    Actor_GetCurrentAimAngles(apActor,arAimAngles.x,arAimAngles.y);
    return;
  }
  NiPoint3A lookAtTarget;
  bool hasTarget=Actor_GetLookAtTarget(apActor,lookAtTarget);
  bool canLook=hasTarget && Actor_CanLookAtTarget(apActor);
  if(canLook) CombatUtilities_CalculateAnticipatedLocation(apActor,afTime,arLocation);
  else {
    NiPoint3 direction;
    if(CalculateAnticipatedPathLocationAndDirection(apActor,afTime,arLocation,direction)) {
      float fignore;
      CombatUtilities_GetAimAnglesFromVector(direction,arRotation.z,apActor->pRace->HasFlag(3)?arRotation.x:fignore);
    } else {
      CombatUtilities_CalculateAnticipatedLocationSimple(apActor,afTime,arLocation);Actor_GetActorRotation(apActor,arRotation);
    }
  }
  if(!hasTarget) return;
  NiPoint3A lookAtVec;
  lookAtVec.Set(arLocation);
  _mm_store_ps(&lookAtVec.x,_mm_sub_ps(_mm_load_ps(&lookAtTarget.x),_mm_load_ps(&lookAtVec.x)));
  lookAtVec.z-=apActor->state.EyeHeight();
  NiPoint2 maxAimHeadingAngles,maxAimLookingAngles;
  bool canAim=Actor_GetMaximumAimAngles(apActor,maxAimHeadingAngles.x,maxAimHeadingAngles.y,maxAimLookingAngles.x,maxAimLookingAngles.y);
  if(canLook) {
    float heading=apActor->Heading();
    float target=(lookAtVec.x!=0 || lookAtVec.y!=0)?NiPoint3_GetZAngleFromVector(&lookAtVec):heading;
    float delta=target-heading,sign=0;
    if(delta!=0) {
      sign=1;
      if(delta<0) {
        if(delta>DAT_142c49ddc) {delta=-delta;sign=-1;}
        else delta+=TWOPI;
      } else if(delta>DAT_142c49dd8) {delta=TWOPI-delta;sign=-1;}
    }
    delta=fabsf(delta);
    if(!Actor_IsPathing(apActor) && delta <= (sign<0?maxAimHeadingAngles.x:maxAimHeadingAngles.y))
      Actor_GetActorRotation(apActor,arRotation);
    else {
      float maxTurn=Actor_GetTurningSpeed(apActor)*afTime;
      arRotation.z=heading+sign*(delta<maxTurn?delta:maxTurn);
    }
  }
  if(canAim) {
    NiPoint3 direction;
    direction.x=lookAtVec.x;direction.y=lookAtVec.y;direction.z=lookAtVec.z;
    ActorUtils_ApplyActorRotationInverse(arRotation,direction);
    CombatUtilities_GetAimAnglesFromVector(direction,arAimAngles.x,arAimAngles.y);
    {float low=-maxAimHeadingAngles.x, high=maxAimHeadingAngles.y;float &value=arAimAngles.x;if(value>high) value=high;else if(value<low) value=low;}
    {float low=-maxAimLookingAngles.x, high=maxAimLookingAngles.y;float &value=arAimAngles.y;if(value>high) value=high;else if(value<low) value=low;}
  }
}
}   // namespace f4m_1410b29c0

// @f4 0x1410b67c0
// CombatUtilities::CalculateAnticipatedDistance   combatutilities.cpp:2577
namespace f4m_1410b67d0 {
// Reasoned: the square root of the squared length (CombatUtilities_CalculateAnticipatedDistanceSquared).
struct FUN_1410b67d0_Vector
{
    float CombatUtilities_CalculateAnticipatedDistanceSquared() const; // squared length
    float CombatUtilities_CalculateAnticipatedDistance() const;
};

float FUN_1410b67d0_Vector::CombatUtilities_CalculateAnticipatedDistance() const
{
    return sqrtf(CombatUtilities_CalculateAnticipatedDistanceSquared());
}
}   // namespace f4m_1410b67d0

// @f4 0x1410b67e0
// CombatUtilities::CalculateAnticipatedDistanceSquared   combatutilities.cpp:2587
namespace f4m_1410b67f0 {
class BSHandleRefObject : public NiRefObject
{
};

class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

enum
{
    kFormType_ACHR = 0x41   // name guess: the form type of an actor reference
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class ExtraDataList;
class BGSInventoryList;
class LOADED_REF_DATA;
class TESObjectCELL;
class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* pPtr;
};

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class Actor : public TESObjectREFR
{
};

extern SettingT<GameSettingCollection> fCombatAnticipatedLocationMinTime;

// CalculateAnticipatedPathLocation (pdb name); not bound in the symbol map.
bool CalculateAnticipatedPathLocation_f(Actor* apActor, float afTime, NiPoint3& arLocation);

class CombatUtilities
{
public:
    static void CalculateAnticipatedLocationSimple(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static float CalculateAnticipatedDistanceSquared(TESObjectREFR* apRef1, TESObjectREFR* apRef2, float afTime);
};

// Same unit as the target (symbol map 0x1410b2710); its body is inlined into the target.
// This form compiles alone to the same bytes as the game copy.
inline void CombatUtilities::CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation)
{
    if (afTime < fCombatAnticipatedLocationMinTime.uValue.f)
    {
        arLocation = apRef->data.Location;
    }
    else
    {
        Actor* pActor = apRef->cFormType == kFormType_ACHR ? static_cast<Actor*>(apRef) : 0;
        if (!CalculateAnticipatedPathLocation_f(pActor, afTime, arLocation))
            CalculateAnticipatedLocationSimple(apRef, afTime, arLocation);
    }
}

// src: PC_PDB_2019 0x1410b67f0
float CombatUtilities::CalculateAnticipatedDistanceSquared(TESObjectREFR* apRef1, TESObjectREFR* apRef2, float afTime)
{
    float fResult = 0.0f;
    if (apRef1 && apRef2)
    {
        NiPoint3 anticipatedLocation1;
        NiPoint3 anticipatedLocation2;
        CalculateAnticipatedLocation(apRef1, afTime, anticipatedLocation1);
        CalculateAnticipatedLocation(apRef2, afTime, anticipatedLocation2);

        float fDeltaX = anticipatedLocation1.x - anticipatedLocation2.x;
        float fDeltaY = anticipatedLocation1.y - anticipatedLocation2.y;
        float fDeltaZ = anticipatedLocation1.z - anticipatedLocation2.z;
        fResult = fDeltaX * fDeltaX + fDeltaY * fDeltaY + fDeltaZ * fDeltaZ;
    }
    return fResult;
}
}   // namespace f4m_1410b67f0

// @f4 0x1410b6b80
// CombatUtilities::CalculateMeleeDistanceSquared   combatutilities.cpp:2667
namespace f4m_1410b6b90 {
struct PathPoint {
  float x, y, z;
  PathPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
  PathPoint operator-(const PathPoint &p) const {
    return PathPoint(x - p.x, y - p.y, z - p.z);
  }
  float squaredLength() const { return x * x + y * y + z * z; }
};
struct PathActor;
struct PathSetting {
  const void *vtable;
  float value;
  const char *name;
};
// src: STRING "fCombatPathingHeightOffsetMult",
// "fCombatPathingFloatHeightOffset"
extern const PathSetting fCombatPathingHeightOffsetMult_f, fCombatPathingFloatHeightOffset_f;
extern const PathPoint NiPoint3_ZERO;
extern float Actor_GetFloatHeight(PathActor *);
extern bool Actor_IsOnCeiling(PathActor *);
extern float Actor_GetHeight(PathActor *);

float CombatUtilities_CalculateMeleeDistanceSquared(PathActor *first, const PathPoint &p, PathActor *second,
                    const PathPoint &q) {
  PathPoint a =
      p - (Actor_GetFloatHeight(first) > 0.0f
               ? PathPoint(0, 0, fCombatPathingFloatHeightOffset_f.value)
               : (Actor_IsOnCeiling(first) ? PathPoint(0, 0, Actor_GetHeight(first))
                                       : NiPoint3_ZERO));
  PathPoint b =
      q - (Actor_GetFloatHeight(second) > 0.0f
               ? PathPoint(0, 0, fCombatPathingFloatHeightOffset_f.value)
               : (Actor_IsOnCeiling(second) ? PathPoint(0, 0, Actor_GetHeight(second))
                                        : NiPoint3_ZERO));
  float secondHeight = Actor_GetHeight(second);
  float firstHeight = Actor_GetHeight(first);

  PathPoint delta = a - b;

  if (a.z + firstHeight < b.z)
    delta.z = b.z - a.z - firstHeight;
  else if (b.z + secondHeight < a.z)
    delta.z = a.z - b.z - secondHeight;
  else
    delta.z = 0.0f;
  delta.z = delta.z * fCombatPathingHeightOffsetMult_f.value;
  return delta.squaredLength();
}
}   // namespace f4m_1410b6b90

// @f4 0x1410b75f0
// CombatUtilities::CalculateVelocityAngle   combatutilities.cpp:2826
namespace f4m_1410b7600 {
class NiPoint3 {
public:
    float x, y, z;
    float GetUnclampedZAngleFromVector() const;
};

float GetAngleDelta(float a, float b);

class TESObjectREFR {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();
    virtual void slot115();
    virtual void slot116();
    virtual void slot117();
    virtual void slot118();
    virtual void slot119();
    virtual void slot120();
    virtual void slot121();
    virtual void slot122();
    virtual void slot123();
    virtual void slot124();
    virtual void slot125();
    virtual void slot126();
    virtual void slot127();
    virtual void slot128();
    virtual void slot129();
    virtual void slot130();
    virtual void slot131();
    virtual void slot132();
    virtual void slot133();
    virtual void slot134();
    virtual void slot135();
    virtual void slot136();
    virtual void slot137();
    virtual void slot138();
    virtual void slot139();
    virtual void slot140();
    virtual void slot141();
    virtual void slot142();
    virtual void slot143();
    virtual void slot144();
    virtual void slot145();
    virtual void slot146();
    virtual void slot147();
    virtual void slot148();
    virtual void slot149();
    virtual void slot150();
    virtual void slot151();
    virtual void slot152();
    virtual void slot153();
    virtual void slot154();
    virtual void slot155();
    virtual void slot156();
    virtual void slot157();
    virtual void slot158();
    virtual void slot159();
    virtual void slot160();
    virtual void slot161();
    virtual void slot162();
    virtual void slot163();
    virtual void slot164();
    virtual void slot165();
    virtual void slot166();
    virtual void slot167();
    virtual void slot168();
    virtual void slot169();
    virtual void slot170();
    virtual void slot171();
    virtual void GetVelocity(NiPoint3& arVelocity);  // vtable +0x560
    char pad[0xc8];
    NiPoint3 position;  // 0xd0
};

class CombatUtilities {
public:
    static float CalculateVelocityAngle(TESObjectREFR* apRef, NiPoint3 const& arLocation);
};

// src: PC_PDB_2019 0x1410b7600
float CombatUtilities::CalculateVelocityAngle(TESObjectREFR* apRef, NiPoint3 const& arLocation)
{
    float angle = -FLT_MAX;
    if (apRef != 0) {
        NiPoint3 velocity;
        NiPoint3 locationVec;
        apRef->GetVelocity(velocity);
        if (velocity.y * velocity.y + velocity.x * velocity.x > 9.99999905104687e-9f) {
            locationVec.x = arLocation.x - apRef->position.x;
            locationVec.y = arLocation.y - apRef->position.y;
            locationVec.z = arLocation.z - apRef->position.z;
            float velocityAngle = velocity.GetUnclampedZAngleFromVector();
            float locationAngle = (locationVec.x == 0.0f && locationVec.y == 0.0f)
                ? velocityAngle : locationVec.GetUnclampedZAngleFromVector();
            float delta = GetAngleDelta(locationAngle, velocityAngle);
            angle = delta < 0.0f ? -delta : delta;
        }
    }
    return angle;
}
}   // namespace f4m_1410b7600

// @f4 0x1410b7a20
// CombatUtilities::CalculateItemRanges   combatutilities.cpp:2945
namespace f4m_1410b7a30 {
class Actor;
enum FormType {
  kENCH = 24,
  kSPEL = 25,
  kSCRL = 26,
  kARMO = 29,
  kLIGH = 34,
  kWEAP = 43,
  kAMMO = 44,
  kSHOU = 123
};
class TESForm {
public:
  char formState[0x1a];
  unsigned char cFormType;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *old = spInstanceData;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
};
class TESAmmo;
class TESObjectWEAP {
public:
  struct InstanceData : TBO_InstanceData {
    char settings[0x68 - 16];
    TESForm *pAmmo;
    char projectileSettings[0xc8 - 0x70];
    float fSpeed;
    char ranges[8];
    float fMaxRange;
    char falloff[8];
    float fOutOfRangeDamageMult;
    char tuning[0x137 - 0xe4];
    signed char eType;
  };
  char objectData[0xd0];
  TESForm *enchantment;
  char formFields[0x198 - 0xd8];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(TESForm *p, TBO_InstanceData *d)
      : BGSObjectInstance(p, d) {}
  T *object() const { return reinterpret_cast<T *>(pObject); }
  typename T::InstanceData *data() const {
    return static_cast<typename T::InstanceData *>(spInstanceData);
  }
};
typedef BGSObjectInstanceT<TESObjectWEAP> BGSObjectInstanceWeapon;
class BGSExplosion {
public:
  char data[0x128];
  float radius;
};
class BGSProjectile {
public:
  char formData[0xc0];
  unsigned flags;
  float gravity, speed;
  char collision[0xe8 - 0xcc];
  BGSExplosion *explosion;
};
class CombatRange {
public:
  float fMinRange, fMaxRange;
};
class MagicItem {
public:
  typedef TBO_InstanceData InstanceData;
  struct Methods {
    void *forms[0x358 / 8];
    int (*GetDelivery)(MagicItem *);
  } *methods;
};
class EffectSetting {
public:
  char formData[0xe0];
  BGSProjectile *projectile;
};
class SpellItem : public TESForm {};
class TESShout {
public:
  enum VariationID { First, Second, Third };
  VariationID GetHighestVariation() const;
  SpellItem *GetHighestVariationSpell() const {
    VariationID index = GetHighestVariation();
    const Variation &variation = pVariationsA[index];
    return variation.spell;
  }
  char formData[0x68];
  struct Variation {
    void *word;
    SpellItem *spell;
    float recovery;
  } pVariationsA[3];
};
extern float CombatUtilities_GetWeaponReach(Actor *, const BGSObjectInstanceWeapon &) throw();
extern BGSProjectile *
TESObjectWEAP_GetProjectile(const TESObjectWEAP *, const TESAmmo *,
              const TESObjectWEAP::InstanceData *) throw();
extern float CombatFormulas_GetArrowWeaponSpeedMult(float) throw();
extern float TESObjectREFR_GetScale(const Actor *) throw();
extern float CombatFormulas_CalcWeaponReach(float) throw();
extern EffectSetting *MagicItem_GetAVEffect(MagicItem *) throw();
extern float CombatUtilities_GetProjectileMaximumRange(BGSProjectile *, float) throw();

extern const CombatRange CombatRange_ZERO;
extern float DAT_14371cc40, DAT_14371cda8, DAT_14371cd90, DAT_14371cc28,
    DAT_14371ea70, DAT_14371ea88, DAT_14371cd78;
class CombatUtilities {
public:
  static void CalculateItemRanges(Actor *, const BGSObjectInstance &,
                                  CombatRange &, TESForm *) throw();
};
// src: PC_PDB_2019 0x1410b7a30
void CombatUtilities::CalculateItemRanges(Actor *apAttacker,
                                          const BGSObjectInstance &arItem,
                                          CombatRange &arRange,
                                          TESForm *apSecondaryItem) throw() {
  arRange = CombatRange_ZERO;
  BGSProjectile *projectile = 0;
  float speed = 0.f;
  TESForm *item = arItem.pObject;
  if (!item)
    arRange.fMaxRange =
        CombatUtilities_GetWeaponReach(apAttacker, BGSObjectInstanceWeapon(0, 0));
  else
    switch (static_cast<int>(item->cFormType)) {
    case kWEAP: {
      BGSObjectInstanceWeapon weapon(item, arItem.spInstanceData);
      signed char type = weapon.object()->WeaponData.eType;
      if (static_cast<unsigned>(type + 1) <= 7)
        arRange.fMaxRange = CombatUtilities_GetWeaponReach(apAttacker, weapon);
      else if ((type == 7 || type == 9) ||
               static_cast<unsigned char>(type - 10) <= 1) {
        if (!apSecondaryItem)
          apSecondaryItem = weapon.data() ? weapon.data()->pAmmo
                                          : weapon.object()->WeaponData.pAmmo;
        TESAmmo *ammo = apSecondaryItem && apSecondaryItem->cFormType == kAMMO
                            ? reinterpret_cast<TESAmmo *>(apSecondaryItem)
                            : 0;
        projectile = TESObjectWEAP_GetProjectile(weapon.object(), ammo, weapon.data());
        float mult =
            weapon.object()->WeaponData.eType == 7
                ? (weapon.data()
                       ? CombatFormulas_GetArrowWeaponSpeedMult(weapon.data()->fSpeed)
                       : CombatFormulas_GetArrowWeaponSpeedMult(weapon.object()->WeaponData.fSpeed))
                : 1.f;
        speed = projectile ? mult * projectile->speed : 0.f;
        if ((weapon.data()
                 ? weapon.data()->fOutOfRangeDamageMult
                 : weapon.object()->WeaponData.fOutOfRangeDamageMult) <= 0.f)
          arRange.fMaxRange = weapon.data()
                                  ? weapon.data()->fMaxRange
                                  : weapon.object()->WeaponData.fMaxRange;
      } else if (type == 8 && weapon.object()->enchantment)
        CalculateItemRanges(
            apAttacker,
            BGSObjectInstanceT<MagicItem>(weapon.object()->enchantment, 0),
            arRange, 0);
      break;
    }
    case kARMO:
    case kLIGH:
      arRange.fMaxRange = TESObjectREFR_GetScale(apAttacker) * CombatFormulas_CalcWeaponReach(1.f);
      break;
    case kENCH:
    case kSPEL:
    case kSCRL: {
      MagicItem *magic = reinterpret_cast<MagicItem *>(item);
      switch (magic->methods->GetDelivery(magic)) {
      case 2:
        projectile = MagicItem_GetAVEffect(magic)->projectile;
        break;
      case 3:
      case 4:
        arRange.fMaxRange = DAT_14371cc40;
        break;
      }
      break;
    }
    case kSHOU: {
      TESShout *shout = reinterpret_cast<TESShout *>(item);
      CalculateItemRanges(
          apAttacker,
          BGSObjectInstanceT<MagicItem>(shout->GetHighestVariationSpell(), 0),
          arRange, 0);
      break;
    }
    }
  if (projectile) {
    float range = CombatUtilities_GetProjectileMaximumRange(projectile, speed);
    arRange.fMaxRange = arRange.fMaxRange > 0 && arRange.fMaxRange < range
                            ? arRange.fMaxRange
                            : range;
    float adjusted =
        ((projectile->flags & 0x7f0000) == 0x20000 ? DAT_14371cda8
                                                   : DAT_14371cd90) *
        arRange.fMaxRange;
    arRange.fMaxRange = adjusted < DAT_14371cc28 ? adjusted : DAT_14371cc28;
    float minRange = arRange.fMaxRange > DAT_14371ea70 ? DAT_14371ea88 : 0.f;
    arRange.fMinRange =
        arRange.fMinRange > minRange ? arRange.fMinRange : minRange;
    if (projectile->explosion) {
      float radius = projectile->explosion->radius;
      minRange = arRange.fMinRange > radius ? arRange.fMinRange : radius;
      arRange.fMinRange =
          minRange < arRange.fMaxRange ? minRange : arRange.fMaxRange;
    }
  }
  float limit = arRange.fMaxRange - DAT_14371cd78;
  limit = limit > 0.f ? limit : 0.f;
  arRange.fMinRange = arRange.fMinRange < limit ? arRange.fMinRange : limit;
}
}   // namespace f4m_1410b7a30

// @f4 0x1410b7ed0
// CombatUtilities::CalculateItemAccurateRange   combatutilities.cpp:3061
namespace f4m_1410b7ee0 {
extern "C" void CombatUtilities_CalculateItemRanges(void* self, void* a, void* out);
extern "C" float CombatAIFormulas_CalcRangedGunAccurateRange(void* self, void* a, void* b);
extern "C" float DAT_142c48d68;

struct Cls_1410b7ee0 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x2cf - 0x1b];
    uint8_t unk2cf;
};

extern "C" float CombatUtilities_CalculateItemAccurateRange(Cls_1410b7ee0* self, void* a, void** b)
{
    void* local = nullptr;
    CombatUtilities_CalculateItemRanges(self, b, &local);
    float result;
    void* rax = *b;
    if (rax != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rax) + 0x1a) == 0x2b) {
        uint8_t v = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rax) + 0x2cf);
        uint8_t d = static_cast<uint8_t>(v - 7);
        if ((d & 0xfd) == 0) {
            result = CombatAIFormulas_CalcRangedGunAccurateRange(self, a, b);
            goto done;
        }
    }
    result = DAT_142c48d68;
done:
    float xmm1 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(&local) + 4);
    if (xmm1 < result) {
        result = xmm1;
    }
    return result;
}
}   // namespace f4m_1410b7ee0

// @f4 0x1410b8630
// CombatUtilities::CalculateMovementAngle   combatutilities.cpp:3357
namespace f4m_1410b8640 {
struct NiPoint2 {
    float x;
    float y;

    NiPoint2(float x, float y) : x(x), y(y) {}
    NiPoint2 operator-(const NiPoint2& other) const { return NiPoint2(x - other.x, y - other.y); }
    float Dot(const NiPoint2& other) const { return x * other.x + y * other.y; }
    float Length() const { return sqrtf(x * x + y * y); }
    void Unitize()
    {
        float length = Length();
        if (length > 1e-06f) {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
        } else {
            x = 0.0f;
            y = 0.0f;
        }
    }
};

// src: reasoned name (angle at origin between the directions to the two points, in radians)
float AngleBetween2D(const NiPoint2& origin, const NiPoint2& first, const NiPoint2& second)
{
    NiPoint2 b = second - origin;
    NiPoint2 a = first - origin;
    a.Unitize();
    b.Unitize();
    float cosine = a.Dot(b);
    float clamped;
    if (cosine > 1.0f) {
        clamped = 1.0f;
    } else if (!(cosine >= -1.0f)) {
        clamped = -1.0f;
    } else {
        clamped = cosine;
    }
    return acosf(clamped);
}
}   // namespace f4m_1410b8640

// @f4 0x1410b8760
// CombatUtilities::CheckMovementAngle   combatutilities.cpp:3386
namespace f4m_1410b8770 {
extern "C" {
    extern float DEG_90;
    extern float DAT_142c49dd8;
}

extern "C" bool CombatUtilities_CheckMovementAngle(float val1, float val2)
{
    float v0 = val1;
    if (v0 <= DEG_90)
    {
        if (val2 > v0)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        float pi = DAT_142c49dd8;
        float diff = pi - val2;
        if (v0 > diff)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
}
}   // namespace f4m_1410b8770

// @f4 0x1410b8980
// CombatUtilities::GetAimAnglesFromVector   combatutilities.cpp:3428
namespace f4m_1410b8990 {
// addr: 0x1410b8990
// src: reasoned layout from PC_PDB_2019 0x1410b8990, CombatUtilities GetAimAnglesFromVector

extern const float NI_HALF_PI;
extern const float DAT_142c49ddc;
extern const float DAT_142c4b1f0;
extern const float DAT_142c48d60;
extern const float DAT_142c54430;

struct NiPoint3_1410b8990
{
    float x;
    float y;
    float z;
};

float NiPoint3_GetUnclampedZAngleFromVector(const NiPoint3_1410b8990& arVector);

void CombatUtilities_GetAimAnglesFromVector(const NiPoint3_1410b8990& arVector, float& arfHorizontalAngle, float& arfVerticalAngle)
{
    float fHorizontal = 0.0f;
    if (arVector.x != 0.0f || arVector.y != 0.0f)
        fHorizontal = NiPoint3_GetUnclampedZAngleFromVector(arVector);
    arfHorizontalAngle = fHorizontal;

    const float fZ = arVector.z;
    const float fSin = fZ / sqrtf(arVector.x * arVector.x + arVector.y * arVector.y + fZ * fZ);

    float fPitch;
    if (fSin > DAT_142c4b1f0)
    {
        if (fSin < DAT_142c48d60)
            fPitch = asinf(fSin);
        else
            fPitch = NI_HALF_PI;
    }
    else
    {
        fPitch = -NI_HALF_PI;
    }
    arfVerticalAngle = -fPitch;

    if (arfHorizontalAngle > 3.14159265f)
        arfHorizontalAngle = fmodf(arfHorizontalAngle - DAT_142c49ddc, DAT_142c54430) - 3.14159265f;
    else if (arfHorizontalAngle < DAT_142c49ddc)
        arfHorizontalAngle = fmodf(arfHorizontalAngle - DAT_142c49ddc, DAT_142c54430) + 3.14159265f;
}
}   // namespace f4m_1410b8990

// @f4 0x1410b8b00
// CombatUtilities::CheckFiringArc   combatutilities.cpp:3455
namespace f4m_1410b8b10 {
extern "C" {
    float fmodf(float, float);
    extern float TWOPI;
    extern float DEG_360;
    extern const float DAT_142c49dd8;
    extern const float DAT_142c49ddc;
    extern const float DAT_142c4b1a0;
}

void CombatUtilities_GetAngleToProjectedPoint(NiPoint3* result, const NiPoint3& a, const NiPoint3& b);

class CombatUtilities
{
public:
    static bool CheckFiringArc(const NiPoint3& arFireLocation, const NiPoint3& arTargetLocation,
                               float afHeading, float afMaxHorizontalAngle);
};

bool CombatUtilities::CheckFiringArc(const NiPoint3& arFireLocation, const NiPoint3& arTargetLocation,
                                     float afHeading, float afMaxHorizontalAngle) // src: PC_PDB_2019 0x1410b8b10
{
    bool result = true;
    if (afMaxHorizontalAngle < TWOPI)
    {
        NiPoint3 v14;
        v14.x = arTargetLocation.x;
        v14.y = arTargetLocation.y;
        v14.z = arTargetLocation.z;
        NiPoint3 v15;
        v15.x = arFireLocation.x;
        v15.y = arFireLocation.y;
        v15.z = arFireLocation.z;
        NiPoint3 rot;
        CombatUtilities_GetAngleToProjectedPoint(&rot, v15, v14);

        float angle = fmodf(rot.z, DEG_360);
        if (angle < 0.0f)
            angle += DEG_360;

        float diff = angle - afHeading;
        if (diff != 0.0f)
        {
            if (diff < 0.0f)
            {
                if (diff > DAT_142c49ddc)
                    diff = -diff;
                else
                    diff += TWOPI;
            }
            else
            {
                if (diff > DAT_142c49dd8)
                    diff = TWOPI - diff;
            }
        }

        float absDiff = fabsf(diff);
        afMaxHorizontalAngle *= 0.5f;
        if (absDiff > afMaxHorizontalAngle)
            result = false;
    }
    return result;
}
}   // namespace f4m_1410b8b10

// @f4 0x1410b98b0
// CalculateActorRange<<lambda_cfb6b9c17f3cf44431cf4918860555a7>,<lambda_5917634f4961025a63e03f4ff2e93e17> >   combatutilities.cpp:3213
namespace f4m_1410b98c0 {
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};
class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    ~BGSObjectInstance() throw() {
        TBO_InstanceData* old = spInstanceData;
        if (old && !_InterlockedDecrement(&old->refCount)) delete old;
    }
};
class TESObjectWEAP;
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class CombatActor : public Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const throw();
};
struct EquippedItem {
    BGSObjectInstance item;
    const class BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    class EquippedItemData* spData;
};
struct EquippedIterator {
    const EquippedItem* ptr;
    EquippedIterator(const EquippedItem* p) : ptr(p) {}
    bool operator!=(const EquippedIterator& that) const { return ptr != that.ptr; }
    void operator++() { ++ptr; }
    const EquippedItem& operator*() const { return *ptr; }
};
struct EquippedArray : BSTArrayHeapAllocator, BSTArrayBase {
    EquippedIterator begin() const {
        return EquippedIterator(!size ? 0 : static_cast<const EquippedItem*>(data));
    }
    EquippedIterator end() const {
        return EquippedIterator(!size ? 0 : static_cast<const EquippedItem*>(data) + size);
    }
};
class CombatRange { public: float fMinRange, fMaxRange;  };
class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance&) throw();
    static void CalculateItemRanges(Actor*,const BGSObjectInstance&,CombatRange&,TESForm*) throw();
    static bool IsActorUsingUnarmed(Actor*) throw();
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*) throw();
};
extern BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess*) throw();
extern const EquippedArray* AIProcess_GetEquippedItemArray(const AIProcess*) throw();
struct IsOffensive {
    bool operator()(const BGSObjectInstance& item) const {
        return CombatUtilities::IsOffensiveItem(item);
    }
};
struct GetMaximumRange {
    Actor* const& actor;
    static float maximum(Actor* actor,const BGSObjectInstance& item) {
        CombatRange range = {0.0f, 0.0f};
        CombatUtilities::CalculateItemRanges(actor,item,range,0);
        return range.fMaxRange;
    }
    float operator()(const BGSObjectInstance& item) const {
        return maximum(actor, item);
    }
};
template<class ItemFunctor, class RangeFunctor> struct EquippedRangeVisitor {
    const ItemFunctor& arItemFunctor;
    const RangeFunctor& arRangeFunctor;
    float& frange;
    __forceinline void operator()(const EquippedItem& equipped) const {
        if (arItemFunctor(equipped.item)) {
            float itemRange = arRangeFunctor(equipped.item);
            frange = frange > itemRange ? frange : itemRange;
        }
    }
};

template<class Visitor> __forceinline void ForEachEquipped(AIProcess* process,const Visitor& visit) {
    BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(process));
    const EquippedArray* items = AIProcess_GetEquippedItemArray(process);
    if (items) {
        for (const EquippedItem& item : *items) visit(item);
    }
}

// src: PC_PDB_2019 0x1410b98c0
template<class ItemFunctor, class RangeFunctor>
float CalculateActorRange(Actor* apActor, Actor* apTarget, const ItemFunctor& arItemFunctor,
                          const RangeFunctor& arRangeFunctor) throw() {
    float frange = 0.0f;
    if (apActor && apActor->pCurrentProcess) {
        AIProcess* process = apActor->pCurrentProcess;
        EquippedRangeVisitor<ItemFunctor, RangeFunctor> visitor = { arItemFunctor, arRangeFunctor, frange };
        ForEachEquipped(process, visitor);
        CombatActor* actor = static_cast<CombatActor*>(apActor);
        if (frange == 0 && arItemFunctor(actor->Actor_GetUnarmedWeapon()) && CombatUtilities::IsActorUsingUnarmed(apActor))
            frange = arRangeFunctor(actor->Actor_GetUnarmedWeapon());
        if (frange > 0.0f)
            frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    }
    return frange;
}

template float CalculateActorRange(Actor*, Actor*, const IsOffensive&, const GetMaximumRange&) throw();
}   // namespace f4m_1410b98c0

// @f4 0x1410ba380
// CalculateActorRange<<lambda_855d791cd9faa814fb06c1f0a38b5e5b>,<lambda_e8bcdb623ca9ad1d9aedf937bceb6ed4> >   combatutilities.cpp:3213
namespace f4m_1410ba390 {
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *old = spInstanceData;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData : TBO_InstanceData {
    char firingAndDamageData[0x110 - sizeof(TBO_InstanceData)];
    unsigned iFlags;
    bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
    char weaponStats[0x137 - 0x114];
    unsigned char eType;
  };
  char weaponComponents[0x198 - sizeof(TESForm)];
  InstanceData weaponData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class CombatActor : public Actor {
public:
  BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const throw();
};
struct EquippedItem {
  BGSObjectInstance item;
  const class BGSEquipSlot *pEquipSlot;
  unsigned EquipIndex;
  class EquippedItemData *spData;
};
struct EquippedIterator {
  const EquippedItem *ptr;
  EquippedIterator(const EquippedItem *p) : ptr(p) {}
  bool operator!=(const EquippedIterator &that) const {
    return ptr != that.ptr;
  }
  void operator++() { ++ptr; }
  const EquippedItem &operator*() const { return *ptr; }
};
struct EquippedArray : BSTArrayHeapAllocator, BSTArrayBase {
  EquippedIterator begin() const {
    return EquippedIterator(!size ? 0
                                  : static_cast<const EquippedItem *>(data));
  }
  EquippedIterator end() const {
    return EquippedIterator(
        !size ? 0 : static_cast<const EquippedItem *>(data) + size);
  }
};
class CombatRange {
public:
  float fMinRange, fMaxRange;
};
class CombatUtilities {
public:
  static bool IsOffensiveItem(const BGSObjectInstance &) throw();
  static void CalculateItemRanges(Actor *, const BGSObjectInstance &,
                                  CombatRange &, TESForm *) throw();
  static bool IsActorUsingUnarmed(Actor *) throw();
  static float GetAttackerTargetExtents(const TESObjectREFR *,
                                        const TESObjectREFR *) throw();
};
extern BSSpinLock *AIProcess_GetEquippedItemArrayLock(const AIProcess *) throw();
extern const EquippedArray *AIProcess_GetEquippedItemArray(const AIProcess *) throw();
struct ItemFilter;
extern bool lambda_855d791c_op_call(const ItemFilter *,
                          const BGSObjectInstance &) throw();
struct ItemFilter {
  bool Accept(const BGSObjectInstance &item) const {
    if (!CombatUtilities::IsOffensiveItem(item))
      return false;
    if (item.pObject->cFormType == 43) {
      const TESObjectWEAP *weapon =
          static_cast<const TESObjectWEAP *>(item.pObject);
      if (weapon->weaponData.eType == 10 || weapon->weaponData.eType == 11)
        return false;
      const TESObjectWEAP::InstanceData *instance =
          static_cast<const TESObjectWEAP::InstanceData *>(item.spInstanceData);
      bool excluded =
          instance ? instance->TestFlag(23) : weapon->weaponData.TestFlag(23);
      if (excluded)
        return false;
    }
    return true;
  }
  bool operator()(const BGSObjectInstance &item) const {
    return lambda_855d791c_op_call(this, item);
  }
};
struct GetMaximumRange {
  Actor *const &actor;
  static float maximum(Actor *actor, const BGSObjectInstance &item) {
    CombatRange range = {0.0f, 0.0f};
    CombatUtilities::CalculateItemRanges(actor, item, range, 0);
    return range.fMaxRange;
  }
  float operator()(const BGSObjectInstance &item) const {
    return maximum(actor, item);
  }
};
template <class ItemFunctor, class RangeFunctor> struct EquippedRangeVisitor {
  const ItemFunctor &arItemFunctor;
  const RangeFunctor &arRangeFunctor;
  float &frange;
  __forceinline void operator()(const EquippedItem &equipped) const {
    if (arItemFunctor.Accept(equipped.item)) {
      float itemRange = arRangeFunctor(equipped.item);
      frange = frange > itemRange ? frange : itemRange;
    }
  }
};

template <class Visitor>
__forceinline void ForEachEquipped(AIProcess *process, const Visitor &visit) {
  BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(process));
  const EquippedArray *items = AIProcess_GetEquippedItemArray(process);
  if (items) {
    for (const EquippedItem &item : *items)
      visit(item);
  }
}

// src: PC_PDB_2019 0x1410ba390
float CalculateActorRange(Actor *apActor, Actor *apTarget,
                          const ItemFilter &arItemFunctor,
                          const GetMaximumRange &arRangeFunctor) throw() {
  float frange = 0.0f;
  if (apActor && apActor->pCurrentProcess) {
    AIProcess *process = apActor->pCurrentProcess;
    EquippedRangeVisitor<ItemFilter, GetMaximumRange> visitor = {
        arItemFunctor, arRangeFunctor, frange};
    ForEachEquipped(process, visitor);
    CombatActor *actor = static_cast<CombatActor *>(apActor);
    if (frange == 0 && arItemFunctor(actor->Actor_GetUnarmedWeapon()) &&
        CombatUtilities::IsActorUsingUnarmed(apActor))
      frange = arRangeFunctor(actor->Actor_GetUnarmedWeapon());
    if (frange > 0.0f)
      frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
  }
  return frange;
}
}   // namespace f4m_1410ba390

// @f4 0x1410ba710
// CalculateActorRange<<lambda_275958fae783b4d2c087f71f114661bd>,<lambda_d3c7e9727c2a1d8c20a05f919382b544> >   combatutilities.cpp:3213
namespace f4m_1410ba720 {
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};
class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    ~BGSObjectInstance() throw() {
        TBO_InstanceData* old = spInstanceData;
        if (old && !_InterlockedDecrement(&old->refCount)) delete old;
    }
};
class TESObjectWEAP;
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class CombatActor : public Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const throw();
};
struct EquippedItem {
    BGSObjectInstance item;
    const class BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    class EquippedItemData* spData;
};
struct EquippedIterator {
    const EquippedItem* ptr;
    EquippedIterator(const EquippedItem* p) : ptr(p) {}
    bool operator!=(const EquippedIterator& that) const { return ptr != that.ptr; }
    void operator++() { ++ptr; }
    const EquippedItem& operator*() const { return *ptr; }
};
struct EquippedArray : BSTArrayHeapAllocator, BSTArrayBase {
    EquippedIterator begin() const {
        return EquippedIterator(!size ? 0 : static_cast<const EquippedItem*>(data));
    }
    EquippedIterator end() const {
        return EquippedIterator(!size ? 0 : static_cast<const EquippedItem*>(data) + size);
    }
};
class CombatRange { public: float fMinRange, fMaxRange;  };
class CombatUtilities {
public:
    static void CalculateItemRanges(Actor*,const BGSObjectInstance&,CombatRange&,TESForm*) throw();
    static bool IsActorUsingUnarmed(Actor*) throw();
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*) throw();
};
extern BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess*) throw();
extern const EquippedArray* AIProcess_GetEquippedItemArray(const AIProcess*) throw();
struct ItemFilter;
extern bool lambda_275958fa_op_call(const ItemFilter*, const BGSObjectInstance&) throw();
struct ItemFilter {
    bool operator()(const BGSObjectInstance& item) const {
        return lambda_275958fa_op_call(this, item);
    }
};
struct GetMaximumRange {
    Actor* const& actor;
    static float maximum(Actor* actor,const BGSObjectInstance& item) {
        CombatRange range = {0.0f, 0.0f};
        CombatUtilities::CalculateItemRanges(actor,item,range,0);
        return range.fMaxRange;
    }
    float operator()(const BGSObjectInstance& item) const {
        return maximum(actor, item);
    }
};
template<class ItemFunctor, class RangeFunctor> struct EquippedRangeVisitor {
    const ItemFunctor& arItemFunctor;
    const RangeFunctor& arRangeFunctor;
    float& frange;
    __forceinline void operator()(const EquippedItem& equipped) const {
        if (arItemFunctor(equipped.item)) {
            float itemRange = arRangeFunctor(equipped.item);
            frange = frange > itemRange ? frange : itemRange;
        }
    }
};

template<class Visitor> __forceinline void ForEachEquipped(AIProcess* process,const Visitor& visit) {
    BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(process));
    const EquippedArray* items = AIProcess_GetEquippedItemArray(process);
    if (items) {
        for (const EquippedItem& item : *items) visit(item);
    }
}

// src: PC_PDB_2019 0x1410ba720
template<class ItemFunctor, class RangeFunctor>
float CalculateActorRange(Actor* apActor, Actor* apTarget, const ItemFunctor& arItemFunctor,
                          const RangeFunctor& arRangeFunctor) throw() {
    float frange = 0.0f;
    if (apActor && apActor->pCurrentProcess) {
        AIProcess* process = apActor->pCurrentProcess;
        EquippedRangeVisitor<ItemFunctor, RangeFunctor> visitor = { arItemFunctor, arRangeFunctor, frange };
        ForEachEquipped(process, visitor);
        CombatActor* actor = static_cast<CombatActor*>(apActor);
        if (frange == 0 && arItemFunctor(actor->Actor_GetUnarmedWeapon()) && CombatUtilities::IsActorUsingUnarmed(apActor))
            frange = arRangeFunctor(actor->Actor_GetUnarmedWeapon());
        if (frange > 0.0f)
            frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    }
    return frange;
}

template float CalculateActorRange(Actor*, Actor*, const ItemFilter&, const GetMaximumRange&) throw();
}   // namespace f4m_1410ba720

// @f4 0x1410bb010
// <lambda_dc037346d000907cf53285b08436038d>::operator()   combatutilities.cpp:3218
namespace f4m_1410bb020 {
typedef uint64_t code_t(...);

struct CombatRange
{
    float minRange; // +0x0
    float maxRange; // +0x4
};

struct LambdaClosure
{
    uint64_t field0; // +0x0
    uint64_t field8; // +0x8
    uint64_t field10; // +0x10

    uint64_t lambda_dc037346_op_call(uint64_t apArg2);
};

void CombatUtilities_CalculateItemRanges(uint64_t actor, uint64_t item, CombatRange* range, void* form);
extern "C" uint64_t CombatUtilities_IsOffensiveItem(uint64_t);

uint64_t LambdaClosure::lambda_dc037346_op_call(uint64_t apArg2)
{
    LambdaClosure& self = *this;
    char enabled = (char)CombatUtilities_IsOffensiveItem(apArg2);
    if (enabled != 0) {
        uint64_t* __restrict actorPtr = ((uint64_t**)self.field8)[0];
        __declspec(align(8)) uint64_t rangeBits = 0;
        CombatUtilities_CalculateItemRanges(*(0 + actorPtr), apArg2, (CombatRange*)&rangeBits, 0);
        float value = *(float*)self.field10;
        float limit = *(float*)((uint8_t*)&rangeBits + 4);
        if (value <= limit) {
            value = limit;
        }
        *(float*)self.field10 = value;
    }
    return 1;
}
}   // namespace f4m_1410bb020

// @f4 0x1410bb310
// <lambda_a33a0595dbba880eced599134eed3525>::operator()   combatutilities.cpp:3218
namespace f4m_1410bb320 {
typedef uint64_t code_t(...);

struct CombatRange
{
    float minRange; // +0x0
    float maxRange; // +0x4
};

struct LambdaClosure
{
    uint64_t field0; // +0x0
    uint64_t field8; // +0x8
    uint64_t field10; // +0x10

    uint64_t lambda_a33a0595_op_call(uint64_t apArg2);
};

void CombatUtilities_CalculateItemRanges(uint64_t actor, uint64_t item, CombatRange* range, void* form);
uint64_t lambda_275958fa_op_call(uint64_t);

uint64_t LambdaClosure::lambda_a33a0595_op_call(uint64_t apArg2)
{
    char enabled = (char)lambda_275958fa_op_call(this->field0);
    if (enabled != 0) {
        uint64_t* __restrict actorPtr = ((uint64_t**)this->field8)[0];
        uint64_t rangeBits = 0;
        CombatUtilities_CalculateItemRanges(actorPtr[0], apArg2, (CombatRange*)&rangeBits, 0);
        float value = *(float*)this->field10;
        float limit = *(float*)((uint8_t*)&rangeBits + 4);
        if (value <= limit) {
            value = limit;
        }
        *(float*)this->field10 = value;
    }
    return 1;
}
}   // namespace f4m_1410bb320
