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
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    void ClearParts();
    BGSBodyPart * GetBodyPart(const BGSEquipSlot * aType) const;
    BGSBodyPart * GetBodyPart(const ActorValueInfo * aType) const;
    BGSBodyPart * GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aType) const;
    void AddBodyPart(BGSBodyPart * apPart);
    const BGSBodyPartDefs::HitReactionData & QDefaultHitReactionData() const;
    void TestHavokLayer();
    static void GenerateDefaultBodyPartData();
private:
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &, IO_TASK_PRIORITY, QueuedFile *, const TBO_InstanceData *);
public:
    static BGSBodyPartData * pDefaultBodyPartData;
    static BGSBodyPartData * pPlayerBodyPartData;
protected:
    BGSBodyPart * pPartArray[26];  // 0x58
    BGSBodyPartDefs::HitReactionData DefaultHitReactionData;  // 0x128
};
