#pragma once
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatblackboard.h"

class AITimer;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorAction;
class CombatBehaviorBranch;
class CombatBehaviorContextBase;
class CombatBehaviorThread;
template <class T, class U> class CombatBehaviorStaticBlackboardBase;
template <class T, class U> class CombatStaticBlackboardMember;

template <class T, class U>
class CombatBehaviorContextChild : public U {
public:
    T * GetContext() const;
};

template <class T>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<T, CombatBehaviorAction> {
};

template <class T>
class CombatBehaviorContextBranch : public CombatBehaviorContextChild<T, CombatBehaviorBranch> {
};

class CombatBehaviorContextBase : public CombatBehaviorAccessors {
};

template <class T>
class CombatBehaviorContext : public CombatBehaviorStaticBlackboard<T, CombatBehaviorContextBase> {
public:
    template <class U>
    struct Member {
        typedef CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase>, AITimer> Type;
    };
    void Enter();
    void Update();
    void Exit();
    void Abort();
    void Fail();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    static T * GetClass(CombatBehaviorThread * apThread);
    static T * GetContext();
    static unsigned int GetObjectExtraSize();
};
