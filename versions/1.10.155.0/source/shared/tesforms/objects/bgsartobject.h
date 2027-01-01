#pragma once
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSArtObject;
class BGSArtObjectCloneTask;
class NiNode;
class TESFile;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T> class EntryDB; }

class BGSArtObject : public TESBoundObject, public BGSKeywordForm, public BGSModelMaterialSwap {
public:
    enum ArtType {
        AT_MAGIC_CASTING_ART,
        AT_MAGIC_HIT_EFFECT,
        AT_MAGIC_ENCHANT_EFFECT,
        AT_COUNT,
    };
    struct Data {
        BGSArtObject::ArtType eArtType;
    };
    BGSArtObject();
    virtual ~BGSArtObject();
    BGSArtObject::ArtType QArtType() const;
    void SetArtType(BGSArtObject::ArtType);
    virtual bool Load(TESFile *apFile);
private:
    BGSArtObject::Data data;
};

class BGSArtObjectCloneTask : public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1> {
public:
    enum Flags {
        DONT_USE_BASE = 1,
    };
private:
    BGSArtObjectCloneTask(const BGSArtObjectCloneTask &apArtObject);
public:
    BGSArtObjectCloneTask(BGSArtObject *apArtObject);
    virtual ~BGSArtObjectCloneTask();
    const NiPointer<NiNode> &QClone() const { return spClone; }
    bool PollAvailableState() const;
    bool IsFlagSet(BGSArtObjectCloneTask::Flags) const;
    void SetFlag(BGSArtObjectCloneTask::Flags aeFlag, bool abValue) {
        if (abValue)
            uiFlags |= aeFlag;
        else
            uiFlags &= ~aeFlag;
    }
    static void Create(NiPointer<BGSArtObjectCloneTask> &arspCloneTask, BGSArtObject *apArtObject);
protected:
    virtual void DoRequestHandles();
    virtual void DoOnCollectionFinished();
    virtual bool Process();
private:
    const BGSArtObjectCloneTask &operator=(const BGSArtObjectCloneTask &);
    BGSArtObject *pArtObject;
    NiPointer<NiNode> spClone;
    unsigned int uiFlags;
};
