#pragma once
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatevent.h"

class Actor;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

class AcquirePartnerLock : public CombatAutoSwapSpinlocks {
public:
    AcquirePartnerLock(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahPartner, bool abLock);
    bool Lock();
    void Clear();
    bool QValid() const;
    Actor & QActor() const;
    Actor & QPartner() const;
protected:
    CombatHandlePtr<Actor> spActor;  // 0x10
    CombatHandlePtr<Actor> spPartner;  // 0x20
};
