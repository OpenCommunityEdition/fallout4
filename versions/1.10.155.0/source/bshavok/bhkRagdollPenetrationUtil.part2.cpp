#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <new>
#include <intrin.h>

// @f4 0x141db5420
// bhkRagdollPenetrationUtil::~bhkRagdollPenetrationUtil   bhkragdollpenetrationutil.cpp:106
namespace f4m_141db5430 {
// Minimal stand-ins for the Havok/BS types this object is built from.
struct hkaNpRagdollRaycastInterface {
    virtual ~hkaNpRagdollRaycastInterface() {}
};

struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
    unsigned int uiPadding;
};

struct ConstrainedSystem;

// The array's allocator and base subobjects are destroyed by these out-of-line
// helpers; the declarations in BSTArray.h leave them as free-function calls.
extern void BSTArrayBase_dtor(BSTArrayBase* pBase);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* pAllocator);

// ActiveSystems: the heap allocator subobject precedes the array base.
struct ActiveSystemsArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~ActiveSystemsArray() {
        if (data != 0) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class bhkRagdollPenetrationUtil : public hkaNpRagdollRaycastInterface,
                                 public BSIntrusiveRefCounted {
public:
    virtual ~bhkRagdollPenetrationUtil();

    void Clear();

    ActiveSystemsArray ActiveSystems;
    const void* pWorld;
};

// src: PC_PDB_2019 0x141db5430
bhkRagdollPenetrationUtil::~bhkRagdollPenetrationUtil() {
    Clear();
}
}   // namespace f4m_141db5430

// @f4 0x141db5480
// bhkRagdollPenetrationUtil::Initialize   bhkragdollpenetrationutil.cpp:301
namespace f4m_141db5490 {
struct ScopedMemoryContext {
  uint32_t saved;
  explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS) {
    etMemContextS = context;
  }
  ~ScopedMemoryContext() { etMemContextS = saved; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  T *begin() { return static_cast<T *>(data); }
  unsigned QSize() const { return size; }
};

struct BSTObjectArenaScrapAllocBase {
  void *pScrapHeap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * PageSize];
    Page *pNext;
  };

  struct const_iterator {
    const T *pPos;
    const Page *pPage;

    const_iterator(const T *apPos, const Page *apPage)
        : pPos(apPos), pPage(apPage) {}
    const_iterator(const const_iterator &aRhs)
        : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

    const T &operator*() const { return *pPos; }
    bool operator!=(const const_iterator &aRhs) const {
      return pPos != aRhs.pPos;
    }
    const_iterator &operator++() {
      ++pPos;
      if (reinterpret_cast<const char *>(pPos) >=
          pPage->buffer + sizeof(pPage->buffer)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = reinterpret_cast<const T *>(pPage);
      }
      return *this;
    }
  };

  BSTObjectArena()
      : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0),
        uiSize(0) {}
  ~BSTObjectArena();

  bool empty() const { return uiSize == 0; }

  unsigned FindIndex(const T &value) const {
    unsigned index = 0;
    for (const_iterator it = begin(), last = end(); it != last; ++index, ++it)
      if (*it == value)
        return index;
    return ~0u;
  }

  const_iterator end() const {
    const T *pPos = pEnd;
    if (pTail &&
        reinterpret_cast<const char *>(pEnd) >=
            pTail->buffer + sizeof(pTail->buffer) &&
        pTail->pNext)
      pPos = reinterpret_cast<const T *>(pTail->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const {
    return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
  }

  template <class ArrayAllocator>
  bool CopyTo(BSTArray<T, ArrayAllocator> &arDestArray) const;

private:
  Page *AllocatePage() {
    Page *pPage = pFree;
    if (pPage)
      pFree = pPage->pNext;
    else
      pPage = static_cast<Page *>(this->Allocate(sizeof(Page)));
    if (pPage) {
      pPage->pNext = 0;
      *ppNext = pPage;
      ppNext = &pPage->pNext;
      return pPage;
    } else {
      return 0;
    }
  }

public:
  void push_back(const T &arItem) {
    if (!pTail || reinterpret_cast<char *>(pEnd) ==
                      pTail->buffer + sizeof(pTail->buffer)) {
      Page *pPage = AllocatePage();
      if (pPage)
        pTail = pPage;
      else
        pTail = 0;
      if (!pBegin)
        pBegin = reinterpret_cast<T *>(pPage);
      pEnd = reinterpret_cast<T *>(pPage);
    }
    ++uiSize;
    T *pItem = pEnd++;
    if (pItem)
      new (pItem) T(arItem);
  }

private:
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned uiSize;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer &operator=(T *pObject) {
    T *pOld = m_pObject;
    if (pOld != pObject) {
      if (pObject)
        pObject->IncRefCount();
      m_pObject = pObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
};

class NiAVObject;
class hkaSkeleton;
class bhkRagdollSystem : public NiRefObject {
public:
  const hkaSkeleton *GetSkeleton() const;
};

class hkaNpRagdollRaycastInterface {
public:
  virtual ~hkaNpRagdollRaycastInterface();
  virtual hkBool castRay(const hkVector4f &arFromWS, const hkVector4f &arToWS,
                         hkVector4f &arHitPointWS, hkVector4f &arHitNormalWS);
};

class hkaNpRagdollPenetrationDetector : public hkReferencedObject {
public:
  struct Setup {
    const hkaSkeleton *m_ragdollSkeleton;
    hkaNpRagdollRaycastInterface *m_raycastInterface;
    Setup();
  };
  struct Output {
    hkArray<int> m_penetrations;
  };
  enum BonePenetrationStatus { HK_NOP, HK_YESP };
  hkaNpRagdollPenetrationDetector(const Setup &setup);
  void resetBoneStates();

  Setup m_setup;
  hkUint32 m_numBonesInAabb;
  hkArray<BonePenetrationStatus> m_boneStates;
  hkBool m_ragdollIsOut;
};

extern float BSPrecisionTimer_fFrequencyMS;
class BSPrecisionTimer {
public:
  __int64 iStartTime;
  __int64 iTargetTime;
  static __int64 GetTimer();
  void Start(float afMilliseconds) {
    iStartTime = GetTimer();
    iTargetTime = static_cast<__int64>(afMilliseconds * BSPrecisionTimer_fFrequencyMS);
  }
};

extern Setting bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec;

class hknpBSWorld;
class bhkRagdollPenetrationUtil : public hkaNpRagdollRaycastInterface {
public:
  struct ConstrainedSystem {
    NiAVObject *pRoot3d;
    NiPointer<bhkRagdollSystem> spRagdollSystem;
    hkaNpRagdollPenetrationDetector *pDetectionUtil;
    hkaNpRagdollPenetrationDetector::Output PenetratedBones;
    bool bPenetrating;

    ConstrainedSystem() : pRoot3d(0), pDetectionUtil(0), bPenetrating(true) {}
    ~ConstrainedSystem();
    void ClearRagdollBodyCollideFlags();
    static void *operator new(size_t size) {
      return MemoryManager::Instance().Allocate(size, 0, false);
    }
    static void operator delete(void *memory) {
      MemoryManager::Instance().Deallocate(memory, false);
    }
  };

  bool Initialize(NiAVObject *apRoot, int aiGroup);

  unsigned int uiRefCount;
  BSTArray<ConstrainedSystem *> ActiveSystems;
  const hknpBSWorld *pWorld;
  BSPrecisionTimer DetectionTimer;
  int iGroup;
  unsigned int uiInitAttempts;
  bool bAttemptToInitializeNextUpdate;
};

typedef BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>
    RagdollSystemArena;
typedef BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32> RootArena;
typedef BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,
                       BSTObjectArenaScrapAlloc, 32>
    ConstrainedSystemArena;

struct RagdollSystemCollector {
  RagdollSystemArena &systemA;
  RootArena &rootA;
};
extern int BSVisit_TraverseScenegraphNPCollision(NiAVObject *apRoot,
                         const RagdollSystemCollector &arFunctor);

// src: PC_PDB_2019 0x141db5490
bool bhkRagdollPenetrationUtil::Initialize(NiAVObject *apRoot, int aiGroup) {
  ScopedMemoryContext context(0x38);
  iGroup = aiGroup;
  RagdollSystemArena systemA;
  RootArena rootA;
  RagdollSystemCollector collector = {systemA, rootA};
  BSVisit_TraverseScenegraphNPCollision(apRoot, collector);
  ConstrainedSystemArena newSystemA;
  const bool bNoSystems = systemA.empty();
  RootArena::const_iterator root = rootA.begin();
  for (RagdollSystemArena::const_iterator system = systemA.begin();
       system != systemA.end(); ++system, ++root) {
    ConstrainedSystem *pNewSystem = new ConstrainedSystem;
    pNewSystem->pRoot3d = *root;
    pNewSystem->spRagdollSystem = *system;
    newSystemA.push_back(pNewSystem);
    hkaNpRagdollPenetrationDetector::Setup setup;
    setup.m_ragdollSkeleton = (*system)->GetSkeleton();
    setup.m_raycastInterface = this;
    pNewSystem->pDetectionUtil = new hkaNpRagdollPenetrationDetector(setup);
    pNewSystem->pDetectionUtil->resetBoneStates();
    DetectionTimer.Start(bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec.uValue.f * 1000.0f);
  }
  for (unsigned i = 0; i < ActiveSystems.QSize(); ++i) {
    ConstrainedSystem **pSystems = ActiveSystems.begin();
    if (newSystemA.FindIndex(pSystems[i]) == ~0u)
      delete pSystems[i];
  }
  newSystemA.CopyTo(ActiveSystems);
  const bool bInitialized = ActiveSystems.QSize() != 0;
  bAttemptToInitializeNextUpdate = !bInitialized && bNoSystems;
  if (bAttemptToInitializeNextUpdate) {
    if (++uiInitAttempts > 5) {
      bAttemptToInitializeNextUpdate = false;
      uiInitAttempts = 0;
    }
  } else {
    uiInitAttempts = 0;
  }
  for (unsigned i = 0; i < ActiveSystems.QSize(); ++i)
    ActiveSystems[i]->ClearRagdollBodyCollideFlags();
  return bInitialized;
}
}   // namespace f4m_141db5490

// @f4 0x141db5a90
// bhkRagdollPenetrationUtil::Update   bhkragdollpenetrationutil.cpp:118
namespace f4m_141db5aa0 {
class hknpBSWorld;
struct hknpBodyId {
  unsigned value;
};
class hknpPhysicsSystem {
public:
  char systemState[0x18];
  hknpBSWorld *m_world;
  hkArray<hknpBodyId> m_bodyIds;
};
class bhkWorld {
public:
  char worldState[0x60];
  const hknpBSWorld *world;
};
class bhkPhysicsSystem {
public:
  char referencedState[0x18];
  hknpPhysicsSystem *spSystemInstance;
  hknpBSWorld *GetInstanceWorld() const { return spSystemInstance->m_world; }
  const bhkWorld *getBhkWorld() const;
  const hknpBSWorld *getWorld() const;
};
class hkaSkeleton {
public:
  char skeletonData[0x28];
  hkArray<void *> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
  char referenceFloats[0x10];
  hkArray<void *> m_floatSlots;
  static int Aligned(int count) { return (count + 3) & ~3; }
  int GetPoseSize() const {
    return Aligned(m_bones.getSize()) * 100 +
           Aligned(m_floatSlots.getSize()) * 4;
  }
};
class hkaPose {
public:
  const hkaSkeleton *m_skeleton;
  hkArray<hkQsTransformf> m_localPose, m_modelPose;
  hkArray<unsigned> m_boneFlags;
  hkBool m_modelInSync, m_localInSync;
  hkArray<float> m_floatSlotValues;
  hkaPose(const hkaSkeleton *skel, void *buffer)
      : m_skeleton(skel),
        m_localPose((hkQsTransformf *)buffer, skel->m_bones.getSize(),
                    skel->m_bones.getSize()),
        m_modelPose(m_localPose.begin() + skel->m_bones.getSize(),
                    skel->m_bones.getSize(), skel->m_bones.getSize()),
        m_boneFlags((unsigned *)(m_modelPose.begin() + skel->m_bones.getSize()),
                    skel->m_bones.getSize(), skel->m_bones.getSize()),
        m_modelInSync(false), m_localInSync(false),
        m_floatSlotValues(
            (float *)(m_boneFlags.begin() + skel->m_bones.getSize()),
            skel->m_floatSlots.getSize(),
            hkaSkeleton::Aligned(skel->m_floatSlots.getSize())) {
    setPoseLocalSpace(skel->m_referencePose);
  }
  void setPoseLocalSpace(const hkArrayBase<hkQsTransformf> &);
  ~hkaPose();
};
class bhkRagdollSystem : public bhkPhysicsSystem {
public:
  const hkaSkeleton *GetSkeleton() const;
  bool GetPoseWorldSpace(hkaPose &) const;
};
class bhkNPCollisionObject;
extern bhkNPCollisionObject *bhkNPCollisionObject_Getbhk(const hknpBSWorld *,
                                           const hknpBodyId &);
extern bool bhkNPCollisionObject_IsBodyStaticOrKeyframed(const bhkNPCollisionObject *);
extern void hknpBSWorld_markForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_markForWrite(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
struct WorldLock {
  enum Mode { Read, Write, Disabled };
  const hknpBSWorld *world;
  Mode mode;
  WorldLock(const bhkWorld *owner, Mode requested) : mode(requested) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = owner ? owner->world : 0;
      if (world) {
        if (requested == Read)
          hknpBSWorld_markForRead(world);
        else
          hknpBSWorld_markForWrite(world);
      }
    } else {
      mode = Disabled;
      world = 0;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};
class hkaNpRagdollPenetrationDetector {
public:
  struct Output {
    hkArray<int> hits;
  };
  char settings[0x28];
  enum BonePenetrationStatus { Clear, Penetrating };
  hkArray<BonePenetrationStatus> m_boneStates;
  const hkArray<BonePenetrationStatus> &getBoneStates() const {
    return m_boneStates;
  }
  void resetBoneStates();
  hkBool detectPenetration(const hkaPose &, Output &);
};
class BSPrecisionTimer {
public:
  __int64 iStartTime, iTargetTime;
  static __int64 GetTimer();
  __int64 Remaining() const {
    const __int64 now = GetTimer();
    return (iTargetTime - now) + iStartTime;
  }
};
extern float BSPrecisionTimer_fFrequencyMSRecip;
template <class T> class NiPointer {
  T *ptr;

public:
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};
class bhkRagdollPenetrationUtil {
public:
  struct ConstrainedSystem {
    void *pRoot3d;
    NiPointer<bhkRagdollSystem> spRagdollSystem;
    hkaNpRagdollPenetrationDetector *pDetectionUtil;
    hkaNpRagdollPenetrationDetector::Output PenetratedBones;
    bool bPenetrating;
    void ClearRagdollBodyCollideFlags();
  };
  void *raycastInterface;
  unsigned references;
  struct Systems : BSTArrayHeapAllocator, BSTArrayBase {
    ConstrainedSystem *&operator[](unsigned index) const {
      return static_cast<ConstrainedSystem **>(data)[index];
    }
  } ActiveSystems;
  const hknpBSWorld *pWorld;
  BSPrecisionTimer DetectionTimer;
  int iGroup;
  unsigned uiInitAttempts;
  bool bAttemptToInitializeNextUpdate;
  void Clear();
  void Update();
};
struct PoseVisitor {
  const hkaSkeleton *&skeleton;
  hkaPose &pose;
};
struct PenetrationVisitor {
  const hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus> &states;
  bhkRagdollPenetrationUtil *owner;
  unsigned &index;
  const hknpBSWorld *&world;
};
extern void bhkRagdollSystem_ForEachBoneIdxAndBody(bhkRagdollSystem *, bool,
                          const PoseVisitor &);
extern void bhkRagdollSystem_ForEachBoneIdxAndBody_2(bhkRagdollSystem *, bool,
                          const PenetrationVisitor &);

static __forceinline void UpdateBoneCollisions(bhkRagdollSystem *system, const hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus> &states, bhkRagdollPenetrationUtil *owner, unsigned &ui, const hknpBSWorld *&pnpWorld) {
  PenetrationVisitor update = {states, owner, ui, pnpWorld};
  bhkRagdollSystem_ForEachBoneIdxAndBody_2(system, false, update);
}

// src: PC_PDB_2019 0x141db5aa0
void bhkRagdollPenetrationUtil::Update() {
  if (!ActiveSystems.size)
    return;
  if (DetectionTimer.Remaining() * BSPrecisionTimer_fFrequencyMSRecip > 0.0f) {
    for (unsigned ui = 0; ui < ActiveSystems.size; ++ui) {
      bool isStatic = false;
      bhkRagdollSystem *system = ActiveSystems[ui]->spRagdollSystem;
      hknpPhysicsSystem *instance = system->spSystemInstance;
      if (instance) {
        int keepGoing = 1;
        for (int i = 0; i < instance->m_bodyIds.getSize() && keepGoing == 1;
             ++i) {
          bhkNPCollisionObject *obj =
              bhkNPCollisionObject_Getbhk(system->GetInstanceWorld(), instance->m_bodyIds[i]);
          if (obj) {
            isStatic = bhkNPCollisionObject_IsBodyStaticOrKeyframed(obj);
            keepGoing = !isStatic;
          }
        }
      }
      if (ActiveSystems[ui]->spRagdollSystem->getBhkWorld() && !isStatic &&
          ActiveSystems[ui]->bPenetrating) {
        ActiveSystems[ui]->pDetectionUtil->resetBoneStates();
        const hkaSkeleton *pragdollSkeleton =
            ActiveSystems[ui]->spRagdollSystem->GetSkeleton();
        MemoryManager::AutoScrapBuffer scrapBuff(
            pragdollSkeleton->GetPoseSize(), 16);
        hkaPose ragdollPoseWS(pragdollSkeleton, scrapBuff.pPtr);
        ActiveSystems[ui]->spRagdollSystem->GetPoseWorldSpace(ragdollPoseWS);
        PoseVisitor buildPose = {pragdollSkeleton, ragdollPoseWS};
        bhkRagdollSystem_ForEachBoneIdxAndBody(ActiveSystems[ui]->spRagdollSystem, false, buildPose);
        const bool wasPenetrating = ActiveSystems[ui]->bPenetrating;
        {
          WorldLock lock(ActiveSystems[ui]->spRagdollSystem->getBhkWorld(),
                         WorldLock::Read);
          pWorld = ActiveSystems[ui]->spRagdollSystem->getWorld();
          ActiveSystems[ui]->bPenetrating =
              ActiveSystems[ui]->pDetectionUtil->detectPenetration(
                  ragdollPoseWS, ActiveSystems[ui]->PenetratedBones);
          pWorld = 0;
        }
        const hknpBSWorld *pnpWorld =
            ActiveSystems[ui]->spRagdollSystem->getWorld();
        if (ActiveSystems[ui]->bPenetrating) {
          const hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>
              &states = ActiveSystems[ui]->pDetectionUtil->getBoneStates();
          WorldLock lock(ActiveSystems[ui]->spRagdollSystem->getBhkWorld(),
                         WorldLock::Write);
          UpdateBoneCollisions(ActiveSystems[ui]->spRagdollSystem, states, this, ui, pnpWorld);
        } else if (wasPenetrating) {
          ActiveSystems[ui]->pDetectionUtil->resetBoneStates();
          ActiveSystems[ui]->ClearRagdollBodyCollideFlags();
        }
      } else if (ActiveSystems[ui]->spRagdollSystem->getWorld())
        ActiveSystems[ui]->pDetectionUtil->resetBoneStates();
    }
  } else {
    for (unsigned ui = 0; ui < ActiveSystems.size; ++ui) {
      ActiveSystems[ui]->pDetectionUtil->resetBoneStates();
      ActiveSystems[ui]->ClearRagdollBodyCollideFlags();
    }
    Clear();
    iGroup = 0;
    uiInitAttempts = 0;
    bAttemptToInitializeNextUpdate = false;
  }
}
}   // namespace f4m_141db5aa0

// @f4 0x141db6230
// bhkRagdollPenetrationUtil::Clear   bhkragdollpenetrationutil.cpp:483
namespace f4m_141db6240 {
// src: PC_PDB_2019 0x141db6240

extern "C" __declspec(thread) int etMemContextS;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~MemoryContextScope() { etMemContextS = iOld; }
    int iOld;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
    uint32_t GetSize() const { return size; }
    void Clear()
    {
        if (data)
        {
            BSTArrayHeapAllocator::Deallocate();
            size = 0;
        }
    }
};

class BSPrecisionTimer
{
public:
    void Reset() { uiElapsed = 0; }
    unsigned __int64 uiStart;
    unsigned __int64 uiElapsed;
};

class hknpBSWorld;

class bhkRagdollPenetrationUtil
{
public:
    class ConstrainedSystem
    {
    public:
        ~ConstrainedSystem();
        void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    };

    void Clear();

    void* vtable;
    unsigned int uiRefCount;
    BSTArray<ConstrainedSystem*> ActiveSystems;
    const hknpBSWorld* pWorld;
    BSPrecisionTimer DetectionTimer;
    int iGroup;
    unsigned int uiInitAttempts;
    bool bAttemptToInitializeNextUpdate;
};

void bhkRagdollPenetrationUtil::Clear()
{
    MemoryContextScope context(0x38);
    for (uint32_t i = 0; i < ActiveSystems.GetSize(); ++i)
    {
        delete ActiveSystems[i];
    }
    ActiveSystems.Clear();
    DetectionTimer.Reset();
}
}   // namespace f4m_141db6240

// @f4 0x141db6340
// bhkRagdollPenetrationUtil::ConstrainedSystem::~ConstrainedSystem   bhkragdollpenetrationutil.cpp:66
namespace f4m_141db6350 {
// Marker slot in the Havok thread-local block.
extern __declspec(thread) unsigned int etMemContextS;

extern "C" void hkaNpRagdollPenetrationDetector_Output_dtor(void*);

struct TlsMarker {
    unsigned int saved;
    TlsMarker() : saved(etMemContextS) { etMemContextS = 0x38; }
    ~TlsMarker() { etMemContextS = saved; }
};

struct hkaNpRagdollPenetrationDetector {
    void** m_vtable;
    unsigned int m_memSizeAndRefCount;
};

struct bhkRagdollSystem {
    void** m_vtable;
    volatile long m_refCount;
};

struct PenetrationOutput {
    void* unk00;
    void* unk08;
};

namespace bhkRagdollPenetrationUtil {

struct ConstrainedSystem {
    void* pRoot3d;
    bhkRagdollSystem* spRagdollSystem;
    hkaNpRagdollPenetrationDetector* pDetectionUtil;
    PenetrationOutput PenetratedBones;
    bool bPenetrating;

    ~ConstrainedSystem();
};

// src: PC_PDB_2019 0x141db6350
ConstrainedSystem::~ConstrainedSystem()
{
    {
        TlsMarker marker;

        hkaNpRagdollPenetrationDetector* detector = pDetectionUtil;
        if (detector != nullptr && (unsigned short)(detector->m_memSizeAndRefCount >> 16) != 0)
        {
            while (true)
            {
                unsigned int oldCount = detector->m_memSizeAndRefCount;
                unsigned int diff = (oldCount - 1) ^ oldCount;
                unsigned int newCount = (diff & 0xffffu) ^ oldCount;
                if (_InterlockedCompareExchange((long*)&detector->m_memSizeAndRefCount,
                                                (long)newCount,
                                                (long)oldCount) == (long)oldCount)
                {
                    if ((unsigned short)newCount == 0)
                        ((void (*)(hkaNpRagdollPenetrationDetector*))detector->m_vtable[3])(detector);
                    break;
                }
            }
        }
    }

    hkaNpRagdollPenetrationDetector_Output_dtor(&PenetratedBones);

    bhkRagdollSystem* system = spRagdollSystem;
    if (system != nullptr)
    {
        long newRefCount = _InterlockedDecrement(&system->m_refCount);
        if (newRefCount == 0)
            ((void (*)(bhkRagdollSystem*))system->m_vtable[1])(system);
    }
}

}
}   // namespace f4m_141db6350

// @f4 0x141db63f0
// bhkRagdollPenetrationUtil::ConstrainedSystem::ClearRagdollBodyCollideFlags   bhkragdollpenetrationutil.cpp:77
namespace f4m_141db6400 {
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

class NiAVObject;
class hkaNpRagdollPenetrationDetector;

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void hknpBSWorld_markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void hknpBSWorld_unmarkForWrite();   // unmarkForWrite
    void hknpBSWorld_unmarkForRead();   // unmarkForRead
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141d993f0 / 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->hknpBSWorld_markForWrite();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->hknpBSWorld_unmarkForRead();
            else
                pWorld->hknpBSWorld_unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

// stand-in for the captureless lambda passed (as a temporary) to bhkPhysicsSystem::ForEachBody
struct ClearCollideFlagsFunctor
{
    ClearCollideFlagsFunctor() {}
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;                    // src: PC_PDB_2019 0x141d83de0
    void bhkPhysicsSystem_ForEachBody(const ClearCollideFlagsFunctor& arFunc);    // ForEachBody<lambda>
};

class bhkRagdollSystem : public bhkPhysicsSystem
{
};

namespace bhkRagdollPenetrationUtil
{
    struct hkaNpRagdollPenetrationDetectorOutput
    {
        unsigned char data[0x10];
    };

    struct ConstrainedSystem
    {
        NiAVObject* pRoot3d;                                  // 00
        NiPointer<bhkRagdollSystem> spRagdollSystem;          // 08
        hkaNpRagdollPenetrationDetector* pDetectionUtil;      // 10
        hkaNpRagdollPenetrationDetectorOutput PenetratedBones; // 18
        bool bPenetrating;                                    // 28

        void ClearRagdollBodyCollideFlags();
    };

    // src: PC_PDB_2019 0x141db6400
    void ConstrainedSystem::ClearRagdollBodyCollideFlags()
    {
        if (spRagdollSystem)
        {
            bhkWorldLock lock(const_cast<hknpBSWorld*>(spRagdollSystem->getWorld()), bhkWorldLock::kWrite);
            spRagdollSystem->bhkPhysicsSystem_ForEachBody(ClearCollideFlagsFunctor());
        }
    }
}
}   // namespace f4m_141db6400
