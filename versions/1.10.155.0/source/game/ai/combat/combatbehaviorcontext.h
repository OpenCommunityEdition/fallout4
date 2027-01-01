#pragma once
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatblackboard.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

// A behavior in the part of the tree below a context of class T.
template <class T, class U>
class CombatBehaviorContextChild : public U {
public:
    T *GetContext() const;
};

template <class T>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<T, CombatBehaviorAction> {};

template <class T>
class CombatBehaviorContextBranch : public CombatBehaviorContextChild<T, CombatBehaviorBranch> {};

class CombatBehaviorContextBase : public CombatBehaviorAccessors {};

// What the behaviors of a part of the tree share. T is the class that derives from this one.
template <class T>
class CombatBehaviorContext : public CombatBehaviorStaticBlackboard<T, CombatBehaviorContextBase> {
public:
    template <class U>
    struct Member {
        typedef CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase>, U> Type;
    };

    void Enter() {}
    void Update() {}
    void Exit() {}
    void Abort();
    void Fail();
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);

    static T *GetClass(CombatBehaviorThread *apThread);
    static T *GetContext();
    static unsigned int GetObjectExtraSize();
};

#include "game/ai/combat/combatbehaviorcontext.inl"
