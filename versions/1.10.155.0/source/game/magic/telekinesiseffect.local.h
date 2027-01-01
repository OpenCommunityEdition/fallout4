#pragma once
#include "bscore/bscoretypes.h"
#include "bsmain/bspointerhandle.h"
#include "game/magic/activeeffect.h"

class Actor;
class EffectItem;
class MagicCaster;
class MagicItem;
class TESObjectREFR;
class TelekinesisEffect;
class hknpBSMouseSpringAction;
template <class T> class hkRefPtr;
template <int T, int U> class BSUntypedPointerHandle;

class TelekinesisEffect : public ActiveEffect {
public:
    enum State {
        DRAW,
        HOLD,
    };
    class CheckRigidBodyFunctor {
    public:
        CheckRigidBodyFunctor();
        BSContainer::ForEachResult operator()(const hkRefPtr<hknpBSMouseSpringAction> &arSpringAction);
        bool QFoundRigidBody() const;
    private:
        bool bFoundRigidBody;
    };
    class RemoveSpringFunctor {
    public:
        RemoveSpringFunctor(TelekinesisEffect &arEffect);
        BSContainer::ForEachResult operator()(const hkRefPtr<hknpBSMouseSpringAction> &arSpringAction) const;
    private:
        TelekinesisEffect::RemoveSpringFunctor & operator=(const TelekinesisEffect::RemoveSpringFunctor &);
        TelekinesisEffect &rEffect;
    };
    TelekinesisEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect);
    static ActiveEffect *Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect);
    static bool CheckCastFunction(MagicCaster *, MagicItem *, EffectItem *, unsigned int &);
protected:
    virtual void Start();
    virtual void Update(float afSecondsElapsed);
    virtual void Finish();
    bool CreateSpring();
    void RemoveSpring();
    void AdjustMoveVelocity(float afSecondsElapsed);
    static const char *GetNoRecastString();
private:
    float fMoveVelocity;
    float fThrowVelocity;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRef;
    TelekinesisEffect::State eState;
    bool bThrow;
    bool bFirstUpdate;
};
