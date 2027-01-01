#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSTArrayHeapAllocator;
class CombatController;
class CombatRange;
class CombatSuppressiveFireBehavior;
class CombatSuppressiveFireRequest;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
template <class T> class CombatFlagsT;
template <int T, int U> class BSUntypedPointerHandle;

class CombatSuppressiveFireBehavior : public CombatSharedObject {
public:
    enum TYPE {
        NONE,
        ADVANCE,
        FLANK,
        FALLBACK,
        TAKE_COVER,
        TYPE_COUNT,
    };
    enum FLAGS {
        IMMEDIATE = 1,
        ORDERED,
        REQUESTED = 4,
        STARTED = 8,
        SUPPRESSING = 16,
        START = 0x20000000,
        CONTINUE = 0x40000000,
        CHECK_AVAILABLE = -2147483648,
    };
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    CombatSuppressiveFireBehavior(Actor * apSuppressor, Actor * apRequester, const NiPoint3 & arThreatLocation, CombatSuppressiveFireBehavior::TYPE aeType, CombatFlagsT<int> aFlags);
    CombatSuppressiveFireBehavior() : Flags(0) {}
    virtual ~CombatSuppressiveFireBehavior();
    bool QValid() const { return hSuppressor && GetRefCount() >= (QSelfSuppression() ? 1u : 2u); }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QSuppressor() const { return hSuppressor; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QRequester() const { return hRequester; }
    unsigned int QRequesterCount() const { return m_uiRefCount - (hSuppressor != hRequester); }
    const NiPoint3 & QThreatLocation() const { return ThreatLocation; }
    void ClearSuppressor();
    bool CheckReady() const;
    void StartedSuppression();
    bool QUseDialogue() const { return hSuppressor != hRequester; }
    bool QSelfSuppression() const { return hSuppressor == hRequester; }
    CombatSuppressiveFireBehavior::TYPE QType() const { return eType; }
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatSuppressiveFireBehavior");
        return uiclassType;
    }
protected:
    NiPoint3 ThreatLocation;  // 0x10
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSuppressor;  // 0x1c
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hRequester;  // 0x20
    AITimer WaitTimer;  // 0x24
    CombatSuppressiveFireBehavior::TYPE eType;  // 0x2c
    CombatFlagsT<int> Flags;  // 0x30
};

class CombatSuppressiveFireRequest : public CombatEventT<CombatSuppressiveFireRequest> {
public:
    enum FLAGS {
    };
    typedef BSTTuple<float, CombatController *> SuppressorData;
    CombatSuppressiveFireRequest(Actor & arActor, const NiPoint3 & arThreatLocation, const NiPoint3 & arDestination, CombatFlagsT<int> aFlags);
    Actor * QRequester() const { return pActor; }
    const NiPoint3 & QRequesterLocation() const { return ActorLocation; }
    const NiPoint3 & QThreatLocation() const { return ThreatLocation; }
    float CalculateSuppressorScore(Actor * apSuppressor, const NiPoint3 & arTargetLocation) const;

    void AddSuppressor(float afScore, CombatController *apSuppressorCombatController) {
        if (afScore > 0.0f)
            SuppressorArray.Add(afScore, apSuppressorCombatController);
    }

    const NiPointer<CombatSuppressiveFireBehavior> & QSuppressiveFireBehavior() const { return spBehavior; }
    const NiPointer<CombatSuppressiveFireBehavior> & CreateSuppressiveFireBehavior(Actor * apSuppressor);
    void SetSuppressiveFireBehavior(CombatSuppressiveFireBehavior *apBehavior) { spBehavior = apBehavior; }
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
protected:
    BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator> & QSuppressorArray() { return SuppressorArray; }
    BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator> SuppressorArray;  // 0x0
    Actor * pActor;  // 0x18
    NiPoint3 ActorLocation;  // 0x20
    NiPoint3 ThreatLocation;  // 0x2c
    float fActorThreatAngle;  // 0x38
    NiPointer<CombatSuppressiveFireBehavior> spBehavior;  // 0x40
    CombatSuppressiveFireBehavior::TYPE eType;  // 0x48
    CombatFlagsT<int> Flags;  // 0x4c
};

class CombatTacticalUtilities {
public:
    enum FIND_PARTNER_FLAGS {
        MOVEMENT = 1,
        TARGET_OBSTRUCTED,
        RANGED = 4,
        MELEE = 8,
    };
    static bool IsSuppressing(Actor * apActor);
    static bool CanRequestSuppressiveFire(Actor * apActor);
    static bool CheckSuppressiveFireAvailable(CombatSuppressiveFireRequest & arRequest);
    static CombatSuppressiveFireBehavior * RequestSuppressiveFireBehavior(CombatSuppressiveFireRequest & arRequest);
    static TESObjectREFR * FindAlternateTarget(Actor & arActor, Actor & arTarget, const CombatRange & arRange);
    static bool CheckAlternateTarget(Actor & arActor, Actor & arTarget, TESObjectREFR & arAlternateTarget, const CombatRange & arRange);
    static bool FindPartner(Actor & arActor, float afDistance, CombatFlagsT<int> aFlags, BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> & arPartnerArray);
protected:
    static float CalculateAlternateTargetDPS(Actor & arActor, Actor & arTarget, TESObjectREFR & arAlternateTarget, const CombatRange & arRange);
    static bool CheckPartner(Actor & arActor, Actor & arPartner, CombatFlagsT<int> aFlags);
    static bool CheckPartnerMovement(Actor & arActor, Actor & arPartner);
    static CombatSuppressiveFireBehavior * FindSuppressor(CombatSuppressiveFireRequest & arRequest);
};
