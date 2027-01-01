#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "game/magic/activeeffect.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class EffectItem;
class Hazard;
class MagicItem;
class QuestTargetArray;
class TESObjectREFR;
class TESQuest;
class TESQuestTarget;
struct ClosestQuestTarget;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;
namespace ActiveEffectFactory { struct CheckTargetArgs; }

struct ClosestQuestTarget {
    ClosestQuestTarget();
    ClosestQuestTarget & operator=(const ClosestQuestTarget &);
    bool operator==(const ClosestQuestTarget &) const;
    TESQuest * pQuest;  // 0x0
    TESQuestTarget * pTarget;  // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTrackingRef;  // 0x10
};

namespace `anonymous-namespace' {

class FindNearestObjectiveFunctor {
public:
    FindNearestObjectiveFunctor();
    TESQuestTarget * QClosestQuestTarget() const;
    TESQuest * QClosestQuest() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QClosestTrackingRef() const;
    BSContainer::ForEachResult operator()(TESQuest * const &, QuestTargetArray *);
private:
    TESQuest * pClosestQuest;  // 0x0
    TESQuestTarget * pClosestQuestTarget;  // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hClosestTrackingRef;  // 0x10
    float fClosestDistance;  // 0x14
};

}  // namespace `anonymous-namespace'

class GuideEffect : public ActiveEffect {
public:
    GuideEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    static bool CheckTarget(ActiveEffectFactory::CheckTargetArgs & arArgs);
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    virtual void Start();
    virtual void Update(float);
    virtual void Finish();
private:
    bool CreateGuide(TESObjectREFR * apTarget);
    ClosestQuestTarget closestTarget;  // 0x98
    BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> hazardsA;  // 0xb0
};
