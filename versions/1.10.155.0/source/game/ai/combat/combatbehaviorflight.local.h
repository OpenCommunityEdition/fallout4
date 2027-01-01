#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatpath.h"
#include "shared/misc/handlemanager.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatPath;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSPointerHandleManagerInterface;
template <class T> class BSPointerHandleSmartPointer;
template <int T, int U> class BSUntypedPointerHandle;

class CombatBehaviorTreeFlight : public CombatBehaviorTree {
public:
    CombatBehaviorTreeFlight();
    virtual void Initialize();
};

class DiveBombPathController : public CombatPathController {
public:
    DiveBombPathController(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget);
    DiveBombPathController();
    virtual void Update(CombatPath * apPath);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("DiveBombPathController");
        return uiclassType;
    }
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x18
};

struct FindLandingAvoidActorsFunctor {
    FindLandingAvoidActorsFunctor();
    bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    BSTSmallArray<Actor *, 128> Array;  // 0x0
};

struct FindPerchFunctor {
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    BSScrapArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > > PerchArray;  // 0x0
};
