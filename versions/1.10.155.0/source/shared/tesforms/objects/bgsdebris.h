#pragma once
#include "bsresource/bsresourceid.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bsmain/iomanagerdef.h"
#include "shared/formcomponents/bgspreloadable.h"
#include "shared/formcomponents/tesform.h"

class BSTArrayHeapAllocator;
class NiAVObject;
class NiPoint3;
class QueuedFile;
class TBO_InstanceData;
class TESFile;
class TESObjectCELL;
class TESObjectREFR;
struct BGSDebrisData;
template <class T> class BSAutoQueuedResourceCollection;
namespace AnimationSystemUtils { class TESModelAndAnimationHandles; }
namespace BSResource { struct ID; }

struct BGSDebrisData {
    enum BGSDebrisDataFlags {
        COLLISION_DATA = 1,
    };
    BGSDebrisData() : pFileName(0), uiNumTexturesSRGB(0), cPercentage(10), cFlags(0) {}
    void SetFileName(const char *apFileName);
    void Copy(BGSDebrisData *apCopy);
    void SetHasCollisionData(bool);
    bool GetHasCollisionData() { return cFlags & 1; }
    void TestHavokLayer();
    BSTArray<BSResource::ID, BSTArrayHeapAllocator> TextureIDA;
    BSTArray<BSResource::ID, BSTArrayHeapAllocator> MaterialIDA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AddOnsA;
    char *pFileName;
    unsigned char uiNumTexturesSRGB;
    char cPercentage;
    char cFlags;
};

class BGSDebris : public TESForm, public BGSPreloadable {
public:
    BGSDebris();
    virtual ~BGSDebris();
    virtual void InitializeData();
    BSSimpleList<BGSDebrisData *> *GetData() { return &DataList; }
    void SpawnDebris(TESObjectCELL *apCell, const NiPoint3 &arLocation, unsigned int auiNumParticles, float afScale, TESObjectREFR *apSourceRef) const;
    static bool TestHavokLayer(NiAVObject *apFilename);
    static void TestHavokLayer(const char *apFilename);
    void TestHavokLayer();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
private:
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &, IO_TASK_PRIORITY, QueuedFile *, const TBO_InstanceData *);
    bool AddDebrisData(BGSDebrisData *apDebrisData);
    BGSDebrisData *AddDebrisData(char acPercentage, const char *apFileName, char acFlags);
    void RemoveDebrisData(BGSDebrisData *apDebrisData);
    BSSimpleList<BGSDebrisData *> DataList;
};
