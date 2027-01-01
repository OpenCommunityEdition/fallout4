#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140734400
// BSTempEffectParticle::~BSTempEffectParticle   bstempeffectparticle.cpp:375
namespace f4m_140734410 {
class NiNode;
class NiAVObject {
public:
  struct Operations {
    void (*Destroy)(NiAVObject *, unsigned);
    void (*DeleteThis)(NiAVObject *);
    void (*typeMethods[2])();
    NiNode *(*IsNode)(const NiAVObject *);
    void (*objectMethods[56])();
    void (*DetachChild)(NiNode *, NiAVObject *);
  } *operations;
  long m_uiRefCount;
  char objectState[28];
  NiNode *m_pkParent;
  void DecRefCount() {
    long refs = _InterlockedDecrement(&m_uiRefCount);
    if (!refs)
      operations->DeleteThis(this);
  }
};
class NiNode : public NiAVObject {};
class BGSParticleObjectCloneTask {
public:
  virtual ~BGSParticleObjectCloneTask();
  char taskState[40];
  long references;
};
template <class T> class NiPointer {
public:
  T *ptr;
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Reset() {
    T *old = ptr;
    if (old) {
      ptr = 0;
      old->DecRefCount();
    }
  }
};
template <> inline NiPointer<BGSParticleObjectCloneTask>::~NiPointer() {
  BGSParticleObjectCloneTask *task = ptr;
  if (task && !_InterlockedDecrement(&task->references))
    delete task;
}
struct EntryBase;
struct ReleaseQueue {
  unsigned __int64 lock;
  EntryBase *head;
  EntryBase **tail;
};
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *apEntry);
extern void BSResource_EntryQueue_Push(void *self, void *apEntry);
struct ModelDB {
  char resourceState[0x88700];
  struct {
    ReleaseQueue Buckets[512];
    volatile unsigned uiStep;
    void Push(EntryBase *entry, unsigned delay) {
      delay += uiStep;
      delay &= 511;
      BSResource_EntryQueue_Push(&Buckets[delay], entry);
    }
  } ReleaseQueueData;
};
extern ModelDB *DAT_1458cd0a0;
struct ModelHandleType {
  EntryBase *entry;
  ~ModelHandleType() {
    EntryBase *released = entry;
    if (released) {
      ModelDB *db = DAT_1458cd0a0;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
        db->ReleaseQueueData.Push(released, 511);
    }
  }
};
class BSTempEffect {
public:
  virtual ~BSTempEffect();
  char effectState[40];
};
struct __declspec(align(16)) NiMatrix3 {
  float m_pEntry[3][4];
};
struct NiTransform {
  NiMatrix3 rotation;
  NiPoint3 translation;
  float scale;
};
struct BSSoundHandle {
  unsigned soundID;
  bool assumeSuccess;
  char state;
};
class BGSImpactData;
class BGSDecalEmitter;
class BSTempEffectParticle : public BSTempEffect {
  NiPointer<NiAVObject> spParticleObject;
  NiPointer<BGSParticleObjectCloneTask> spCloneTask;
  ModelHandleType ModelHandle;
  NiPointer<NiNode> spParentNode;
  NiMatrix3 Rotation;
  NiPoint3 Position;
  float fScale;
  unsigned uiFlags;
  NiPointer<NiAVObject> spFollowObject;
  NiTransform kFollowOffset;
  BGSImpactData *pDecalImpactData;
  BGSDecalEmitter *pDecalEmitter;
  BSSoundHandle Sound1, Sound2;

public:
  virtual ~BSTempEffectParticle();
};
extern void BSTempEffectParticle_StopSounds(BSTempEffectParticle *self);
extern void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void *self, NiAVObject *ap3D);
extern bool TESObjectREFR_RemoveMasterParticleAddonNodes(NiNode *apNode);
extern void *DAT_1458d0aa8;

// src: PC_PDB_2019 0x140734410
BSTempEffectParticle::~BSTempEffectParticle() {
  BSTempEffectParticle_StopSounds(this);
  if (spParticleObject.ptr) {
    BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(DAT_1458d0aa8, spParticleObject.ptr);
    NiAVObject *particle = spParticleObject.ptr;
    NiNode *parent = particle->m_pkParent;
    if (parent)
      parent->operations->DetachChild(parent, particle);
    NiNode *node =
        spParticleObject.ptr->operations->IsNode(spParticleObject.ptr);
    if (node)
      TESObjectREFR_RemoveMasterParticleAddonNodes(node);
  }
  spParticleObject.Reset();
}
}   // namespace f4m_140734410

// @f4 0x140734b30
// BSTempEffectParticle::PlaySequence   bstempeffectparticle.cpp:419
namespace f4m_140734b40 {
// src: PC_PDB_2019 0x140734b40
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* pString;
};

class NiObjectNET;
class NiControllerSequence
{
public:
    bool Activate(char acPriority, bool abStartOver, float afWeight, float afEaseInTime, NiControllerSequence* apTimeSyncSeq, bool abTransition);
    char pad[0x4c];
    float fEndKeyTime; // +0x4c
};

class NiControllerManager
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
    NiControllerSequence* GetSequenceByName(const BSFixedString& arName);
};

template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    char pad08[0x08];
    float fLifetime; // +0x10
    char pad14[0x1c];
};

class BSTempEffectParticle : public BSTempEffect
{
public:
    NiPointer<NiObjectNET> spParticleObject; // +0x30
    void PlaySequence(const char* apcSequenceName);
};

void BSTempEffectParticle::PlaySequence(const char* apcSequenceName)
{
    if (spParticleObject)
    {
        NiControllerManager* pManager = NiControllerManager::GetNiControllerManager(spParticleObject);
        if (pManager)
        {
            NiControllerSequence* pSequence = pManager->GetSequenceByName(BSFixedString(apcSequenceName));
            if (pSequence)
            {
                pSequence->Activate(0, false, 1.0f, 0.0f, NULL, false);
                if (pSequence->fEndKeyTime > fLifetime)
                    fLifetime = pSequence->fEndKeyTime;
            }
        }
    }
}
}   // namespace f4m_140734b40

// @f4 0x140736440
// BSResource::Replicate<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits> >   bsresourceutil.h:96
namespace f4m_140736450 {
// addr: 0x140736450
// src: PC_PDB_2019 0x140736450
// src: public symbol name, PC_PDB_2019 0x140736450

// BSResource::Entry
struct Entry_140736450
{
    uint8_t pad00[0xC];
    long iRefCount;
};

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry_140736450* apEntry) throw();
void BSResource_EntryQueue_Push(void* apThis, Entry_140736450* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_140736450
{
    void* pItems[3];
    void Push(Entry_140736450* apEntry) { BSResource_EntryQueue_Push(this, apEntry); }
};

// BSResource::EntryDB for models
struct EntryDB_140736450
{
    uint8_t pad00[0x88700];
    EntryQueue_140736450 kQueues[512];
    volatile uint32_t uiQueueIndex;
    EntryQueue_140736450& GetQueue(uint32_t auiOffset)
    {
        uint32_t i = uiQueueIndex + auiOffset; return kQueues[i % 512];
    }
    void Release(Entry_140736450* apEntry)
    {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        {
            GetQueue(511).Push(apEntry);
        }
    }
};

extern EntryDB_140736450* DAT_1458cd0a0;

// BSResource::RHandleType
class RHandle_140736450
{
public:
    RHandle_140736450() : pEntry(0) {}
    RHandle_140736450(Entry_140736450* apEntry)
    {
        _InterlockedIncrement(&apEntry->iRefCount);
        pEntry = apEntry;
    }
    ~RHandle_140736450()
    {
        if (pEntry)
        {
            DAT_1458cd0a0->Release(pEntry);
        }
    }
    void Swap(RHandle_140736450& arRhs)
    {
        Entry_140736450* pLhs = pEntry;
        Entry_140736450* pRhs = arRhs.pEntry;
        if (pLhs != pRhs)
        {
            arRhs.pEntry = pLhs;
            pEntry = pRhs;
        }
    }
    Entry_140736450* pEntry;
};

// BSResource
namespace BSResource_140736450
{
    // Replicate
    void BSResource_Replicate(RHandle_140736450& arDest, const RHandle_140736450& arSource);
}

void BSResource_140736450::BSResource_Replicate(RHandle_140736450& arDest, const RHandle_140736450& arSource)
{
    (arSource.pEntry ? RHandle_140736450(arSource.pEntry) : RHandle_140736450()).Swap(arDest);
}
}   // namespace f4m_140736450

// @f4 0x1407368d0
// BGSParticleObjectCloneTask::~BGSParticleObjectCloneTask   bstempeffectparticle.cpp:113
namespace f4m_1407368e0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;

    void DecRefCount() {
        uint32_t newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }
};

class NiNode;
class NiAVObject : public NiRefObject {};

template <class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk00000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" ModelDB* DAT_1458cd0a0;

namespace BSResource {
    template <>
    inline RHandleType<ModelEntry, ModelDB>::~RHandleType() {
        ModelEntry* pEntry = this->pEntry;
        if (pEntry) {
            ModelDB* pDB = DAT_1458cd0a0;
            if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEntry)) {
                // The ring slot before the current one; kept as add/and like the shipped code.
                const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
                pDB->aQueues[ruiPrev & 511].Push(pEntry);
            }
        }
    }
}

class IOTask {
public:
    virtual ~IOTask();
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class BGSParticleObjectCloneTask : public IOTask {
public:
    virtual ~BGSParticleObjectCloneTask();

    BSResource::RHandleType<ModelEntry, ModelDB> ModelHandle;  // +0x40
    uint32_t uiFlags;                                          // +0x48
    NiPointer<NiAVObject> spClone;                             // +0x50
    uint32_t uiAdded;                                          // +0x58
};

// src: PC_PDB_2019 0x1407368e0
BGSParticleObjectCloneTask::~BGSParticleObjectCloneTask() {
}
}   // namespace f4m_1407368e0
