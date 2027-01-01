#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x140c64a10
// MagicCaster::FindTargets   magiccaster.cpp:937
namespace f4m_140c64a20 {
class NiPoint3;
class TESObjectREFR;
class Explosion
{
public:
    char pad00[0x53C];
    float fOuterRadius;   // 0x53C
};

class Projectile
{
public:
    const NiPoint3& GetLocation() const { return *reinterpret_cast<const NiPoint3*>(Location); }

    char pad00[0xD0];
    float Location[4];   // 0xD0
    char padE0[0x138];
    float fPower;        // 0x218
};

class MagicCaster
{
public:
    void FindTargets(Explosion* apExplosion, Projectile* apProjectile);
    void FindTargets(const NiPoint3& arLocation, Projectile* apProjectile, TESObjectREFR* apCollidee, float afPowerScale, float afAreaOverride, bool abAreaOverrideInWorldUnits, bool);
};

// src: PC_PDB_2019 0x140c64a20
void MagicCaster::FindTargets(Explosion* apExplosion, Projectile* apProjectile)
{
    if (apExplosion && apProjectile) {
        FindTargets(apProjectile->GetLocation(), apProjectile, NULL, apProjectile->fPower, apExplosion->fOuterRadius, true, true);
    }
}
}   // namespace f4m_140c64a20

// @f4 0x140c686a0
// MagicCaster::FindTargetsInAreaFunctor::FindTargetsInAreaFunctor   magiccaster.cpp:499
namespace f4m_140c686b0 {
class Actor;
class MagicItem;
class MagicTarget;
class NiPoint3;
class Projectile;
class TESBoundObject;
class TESObjectREFR;
class EffectItem
{
public:
    int GetArea() const;
};

namespace MagicSystem {
enum CannotCastReason : int;
}

extern float DAT_14372d328;   // the setting fMagicUnitsPerFoot

class MagicCaster
{
public:
    struct FindTargetsInAreaFunctor
    {
        FindTargetsInAreaFunctor(MagicCaster& arCaster, MagicTarget* apTarget, bool abLoadCast, EffectItem* apEffectItem, EffectItem* apDominantEffect, MagicItem* apSpell,
                                 TESBoundObject* apSource, float afEffectivenessMult, bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster,
                                 const NiPoint3& arExplosionLocation, bool abSkipAreaCheck, Projectile* apProjectile);

        MagicCaster& rCaster;                        // 0x0
        MagicTarget* pTarget;                        // 0x8
        EffectItem* pEffectItem;                     // 0x10
        EffectItem* pDominantEffect;                 // 0x18
        MagicItem* pSpell;                           // 0x20
        TESBoundObject* pSource;                     // 0x28
        Actor* pActorCaster;                         // 0x30
        float fEffectivenessMult;                    // 0x38
        const NiPoint3& rLocation;                   // 0x40
        float fAreaSq;                               // 0x48
        Projectile* pProjectile;                     // 0x50
        unsigned int uiTargetCount;                  // 0x58
        bool bLoadCast;                              // 0x5C
        bool bAdjustOnlyHostileEffectiveness;        // 0x5D
        bool bTargetLocationEffectAppliedToCaster;   // 0x5E
        bool bSkipAreaCheck;                         // 0x5F
        bool bProjectileCollision;                   // 0x60
    };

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
};

// src: PC_PDB_2019 0x140c686b0
MagicCaster::FindTargetsInAreaFunctor::FindTargetsInAreaFunctor(MagicCaster& arCaster, MagicTarget* apTarget, bool abLoadCast, EffectItem* apEffectItem, EffectItem* apDominantEffect,
                                                                MagicItem* apSpell, TESBoundObject* apSource, float afEffectivenessMult, bool abAdjustOnlyHostileEffectiveness,
                                                                bool abTargetLocationEffectAppliedToCaster, const NiPoint3& arExplosionLocation, bool abSkipAreaCheck,
                                                                Projectile* apProjectile)
    : rCaster(arCaster),
      pTarget(apTarget),
      pEffectItem(apEffectItem),
      pDominantEffect(apDominantEffect),
      pSpell(apSpell),
      pSource(apSource),
      fEffectivenessMult(afEffectivenessMult),
      rLocation(arExplosionLocation),
      pProjectile(apProjectile),
      uiTargetCount(0),
      bLoadCast(abLoadCast),
      bAdjustOnlyHostileEffectiveness(abAdjustOnlyHostileEffectiveness),
      bTargetLocationEffectAppliedToCaster(abTargetLocationEffectAppliedToCaster),
      bSkipAreaCheck(abSkipAreaCheck),
      bProjectileCollision(false)
{
    const float unitsPerFoot = DAT_14372d328;
    const float area = apEffectItem->GetArea() * unitsPerFoot;
    fAreaSq = area * area;
    pActorCaster = rCaster.GetCasterAsActor();
}
}   // namespace f4m_140c686b0

// @f4 0x140c68a70
// MagicCaster::PostCreationCallback::PostCreationCallback   magiccaster.cpp:553
namespace f4m_140c68a80 {
class ActiveEffect;
class Actor;
class EffectItem;
class MagicItem;
class MagicTarget;
class NiPoint3;
class Projectile;
class TESObjectREFR;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicCaster
{
public:
    struct PostCreationCallback
    {
        PostCreationCallback(MagicCaster& arCaster, bool abLoadCast, EffectItem* apEffectItem, EffectItem* apDominantEffect, float afEffectivenessMult,
                             bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster, const NiPoint3& arExplosionLocation, Projectile* apProjectile);
        virtual ~PostCreationCallback();
        virtual void ModifyActiveEffect(ActiveEffect* apActiveEffect);

        MagicCaster& rCaster;                        // 0x8
        EffectItem* pEffectItem;                     // 0x10
        EffectItem* pDominantEffect;                 // 0x18
        Actor* pActorCaster;                         // 0x20
        Projectile* pProjectile;                     // 0x28
        float fEffectivenessMult;                    // 0x30
        const NiPoint3& rLocation;                   // 0x38
        bool bLoadCast;                              // 0x40
        bool bAdjustOnlyHostileEffectiveness;        // 0x41
        bool bTargetLocationEffectAppliedToCaster;   // 0x42
        bool bProjectileCollision;                   // 0x43
        bool bDualCasting;                           // 0x44
    };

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
};

// src: PC_PDB_2019 0x140c68a80
MagicCaster::PostCreationCallback::PostCreationCallback(MagicCaster& arCaster, bool abLoadCast, EffectItem* apEffectItem, EffectItem* apDominantEffect, float afEffectivenessMult,
                                                        bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster, const NiPoint3& arExplosionLocation,
                                                        Projectile* apProjectile)
    : rCaster(arCaster),
      pEffectItem(apEffectItem),
      pDominantEffect(apDominantEffect),
      pProjectile(apProjectile),
      fEffectivenessMult(afEffectivenessMult),
      rLocation(arExplosionLocation),
      bLoadCast(abLoadCast),
      bAdjustOnlyHostileEffectiveness(abAdjustOnlyHostileEffectiveness),
      bTargetLocationEffectAppliedToCaster(abTargetLocationEffectAppliedToCaster),
      bProjectileCollision(false),
      bDualCasting(false)
{
    pActorCaster = rCaster.GetCasterAsActor();
}
}   // namespace f4m_140c68a80

// @f4 0x140c68c10
// CastPermanentMagicFunctor::operator()   magiccaster.cpp:2317
namespace f4m_140c68c20 {
namespace BSContainer {
enum ForEachResult { Stop, Continue, SkipChildren };
}

class MagicItem;
class TESBoundObject;
class TESObjectREFR;

namespace MagicUtilities {
struct QuickReleaseParameters
{
    MagicItem* pSpell;                                                    // 0x0
    TESObjectREFR* pTarget;                                               // 0x8
    TESBoundObject* pSource;                                              // 0x10
    void (*pSuccessCallback)(MagicItem&, TESObjectREFR*, unsigned int);   // 0x18
    unsigned int SuccessCallbackPayload;                                  // 0x20
    bool LoadCast;                                                        // 0x24
};
}

class TESObjectREFR
{
public:
    void QuickRelease(const MagicUtilities::QuickReleaseParameters& arParams);
};

class Actor;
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
};

class CastPermanentMagicFunctor
{
public:
    BSContainer::ForEachResult operator()(MagicItem* apItemToCast);
    bool ShouldCast(MagicItem* apItemToCast) const;

    MagicCaster& rCaster;                                                 // 0x0
    TESObjectREFR* pDesiredTarget;                                        // 0x8
    void (*pSuccessCallback)(MagicItem&, TESObjectREFR*, unsigned int);   // 0x10
    unsigned char ucSingleInclusion;                                      // 0x18
    unsigned char ucSingleExclusion;                                      // 0x19
    bool bLoadCast : 1;                                                   // 0x1A
    bool bPerformed : 1;
    bool bSuccess : 1;
};

// src: PC_PDB_2019 0x140c68c20
BSContainer::ForEachResult CastPermanentMagicFunctor::operator()(MagicItem* apItemToCast)
{
    MagicUtilities::QuickReleaseParameters params;
    if (ShouldCast(apItemToCast)) {
        TESObjectREFR* pcasterRef = rCaster.GetCasterObjectReference(NULL);
        if (pcasterRef) {
            params.pSpell = apItemToCast;
            params.pTarget = pDesiredTarget;
            params.pSource = NULL;
            params.SuccessCallbackPayload = 0;
            params.pSuccessCallback = pSuccessCallback;
            params.LoadCast = bLoadCast;
            pcasterRef->QuickRelease(params);
        }
        bPerformed = true;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140c68c20

// @f4 0x140c68c90
// CastPermanentMagicFunctor::ShouldCast   magiccaster.cpp:2335
namespace f4m_140c68ca0 {
// True when the reference passes MagicItem_IsPermanent and its value from virtual slot 103 equals the required value
// (+0x18), or, when no value is required, differs from the excluded one (+0x19). 0xff in either byte means "none"
// (14). Real names unknown.

class Reference140c68ca0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual uint32_t GetKind();   // slot 103
};

bool MagicItem_IsPermanent(Reference140c68ca0* reference);

struct KindFilter140c68ca0
{
    bool Accepts(Reference140c68ca0* reference) const;

    uint32_t GetRequired() const { return required == 0xff ? 14 : required; }
    uint32_t GetExcluded() const { return excluded == 0xff ? 14 : excluded; }

    char unk00[0x18];
    uint8_t required;   // 18
    uint8_t excluded;   // 19
};

bool KindFilter140c68ca0::Accepts(Reference140c68ca0* reference) const
{
    if (reference && MagicItem_IsPermanent(reference)) {
        uint32_t kind = reference->GetKind();
        uint32_t requiredKind = GetRequired();
        uint32_t excludedKind = GetExcluded();
        if (kind == requiredKind || (requiredKind == 14 && kind != excludedKind))
            return true;
    }
    return false;
}
}   // namespace f4m_140c68ca0

// @f4 0x140c68d20
// <lambda_366084acc6495c99f1722559f7704f42>::operator()   aiprocess.h:1380
namespace f4m_140c68d30 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_366084ac_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140c68d30

// @f4 0x140c68d50
// <lambda_63b842c05642de96c43ca4adb3c5bc46>::operator()   aiprocess.h:1395
namespace f4m_140c68d60 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_63b842c0_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140c68d60

// @f4 0x140c68e70
// <lambda_817c531222f5ed3cca7d9d8bf67ada4b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c68e80 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_817c5312_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c68e80

// @f4 0x140c68ef0
// <lambda_f94118290364dd1d043b0b783ef8a666>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c68f00 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f9411829_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c68f00

// @f4 0x140c68f70
// <lambda_a33d9f8c7a07d847871c23cf37cc877b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c68f80 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a33d9f8c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c68f80

// @f4 0x140c69000
// <lambda_cddf3ba02010cd63b0a771986d8f6b2b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c69010 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cddf3ba0_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c69010

// @f4 0x140c69050
// <lambda_cddf3ba02010cd63b0a771986d8f6b2b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c69060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cddf3ba0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c69060

// @f4 0x140c690d0
// <lambda_2d22699f820b90abe8636582c60c38f9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c690e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2d22699f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c690e0

// @f4 0x140c690f0
// <lambda_2d22699f820b90abe8636582c60c38f9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c69100 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_2d22699f(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c69100

// @f4 0x140c69140
// <lambda_88029055a3da63080fc79e34499c26a7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c69150 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_88029055_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c69150

// @f4 0x140c69190
// <lambda_88029055a3da63080fc79e34499c26a7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c691a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_88029055(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c691a0

// @f4 0x140c69250
// <lambda_e2ba4da922c815e8baca20d39da92064>::operator()   aiprocess.h:1441
namespace f4m_140c69260 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_e2ba4da9_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140c69260

// @f4 0x140c69290
// <lambda_4e93d8f73ee1ccddceca7b3baf78ad47>::operator()   aiprocess.h:1453
namespace f4m_140c692a0 {
void BSTArray_Add_2(void* apArg1);

int lambda_4e93d8f7_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140c692a0

// @f4 0x140c692d0
// <lambda_5de3dc32af2e59413faeb6ab3fe3ae99>::operator()   aiprocess.h:1441
namespace f4m_140c692e0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_5de3dc32_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140c692e0

// @f4 0x140c69310
// Find<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,Projectile::FindMatchingProjectileFunctor,BSTArrayHeapAllocator,ProjectileLaunchData>   bstarrayalg.h:197
namespace f4m_140c69320 {
extern "C" bool Projectile_FindMatchingProjectileFunctor_op_call(void* a, void* b, void* c);

struct Cls_140c69320 {
    void** data;
    uint64_t unk08;
    uint32_t count;
};

extern "C" uint32_t Find_f(Cls_140c69320* self, void* key, uint32_t start, void* value)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    for (uint32_t i = start; i < count && idx == 0xFFFFFFFF; ++i) {
        if (Projectile_FindMatchingProjectileFunctor_op_call(value, &self->data[i], key)) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_140c69320

// @f4 0x140c694c0
// BSTArray<NiPointer<TESObjectREFR>,BSScrapArrayAllocator>::ForEach<MagicCaster::FindTargetsInAreaFunctor>   bstarray.h:676
namespace f4m_140c694d0 {
class Item;

class ItemVisitor
{
public:
    uint32_t MagicCaster_FindTargetsInAreaFunctor_op_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->MagicCaster_FindTargetsInAreaFunctor_op_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c694d0

// @f4 0x140c69530
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_6aec5a6bf2d22970d151ad3a3efaefd2> >   bstarray.h:700
namespace f4m_140c69540 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_6aec5a6b_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_2(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_6aec5a6b_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c69540

// @f4 0x140c695a0
// ActiveEffectList::ForEach<<lambda_6aec5a6bf2d22970d151ad3a3efaefd2> >   magictarget.h:69
namespace f4m_140c695b0 {
class TESObjectREFR;

void BSTArray_ForEach_2(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach()
{
    unk18++;
    BSTArray_ForEach_2(this);
    unk18--;
}
}   // namespace f4m_140c695b0

// @f4 0x140c695c0
// MagicTarget::ForEachActiveEffect<<lambda_6aec5a6bf2d22970d151ad3a3efaefd2> >   magictarget.h:260
namespace f4m_140c695d0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_2(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_2(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c695d0

// @f4 0x140c69600
// EffectSetting::ForEachCastingSound<PrepareSoundFunctor>   effectsetting.h:192
namespace f4m_140c69610 {
struct FUN_140c69610_Struct {
    void* unk00;
    void* unk08;
};

extern "C" void EffectSetting_ForEachCastingSound(FUN_140c69610_Struct* self)
{
    int32_t index = 0;
    do {
        void* obj = self->unk00;
        void* arg = self->unk08;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, int32_t, void*);
        Func func = reinterpret_cast<Func>(vtable[0x1C]);
        func(obj, index, arg);
        ++index;
    } while (index <= 4);
}
}   // namespace f4m_140c69610

// @f4 0x140c69640
// EffectSetting::ForEachCastingSound<ReleaseSoundFunctor>   effectsetting.h:192
namespace f4m_140c69650 {
struct SlotEntry
{
    uint64_t value;
};

bool BSSoundHandle_IsValid(SlotEntry* entry);
void BSSoundHandle_Release(SlotEntry* entry, uint8_t flag);

struct SlotTable
{
    uint8_t    unk00[8];
    SlotEntry* entries;
};

struct SlotWalker
{
    SlotTable* table;

    void EffectSetting_ForEachCastingSound_2();
};

void SlotWalker::EffectSetting_ForEachCastingSound_2()
{
    int i = 0;
    do
    {
        SlotTable* t = table;
        SlotEntry* e = t->entries + static_cast<uint32_t>(i);
        if (BSSoundHandle_IsValid(e))
            BSSoundHandle_Release(t->entries + static_cast<uint32_t>(i), 1);
        ++i;
    } while (i <= 4);
}
}   // namespace f4m_140c69650

// @f4 0x140c696b0
// EffectSetting::ForEachCastingSound<StopSoundFunctor>   effectsetting.h:192
namespace f4m_140c696c0 {
uint64_t BSSoundHandle_Stop(uint64_t, uint64_t);

uint64_t EffectSetting_ForEachCastingSound_3(uint64_t arg1)
{
    uint32_t loopValue1 = 0;
    for (;;) {
        const uint64_t value161 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value191 = *reinterpret_cast<const uint64_t*>(value161 + 0x8);
        const uint64_t callResult271 = BSSoundHandle_Stop(value191 + (static_cast<uint64_t>(loopValue1) * 8), value191);
        loopValue1 = (loopValue1 + 1);
        if (static_cast<int32_t>(loopValue1) <= static_cast<int32_t>(4)) {
            continue;
        } else {
            return callResult271;
        }
    }
}
}   // namespace f4m_140c696c0

// @f4 0x140c696f0
// BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >::BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >   bspointerhandlesmartpointer.h:69
namespace f4m_140c69700 {
extern "C" {
    void BSPointerHandleManagerInterface_GetSmartPointer(void* param1, void* param2);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* BSPointerHandleSmartPointer_ctor(TargetObject* self, void* unk_arg1) {
    self->unk_field_0 = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(unk_arg1, self);
    return self;
}
}   // namespace f4m_140c69700

// @f4 0x140c69830
// NiPointer<Projectile>::operator=   nismartpointer.h:143
namespace f4m_140c69840 {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& NiPointer_op_assign(RefPtr* self, RefPtr* source)
{
    RefObject* next = source->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.refCount);
        self->object = next;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->refCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
    return *self;
}
}   // namespace f4m_140c69840

// @f4 0x140c698a0
// PrepareSoundFunctor::operator()   magiccaster.cpp:2159
namespace f4m_140c698b0 {
namespace BSContainer {
enum ForEachResult { Stop, Continue, SkipChildren };
}

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class MagicItem;
class MagicTarget;
class NiNode;
class TESObjectREFR;

namespace MagicSystem {
enum CannotCastReason : int;
enum CastingSource : int;
enum SoundID { ESSID_DRAWSHEATHE_LPM, ESSID_CHARGE, ESSID_READY_LOOP, ESSID_RELEASE, ESSID_CAST_LOOP, ESSID_HIT, ESSID_COUNT };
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
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem*);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool GetIsDualCasting() const;
    virtual void SetDualCasting(bool);
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void LoadGame(BGSLoadFormBuffer*);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void PrepareSound(MagicSystem::SoundID, MagicItem*);   // slot 28
};

class PrepareSoundFunctor
{
public:
    BSContainer::ForEachResult operator()(MagicSystem::SoundID aeID) const;

    MagicCaster& rCaster;   // 0x0
    MagicItem* pSpell;      // 0x8
};

// src: PC_PDB_2019 0x140c698b0
BSContainer::ForEachResult PrepareSoundFunctor::operator()(MagicSystem::SoundID aeID) const
{
    rCaster.PrepareSound(aeID, pSpell);
    return BSContainer::Continue;
}
}   // namespace f4m_140c698b0

// @f4 0x140c698d0
// ReleaseSoundFunctor::operator()   magiccaster.cpp:104
namespace f4m_140c698e0 {
namespace BSContainer {
enum ForEachResult { Stop, Continue, SkipChildren };
}

namespace MagicSystem {
enum SoundID { ESSID_DRAWSHEATHE_LPM, ESSID_CHARGE, ESSID_READY_LOOP, ESSID_RELEASE, ESSID_CAST_LOOP, ESSID_HIT, ESSID_COUNT };
}

class BSSoundHandle
{
public:
    bool IsValid() const;
    bool Release(bool abImmediate);

    unsigned int iSoundID;   // 0x0
    bool bAssumeSuccess;     // 0x4
    unsigned char eState;    // 0x5
};

class MagicCaster
{
public:
    char pad00[0x8];
    BSSoundHandle* hSounds;   // 0x8 (the array's data pointer)
};

class ReleaseSoundFunctor
{
public:
    BSContainer::ForEachResult operator()(MagicSystem::SoundID aeID) const;

    MagicCaster& rCaster;   // 0x0
};

// src: PC_PDB_2019 0x140c698e0
BSContainer::ForEachResult ReleaseSoundFunctor::operator()(MagicSystem::SoundID aeID) const
{
    MagicCaster& caster = rCaster;
    if (caster.hSounds[static_cast<uint32_t>(aeID)].IsValid()) {
        caster.hSounds[static_cast<uint32_t>(aeID)].Release(true);
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140c698e0

// @f4 0x140c69920
// StopSoundFunctor::operator()   magiccaster.cpp:2210
namespace f4m_140c69930 {
namespace BSContainer {
enum ForEachResult { Stop, Continue, SkipChildren };
}

namespace MagicSystem {
enum SoundID { ESSID_DRAWSHEATHE_LPM, ESSID_CHARGE, ESSID_READY_LOOP, ESSID_RELEASE, ESSID_CAST_LOOP, ESSID_HIT, ESSID_COUNT };
}

class BSSoundHandle
{
public:
    bool Stop();

    unsigned int iSoundID;   // 0x0
    bool bAssumeSuccess;     // 0x4
    unsigned char eState;    // 0x5
};

class MagicCaster
{
public:
    char pad00[0x8];
    BSSoundHandle* hSounds;   // 0x8 (the array's data pointer)
};

class StopSoundFunctor
{
public:
    BSContainer::ForEachResult operator()(MagicSystem::SoundID aeID) const;

    MagicCaster& rCaster;   // 0x0
};

// src: PC_PDB_2019 0x140c69930
BSContainer::ForEachResult StopSoundFunctor::operator()(MagicSystem::SoundID aeID) const
{
    rCaster.hSounds[static_cast<uint32_t>(aeID)].Stop();
    return BSContainer::Continue;
}
}   // namespace f4m_140c69930

// @f4 0x140c69950
// ActorTargetCheck::`scalar deleting destructor'
namespace f4m_140c69960 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGetActorsFilter@ProcessLists@@)
class ProcessLists {
public:
    class GetActorsFilter {
    public:
        virtual ~GetActorsFilter() {}
    };
};

// src: RTTI (.?AVActorTargetCheck@@)
class ActorTargetCheck : public ProcessLists::GetActorsFilter {
public:
    virtual ~ActorTargetCheck() {}
};

// src: RTTI (slot 0 of ActorTargetCheck's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorTargetCheck* object, unsigned int flags)
{
    object->ActorTargetCheck::~ActorTargetCheck();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c69960

// @f4 0x140c699a0
// ProcessLists::GetActorsFilter::`scalar deleting destructor'
namespace f4m_140c699b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGetActorsFilter@ProcessLists@@)
class ProcessLists {
public:
    class GetActorsFilter {
    public:
        virtual ~GetActorsFilter() {}
    };
};

// src: RTTI (slot 0 of ProcessLists::GetActorsFilter's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ProcessLists::GetActorsFilter* object, unsigned int flags)
{
    object->ProcessLists::GetActorsFilter::~GetActorsFilter();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c699b0

// @f4 0x140c699f0
// MagicCaster::`scalar deleting destructor'
namespace f4m_140c69a00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MagicCaster;

void MagicCaster_dtor(MagicCaster* object);  // MagicCaster's destructor

// src: RTTI (slot 0 of MagicCaster's vtable, .?AVMagicCaster@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MagicCaster* object, unsigned int flags)
{
    MagicCaster_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c69a00

// @f4 0x140c69a50
// MagicCaster::PostCreationCallback::`scalar deleting destructor'
namespace f4m_140c69a60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MagicTarget_IPostCreationModification_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MagicCaster_PostCreationCallback_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MagicTarget_IPostCreationModification_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c69a60

// @f4 0x140c69b20
// bhkCharacterController::GetCollisionGroup   bhkcharactercontroller.h:565
namespace f4m_140c69b30 {
class CFilter
{
public:
    CFilter();

    unsigned int GetGroup() const { return uiFilter >> 16; }

    unsigned int uiFilter;   // 0x0
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController : public bhkNPCollisionObject
{
public:
    unsigned int GetCollisionGroup() const;
};

// The group is the upper half of the filter.
// src: PC_PDB_2019 0x140c69b30
unsigned int bhkCharacterController::GetCollisionGroup() const
{
    return GetCollisionFilterInfo().GetGroup();
}
}   // namespace f4m_140c69b30

// @f4 0x140c69b70
// BSPointerHandleManagerInterface<Projectile,HandleManager>::GetSmartPointer   bspointerhandlemanager.h:460
namespace f4m_140c69b80 {
// src: PC_PDB_2019 0x140c69b80
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};

class TESForm
{
public:
	virtual void Unk_00();
	char pad08[0x18];	// 0x08
};

// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

// Owns the slot table BSPointerHandleManager_HandleEntries; the lookup is done in the interface below.
class HandleManager
{
};

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer_140c69b80(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer_140c69b80(Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &BSPointerHandleManager_HandleEntries[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<TESObjectREFR*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace f4m_140c69b80

// @f4 0x140c69cc0
// ActorTargetCheck::IsValid   magiccaster.cpp:1950
namespace f4m_140c69cd0 {
class NiAVObject;
class NiPoint3;
class Actor
{
public:
    // TESObjectREFR::Get3D, slot 140.
    NiAVObject* Get3D() { return (*reinterpret_cast<NiAVObject* (***)(Actor*)>(this))[140](this); }
    bool GetGhost() const;
};

class MagicCaster
{
public:
    static bool RunExplosionLOSPick(const NiPoint3& arLocation, Actor* apTarget);
};

class ActorTargetCheck
{
public:
    virtual ~ActorTargetCheck();
    virtual bool IsValid(Actor* apActor);

    const NiPoint3& rExplosionLocation;   // 0x8
    Actor* pCaster;                       // 0x10
    bool bIgnoreLOS;                      // 0x18
};

// src: PC_PDB_2019 0x140c69cd0
bool ActorTargetCheck::IsValid(Actor* apActor)
{
    if (apActor && apActor->Get3D() && !apActor->GetGhost() && apActor != pCaster) {
        if (!bIgnoreLOS && !MagicCaster::RunExplosionLOSPick(rExplosionLocation, apActor)) {
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140c69cd0

// @f4 0x140c69ec0
// BSTArray<BSSoundHandle,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140c69ed0 {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void op_delete_array(void* ptr);
}

struct SoundHandle_140c69ed0 {
    SoundHandle_140c69ed0() : soundID(0xffffffffu), assumeSuccess(false), state(0) {}
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

struct Arr_140c69ed0 : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t startIndex, uint32_t count) {
        SoundHandle_140c69ed0* p = static_cast<SoundHandle_140c69ed0*>(data) + startIndex;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) SoundHandle_140c69ed0();
            ++p;
        }
    }
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x140c69ed0
bool Arr_140c69ed0::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(SoundHandle_140c69ed0));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(SoundHandle_140c69ed0));
        }
        if (ok) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_140c69ed0

// @f4 0x142a96a40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a96a50 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a96a50

// @f4 0x142a96a60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a96a70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a96a70

// @f4 0x142a96a80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a96a90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a96a90

// @f4 0x142a96af0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a96b00 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a96b00

// @f4 0x142a96bf0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a96c00 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a96c00

// @f4 0x142a96c10
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a96c20 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a96c20

// @f4 0x142a96c30
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a96c40 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a96c40

// @f4 0x142a96c50
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a96c60 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a96c60

// @f4 0x142a96c70
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a96c80 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6a534;
extern float DAT_145a6a538;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6a534 = fBS2HkScaleSC_f;
	DAT_145a6a538 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a96c80

// @f4 0x142a96ca0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a96cb0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6a524;
extern float DAT_145a6a528;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6a524 = fHk2BSScaleSC;
	DAT_145a6a528 = fHk2BSScaleSC;
}
}   // namespace f4m_142a96cb0

// @f4 0x142bd5460
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd5470 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd5470
