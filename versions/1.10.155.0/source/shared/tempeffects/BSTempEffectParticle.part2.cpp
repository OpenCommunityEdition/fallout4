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
