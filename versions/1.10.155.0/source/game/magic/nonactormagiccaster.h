#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "shared/extradata/extradataobjects.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class MagicItem;
class NiNode;
class TESObjectREFR;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSJobs { class JobList; }

class NonActorMagicCaster : public ExtraMagicCaster {
public:
    class Manager : public BSTSingletonSDM<NonActorMagicCaster::Manager, BSTSingletonSDMOpStaticBuffer> {
    public:
        Manager();
        ~Manager() {}
        void Add(TESObjectREFR *apCaster);
        void Remove(TESObjectREFR *apCaster);
        void Update(float aDelta, BSJobs::JobList *apJobList);
    protected:
        static NonActorMagicCaster::Manager *pInstance;
        BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> listData;
    };
    NonActorMagicCaster(TESObjectREFR *apCasterObject) : pCasterObject(apCasterObject) {}
    NonActorMagicCaster() : pCasterObject(nullptr) {}
    virtual ~NonActorMagicCaster();
    virtual void CastSpellImmediate(MagicItem *apSpell, bool abLoadCast, TESObjectREFR *apDesiredTarget, float afEffectivenessMult,
                                    bool abAdjustOnlyHostileEffectiveness, float afMagnitudeOverride, Actor *apBlameActor);
    virtual Actor *GetCasterAsActor() const;
    virtual TESObjectREFR *GetCasterObjectReference(Actor **) const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual NiNode *GetMagicNode();
protected:
    virtual TESObjectREFR *GetCasterStatsObject() const;
    virtual void FinishCastImpl();
private:
    TESObjectREFR *pCasterObject;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hBlameActor;
};
