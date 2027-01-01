#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#ifdef BETAVERSION
class CombatDebugText;
#endif

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatController;
class CombatTarget;
class CombatTargetSelectorData;
class CombatUnreachableTargetAddedEvent;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

class CombatTargetSelector : public CombatObject {
public:
    enum PRIORITY {
        NONE,
        LOW,
        MEDIUM,
        HIGH,
        PRIORITY_COUNT,
    };
    enum FLAGS {
        ACTIVE = 1,
        DISABLED,
    };
    virtual void Update();
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > SelectTarget() = 0;
    virtual void ClearCombatController() { pCombatController = 0; }
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
    virtual void DisplayDebugTextInternal(const CombatDebugText & arDebugText) const;
#endif
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    CombatTargetSelector(CombatController * apCombatController, CombatTargetSelector::PRIORITY aePriority);
    CombatTargetSelector() : Flags(0) {}
    virtual ~CombatTargetSelector();
    void Start() { Update(); }
    unsigned int QPriority() const { return ePriority; }
    bool QActive() const { return (Flags.QFlags() & 1) != 0; }
    void Enable() { SetFlag(DISABLED, false); }
    void Disable() { SetFlag(DISABLED, true); }
    bool QEnabled() const { return !QFlag(DISABLED); }
    void SetCombatController(CombatController * apCombatController) { pCombatController = apCombatController; }
    static bool IsValidTarget(Actor * apAttacker, Actor * apTarget);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatTargetSelector");
        return uiclassType;
    }
protected:
    CombatController * pCombatController;  // 0x10
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x18
    CombatTargetSelector::PRIORITY ePriority;  // 0x1c
    CombatFlagsT<int> Flags;  // 0x20
};

class CombatTargetSelectorStandard : public CombatTargetSelector {
protected:
    virtual float CalculateTargetScore(Actor * apAttacker, const CombatTarget * apCombatTarget, const CombatTargetSelectorData & arData) const;
public:
    CombatTargetSelectorStandard(CombatController * apCombatController, CombatTargetSelector::PRIORITY aePriority);
    CombatTargetSelectorStandard() {}
    virtual ~CombatTargetSelectorStandard();
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > SelectTarget();
    virtual void ClearCombatController();
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
    void DisplayTargetScores(const CombatDebugText &arDebugText) const;
#endif
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatTargetSelectorStandard");
        return uiclassType;
    }
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > FindBestTarget() const;
    bool CheckAcquiringTargetDetection(Actor & arAttacker) const;
    void ProcessEvent(const CombatUnreachableTargetAddedEvent & arEvent);
    AITimer UpdateTimer;  // 0x28
};

class CombatTargetSelectorPreferred : public CombatTargetSelectorStandard {
public:
    CombatTargetSelectorPreferred(CombatController * apCombatController, Actor * apPreferredTarget, CombatTargetSelector::PRIORITY aePriority);
    CombatTargetSelectorPreferred() {}
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
#endif
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatTargetSelectorPreferred");
        return uiclassType;
    }
protected:
    virtual float CalculateTargetScore(Actor * apAttacker, const CombatTarget * apCombatTarget, const CombatTargetSelectorData & arData) const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPreferredTarget;  // 0x30
};

class CombatTargetSelectorFixed : public CombatTargetSelector {
public:
    CombatTargetSelectorFixed(CombatController * apCombatController, Actor * apTarget, CombatTargetSelector::PRIORITY aePriority);
    CombatTargetSelectorFixed() {}
    virtual void Update();
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > SelectTarget();
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
#endif
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatTargetSelectorFixed");
        return uiclassType;
    }
};

class CombatTargetSelectorRandom : public CombatTargetSelector {
public:
    CombatTargetSelectorRandom(CombatController * apCombatController, CombatTargetSelector::PRIORITY aePriority, float aChance, float aInterval);
    CombatTargetSelectorRandom() : Chance(0.1f), Interval(0.5f) {}
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > SelectTarget();
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText & arDebugText) const;
#endif
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatTargetSelectorRandom");
        return uiclassType;
    }
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > PickRandomTarget() const;
    AITimer UpdateTimer;  // 0x28
    float Chance;  // 0x30
    float Interval;  // 0x34
};
