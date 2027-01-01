#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/ai/detection/detectionlistener.h"
#include "game/magic/activeeffect.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class DetectionListener;
class DisguiseEffect;
class EffectItem;
class MagicItem;
template <int T, int U> class BSUntypedPointerHandle;
namespace ActiveEffectFactory { struct CheckTargetArgs; }

class DisguiseEffect : public ActiveEffect {
public:
    class DetectionChecker : public DetectionCollector {
    public:
        DetectionChecker(DisguiseEffect * apEffect);
        virtual void DetectionFinished();
        void InvalidateStoredEffect();
    private:
        DisguiseEffect * pDisguiseEffect;  // 0x30
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hEffectTarget;  // 0x38
    };
    class InitiatePlayerDetectionFunctor {
    public:
        InitiatePlayerDetectionFunctor(DetectionListener * apListener);
        bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    private:
        DetectionListener * pListener;  // 0x0
    };
    enum State {
        DES_INITIATE,
        DES_WAITING,
        DES_NORMAL,
        DES_FAIL,
    };
    DisguiseEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void InitiateDetectionCheck();
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static bool CheckTarget(ActiveEffectFactory::CheckTargetArgs & arArgs);
protected:
    virtual void Start();
    virtual void Finish();
private:
    DisguiseEffect::State eState;  // 0x98
};
