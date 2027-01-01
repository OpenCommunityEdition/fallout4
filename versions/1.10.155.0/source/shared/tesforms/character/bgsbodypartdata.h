#pragma once
#include "bsmain/iomanagerdef.h"
#include "shared/formcomponents/bgspreloadable.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"

class ActorValueInfo;
class BGSBodyPart;
class BGSBodyPartData;
class BGSEquipSlot;
class QueuedFile;
class TBO_InstanceData;
class TESFile;
template <class T> class BSAutoQueuedResourceCollection;
namespace AnimationSystemUtils { class TESModelAndAnimationHandles; }

class BGSBodyPartData : public TESForm, public TESModel, public BGSPreloadable {
public:
    BGSBodyPartData();
    virtual ~BGSBodyPartData();
    virtual void ClearData();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    void ClearParts();
    BGSBodyPart *GetBodyPart(const BGSEquipSlot *aType) const;
    BGSBodyPart *GetBodyPart(const ActorValueInfo *aType) const;
    BGSBodyPart *GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aType) const;
    void AddBodyPart(BGSBodyPart *apPart);
    const BGSBodyPartDefs::HitReactionData &QDefaultHitReactionData() const { return DefaultHitReactionData; }
    void TestHavokLayer();
    static void GenerateDefaultBodyPartData();
private:
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &, IO_TASK_PRIORITY,
                                 QueuedFile *, const TBO_InstanceData *);
public:
    // Calls arFunctor(part) until it returns false.
    template <class Functor>
    void ForEachPart(const Functor &arFunctor) {
        bool bcontinue = true;
        for (unsigned int i = 0; i < 26 && bcontinue; ++i) {
            if (pPartArray[i])
                bcontinue = arFunctor(*pPartArray[i]);
        }
    }

    template <class Functor>
    void ForEachPart(const ActorValueInfo &arCondition, const Functor &arVisitor) {
        for (unsigned int i = 0; i < 26; ++i) {
            if (pPartArray[i] && pPartArray[i]->QActorValue() == &arCondition)
                arVisitor(pPartArray[i]);
        }
    }
public:
    static BGSBodyPartData *pDefaultBodyPartData;
    static BGSBodyPartData *pPlayerBodyPartData;
protected:
    BGSBodyPart *pPartArray[26];
    BGSBodyPartDefs::HitReactionData DefaultHitReactionData;
};
