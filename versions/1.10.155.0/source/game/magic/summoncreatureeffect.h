#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/magic/activeeffect.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;
class EffectItem;
class MagicItem;
class SummonPlacementEffect;
template <int T, int U> class BSUntypedPointerHandle;

class SummonCreatureEffect : public ActiveEffect {
public:
    SummonCreatureEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual ~SummonCreatureEffect();
    virtual void ClearTargetImpl();
    static ActiveEffect * Instantiate(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    virtual void Start();
    virtual void Finish();
    virtual void Update(float);
    void DoSummon();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QSummonedCreature() const;
    bool GetBestSummonLocation(Actor * apOwnerActor, NiPoint3 & arReturnLocation);
    static float computeDesirability(Actor * summoner, const NiPoint3 & aLocation);

    virtual void SetLocation(const NiPoint3 & arLocation) {
        AppearLocation.x = arLocation.x;
        AppearLocation.y = arLocation.y;
        AppearLocation.z = arLocation.z;
    }

    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void HandleEvent(const BSFixedString & arEvent);
private:
    NiPoint3 AppearLocation;  // 0x98
    NiPoint3 AppearRotation;  // 0xa4
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSummonedCreature;  // 0xb0
    NiPointer<SummonPlacementEffect> spSummonVisual;  // 0xb8
    bool bPlacement;  // 0xc0
    bool bSummonStarted;  // 0xc1
    bool bSummonVisualPlaced;  // 0xc2
};
