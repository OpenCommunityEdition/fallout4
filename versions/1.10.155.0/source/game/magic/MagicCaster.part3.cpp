#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <stdint.h>
#include <float.h>
#include <intrin.h>

// @f4 0x140c62ee0
// MagicCaster::Update   magiccaster.cpp:306
namespace f4m_140c62ef0 {
class TESBoundObject;
class BGSProjectile {
public:
    static float GetRelaunchInterval(const BGSProjectile* apProjectile);
};

namespace MagicSystem {
enum SoundID { SOUND_DRAW = 0, SOUND_CHARGE = 1, SOUND_READY = 2, SOUND_RELEASE = 3 };
enum CastingType { CONSTANT_EFFECT = 0, FIRE_AND_FORGET = 1, CONCENTRATION = 2 };
enum Delivery { SELF = 0, TOUCH = 1, AIMED = 2 };
}

class MagicItem {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual void VUnk028();
    virtual void VUnk029();
    virtual void VUnk030();
    virtual void VUnk031();
    virtual void VUnk032();
    virtual void VUnk033();
    virtual void VUnk034();
    virtual void VUnk035();
    virtual void VUnk036();
    virtual void VUnk037();
    virtual void VUnk038();
    virtual void VUnk039();
    virtual void VUnk040();
    virtual void VUnk041();
    virtual void VUnk042();
    virtual void VUnk043();
    virtual void VUnk044();
    virtual void VUnk045();
    virtual void VUnk046();
    virtual void VUnk047();
    virtual void VUnk048();
    virtual void VUnk049();
    virtual void VUnk050();
    virtual void VUnk051();
    virtual void VUnk052();
    virtual void VUnk053();
    virtual void VUnk054();
    virtual void VUnk055();
    virtual void VUnk056();
    virtual void VUnk057();
    virtual void VUnk058();
    virtual void VUnk059();
    virtual void VUnk060();
    virtual void VUnk061();
    virtual void VUnk062();
    virtual void VUnk063();
    virtual void VUnk064();
    virtual void VUnk065();
    virtual void VUnk066();
    virtual void VUnk067();
    virtual void VUnk068();
    virtual void VUnk069();
    virtual void VUnk070();
    virtual void VUnk071();
    virtual void VUnk072();
    virtual void VUnk073();
    virtual void VUnk074();
    virtual void VUnk075();
    virtual void VUnk076();
    virtual void VUnk077();
    virtual void VUnk078();
    virtual void VUnk079();
    virtual void VUnk080();
    virtual void VUnk081();
    virtual void VUnk082();
    virtual void VUnk083();
    virtual void VUnk084();
    virtual void VUnk085();
    virtual void VUnk086();
    virtual void VUnk087();
    virtual void VUnk088();
    virtual void VUnk089();
    virtual void VUnk090();
    virtual void VUnk091();
    virtual void VUnk092();
    virtual void VUnk093();
    virtual void VUnk094();
    virtual void VUnk095();
    virtual void VUnk096();
    virtual void VUnk097();
    virtual void VUnk098();
    virtual void VUnk099();
    virtual void VUnk100();
    virtual void VUnk101();
    virtual void VUnk102();
    virtual void VUnk103();
    virtual void VUnk104();
    virtual MagicSystem::CastingType GetCastingType() const;
    virtual void VUnk106();
    virtual MagicSystem::Delivery GetDelivery() const;
    virtual void VUnk108();
    virtual float GetMaxConcentrationTime() const;
};

class MagicCaster {
public:
    enum State { STATE_NONE = 0, STATE_START = 1, STATE_CHARGING = 2, STATE_READY = 3, STATE_RELEASE = 4, STATE_STOP = 5, STATE_CONCENTRATING = 6 };

    virtual void VCaster000();
    virtual void VCaster001();
    virtual void VCaster002();
    virtual void VCaster003();
    virtual void VCaster004();
    virtual void VCaster005();
    virtual void SpellChargeComplete();
    virtual void Update(float afDelta);

    bool ReleaseCast(TESBoundObject* apSource, bool abFromLoop);
    void InterruptCast(bool abRefund);
    void PlaySound(MagicSystem::SoundID aeSound);
    void SendCastingDetectionEvent(MagicItem* apSpell);
    void SetNextTargetUpdate();

    uint64_t hSounds08;
    uint64_t hSounds10;
    uint64_t hSounds18;
    uint32_t hDesiredTarget;     // 20
    MagicItem* pCurrentSpell;    // 28
    State eState;                // 30
    float fCastingTimer;         // 34
    float fCurrentSpellCost;     // 38
    float fMagnitudeOverride;    // 3c
    float fNextTargetUpdate;     // 40
    float fProjectileTimer;      // 44

protected:
    BGSProjectile* FireProjectileFromSource();
};

// src: PC_PDB_2019 0x140c62ef0
void MagicCaster::Update(float afDelta) {
    switch (eState) {
    case STATE_CHARGING:
        fCastingTimer -= afDelta;
        if (fCastingTimer <= 0.0f) {
            eState = STATE_READY;
            fCastingTimer = 0.0f;
            fNextTargetUpdate = 0.0f;
            SpellChargeComplete();
            if (eState == STATE_READY)
                PlaySound(MagicSystem::SOUND_READY);
        }
        break;
    case STATE_CONCENTRATING: {
        MagicItem* pSpell = pCurrentSpell;
        if (pSpell) {
            fCastingTimer += afDelta;
            if (pSpell->GetCastingType() == MagicSystem::CONCENTRATION) {
                if (pSpell->GetDelivery() == MagicSystem::AIMED) {
                    fProjectileTimer -= afDelta;
                    if (fProjectileTimer <= 0.0f) {
                        fProjectileTimer = BGSProjectile::GetRelaunchInterval(FireProjectileFromSource());
                        SendCastingDetectionEvent(pSpell);
                    }
                }
                float fMaxTime = pSpell->GetMaxConcentrationTime();
                if (fMaxTime > 0.0f && fMaxTime < fCastingTimer) {
                    InterruptCast(false);
                } else if (fCastingTimer >= fNextTargetUpdate) {
                    ReleaseCast(0, true);
                    SetNextTargetUpdate();
                }
            }
        }
        break;
    }
    }
}
}   // namespace f4m_140c62ef0

// @f4 0x140c65c90
// MagicCaster::ExplodeHitBody   magiccaster.cpp:1494
namespace f4m_140c65ca0 {
extern const __m128 DAT_142d2ffe0;   // the first component's mask
extern const __m128 DAT_142d2fff0;   // the second's
extern const __m128 DAT_142d30010;   // the third's
extern float fHk2BSScaleSC_f;          // fHk2BSScaleSC
extern float fBS2HkScaleSC_f;          // fBS2HkScaleSC
extern float DAT_14372d328;          // the setting fMagicUnitsPerFoot
extern float DAT_14372d538;          // the setting fMagicExplosionPowerMax
extern float DAT_14372d5e0;          // the setting fMagicExplosionClutterMult
extern const float DAT_142c4b190;    // 1e-06f
extern const float DAT_142c48d60;    // 1.0f
extern const float DAT_142c4b1a0;    // 0.5f

class NiAVObject;
class NiPoint3
{
public:
    float UnitizeGetLength()
    {
        float fLength = sqrtf(x * x + y * y + z * z);
        if (fLength > DAT_142c4b190) {
            const float fRecip = DAT_142c48d60 / fLength;
            x *= fRecip;
            y *= fRecip;
            z *= fRecip;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            fLength = 0.0f;
        }
        return fLength;
    }

    float x, y, z;   // 0x0
};

class hkVector4f
{
public:
    __m128 m_quad;   // 0x0
};

struct hknpBodyId
{
    uint32_t value;   // 0x0
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;   // 0x0
    };

    hkVector4f m_position;    // 0x0
    char pad10[0x30];
    BodyInfo m_hitBodyInfo;   // 0x40
};

class EffectItem
{
public:
    int GetArea() const;
};

class MagicFormulas
{
public:
    static float CheckExplosionStrength(int aiCost, int aiArea, float afDistance, int aiAgility, int);
};

class bhkWorld
{
public:
    static bool Activate(NiAVObject* apObject, bool abActivate, bool abRecurse, bool abForce);
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const bhkWorld* apWorld, const hknpBodyId& aBodyId);
    bool ApplyLinearImpulse(const hkVector4f& arLinImpl);
    float GetMass() const;

    char pad00[0x10];
    NiAVObject* m_pkSceneObject;   // 0x10
};

class MagicCaster
{
public:
    void ExplodeHitBody(const hknpCollisionResult* apHit, bhkWorld* apWorld, NiPoint3 aSourceLoc, EffectItem* apDominantEffect, float afSpellCost);
};

// The component that the mask leaves.
static inline float GetComponent(const __m128& arVector, const __m128& arMask)
{
    const __m128 masked = _mm_and_ps(arMask, arVector);
    const __m128 pair = _mm_or_ps(_mm_shuffle_ps(masked, masked, 0x4e), masked);
    return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(pair, pair, 0xb1), pair));
}

// Pushes a body that an explosion hit away from the source, a little upwards.
// src: PC_PDB_2019 0x140c65ca0
void MagicCaster::ExplodeHitBody(const hknpCollisionResult* apHit, bhkWorld* apWorld, NiPoint3 aSourceLoc, EffectItem* apDominantEffect, float afSpellCost)
{
    const __m128 position = apHit->m_position.m_quad;
    NiPoint3 direction;
    direction.x = GetComponent(position, DAT_142d2ffe0) * fHk2BSScaleSC_f - aSourceLoc.x;
    direction.y = GetComponent(position, DAT_142d2fff0) * fHk2BSScaleSC_f - aSourceLoc.y;
    direction.z = GetComponent(position, DAT_142d30010) * fHk2BSScaleSC_f - aSourceLoc.z;
    const float distance = direction.UnitizeGetLength();

    const float unitsPerFoot = DAT_14372d328;
    const int area = static_cast<int>(apDominantEffect->GetArea() * unitsPerFoot);
    float fmagnitude = MagicFormulas::CheckExplosionStrength(static_cast<int>(afSpellCost), area, distance, 0, 0);
    if (fmagnitude > 0.0f) {
        if (fmagnitude > DAT_14372d538) {
            fmagnitude = DAT_14372d538;
        }
        fmagnitude *= DAT_14372d5e0;
        direction.z += DAT_142c4b1a0;
        direction.x *= fmagnitude;
        direction.y *= fmagnitude;
        direction.z *= fmagnitude;
        direction.x *= fBS2HkScaleSC_f;
        direction.y *= fBS2HkScaleSC_f;
        direction.z *= fBS2HkScaleSC_f;
        hkVector4f forceHK;
        forceHK.m_quad.m128_f32[0] = direction.x;
        forceHK.m_quad.m128_f32[1] = direction.y;
        forceHK.m_quad.m128_f32[2] = direction.z;
        forceHK.m_quad.m128_f32[3] = 0.0f;
        if (apWorld) {
            bhkNPCollisionObject* pcol = bhkNPCollisionObject::Getbhk(apWorld, apHit->m_hitBodyInfo.m_bodyId);
            const float mass = pcol->GetMass();
            const bool activate = true;
            forceHK.m_quad = _mm_mul_ps(forceHK.m_quad, _mm_load1_ps(&mass));
            bhkWorld::Activate(pcol->m_pkSceneObject, activate, activate, false);
            pcol->ApplyLinearImpulse(forceHK);
        }
    }
}
}   // namespace f4m_140c65ca0

// @f4 0x140c65ef0
// MagicCaster::CheckWillKill   magiccaster.cpp:1315
namespace f4m_140c65f00 {
class ActorValueInfo;
class ActorValue {
public:
    char actorValues[0xd8];
    ActorValueInfo *pHEALTH;
};
template <class T> class BSTSingletonImplicit {
public:
    static T &QInstance();
};
class EffectSetting : public TESForm {
public:
    struct EffectSettingData {
        unsigned iFlags;
        char effectParameters[0x68 - sizeof(unsigned)];
        ActorValueInfo *pPrimaryAV;
        bool HasFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
    };
    char formComponents[0x70 - sizeof(TESForm)];
    EffectSettingData data;
};
class MagicItem : public TESForm {
public:
    char spellComponents[0xb0 - sizeof(TESForm)];
    int iHostileCount;
};
class ActiveEffect {
public:
    char effectState[0x48];
    MagicItem *pSpell;
    char effectData[0x7c - 0x50];
    float fDuration;
    EffectSetting *QEffectSetting() const;
    float GetMagnitude() const;
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T *pPtr;
    T *operator->() const { return pPtr; }
};
template <class T> class BSTArrayIterator {
public:
    T *current;
    BSTArrayIterator(T *ptr) : current(ptr) {}
    BSTArrayIterator(const BSTArrayIterator &rhs) : current(rhs.current) {}
    T &operator*() const { return *current; }
    bool operator!=(const BSTArrayIterator &rhs) const { return current != rhs.current; }
    BSTArrayIterator &operator++() { ++current; return *this; }
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    BSTArrayIterator<T> begin() const { return empty() ? 0 : static_cast<T *>(this->data); }
    BSTArrayIterator<T> end() const { return empty() ? 0 : static_cast<T *>(this->data) + size; }
};
class ActiveEffectList {
public:
    BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> DataA;
    unsigned char ucIterating;
};
class MagicTarget {
public:
    struct VTable {
        void (*baseMethods[7])();
        ActiveEffectList *(*GetActiveEffectList)(MagicTarget *);
    };
    VTable *vtable;
};
class Actor;
class NiAVObject;
class TESObjectREFR : public TESForm {
public:
    struct VTable {
        void (*baseMethods[125])();
        MagicTarget *(*GetMagicTarget)(TESObjectREFR *);
        void (*referenceMethods[14])();
        NiAVObject *(*Get3D)(TESObjectREFR *);
    };
    const VTable *Methods() const { return *reinterpret_cast<const VTable *const *>(this); }
    float GetHealth() const;
    Actor *AsActor();
};
class Actor : public TESObjectREFR {
public:
    float DifficultyLevelAdjustHealthModifier(float afValue);
};
inline Actor *TESObjectREFR::AsActor() {
    return cFormType == 65 ? static_cast<Actor *>(this) : 0;
}
extern Actor *TESObjectREFR_pPlayerRefr;
inline float ClampDuration(float value, float lo, float hi) {
    if (lo > value) return lo;
    if (hi < value) return hi;
    return value;
}
class MagicCaster {
public:
    struct VTable {
        void (*baseMethods[13])();
        Actor *(*GetCasterAsActor)(const MagicCaster *);
    };
    VTable *vtable;
    bool CheckWillKill(TESObjectREFR *apTarget, MagicItem *apSpell);
};

// src: PC_PDB_2019 0x140c65f00
bool MagicCaster::CheckWillKill(TESObjectREFR *apTarget, MagicItem *apSpell) {
    if (apTarget && apSpell && apTarget->AsActor() && apTarget->Methods()->Get3D(apTarget) &&
        apSpell->iHostileCount > 0) {
        Actor *actor = apTarget->AsActor();
        MagicTarget *target = apTarget->Methods()->GetMagicTarget(apTarget);
        float health = apTarget->GetHealth();
        float totalDamage = 0.0f;
        if (target) {
            ActiveEffectList *list = target->vtable->GetActiveEffectList(target);
            if (list) {
                ++list->ucIterating;
                for (auto it = list->DataA.begin(), end = list->DataA.end(); it != end; ++it) {
                    const BSTSmartPointer<ActiveEffect> &effect = *it;
                    if (!effect.pPtr || effect->pSpell != apSpell) continue;
                    ActorValueInfo *primary = effect->QEffectSetting()->data.pPrimaryAV;
                    if (BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH != primary ||
                        !effect->QEffectSetting()->data.HasFlag(2) || effect->QEffectSetting()->data.HasFlag(1)) continue;
                    float magnitude = effect->GetMagnitude();
                    float duration = effect->fDuration;
                    if (duration > 0) {
                        magnitude *= ClampDuration(duration, 0.0f, 4.0f);
                    }
                    totalDamage += magnitude;
                }
                --list->ucIterating;
            }
        }
        if (actor) {
            bool adjust = actor == TESObjectREFR_pPlayerRefr;
            if (!adjust) {
                Actor *caster = vtable->GetCasterAsActor(this);
                adjust = caster && caster == TESObjectREFR_pPlayerRefr;
            }
            if (adjust) totalDamage = actor->DifficultyLevelAdjustHealthModifier(totalDamage);
        }
        if (totalDamage >= health) return true;
    }
    return false;
}
}   // namespace f4m_140c65f00

// @f4 0x140c662c0
// MagicCaster::GetCurrentSpellCost   magiccaster.cpp:2356
namespace f4m_140c662d0 {
class Actor;
class MagicTarget;
class TESObjectREFR;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicItem
{
public:
    float GetCost(Actor* apActor) const;
};

extern float DAT_142c48d60;   // 1.0f

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;   // slot 13

    float GetCurrentSpellCost();

    char pad08[0x20];
    MagicItem* pCurrentSpell;   // 0x28
    char pad30[0x8];
    float fCurrentSpellCost;    // 0x38
};

// The stored cost, or the spell's cost for this caster while the stored one is still 1.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).
// src: PC_PDB_2019 0x140c662d0
float MagicCaster::GetCurrentSpellCost()
{
    if (fCurrentSpellCost == DAT_142c48d60) {
        MagicItem* pspell = pCurrentSpell;
        if (pspell) {
            return pspell->GetCost(GetCasterAsActor());
        }
    }
    return fCurrentSpellCost;
}
}   // namespace f4m_140c662d0

// @f4 0x140c684d0
// MagicCaster::CheckPotentialTouchTarget   magiccaster.cpp:1165
namespace f4m_140c684e0 {
class BGSAttackData;
class TESObjectREFR
{
public:
    float GetDistanceFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace) const;
    float GetScale() const;
};

class Actor : public TESObjectREFR
{
public:
    float GetReach() const;
};

class CombatUtilities
{
public:
    static float CalculateMeleeDistanceSquared(const Actor* apAttacker, const Actor* apTarget);
    static float GetAttackerTargetExtents(const Actor* apAttacker, const Actor* apTarget);
    static bool IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget, BGSAttackData* apAttackData, float afAngleMult, float* afDelta, bool abStriking);
};

extern float DAT_1437286b8;   // the setting fCombatDistance

class MagicItem;
class MagicTarget;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;   // slot 14

private:
    void CheckPotentialTouchTarget(Actor* apTarget, Actor** apClosestActor, float* afClosestDelta);
};

// Keeps the target if it is in reach, in front of the caster, and closer to straight ahead than the one so far.
// src: PC_PDB_2019 0x140c684e0
void MagicCaster::CheckPotentialTouchTarget(Actor* apTarget, Actor** apClosestActor, float* afClosestDelta)
{
    Actor* pactor = NULL;
    TESObjectREFR* pcaster = GetCasterObjectReference(&pactor);

    float freach;
    if (pactor) {
        freach = pactor->GetReach() * pactor->GetScale();
    } else {
        freach = DAT_1437286b8;
    }

    float frange;
    if (pactor) {
        Actor* pattacker = pactor;
        const float distanceSquared = CombatUtilities::CalculateMeleeDistanceSquared(pattacker, apTarget);
        frange = sqrtf(distanceSquared - CombatUtilities::GetAttackerTargetExtents(pattacker, apTarget));
        if (frange <= 0.0f) {
            frange = 0.0f;
        }
    } else {
        frange = pcaster->GetDistanceFromReference(apTarget, false, false);
    }
    if (frange > freach) {
        return;
    }

    float fdelta = FLT_MAX;
    if (pactor && !CombatUtilities::IsTargetWithinStrikeAngle(pactor, apTarget, NULL, 1.0f, &fdelta, false)) {
        return;
    }
    if (fdelta <= *afClosestDelta) {
        *afClosestDelta = fdelta;
        *apClosestActor = apTarget;
    }
}
}   // namespace f4m_140c684e0

// @f4 0x140c68610
// MagicCaster::FindExplosionTargets   magiccaster.cpp:1969
namespace f4m_140c68620 {
class Actor;
class NiPoint3;
class TESObjectREFR;

template <class T>
class BSScrapArray;

template <class T>
class NiPointer;

class ProcessLists
{
public:
    class GetActorsFilter
    {
    public:
        virtual bool IsValid(Actor* apActor);
    };

    void GetActorsWithinRangeOfPointFilter(const NiPoint3& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& aRetArray, GetActorsFilter& arFilter) const;
};

extern ProcessLists* DAT_1458cee98;   // the ProcessLists singleton
extern float DAT_14372d328;           // the setting fMagicUnitsPerFoot

class ActorTargetCheck : public ProcessLists::GetActorsFilter
{
public:
    ActorTargetCheck(const NiPoint3& arExplosionLocation, Actor* apCaster, bool abIgnoreLOS)
        : rExplosionLocation(arExplosionLocation), pCaster(apCaster), bIgnoreLOS(abIgnoreLOS)
    {
    }

    virtual bool IsValid(Actor* apActor);

    const NiPoint3& rExplosionLocation;   // 0x8
    Actor* pCaster;                       // 0x10
    bool bIgnoreLOS;                      // 0x18
};

class MagicItem;
class MagicTarget;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;   // slot 13

private:
    void FindExplosionTargets(BSScrapArray<NiPointer<TESObjectREFR> >& arActorList, const NiPoint3& arExplosionLocation, float afRadius, bool abConvertToWorldUnits, bool abIgnoreLOS);
};

// src: PC_PDB_2019 0x140c68620
void MagicCaster::FindExplosionTargets(BSScrapArray<NiPointer<TESObjectREFR> >& arActorList, const NiPoint3& arExplosionLocation, float afRadius, bool abConvertToWorldUnits, bool abIgnoreLOS)
{
    if (afRadius != 0.0f) {
        if (abConvertToWorldUnits) {
            afRadius *= DAT_14372d328;
        }
        ActorTargetCheck filter(arExplosionLocation, GetCasterAsActor(), abIgnoreLOS);
        DAT_1458cee98->GetActorsWithinRangeOfPointFilter(arExplosionLocation, afRadius, arActorList, filter);
    }
}
}   // namespace f4m_140c68620

// @f4 0x140c68af0
// MagicCaster::PostCreationCallback::ModifyActiveEffect   magiccaster.cpp:558
namespace f4m_140c68b00 {
struct SharedObject {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct PlacedRef {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void SetTarget(void* target);
    uint8_t unknown_08[0x38];
    SharedObject* sharedData;
    uint8_t unknown_48[0x38];
    float scale;
    uint32_t flags;
};

struct CasterSource {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual SharedObject* GetSharedData();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual bool GetFlag();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Apply(PlacedRef* placed, float amount, bool flag);
    uint8_t unknown_08[0x34];
    float scale;
};

struct CasterState {
    uint8_t unknown_00[0x260];
    uint64_t stateFlags;
    bool IsBit28() const { return (stateFlags >> 28) & 1; }
};

extern void* TESObjectREFR_pPlayerRefr;
void ActiveEffect_SetLoadCasting(PlacedRef* placed, bool flag);

struct MagicCaster {
    struct PostCreationCallback {
        virtual void Slot0();
        virtual void Run(PlacedRef* placed);

        CasterSource* caster;
        uint8_t unknown_10[0x10];
        void* target;
        CasterState* state;
        float amount;
        void* data;
        bool option;
        bool flag;
        bool setTarget;
    };
};

void MagicCaster::PostCreationCallback::Run(PlacedRef* placed)
{
    if (!placed) {
        return;
    }
    if (!state) {
        if (caster->GetFlag()) {
            placed->flags |= 0x1000;
        } else {
            placed->flags &= ~0x1000u;
        }
        float scale = caster->scale;
        if (scale != 0.0f) {
            placed->scale = scale;
        }
        SharedObject* newData = caster->GetSharedData();
        SharedObject* oldData = placed->sharedData;
        if (oldData != newData) {
            if (newData) {
                _InterlockedIncrement(reinterpret_cast<long*>(&newData->refCount));
            }
            placed->sharedData = newData;
            if (oldData) {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&oldData->refCount)) == 0) {
                    oldData->DeleteThis();
                }
            }
        }
    } else if (state->IsBit28()) {
        placed->flags |= 0x1000;
    } else {
        placed->flags &= ~0x1000u;
    }
    if (option) {
        ActiveEffect_SetLoadCasting(placed, true);
    }
    caster->Apply(placed, amount, flag);
    if (setTarget && target && target == TESObjectREFR_pPlayerRefr) {
        placed->SetTarget(data);
    }
}
}   // namespace f4m_140c68b00

// @f4 0x140c68d90
// <lambda_6aec5a6bf2d22970d151ad3a3efaefd2>::operator()   magiccaster.cpp:1332
namespace f4m_140c68da0 {
class MagicItem;
class ActorValueInfo;

class EffectSetting {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint32_t flags, unk74;
    uint64_t unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint64_t unkB8, unkC0, unkC8, unkD0;
    ActorValueInfo* actorValue;
};

class ActorValue {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0;
    ActorValueInfo* unkD8;
};

template<class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
    float GetMagnitude() const;
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    MagicItem* spell;
    uint64_t unk50, unk58, unk60, unk68, unk70;
    uint32_t unk78;
    float duration;
};

class lambda_6aec5a6bf2d22970d151ad3a3efaefd2 {
    MagicItem*& spell;
    float& total;
public:
    int operator()(ActiveEffect* const& arspEffect) const;
};

// src: PC_PDB_2019 0x140c68da0
int lambda_6aec5a6bf2d22970d151ad3a3efaefd2::operator()(ActiveEffect* const& arspEffect) const
{
    if (arspEffect && arspEffect->spell == spell) {
        ActorValueInfo* actorValue = arspEffect->QEffectSetting()->actorValue;
        if (BSTSingletonImplicit<ActorValue>::QInstance().unkD8 != actorValue ||
            !(static_cast<uint8_t>(arspEffect->QEffectSetting()->flags >> 2) & 1) ||
            (static_cast<uint8_t>(arspEffect->QEffectSetting()->flags >> 1) & 1))
            return 1;
        float magnitude = arspEffect->GetMagnitude();
        float duration = arspEffect->duration;
        // Q14: normalize duration before testing it, then clamp the multiplier.
        duration = duration <= 0.0f ? 0.0f : duration;
        if (duration != 0.0f) {
            float bounded = duration < 0.0f ? 0.0f : duration;
            magnitude *= bounded > 4.0f ? 4.0f : bounded;
        }
        total += magnitude;
    }
    return 1;
}
}   // namespace f4m_140c68da0
