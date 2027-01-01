#pragma once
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
    BGSDebrisData();
    void SetFileName(const char * apFileName);
    void Copy(BGSDebrisData * apCopy);
    void SetHasCollisionData(bool);
    bool GetHasCollisionData();
    void TestHavokLayer();
    BSTArray<BSResource::ID, BSTArrayHeapAllocator> TextureIDA;  // 0x0
    BSTArray<BSResource::ID, BSTArrayHeapAllocator> MaterialIDA;  // 0x18
    BSTArray<unsigned int, BSTArrayHeapAllocator> AddOnsA;  // 0x30
    char * pFileName;  // 0x48
    unsigned char uiNumTexturesSRGB;  // 0x50
    char cPercentage;  // 0x51
    char cFlags;  // 0x52
};

class BGSDebris : public TESForm, public BGSPreloadable {
public:
    BGSDebris();
    virtual ~BGSDebris();
    virtual void InitializeData();
    BSSimpleList<BGSDebrisData *> * GetData();
    void SpawnDebris(TESObjectCELL * apCell, const NiPoint3 & arLocation, unsigned int auiNumParticles, float afScale, TESObjectREFR * apSourceRef) const;
    static bool TestHavokLayer(NiAVObject * apFilename);
    static void TestHavokLayer(const char * apFilename);
    void TestHavokLayer();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
private:
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &, IO_TASK_PRIORITY, QueuedFile *, const TBO_InstanceData *);
    bool AddDebrisData(BGSDebrisData * apDebrisData);
    BGSDebrisData * AddDebrisData(char acPercentage, const char * apFileName, char acFlags);
    void RemoveDebrisData(BGSDebrisData * apDebrisData);
    BSSimpleList<BGSDebrisData *> DataList;  // 0x28
};
