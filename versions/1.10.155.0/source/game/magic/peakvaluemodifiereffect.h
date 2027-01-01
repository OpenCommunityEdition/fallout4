#pragma once
#include "bssystem/bstsmartpointer.h"
#include "game/magic/valuemodifiereffect.h"

class ActiveEffect;
class Actor;
class BGSKeyword;
class BGSLoadFormBuffer;
class EffectItem;
class MagicItem;
class MagicTarget;
class PeakValueModifierEffect;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class PeakValueModifierEffect : public ValueModifierEffect {
public:
    PeakValueModifierEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect);
    virtual ~PeakValueModifierEffect();
    virtual void ClearTargetImpl();
    static ActiveEffect *Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect);
    virtual void OnAdd(MagicTarget *apOriginalTarget);
    virtual void OnRemove();
    virtual void FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual int Compare(ActiveEffect *apCompare);
    bool IsPeakValue() const { return IsFlagSet(IS_PEAK_LIST_HEAD | IS_PEAK_OVERRIDE); }
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);
    BGSKeyword *GetKeyword();
    bool HasMatchingKeyword(PeakValueModifierEffect *apOtherEffect);
    bool IsPeakValueMatch(PeakValueModifierEffect *apEffect);
    void FindListPosition();
    PeakValueModifierEffect *GetNext() const { return static_cast<PeakValueModifierEffect *>(spNext.GetPtr()); }
private:
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spNext;
};
