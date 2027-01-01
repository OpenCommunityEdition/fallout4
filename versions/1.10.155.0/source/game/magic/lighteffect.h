#pragma once
#include "bscore/bscoretypes.h"
#include "game/magic/activeeffect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class BGSLoadFormBuffer;
class EffectItem;
class LightEffect;
class MagicItem;
class MagicTarget;
class NiLight;
class NiNode;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class LightEffect : public ActiveEffect {
public:
    struct AttachBestLightVisitor {
        AttachBestLightVisitor(MagicTarget *apTarget) : pTarget(apTarget), pBestThusFar(nullptr) {}
        BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &arspEffect);
        MagicTarget *pTarget;
        LightEffect *pBestThusFar;
    };
    LightEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect);
    static ActiveEffect *Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect);
    virtual void SwitchAttachedRoot(NiNode *, NiNode *);
protected:
    virtual void Update(float);
    virtual void Start();
    virtual void Finish();
    void AttachLight();
    void DetachLight();
    static void AttachBestLightEffect(MagicTarget *apTarget);
    virtual void FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
private:
    static int iLightCount;
    NiPointer<NiLight> spPointLight;
};
