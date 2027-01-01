#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSTEventSource.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>
#include "BSTSmallArrayHeapAllocator_24.h"
#include <stddef.h>
#include <xmmintrin.h>

// @f4 0x14161c1a0
// BShkbAnimationGraph::PushSpeedContour   bshkbanimationgraph.cpp:1866
namespace f4m_14161c1b0 {
class hkbContext;
class hkbStateMachine;
struct ContourID;
extern void SubgraphIdentifier_ctor(ContourID *) throw();
struct ContourID {
  unsigned __int64 value;
  ContourID() { SubgraphIdentifier_ctor(this); }
};
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_ctor_2(BSFixedString *, const BSFixedString &) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern unsigned BSFixedString_QLength(const BSFixedString *) throw();
struct ContourName : BSFixedString {
  ContourName() { BSFixedString_ctor(this); }
  ContourName(const ContourName &rhs) { BSFixedString_ctor_2(this, rhs); }
  ~ContourName() { BSFixedString_dtor(this); }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
protected:
  unsigned capacity : 31;
  unsigned localBuffer : 1;
  union {
    void *heap;
    unsigned char local[N];
  };
  void *buffer() { return localBuffer ? local : heap; }
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *data() { return static_cast<T *>(this->buffer()); }
  T *begin() { return size ? data() : 0; }
  unsigned Add(const T &) throw();
  bool Insert(unsigned, const T &) throw();
  bool Insert(T *position, const T &value) {
    return Insert(static_cast<unsigned>(position - data()), value);
  }
  void Clear() {
    if (data()) {
      unsigned count = size;
      T *first = data();
      for (unsigned i = 0; i < count; ++i)
        first[i].~T();
      size = 0;
    }
  }
};
struct BSMovementDataChangedEvent {};
template <class E> class BSTEventSource {
public:
  void Notify(const E &) throw();
};
class BShkbAnimationGraph {
public:
  struct PushedSpeedContourInfo {
    ContourID stateMachine;
    ContourName name;
    bool active;
    bool operator!=(const PushedSpeedContourInfo &rhs) const {
      return stateMachine.value != rhs.stateMachine.value ||
             name.pData != rhs.name.pData;
    }
    PushedSpeedContourInfo() : active(true) {}
  };
  char graphBase[0xc0];
  BSTEventSource<BSMovementDataChangedEvent> movementEvents;
  char characterState[0x328 - 0xc1];
  BSTArray<PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24>>
      SpeedContourQueueA;
  char graphState[0x3c3 - 0x350];
  bool bIsInLoad;
  void PushSpeedContour(const hkbContext &arContextC,
                        const hkbStateMachine &arStateMachineC);

private:
  bool RemoveStateMachineFromContourQueue(const hkbContext &,
                                          const hkbStateMachine &,
                                          PushedSpeedContourInfo &) throw();
};

// src: PC_PDB_2019 0x14161c1b0
void BShkbAnimationGraph::PushSpeedContour(
    const hkbContext &arContextC, const hkbStateMachine &arStateMachineC) {
  PushedSpeedContourInfo currentContour(SpeedContourQueueA.size
                                            ? SpeedContourQueueA.data()[0]
                                            : PushedSpeedContourInfo());
  PushedSpeedContourInfo contourInfo;
  if (RemoveStateMachineFromContourQueue(arContextC, arStateMachineC,
                                         contourInfo)) {
    if (SpeedContourQueueA.size == 1 && !SpeedContourQueueA.data()[0].active)
      SpeedContourQueueA.Clear();
    if (!SpeedContourQueueA.size)
      SpeedContourQueueA.Add(contourInfo);
    else
      SpeedContourQueueA.Insert(SpeedContourQueueA.begin(), contourInfo);
    if (!currentContour.stateMachine.value ||
        !BSFixedString_QLength(&currentContour.name) ||
        currentContour != SpeedContourQueueA.data()[0]) {
      if (!bIsInLoad) {
        BSMovementDataChangedEvent event;
        movementEvents.Notify(event);
      }
    }
  }
}
}   // namespace f4m_14161c1b0

// @f4 0x14161ca40
// BShkbAnimationGraph::UpdateHavokState   bshkbanimationgraph.cpp:1143
namespace f4m_14161ca50 {
class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class BShkbAnimationGraph;

class BSBehaviorGraphSwapSingleton {
public:
    bool PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph& graph);
};

extern BSBehaviorGraphSwapSingleton* DAT_145a58600;

struct hkbContext {
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface, hkbAttachmentManager* attachmentManager);
    ~hkbContext();
    uint8_t unk000[0x60];
};

extern "C" __declspec(thread) uint32_t etMemContextS;

class hkbCharacter {
public:
    uint8_t unk000[0x8];
};

struct PhysicsWorld14161ca50 {
    uint8_t unk000[0x30];
    hkbPhysicsInterface* physicsInterface;
};

struct BehaviorGraph14161ca50 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void update(hkbContext* context, float deltaTime);
};

class BShkbAnimationGraph {
public:
    uint8_t unk000[0x1c8];
    hkbCharacter character;
    uint8_t unk1d0[0x188];
    BSSpinLock swapDataLock;
    uint8_t unk360[0x18];
    BehaviorGraph14161ca50* behaviorGraph;
    uint8_t unk380[0x38];
    PhysicsWorld14161ca50* physicsWorld;
    uint8_t unk3c0[0xa];
    bool queuedRelink;
    uint8_t unk3cb[5];

    void BShkbAnimationGraph_UpdateHavokState(float afDeltaTime);
};

struct TlsGuard {
    uint32_t saved;
    TlsGuard(uint32_t val) : saved(etMemContextS) {
        etMemContextS = val;
    }
    ~TlsGuard() {
        etMemContextS = saved;
    }
};

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* l) : lock(l) {
        lock->Lock(0);
    }
    ~SpinLockGuard() {
        if (lock)
            lock->Unlock();
    }
};

void BShkbAnimationGraph::BShkbAnimationGraph_UpdateHavokState(float afDeltaTime)
{
    TlsGuard guard(0x73);

    hkbContext context(
        &character,
        physicsWorld ? physicsWorld->physicsInterface : 0,
        0);

    {
        SpinLockGuard lock(&swapDataLock);
        behaviorGraph->update(&context, afDeltaTime);
    }

    if (queuedRelink)
    {
        DAT_145a58600->PerformQueuedGlobalTransitionRelink(*this);
        queuedRelink = false;
    }
}
}   // namespace f4m_14161ca50

// @f4 0x14161cb50
// BShkbAnimationGraph::GenerateHavokBones   bshkbanimationgraph.cpp:1168
namespace f4m_14161cb60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Entry
{
    uint8_t pad0[0x2];
    uint16_t m2;
    uint8_t pad4[0x4];
    int m8;
    uint8_t mc;
};

struct Object4
{
    uint8_t pad0[0x4];
    int m4;
    uint8_t pad8[0x8];
    Entry m10[1];
    uint8_t pad20[0x18];
    int m38;
};

struct Object3
{
    Object4* m0;
    Entry& getTrack(int i) { return m0->m10[i]; }
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30;
};

struct Object5
{
    uint8_t pad0[0x20];
    void* m20;
};

struct Object6
{
    Object7* m0;
};

struct Object7
{
    uint8_t pad0[0x34];
    short m34;
};

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual unsigned char vf19();
    void BShkbAnimationGraph_GenerateHavokBones();
    uint8_t pad8[0x1c0];
    unsigned char m1c8;
    uint8_t pad1c9[0x2f];
    Object6* m1f8;
    uint8_t pad200[0x40];
    Object5* m240;
    uint8_t pad248[0x58];
    unsigned char m2a0;
    uint8_t pad2a1[0xbf];
    unsigned char m360;
    uint8_t pad361[0x17];
    void* m378;
    uint8_t pad380[0x10];
    Object3* m390;
    uint8_t pad398[0x20];
    Object2* m3b8;
    unsigned short m3c0;
};

void* BShkbAnimationGraph_SyncNonTransControllers(Object*, void*);
void* BShkbAnimationGraph_InterpPose(Object*, int, int);
void* SetNumData(void*, int, void*);
void* BShkbUtils_SyncSceneGraphs(void*, void*, int, void*);
void* hkbContext_ctor(void*, void*, void*, int) throw();
void* hkbContext_dtor(void*) throw();
void* hkbBehaviorGraph_generate(void*, void*, void*, int, float, unsigned char) throw();

struct hkbContext
{
    uint8_t data[96];
    hkbContext(void* a, void* b, int c) throw() { hkbContext_ctor(this, a, b, c); }
    ~hkbContext() throw() { hkbContext_dtor(this); }
};

void Object::BShkbAnimationGraph_GenerateHavokBones()
{
    hkbContext context(&m1c8, m3b8 != 0 ? m3b8->m30 : 0, 0);
    if (m390 != 0)
    {
        Object3* value4 = m390;
        for (int i = 0; i < value4->m0->m4; i++)
        {
            value4->getTrack(i).m8 = 0;
            value4->getTrack(i).mc &= 0xfc;
            if ((value4->getTrack(i).mc & 0xc) != 0)
            {
                value4->getTrack(i).m2 = 0;
            }
        }
        SetNumData(m390, m3c0, m240->m20);
        hkbBehaviorGraph_generate(m378, &context, m390, 0, 0.0f, 0);
    }
    m390->m0->m38 = 0x3f800000;
    BShkbAnimationGraph_SyncNonTransControllers(this, m390);
    BShkbAnimationGraph_InterpPose(this, m3c0, 0);
    unsigned char result6 = vf19();
    if (result6 == 0 && m3c0 != 0)
    {
        BShkbUtils_SyncSceneGraphs((uint8_t*)m1f8->m0 + m1f8->m0->m34, &m2a0, m3c0, &m360);
    }
}
}   // namespace f4m_14161cb60

// @f4 0x14161d130
// BShkbAnimationGraph::GenerateNonTransControllers   bshkbanimationgraph.cpp:3371
namespace f4m_14161d140 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14161d140Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown14161d140Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A Havok object with an intrusive count: the low 16 bits count references, the high 16 bits hold the
// allocation size (0 for objects that are not reference counted).  src: PC_PDB_2019 hkReferencedObject
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk08();
    virtual void Unk10();
    virtual void deleteThisReferencedObject() const;

    uint16_t GetMemSize() const { return reinterpret_cast<const uint16_t*>(&m_memSizeAndRefCount)[1]; }

    void addReference() const
    {
        if (GetMemSize() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue)) != oldValue);
        }
    }

    void removeReference() const
    {
        if (GetMemSize() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue)) != oldValue);
            if ((newValue & 0xffff) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    mutable uint32_t m_memSizeAndRefCount;
};

// A Havok string.  src: PC_PDB_2019 hkStringPtr
class hkStringPtr {
public:
    const char* m_stringAndFlag;
};

// src: PC_PDB_2019 hkaSkeleton (m_floatSlots at 0x58)
class hkaSkeleton : public hkReferencedObject {
public:
    const char* m_name;
    void* m_parentIndicesData;
    int m_parentIndicesSize;
    int m_parentIndicesCapacity;
    void* m_bonesData;
    int m_bonesSize;
    int m_bonesCapacity;
    void* m_referencePoseData;
    int m_referencePoseSize;
    int m_referencePoseCapacity;
    void* m_referenceFloatsData;
    int m_referenceFloatsSize;
    int m_referenceFloatsCapacity;
    hkStringPtr* m_floatSlotsData;
    int m_floatSlotsSize;
    int m_floatSlotsCapacity;
};

// A reference to a Havok object.  src: PC_PDB_2019 0x14161d140 (hkRefPtr)
template <class T>
class Unknown14161d140RefPtr {
public:
    Unknown14161d140RefPtr(const Unknown14161d140RefPtr& other)
    {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        m_pntr = other.m_pntr;
    }
    ~Unknown14161d140RefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
    }

    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }

    T* m_pntr;
};

// src: PC_PDB_2019 hkbCharacterSetup
class hkbCharacterSetup : public hkReferencedObject {
public:
    void* m_retargetingSkeletonMappersData;
    int m_retargetingSkeletonMappersSize;
    int m_retargetingSkeletonMappersCapacity;
    Unknown14161d140RefPtr<const hkaSkeleton> m_animationSkeleton;
};

class NiAVObject;

// src: f4decomp_symbols.json (BShkNonTransformController)
class BShkNonTransformController {
public:
    // src: f4decomp_symbols.json (BShkNonTransformController::Create)
    static BShkNonTransformController* Create(const hkStringPtr& arName, uint32_t auiIndex, NiAVObject* apRoot);
};

// A BSTArray of controllers on the heap allocator.
struct Unknown14161d140ControllerArray {
    void SetAllocSize(uint32_t count)
    {
        Unknown14161d140Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, count, sizeof(BShkNonTransformController*));
    }

    void Add(BShkNonTransformController* const& item)
    {
        Unknown14161d140Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BShkNonTransformController*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BShkNonTransformController**>(allocator.data) + index) BShkNonTransformController*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 hkbCharacter
class hkbCharacter : public hkReferencedObject {
public:
    void* m_nearbyCharactersData;
    int m_nearbyCharactersSize;
    int m_nearbyCharactersCapacity;
    uint64_t m_userData;
    int16_t m_currentLod;
    int16_t m_numTracksInLod;
    void* m_generatorOutput;
    hkStringPtr m_name;
    hkReferencedObject* m_ragdollDriver;
    hkReferencedObject* m_ragdollInterface;
    hkReferencedObject* m_characterControllerDriver;
    hkReferencedObject* m_footIkDriver;
    hkReferencedObject* m_handIkDriver;
    hkReferencedObject* m_dockingDriver;
    hkReferencedObject* m_aiControlDriver;
    Unknown14161d140RefPtr<hkbCharacterSetup> m_setup;
    hkReferencedObject* m_behaviorGraph;
    hkReferencedObject* m_projectData;
    hkReferencedObject* m_animationBindingSet;
    void* m_spatialQueryInterface;
    void* m_world;
    void* m_boneAttachmentsData;
    int m_boneAttachmentsSize;
    int m_boneAttachmentsCapacity;
    void* m_eventQueue;
    void* m_characterLuaState;
    void* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};

// src: PC_PDB_2019 BShkbAnimationGraph (base BSIRagdollDriver)
class BSIRagdollDriver {
public:
    virtual ~BSIRagdollDriver();
};

// src: PC_PDB_2019 BShkbAnimationGraph (base BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted {
    uint32_t uiRefCount;
};

// A BSTArray on the heap allocator, its items not used here.
struct Unknown14161d140Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 BShkbAnimationGraph (base BSTEventSource<...>)
struct Unknown14161d140EventSource {
    Unknown14161d140Array sinks;
    Unknown14161d140Array pendingRegisters;
    Unknown14161d140Array pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

// A BSTSmallArray with room for one local item of type T.  src: PC_PDB_2019 BShkbAnimationGraph
template <class T>
struct Unknown14161d140SmallArray {
    uint32_t capacity : 31;
    uint32_t local : 1;
    T localItem;
    uint32_t size;
};

// One pushed animation state or speed contour: three 8-byte words.
struct Unknown14161d140QueueItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: PC_PDB_2019 BShkbAnimationGraph
class BShkbAnimationGraph : public BSIRagdollDriver, public BSIntrusiveRefCounted {
public:
    // src: f4decomp_symbols.json (BShkbAnimationGraph::KillNonTransControllers)
    void KillNonTransControllers();
    void GenerateNonTransControllers();

    Unknown14161d140EventSource activeGraphIfInactiveEventSource;
    Unknown14161d140EventSource animationGraphEventSource;
    Unknown14161d140EventSource movementDataChangedEventSource;
    Unknown14161d140EventSource subGraphActivationUpdateSource;
    Unknown14161d140EventSource transformDeltaEventSource;
    hkbCharacter CharacterInstance;
    Unknown14161d140Array BoneMappingA;
    Unknown14161d140ControllerArray NonTransControllerA;
    Unknown14161d140Array BoneLODA;
    Unknown14161d140SmallArray<hkReferencedObject*> LoadedEventPayloadA;
    Unknown14161d140SmallArray<Unknown14161d140QueueItem> iStateQueueA;
    Unknown14161d140SmallArray<Unknown14161d140QueueItem> SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2];
    BSSpinLock SwapDataLock;
    const char* ProjectName;
    void* ProjectHandle;
    void* pProjectDBData;
    hkReferencedObject* sphkbBehaviorGraph;
    uint64_t uiHolderID;
    NiAVObject* spSkeletonRoot;
};
// Makes a controller for every float slot of the character's skeleton.
// src: PC_PDB_2019 0x14161d140
void BShkbAnimationGraph::GenerateNonTransControllers()
{
    KillNonTransControllers();
    Unknown14161d140RefPtr<const hkaSkeleton> spSkeleton(CharacterInstance.m_setup->m_animationSkeleton);
    if (spSkeleton) {
        uint32_t count = spSkeleton->m_floatSlotsSize;
        NonTransControllerA.SetAllocSize(count);
        for (uint32_t i = 0; i < count; ++i) {
            BShkNonTransformController* pController = BShkNonTransformController::Create(spSkeleton->m_floatSlotsData[static_cast<int>(i)], i, spSkeletonRoot);
            if (pController) {
                NonTransControllerA.Add(pController);
            }
        }
    }
}
}   // namespace f4m_14161d140

// @f4 0x14161d700
// BShkbAnimationGraph::SetupGeneratorOutputs   bshkbanimationgraph.cpp:3313
namespace f4m_14161d710 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct hkMemoryRouter_14161d710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* heap;
};

inline hkMemoryAllocator* getHeap()
{
    return static_cast<hkMemoryRouter_14161d710*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap;
}

void hkMemoryRouter_easyFree(hkMemoryAllocator* allocator, void* p);

template <typename T>
struct hkArray_14161d710
{
    hkArray_14161d710() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
    ~hkArray_14161d710()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            getAllocator().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Cinfo_14161d710
{
    Cinfo_14161d710() : unk00(1), unk04(0), unk08(0), unk10(0), unk14(0x15), unk28(0) {}

    int unk00;
    int unk04;
    void* unk08;
    int unk10;
    int unk14;
    hkArray_14161d710<int> unk18;
    int unk28;
};

struct Block_14161d710
{
    ~Block_14161d710()
    {
        if (owned)
        {
            void* block = data;
            hkMemoryRouter_easyFree(getHeap(), block);
        }
    }

    void operator delete(void* p)
    {
        getHeap()->blockFree(p, sizeof(Block_14161d710));
    }

    void* data;
    bool owned;
};

Block_14161d710* hkbGeneratorOutput_ctor(void* memory, Cinfo_14161d710* cinfo);

struct Shape_14161d710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    int unk60;
};

struct Collidable_14161d710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Shape_14161d710* unk20;
};

struct Entity_14161d710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    Collidable_14161d710* unk78;
};

void hkbCharacter_getOutputSetupInternal(Entity_14161d710* entity, Cinfo_14161d710* cinfo);
void hkbCharacter_allocateOutput(Entity_14161d710* entity);
void SetNumData(Block_14161d710* block, int flags, Shape_14161d710* shape);

struct Owner_14161d710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    Entity_14161d710 unk1c8;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    Block_14161d710* unk390;
    Block_14161d710* unk398;

    void BShkbAnimationGraph_SetupGeneratorOutputs();
};

void Owner_14161d710::BShkbAnimationGraph_SetupGeneratorOutputs()
{
    delete unk390;
    delete unk398;

    Cinfo_14161d710 cinfo;
    hkbCharacter_getOutputSetupInternal(&unk1c8, &cinfo);
    cinfo.unk10 = unk1c8.unk78->unk20->unk60;

    void* memory = getHeap()->blockAlloc(sizeof(Block_14161d710));
    unk390 = memory ? hkbGeneratorOutput_ctor(memory, &cinfo) : 0;
    memory = getHeap()->blockAlloc(sizeof(Block_14161d710));
    unk398 = memory ? hkbGeneratorOutput_ctor(memory, &cinfo) : 0;

    if (unk390)
    {
        SetNumData(unk390, 0, unk1c8.unk78->unk20);
    }
    if (unk398)
    {
        SetNumData(unk398, 0, unk1c8.unk78->unk20);
    }
    hkbCharacter_allocateOutput(&unk1c8);
}
}   // namespace f4m_14161d710

// @f4 0x141620db0
// BShkbAnimationGraph::ActivateImpl   bshkbanimationgraph.cpp:874
namespace f4m_141620dc0 {
namespace BShkbHkxDB {
    class ProjectDBData;
}

// A Havok behavior character (0xD8 bytes); its members are not modelled here.
class hkbCharacter
{
    std::aligned_storage<0xD8, 8>::type unk000;
};
class hkbPhysicsInterface;
class hkbAttachmentManager;
class BShkbAnimationGraphSwapData;
class hkbGeneratorOutput;
class NiAVObject;

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit (the
// game wraps these context switches in a scope object; the name is reasoned).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// The per-update context a behavior graph runs in.
class hkbContext
{
public:
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface, hkbAttachmentManager* attachmentManager);
    ~hkbContext();

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
};

class hkbBehaviorGraph
{
public:
    virtual ~hkbBehaviorGraph();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void activate(const hkbContext& context);   // 0x38

    std::aligned_storage<0x1a2, 1>::type unk008;
    hkBool m_isActive;                                  // 0x1aa
};

// The game's physics world; the Havok behavior physics interface it hands to behavior contexts is at 0x30 (name reasoned).
class bhkWorld
{
public:
    std::aligned_storage<0x30, 8>::type unk000;
    hkbPhysicsInterface* pBehaviorPhysicsInterface;     // 0x30
};

class BShkbAnimationGraph;

class BSBehaviorGraphSwapSingleton
{
public:
    bool PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph& arGraph);
};

extern BSBehaviorGraphSwapSingleton* DAT_145a58600;

// Bases and members of BShkbAnimationGraph (layout from the 2019 PC symbols; unmodelled members are opaque storage).
class BSIRagdollDriver {
public:
    virtual ~BSIRagdollDriver();
};

struct BSIntrusiveRefCounted {
    unsigned int refCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
struct BSTransformDeltaEvent;
struct BSFlattenedBoneRef;
class BShkNonTransformController;
struct BSBoneLODSetting;

class BShkbAnimationGraph :
    public BSIRagdollDriver,
    public BSIntrusiveRefCounted,
    public BSTEventSource<BSActiveGraphIfInactiveEvent>,
    public BSTEventSource<BSAnimationGraphEvent>,
    public BSTEventSource<BSMovementDataChangedEvent>,
    public BSTEventSource<BSSubGraphActivationUpdate>,
    public BSTEventSource<BSTransformDeltaEvent> {
    hkbCharacter CharacterInstance;
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA;
    BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator> NonTransControllerA;
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;
    std::aligned_storage<24, 8>::type LoadedEventPayloadA;
    std::aligned_storage<40, 8>::type iStateQueueA;
    std::aligned_storage<40, 8>::type SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2];
    BSSpinLock SwapDataLock;
    BSFixedString ProjectName;
    void* ProjectHandle;
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;      // 0x378
    unsigned __int64 uiHolderID;                        // 0x380
    NiAVObject* spSkeletonRoot;                         // 0x388 (NiPointer)
    hkbGeneratorOutput* pOutput;                        // 0x390
    hkbGeneratorOutput* pLastOutput;                    // 0x398
    BShkbAnimationGraphSwapData* pSwapData;             // 0x3A0
    float fTimestep;                                    // 0x3A8
    float fCurrentOutputWeight;                         // 0x3AC
    float fPreviousOutputWeight;                        // 0x3B0
    bhkWorld* pPhysicsWorld;                            // 0x3B8
    unsigned short usNumBones;                          // 0x3C0
    bool bDirtyNonTransTargets;                         // 0x3C2
    bool bIsInLoad;                                     // 0x3C3
    bool bIsInActivate;                                 // 0x3C4
    bool bUpdate;                                       // 0x3C5
    bool bGenerate;                                     // 0x3C6
    bool bUseBoneLOD;                                   // 0x3C7
    bool bControlsGamebryoAnimation;                    // 0x3C8
    bool bFootIKEnabled;                                // 0x3C9
    bool bQueuedRelinkGlobalTransitions;                // 0x3CA

public:
    bool ActivateImpl();
};

// src: PC_PDB_2019 0x141620dc0
bool BShkbAnimationGraph::ActivateImpl()
{
    MemoryContextScope memoryContext(0x73);
    if (sphkbBehaviorGraph.val() && !sphkbBehaviorGraph.val()->m_isActive)
    {
        bIsInActivate = true;
        hkbContext context(&CharacterInstance, pPhysicsWorld ? pPhysicsWorld->pBehaviorPhysicsInterface : 0, 0);
        sphkbBehaviorGraph.val()->activate(context);
        bIsInActivate = false;
        if (pSwapData)
        {
            DAT_145a58600->PerformQueuedGlobalTransitionRelink(*this);
            bQueuedRelinkGlobalTransitions = false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141620dc0

// @f4 0x1416216d0
// BShkbAnimationGraph::ReceiveRequestImpl   bshkbanimationgraph.cpp:1653
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1416216e0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

template <class A, class B> struct BSTTuple;
template <class T> class BSScrapArray;

extern void BSCRC32_GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned next) : previous(etMemContextS) { etMemContextS = next; }
    ~MemoryContext() { etMemContextS = previous; }
};

struct ScatterTable {
    struct Entry {
        BSFixedString key;
        int value;
        Entry *next;
    };
    unsigned pad00, size, freeCount, capacity, freeIndex, pad14;
    Entry *sentinel;
    void *allocatorPad;
    Entry *entries;
    __forceinline bool find(const BSFixedString &key, int &out) const {
        unsigned hash;
        BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        Entry *found = 0;
        if (entries) {
            Entry *e = entries + (hash & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key.pData == key.pData) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool exists = found != 0;
        if (exists)
            out = found->value;
        return exists;
    }
};

namespace BShkbHkxDB {
struct ProjectDBData {
    char pad00[0xa8];
    ScatterTable EventIDMap;
    char padd8[0x150 - 0xd8];
    void *pCharacterData;
};
}

class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbNode;
class hkbEventPayload;
class hkbContext {
public:
    void *contextState[8];
    hkBool m_eventTriggeredTransition;
    void *physics;
    void *attachments;
    hkbContext(hkbCharacter *, hkbPhysicsInterface *, hkbAttachmentManager *) throw();
    ~hkbContext() throw();
};

class hkbEventBase {
public:
    int m_id;
    hkbEventPayload *m_payload;
    hkbEventBase(int id) : m_id(id), m_payload(0) {}
    hkbEventBase(const hkbEventBase &e) : m_id(e.m_id), m_payload(e.m_payload) {}
};
class hkbEvent : public hkbEventBase {
public:
    hkbNode *m_sender;
    hkbEvent(int id) : hkbEventBase(id), m_sender(0) {}
    hkbEvent(const hkbEvent &e) : hkbEventBase(e), m_sender(e.m_sender) {}
};

class hkbBehaviorGraph {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void handleEvent(const hkbContext &context, const hkbEvent e);
    char pad08[0x1aa - 8];
    bool m_isActive;
};

class bhkWorld {
public:
    char listenerData[0x30];
    hkbPhysicsInterface *spBehaviorInterface;
};

class BShkbAnimationGraph {
public:
    char pad000[0x1c8];
    char CharacterInstance[0x358 - 0x1c8];
    BSSpinLock SwapDataLock;
    char pad360[0x370 - 0x360];
    BShkbHkxDB::ProjectDBData *pProjectDBData;
    hkbBehaviorGraph *sphkbBehaviorGraph;
    char pad380[0x3b8 - 0x380];
    bhkWorld *pPhysicsWorld;
    char pad3c0[0x3ca - 0x3c0];
    bool bQueuedRelinkGlobalTransitions;

private:
    void UseContextEventQueue(const hkbContext &arContext, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > *apEventQueue) throw();
    bool ReceiveRequestImpl(const BSFixedString &arRequest, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > *apEventQueue);
};

// src: PC_PDB_2019 0x1416216e0
bool BShkbAnimationGraph::ReceiveRequestImpl(const BSFixedString &arRequest, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > *apEventQueue) {
    bool bHandled = false;
    MemoryContext memoryContext(0x73);
    if (sphkbBehaviorGraph && sphkbBehaviorGraph->m_isActive && !bQueuedRelinkGlobalTransitions) {
        if (pProjectDBData->pCharacterData) {
            int iEventID;
            if (pProjectDBData->EventIDMap.find(arRequest, iEventID)) {
                hkbContext context(reinterpret_cast<hkbCharacter *>(CharacterInstance),
                                   pPhysicsWorld ? pPhysicsWorld->spBehaviorInterface : 0, 0);
                {
                    BSAutoLock<BSSpinLock> lock(SwapDataLock);
                    sphkbBehaviorGraph->handleEvent(context, hkbEvent(iEventID));
                }
                bHandled = context.m_eventTriggeredTransition;
                if (bHandled && apEventQueue)
                    UseContextEventQueue(context, apEventQueue);
            }
        }
    }
    return bHandled;
}
}   // namespace f4m_1416216e0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416268b0
// BShkbAnimationGraph::DeactivateImpl   bshkbanimationgraph.cpp:3020
namespace f4m_1416268c0 {
// The per-thread script-operation flag this routine raises (TLS offset 0x9c0).
extern "C" __declspec(thread) uint32_t g_146a8c9c0;

// Saves the thread flag on construction and restores it on destruction.
struct TlsGuard
{
    uint32_t m_uiSaved;
    TlsGuard(uint32_t uiValue) : m_uiSaved(g_146a8c9c0) { g_146a8c9c0 = uiValue; }
    ~TlsGuard() { g_146a8c9c0 = m_uiSaved; }
};

// The 0x58-byte stack block filled by the constructor and released by the
// destructor.  src: reasoned name
struct ScriptStack
{
    uint8_t m_auBytes[0x58];
};

// The handler stored at owner+0x378; only its slot 0x50 and flag byte are used.
// src: reasoned name
struct Handler
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50(ScriptStack* pStack);   // +0x50
    uint8_t m_auGap08[0x1aa - 8];
    uint8_t m_ucFlag1aa;                      // +0x1aa
};

// The extra object stored at owner+0x3b8.  src: reasoned name
struct Extra
{
    uint8_t m_auGap00[0x30];
    void*   m_pField30;   // +0x30
};

// The script owner.  src: reasoned name
struct Owner
{
    uint8_t  m_auGap000[0x1c8];
    uint8_t  m_object1c8[0x378 - 0x1c8];   // +0x1c8
    Handler* m_pHandler378;                // +0x378
    uint8_t  m_auGap380[0x3b8 - 0x380];
    Extra*   m_pExtra3b8;                  // +0x3b8
};

extern "C" void BShkbAnimationGraph_ResetGeneratingInternals(Owner* self);
extern "C" void hkbContext_ctor(ScriptStack* pStack, void* pSource, void* pObject, uint32_t uiFlags);
extern "C" void hkbContext_dtor(ScriptStack* pStack);
extern "C" void BShkbAnimationGraph_UseContextEventQueue(Owner* self, ScriptStack* pStack, void* pArg);

// Runs the pending script call through the handler, guarded by the thread flag.
// src: reasoned name
bool BShkbAnimationGraph_DeactivateImpl(Owner* self, void* pArg)
{
    TlsGuard guard(0x73);

    if (self->m_pHandler378 != 0 && self->m_pHandler378->m_ucFlag1aa != 0)
    {
        BShkbAnimationGraph_ResetGeneratingInternals(self);

        Extra* pExtra = self->m_pExtra3b8;
        void* pObject = pExtra != 0 ? pExtra->m_pField30 : 0;

        ScriptStack stack;
        hkbContext_ctor(&stack, self->m_object1c8, pObject, 0);

        self->m_pHandler378->v50(&stack);
        BShkbAnimationGraph_UseContextEventQueue(self, &stack, pArg);
        hkbContext_dtor(&stack);
    }

    return true;
}
}   // namespace f4m_1416268c0

// @f4 0x141627070
// BShkbAnimationGraph::RemoveRagdollFromPhysicsWorldImpl   bshkbanimationgraph.cpp:3745
#pragma push_macro("VSLOT")
namespace f4m_141627080 {
// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void hknpBSWorld_markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void hknpBSWorld_unmarkForWrite();   // unmarkForWrite
    void hknpBSWorld_unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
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

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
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

#define VSLOT(n) virtual void VirtualSlot##n();

// stand-in: only the virtual slots used here
class hkbRagdollInterface
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03)
    virtual bool isInWorld() const;     // slot 4 (+0x20)
    VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14)
    virtual void removeFromWorld();     // slot 15 (+0x78)
};

class hkbnpRagdollInterface : public hkbRagdollInterface
{
};

namespace BSRagdollUtils
{
    hkbnpRagdollInterface* GetNPRagdollInterface(hkbRagdollInterface* apRagdollInterface);
}

// stand-in for hkbCharacter (only the members used here)
class hkbCharacter
{
public:
    uint8_t pad00[0x48];
    hkbRagdollInterface* m_ragdollInterface;   // 48
};

class BShkbAnimationGraph
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03)
    virtual bool RemoveRagdollFromPhysicsWorldImpl();   // slot 4 (+0x20)
    VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11)
    virtual void VirtualSlot12(bool abEnable);          // slot 12 (+0x60)

    uint8_t pad008[0x1c8 - 0x8];
    hkbCharacter CharacterInstance;                     // 1C8
    uint8_t pad218[0x3b8 - 0x218];
    bhkWorld* pPhysicsWorld;                            // 3B8
};

// src: PC_PDB_2019 0x141627080
bool BShkbAnimationGraph::RemoveRagdollFromPhysicsWorldImpl()
{
    hkbnpRagdollInterface* pRagdoll = BSRagdollUtils::GetNPRagdollInterface(CharacterInstance.m_ragdollInterface);
    if (pPhysicsWorld && pRagdoll)
    {
        bhkWorldLock lock(pPhysicsWorld, bhkWorldLock::kWrite);
        if (CharacterInstance.m_ragdollInterface->isInWorld())
            CharacterInstance.m_ragdollInterface->removeFromWorld();
        VirtualSlot12(false);
    }
    return pRagdoll && !pRagdoll->isInWorld();
}
}   // namespace f4m_141627080
#pragma pop_macro("VSLOT")

// @f4 0x1416271a0
// BShkbAnimationGraph::InitRagdollImpl   bshkbanimationgraph.cpp:3809
namespace f4m_1416271b0 {
// MemoryManager singleton storage (cbuffer, initialized data) and its init fence (uiinitFence, bss).
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class ScrapHeap {
public:
    void Deallocate(void* apMemory);
};

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// hkString::memCpy: the symbol map names this address hkString::memSet, but its body forwards to memcpy.
void hkString_memCpy(void* dst, const void* src, int n);

class hkbGeneratorOutput {
public:
    enum StandardTracks {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    struct TrackHeader {
        short m_capacity;          // 00
        short m_numData;           // 02
        short m_dataOffset;        // 04: byte offset of the track's data from the start of the Tracks block
        short m_elementSizeBytes;  // 06
        float m_onFraction;        // 08
        char m_flags;              // 0C
        char m_type;               // 0D
    };

    struct TrackMasterHeader {
        int m_numBytes;    // 00
        int m_numTracks;   // 04
        int m_unused08;    // 08
        int m_unused0C;    // 0C
    };

    struct Tracks {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    hkbGeneratorOutput(Tracks* tracks) : m_tracks(tracks), m_deleteTracks(false) {}
    ~hkbGeneratorOutput() {
        if (m_deleteTracks) {
            hkDeallocate(m_tracks);
        }
    }

    bool isValid(int track) const {
        // a track counts as valid only while its header's flag bit 0x10 is clear
        return m_tracks->m_masterHeader.m_numTracks > track && !(m_tracks->m_trackHeaders[track].m_flags & 0x10);
    }
    void* getTrackData(int track) const {
        return reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[track].m_dataOffset;
    }

    // An hkQsTransformf is three vectors: translation, rotation, scale.
    const hkVector4f* getWorldFromModel() const { return static_cast<const hkVector4f*>(getTrackData(TRACK_WORLD_FROM_MODEL)); }
    hkVector4f* accessWorldFromModel() { return static_cast<hkVector4f*>(getTrackData(TRACK_WORLD_FROM_MODEL)); }
    int getNumPoseLocal() const { return isValid(TRACK_POSE) ? m_tracks->m_trackHeaders[TRACK_POSE].m_numData : 0; }
    const hkQsTransformf* getPoseLocal() const { return static_cast<const hkQsTransformf*>(getTrackData(TRACK_POSE)); }
    hkQsTransformf* accessPoseLocal() { return static_cast<hkQsTransformf*>(getTrackData(TRACK_POSE)); }

    Tracks* m_tracks;      // 00
    bool m_deleteTracks;   // 08
};

class hkbBehaviorGraph;
class hkbCharacterSetup;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbContext;

class hkbRagdollDriver {
public:
    void driveToPose(float deltaTime, const hkbContext& context, hkbGeneratorOutput& inOut);
};

// Only the members this unit touches are named; the rest are listed by offset.
class hkbCharacter : public hkReferencedObject {
public:
    void* pUnknown10;                            // 10
    void* pUnknown18;                            // 18
    void* pUnknown20;                            // 20
    void* pUnknown28;                            // 28
    hkbGeneratorOutput* m_generatorOutput;       // 30
    void* pUnknown38;                            // 38
    hkbRagdollDriver* m_ragdollDriver;           // 40
    void* pUnknown48;                            // 48
    void* pUnknown50;                            // 50
    void* pUnknown58;                            // 58
    void* pUnknown60;                            // 60
    void* pUnknown68;                            // 68
    void* pUnknown70;                            // 70
    hkbCharacterSetup* m_setup;                  // 78
    void* pUnknown80;                            // 80
    void* pUnknown88;                            // 88
    void* pUnknown90;                            // 90
    void* pUnknown98;                            // 98
    void* pUnknownA0;                            // A0
    void* pUnknownA8;                            // A8
    void* pUnknownB0;                            // B0
    void* pUnknownB8;                            // B8
    void* pUnknownC0;                            // C0
    void* pUnknownC8;                            // C8
    void* pUnknownD0;                            // D0
};

class hkbContext {
public:
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface, hkbAttachmentManager* attachmentManager);
    ~hkbContext();

    void* pUnknown00;   // 00
    void* pUnknown08;   // 08
    void* pUnknown10;   // 10
    void* pUnknown18;   // 18
    void* pUnknown20;   // 20
    void* pUnknown28;   // 28
    void* pUnknown30;   // 30
    void* pUnknown38;   // 38
    void* pUnknown40;   // 40
    void* pUnknown48;   // 48
    void* pUnknown50;   // 50
    void* pUnknown58;   // 58
};

class bhkWorld {
public:
    void* pUnknown00;                         // 00
    void* pUnknown08;                         // 08
    void* pUnknown10;                         // 10
    void* pUnknown18;                         // 18
    void* pUnknown20;                         // 20
    void* pUnknown28;                         // 28
    hkbPhysicsInterface* pPhysicsInterface;   // 30
};

class BShkbAutoScrapTracks;
class hkbBehaviorGraph;

// `anonymous namespace'::BShkbAutoScrapTracks::BShkbAutoScrapTracks. Declared noalias: it writes only the object it
// builds (and heap memory it allocates), so the caller keeps the built track pointer in a register.
__declspec(noalias) void BShkbAutoScrapTracks_ctor(BShkbAutoScrapTracks* tracks, hkbCharacter* character, hkbBehaviorGraph* behaviorGraph,
                   hkbGeneratorOutput::Tracks* externalBuffer);

// A track buffer on the scrap heap for the character's graph (or an external buffer, which it does not free).
class BShkbAutoScrapTracks {
public:
    // The out-of-line constructor (anonymous namespace, so called by placeholder).
    BShkbAutoScrapTracks(hkbCharacter* character, hkbBehaviorGraph* behaviorGraph, hkbGeneratorOutput::Tracks* externalBuffer) {
        BShkbAutoScrapTracks_ctor(this, character, behaviorGraph, externalBuffer);
    }
    ~BShkbAutoScrapTracks() {
        if (!bExternalBuffer) {
            MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(pTracks);
        }
    }

    hkbGeneratorOutput::Tracks* pTracks;   // 00
    bool bExternalBuffer;                  // 08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class T, unsigned int N>
class BSTSmallArray {
public:
    unsigned int uiCapacity;   // 00: the high bit marks the inline storage
    union {
        T* pHeap;                                     // 08
        __declspec(align(8)) char LocalBuffer[sizeof(T) * N];   // 08: inline storage for N elements
    };
    unsigned int uiSize;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> Sinks;                // 00
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> PendingRegisters;     // 18
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> PendingUnregisters;   // 30
    BSSpinLock Lock;                                                            // 48
    bool bNotifying;                                                            // 50
};

class BSIntrusiveRefCounted {
public:
    volatile unsigned int uiRefCount;
};

class BSIRagdollDriver {
public:
    virtual ~BSIRagdollDriver();                       // 00
    virtual void VirtualSlot01();                      // 01
    virtual void VirtualSlot02();                      // 02
    virtual bool AddRagdollToPhysicsWorldImpl() = 0;   // 03
    virtual bool RemoveRagdollFromPhysicsWorldImpl() = 0;   // 04
    virtual void VirtualSlot05();                      // 05
    virtual void VirtualSlot06() = 0;                  // 06: unnamed; the graph's override resets the ragdoll driver
    virtual void InitRagdollImpl() = 0;                // 07
};

class hkbEventPayload;
class BSFlattenedBoneRef;
class BShkNonTransformController;
class BSBoneLODSetting;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
class BSMovementDataChangedEvent;
class BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class NiAVObject;
class BShkbAnimationGraphSwapData;
namespace BShkbHkxDB {
class ProjectDBData;
}

// src: PC_PDB_2019 (layout)
class BShkbAnimationGraph : public BSIRagdollDriver,
                            public BSIntrusiveRefCounted,
                            public BSTEventSource<BSActiveGraphIfInactiveEvent>,
                            public BSTEventSource<BSAnimationGraphEvent>,
                            public BSTEventSource<BSMovementDataChangedEvent>,
                            public BSTEventSource<BSSubGraphActivationUpdate>,
                            public BSTEventSource<BSTransformDeltaEvent> {
public:
    struct PushediStateInfo {
        int iUnknown00;
        int iUnknown04;
        void* pUnknown08;
    };
    struct PushedSpeedContourInfo {
        void* pUnknown00;
        void* pUnknown08;
        void* pUnknown10;
    };

private:
    virtual bool AddRagdollToPhysicsWorldImpl();
    virtual bool RemoveRagdollFromPhysicsWorldImpl();
    virtual void VirtualSlot06();
    virtual void InitRagdollImpl();

public:
    hkbCharacter CharacterInstance;                                                         // 1C8
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA;                       // 2A0
    BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator> NonTransControllerA;       // 2B8
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;                             // 2D0
    BSTSmallArray<hkRefPtr<hkbEventPayload>, 1> LoadedEventPayloadA;                        // 2E8
    BSTSmallArray<BSTTuple<int, PushediStateInfo>, 1> iStateQueueA;                         // 300
    BSTSmallArray<PushedSpeedContourInfo, 1> SpeedContourQueueA;                            // 328
    float fInterpolationTimeOffsetA[2];                                                     // 350
    BSSpinLock SwapDataLock;                                                                // 358
    BSFixedString ProjectName;                                                              // 360
    void* ProjectHandle;                                                                    // 368
    BShkbHkxDB::ProjectDBData* pProjectDBData;                                              // 370
    hkbBehaviorGraph* sphkbBehaviorGraph;                                                   // 378
    unsigned __int64 uiHolderID;                                                            // 380
    NiAVObject* spSkeletonRoot;                                                             // 388
    hkbGeneratorOutput* pOutput;                                                            // 390
    hkbGeneratorOutput* pLastOutput;                                                        // 398
    BShkbAnimationGraphSwapData* pSwapData;                                                 // 3A0
    float fTimestep;                                                                        // 3A8
    float fCurrentOutputWeight;                                                             // 3AC
    float fPreviousOutputWeight;                                                            // 3B0
    bhkWorld* pPhysicsWorld;                                                                // 3B8
    unsigned short usNumBones;                                                              // 3C0
    bool bDirtyNonTransTargets;                                                             // 3C2
    bool bIsInLoad;                                                                         // 3C3
    bool bIsInActivate;                                                                     // 3C4
    bool bUpdate;                                                                           // 3C5
    bool bGenerate;                                                                         // 3C6
    bool bUseBoneLOD;                                                                       // 3C7
    bool bControlsGamebryoAnimation;                                                        // 3C8
};

// src: PC_PDB_2019 0x1416271b0
void BShkbAnimationGraph::InitRagdollImpl() {
    if (CharacterInstance.m_ragdollDriver && CharacterInstance.m_setup) {
        VirtualSlot06();
        BShkbAutoScrapTracks tracks(&CharacterInstance, sphkbBehaviorGraph, 0);
        hkbGeneratorOutput temp(tracks.pTracks);
        const hkVector4f* sourceWorldFromModel = CharacterInstance.m_generatorOutput->getWorldFromModel();
        hkVector4f* worldFromModel = temp.accessWorldFromModel();
        worldFromModel[0] = sourceWorldFromModel[0];
        worldFromModel[1] = sourceWorldFromModel[1];
        worldFromModel[2] = sourceWorldFromModel[2];
        hkString_memCpy(temp.accessPoseLocal(), CharacterInstance.m_generatorOutput->getPoseLocal(),
                      temp.getNumPoseLocal() * 3 * sizeof(hkVector4f));
        hkbContext context(&CharacterInstance, pPhysicsWorld ? pPhysicsWorld->pPhysicsInterface : 0, 0);
        CharacterInstance.m_ragdollDriver->driveToPose(0.0f, context, temp);
    }
}
}   // namespace f4m_1416271b0

// @f4 0x141629b30
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::ConditionalRemove<<lambda_f239e3f8c8aa1119d9651a6ee780d91a> >   bstarray.h:614
namespace f4m_141629b40 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (a BSTArray over the small-array allocator: its flag word at 0x00 marks the local buffer at
// 0x08; otherwise 0x08 holds the heap block)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QData()
    {
        unsigned char* pBuffer = Allocator::ExtendedBuffer;
        if (*reinterpret_cast<uint32_t*>(pBuffer) & 0x80000000)
            return reinterpret_cast<T*>(pBuffer + 8);
        return *reinterpret_cast<T**>(pBuffer + 8);
    }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : QData()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : QData() + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - QData());
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : QData() + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - QData());
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : QData() + uiIndex);
    }
};

class BShkbAnimationGraph
{
public:
    // A speed contour pushed onto the graph: who pushed it (the key) and its contour.
    struct PushedSpeedContourInfo
    {
        const void* pOwner;          // 0x00
        uint64_t uiContourID;        // 0x08
        const void* pContour;        // 0x10
    };
};

typedef BShkbAnimationGraph::PushedSpeedContourInfo PushedSpeedContourInfo;

// The functor (a lambda in the source) that marks every pushed contour with the key's owner and id.
class PushedSpeedContourMatcher
{
public:
    BSContainer::ForEachResult operator()(const PushedSpeedContourInfo& arInfo, bool& rbRemove) const
    {
        rbRemove = rKey.pOwner == arInfo.pOwner && rKey.uiContourID == arInfo.uiContourID;
        return BSContainer::Continue;
    }

    const PushedSpeedContourInfo& rKey;
};

// The graph's pushed speed contours.
struct PushedSpeedContourArray : public BSTArray<PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >
{
    void BSTArray_ConditionalRemove(const PushedSpeedContourMatcher& aFunctor, bool abRemoveFast);
};

// The array's ConditionalRemove with that functor (a lambda in the source, so the instance keeps its address name):
// removes every contour it marks.
// src: PC_PDB_2019 0x141629b40
void PushedSpeedContourArray::BSTArray_ConditionalRemove(const PushedSpeedContourMatcher& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<PushedSpeedContourInfo> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}
}   // namespace f4m_141629b40

// @f4 0x141629dc0
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::ConstructItems<BShkbAnimationGraph::PushedSpeedContourInfo const &>   bstarray.inl:1352
namespace f4m_141629dd0 {
// The game's 8-byte string handle. Only the copy constructor is needed; it is
// declared so the compiler emits a call bound to the real constructor by name.
class BSFixedString {
public:
    const char* str;
    BSFixedString(const BSFixedString& other);
};

// One 24-byte element: a raw pointer, a string handle and a byte flag.
struct PushedSpeedContourInfo {
    void* field0;
    BSFixedString field8;
    bool field16;

    PushedSpeedContourInfo(const PushedSpeedContourInfo& other)
        : field0(other.field0), field8(other.field8), field16(other.field16) {}
};

// Small-array stand-in: bit 31 of flags says the elements live inline at
// offset 8; otherwise offset 8 holds a pointer to the element block.
struct PushedSpeedContourArray {
    unsigned int flags;
    unsigned int capacity;
    void* storage;

    PushedSpeedContourInfo* data() const {
        return (flags & 0x80000000u)
            ? reinterpret_cast<PushedSpeedContourInfo*>(
                  reinterpret_cast<char*>(const_cast<PushedSpeedContourArray*>(this)) + 8)
            : static_cast<PushedSpeedContourInfo*>(storage);
    }
};

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

void BSTArray_ConstructItems(PushedSpeedContourArray* self, unsigned int index, unsigned int count,
                   const PushedSpeedContourInfo& value)
{
    PushedSpeedContourInfo* dst = &self->data()[index];
    if (count != 0) {
        size_t n = count;
        do {
            new (dst) PushedSpeedContourInfo(value);
            ++dst;
        } while (--n != 0);
    }
}
}   // namespace f4m_141629dd0

// @f4 0x14162aa50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStr   bstscattertable.h:1505
namespace f4m_14162aa60 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arCopy);
    const char* data;
};

class BSTObjectArenaScrapAlloc {
public:
    void* Allocate(unsigned int auiSize) const;
    void* reserved;
};

struct StringBlock {
    StringBlock() : next(0) {}
    char entries[32 * sizeof(BSFixedString)];
    StringBlock* next;
};

class StringArena : public BSTObjectArenaScrapAlloc {
public:
    __forceinline void Add(const BSFixedString& arItem) {
        if (!tail || write == reinterpret_cast<BSFixedString*>(tail->entries) + 32) {
            StringBlock* pBlock = freeBlocks;
            if (pBlock) {
                freeBlocks = pBlock->next;
            } else {
                pBlock = static_cast<StringBlock*>(Allocate(sizeof(StringBlock)));
            }
            StringBlock* pNew = pBlock ? new (pBlock) StringBlock : 0;
            if (pNew) {
                *tailLink = pNew;
                tailLink = &pNew->next;
            }
            tail = pNew;
            write = reinterpret_cast<BSFixedString*>(pNew);
            if (!read)
                read = reinterpret_cast<BSFixedString*>(pNew);
        }
        BSFixedString* pSlot = write;
        ++count;
        ++write;
        if (pSlot)
            new (pSlot) BSFixedString(arItem);
    }

    StringBlock* head;
    StringBlock** tailLink;
    StringBlock* tail;
    StringBlock* freeBlocks;
    BSFixedString* write;
    BSFixedString* read;
    unsigned int count;
};

struct PublishChannelsFunctor {
    StringArena* pArena;
};

struct ChannelEntry {
    BSFixedString key;
    int value;
    ChannelEntry* next;
};

struct ChannelIterator {
    ChannelEntry* cur;
    ChannelEntry* limit;
};

class ChannelTable {
public:
    void ForEachImpl(const PublishChannelsFunctor& aFunctor) const;

    __forceinline ChannelIterator Begin() const {
        ChannelIterator it = { 0, 0 };
        if (entries) {
            it.limit = entries + capacity;
            it.cur = entries;
            bool found = false;
            while (!found && it.cur < it.limit) {
                if (it.cur->next) found = true; else ++it.cur;
            }
        }
        return it;
    }

    __forceinline ChannelIterator End() const {
        ChannelIterator it = { 0, 0 };
        if (entries) {
            it.limit = entries + capacity;
            it.cur = it.limit;
        }
        return it;
    }

    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeList;
    uint32_t freeCount;
    void* sentinel;
    void* allocator;
    ChannelEntry* entries;
};

// src: PC_PDB_2019 0x14162aa60
void ChannelTable::ForEachImpl(const PublishChannelsFunctor& aFunctor) const
{
    ChannelIterator it = Begin();
    ChannelEntry* pEnd = entries ? entries + capacity : 0;
    while (it.cur != pEnd) {
        aFunctor.pArena->Add(it.cur->key);
        do {
            ++it.cur;
        } while (it.cur < it.limit && !it.cur->next);
    }
}
}   // namespace f4m_14162aa60

// @f4 0x14162bba0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:962
namespace f4m_14162bbb0 {
// src: reasoned name unknown; kept as the placeholder.

class BSFixedString {
public:
    ~BSFixedString();
    void* pString;
};

class ScrapHeap {
public:
    void Deallocate(void* apMemory);
};

// The heap block of a scrap-heap array.
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiCapacity;
};

void BSTArrayBase_dtor(BSTArrayBase* apArray);

// A scrap-heap array: frees its block when destroyed.
template <class T>
class ScrapArray14162bbb0 : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~ScrapArray14162bbb0()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// Saved look-at modifier state: two arrays of saved values.
struct SavedLookAtData14162bbb0 {
    uint8_t unk00[0x10];
    ScrapArray14162bbb0<uint32_t> First;
    ScrapArray14162bbb0<uint32_t> Second;
};

// One slot: key, value and the chain link (null when the slot is empty).
struct Entry14162bbb0 {
    BSFixedString key;
    SavedLookAtData14162bbb0 value;
    Entry14162bbb0* pNext;
};

typedef void Visitor14162bbb0(const BSFixedString&, const SavedLookAtData14162bbb0&);

// A scatter table of saved look-at data on the scrap heap.
struct Table14162bbb0 {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    ScrapHeap* pHeap;
    Entry14162bbb0* pEntries;

    void BSTScatterTableBase_KillTable(Visitor14162bbb0& arFunctor, bool abFreeMemory);
};

// Calls the functor on every entry and destroys it; optionally frees the entry block. The table ends up empty.
void Table14162bbb0::BSTScatterTableBase_KillTable(Visitor14162bbb0& arFunctor, bool abFreeMemory)
{
    Entry14162bbb0* pEntry = pEntries;
    if (pEntry) {
        uint32_t uiCount = uiSize;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                arFunctor(pEntry->key, pEntry->value);
                pEntry->pNext = 0;
                pEntry->~Entry14162bbb0();
            }
            ++pEntry;
        }
        if (abFreeMemory) {
            pHeap->Deallocate(pEntries);
            uiSize = 0;
            pEntries = 0;
        }
    } else {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace f4m_14162bbb0

// @f4 0x14162c130
// `anonymous namespace'::ReadNodeData<float>   bshkbanimationgraph.cpp:2553
namespace f4m_14162c140 {
class BSFixedString {
public:
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *data;
};
extern void BSCRC32_GenerateCRC(unsigned *, const char *, unsigned);
extern void BSTScatterTableBase_Rehash(void *);

struct ScatterTable {
  void *vptr;
  struct Entry {
    BSFixedString key;
    float value;
    Entry *next;
    Entry(const BSFixedString &k, const float &v, Entry *n) : key(k), value(v), next(n) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline void insert(const BSFixedString &key, const float &value) {
    unsigned secondHash;
    BSCRC32_GenerateCRC(&secondHash, key.data, 0);
    const unsigned hash = secondHash;
    for (;;) {
      Entry *cells = entries;
      if (cells) {
        Entry *entry = cells + (size_t(hash) & (capacity - 1));
        if (!entry->next) {
          new (entry) Entry(key, value, sentinel);
          --freeCount;
          break;
        }
        if (updateExisting(entry, key, value))
          break;
        Entry *slot = getFree(cells);
        if (slot) {
          unsigned homeHash;
          BSCRC32_GenerateCRC(&homeHash, entry->key.data, 0);
          Entry *home = cells + (size_t(homeHash) & (capacity - 1));
          if (entry == home) {
            new (slot) Entry(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            new (entry) Entry(key, value, sentinel);
          }
          break;
        }
      }
      BSTScatterTableBase_Rehash(&metadata);
    }
  }
  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, const BSFixedString &key, const float &value) {
    do {
      if (entry->key.data == key.data) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
  __forceinline bool find(const BSFixedString &key, float &out) const {
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key.data, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key.data == key.data) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      out = found->value;
    return exists;
  }
};

class IAnimationStreamRead {
public:
  virtual ~IAnimationStreamRead();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void ReadFloat(float &);
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void ReadString(BSFixedString &);
};

typedef ScatterTable ScrapHashMap;

namespace {
// src: PC_PDB_2019 0x14162c140
void ReadNodeData(IAnimationStreamRead &arReadFrom, ScrapHashMap &arDataMap,
                  unsigned auiNumItems) {
  BSFixedString readDataName;
  for (unsigned i = 0; i < auiNumItems; ++i) {
    float readData;
    arReadFrom.ReadString(readDataName);
    arReadFrom.ReadFloat(readData);
    float oldValue;
    arDataMap.find(readDataName, oldValue);
    arDataMap.insert(readDataName, readData);
  }
}
}
}   // namespace f4m_14162c140

// @f4 0x14162f020
// hkArrayUtil::constructWithArray<hkaSkeleton::Partition>   hkarrayutil.inl:52
namespace f4m_14162f030 {
class hkStringPtr
{
public:
	hkStringPtr(const hkStringPtr& strRef);
	const char* m_stringAndFlag;
};

class hkaSkeleton
{
public:
	struct Partition
	{
		hkStringPtr m_name;          // 00
		int16_t m_startBoneIndex;    // 08
		int16_t m_numBones;          // 0A
	};
};

namespace hkTrait { template <int B> struct TraitBool {}; }

struct hkArrayUtil
{
	template <class T> static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x14162f030
template <>
void hkArrayUtil::constructWithArray<hkaSkeleton::Partition>(hkaSkeleton::Partition* t, int n, const hkaSkeleton::Partition* tcopy, hkTrait::TraitBool<0>)
{
	for (int i = 0; i < n; ++i)
		::new (t + i) hkaSkeleton::Partition(tcopy[i]);
}
}   // namespace f4m_14162f030

// @f4 0x14162f080
// hkArrayUtil::constructWithArray<hkStringPtr>   hkarrayutil.inl:52
namespace f4m_14162f090 {
class hkStringPtr {
public:
  hkStringPtr();
  hkStringPtr(const hkStringPtr& other);
};

inline void* operator new(size_t, void* address) { return address; }
inline void operator delete(void*, void*) {}

void hkArrayUtil_constructWithArray(int64_t argument1,uint32_t argument2,int64_t argument3)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    const char* delta = (const char*)(argument3 - argument1);
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        new ((void*)argument1) hkStringPtr(*(const hkStringPtr*)(delta + argument1));
      }
      argument1 = argument1 + 8;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_14162f090

// @f4 0x14162f0d0
// hkArrayUtil::constructWithArray<hkaBone>   hkarrayutil.inl:52
namespace f4m_14162f0e0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkBool
{
public:
    char m_bool;
};

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;
};

class hkaBone
{
public:
    hkaBone(const hkaBone& other) { *this = other; }

    hkaBone& operator=(const hkaBone& other)
    {
        if (this == &other)
            return *this;
        m_name = other.m_name;
        m_lockTranslation = other.m_lockTranslation;
        return *this;
    }

    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkArrayUtil
{
public:
    // Copy-constructs n objects in place from tcopy[0..n).
    // src: PC_PDB_2019 0x14162f0e0
    template<typename T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<false>)
    {
        for (int i = 0; i < n; ++i)
        {
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy[i]);
        }
    }
};

template void hkArrayUtil::constructWithArray<hkaBone>(hkaBone* t, int n, const hkaBone* tcopy, hkTrait::TraitBool<false>);
}   // namespace f4m_14162f0e0

// @f4 0x141634180
// hkaSkeleton::hkaSkeleton   hkaskeleton.inl:24
namespace f4m_141634190 {
// hkaSkeleton copy constructor (src: RTTI vtable ??_7hkaSkeleton@@6B@).
// Havok container code written out from the game: every hkArray member is
// copied with the POD or non-POD hkArray copy rules.

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

static inline hkMemoryAllocator& ContainerHeap() { return hkContainerHeapAllocator_s_alloc; }

struct hkResult { int m_enum; };

void hkArrayUtil_reserve(hkResult* out, hkMemoryAllocator* alloc, void* array, int numElements, int sizeElem);

class hkStringPtr
{
public:
	hkStringPtr() { hkStringPtr_ctor(); }
	hkStringPtr(const hkStringPtr& s) { hkStringPtr_ctor_2(s); }
	~hkStringPtr() { hkStringPtr_dtor(); }
	hkStringPtr& operator=(const hkStringPtr& s) { hkStringPtr_op_assign(s); return *this; }

	void hkStringPtr_ctor();
	void hkStringPtr_ctor_2(const hkStringPtr& s);
	void hkStringPtr_dtor();
	void hkStringPtr_op_assign(const hkStringPtr& s);

	const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
	hkReferencedObject(const hkReferencedObject&) { m_memSizeAndRefCount = 0xffff0001; }
	virtual ~hkReferencedObject();
	virtual void unk08();
	virtual void unk10();
	virtual void deleteThisReferencedObject();

	void addReference()
	{
		if (m_memSize != 0)
		{
			long oldValue;
			long newValue;
			do
			{
				oldValue = m_refCountValue;
				newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
			} while (_InterlockedCompareExchange(&m_refCountValue, newValue, oldValue) != oldValue);
		}
	}

	void removeReference()
	{
		if (m_memSize != 0)
		{
			long oldValue;
			long newValue;
			do
			{
				oldValue = m_refCountValue;
				newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
			} while (_InterlockedCompareExchange(&m_refCountValue, newValue, oldValue) != oldValue);
			if ((uint16_t)newValue == 0)
				deleteThisReferencedObject();
		}
	}

	union
	{
		uint32_t m_memSizeAndRefCount;
		long m_refCountValue;
		struct
		{
			uint16_t m_refCount;
			uint16_t m_memSize;
		};
	};
};

template <class T>
class hkRefPtr
{
public:
	hkRefPtr(const hkRefPtr& rp)
	{
		if (rp.m_pntr)
			rp.m_pntr->addReference();
		m_pntr = rp.m_pntr;
	}
	~hkRefPtr()
	{
		if (m_pntr)
			m_pntr->removeReference();
		m_pntr = 0;
	}
	T* m_pntr;
};

class hkLocalFrame : public hkReferencedObject
{
};

class hkVector4
{
public:
	hkVector4& operator=(const hkVector4& v) { m_quad = v.m_quad; return *this; }
	__m128 m_quad;
};

class hkQuaternion
{
public:
	hkQuaternion& operator=(const hkQuaternion& q) { m_vec = q.m_vec; return *this; }
	hkVector4 m_vec;
};

struct hkQsTransform
{
	hkVector4 m_translation;
	hkQuaternion m_rotation;
	hkVector4 m_scale;
};

struct hkaBone
{
	hkaBone(const hkaBone& b) { *this = b; }
	hkaBone& operator=(const hkaBone& b)
	{
		if (this != &b)
		{
			m_name = b.m_name;
			m_lockTranslation = b.m_lockTranslation;
		}
		return *this;
	}
	hkStringPtr m_name;
	bool m_lockTranslation;
};

struct hkaSkeletonLocalFrameOnBone
{
	hkaSkeletonLocalFrameOnBone& operator=(const hkaSkeletonLocalFrameOnBone& o) { hkaSkeleton_LocalFrameOnBone_op_assign(o); return *this; }
	void hkaSkeleton_LocalFrameOnBone_op_assign(const hkaSkeletonLocalFrameOnBone& o);

	hkRefPtr<hkLocalFrame> m_localFrame;
	int16_t m_boneIndex;
};

struct hkaSkeletonPartition
{
	hkStringPtr m_name;
	int16_t m_startBoneIndex;
	int16_t m_numBones;
};

template <class T>
class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

	hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkaSkeleton : public hkReferencedObject
{
public:
	hkaSkeleton(const hkaSkeleton& skel);
	virtual ~hkaSkeleton();

	hkStringPtr m_name;
	hkArray<int16_t> m_parentIndices;
	hkArray<hkaBone> m_bones;
	hkArray<hkQsTransform> m_referencePose;
	hkArray<float> m_referenceFloats;
	hkArray<hkStringPtr> m_floatSlots;
	hkArray<hkaSkeletonLocalFrameOnBone> m_localFrames;
	hkArray<hkaSkeletonPartition> m_partitions;
};


hkaSkeleton::hkaSkeleton(const hkaSkeleton& skel) : hkReferencedObject(skel)
{
	m_name = skel.m_name;

	// parent indices (plain data)
	{
		hkArray<int16_t>& a = m_parentIndices;
		const hkArray<int16_t>& s = skel.m_parentIndices;
		int capacity = a.getCapacity();
		if (capacity < s.m_size)
		{
			if ((a.m_capacityAndFlags & 0x80000000) == 0)
				ContainerHeap().bufFree(a.m_data, capacity * int(sizeof(int16_t)));
			int numBytes = s.m_size * int(sizeof(int16_t));
			a.m_data = (int16_t*)ContainerHeap().bufAlloc(numBytes);
			a.m_capacityAndFlags = numBytes / int(sizeof(int16_t));
		}
		a.m_size = s.m_size;
		{
			int n = a.m_size;
			const int16_t* src = s.m_data;
			int16_t* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
	}

	// bones
	{
		hkArray<hkaBone>& a = m_bones;
		const hkArray<hkaBone>& s = skel.m_bones;
		int oldSize = a.m_size;
		int newSize = s.m_size;
		int copiedSize = newSize;
		if (newSize > oldSize)
			copiedSize = oldSize;
		int capacity = a.getCapacity();
		if (capacity < newSize)
		{
			int cap2 = 2 * capacity;
			hkResult res;
			hkArrayUtil_reserve(&res, &ContainerHeap(), &a, newSize < cap2 ? cap2 : newSize, sizeof(hkaBone));
		}
		{
			hkaBone* p = a.m_data + newSize;
			int n = oldSize - newSize;
			for (int i = n - 1; i >= 0; --i)
				p[i].~hkaBone();
		}
		{
			int n = copiedSize;
			const hkaBone* src = s.m_data;
			hkaBone* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
		{
			const hkaBone* src = s.m_data + copiedSize;
			int n = newSize - copiedSize;
			hkaBone* p = a.m_data + copiedSize;
			for (int i = 0; i < n; ++i)
				new (&p[i]) hkaBone(src[i]);
		}
		a.m_size = newSize;
	}

	// reference pose (plain data)
	{
		hkArray<hkQsTransform>& a = m_referencePose;
		const hkArray<hkQsTransform>& s = skel.m_referencePose;
		int capacity = a.getCapacity();
		if (capacity < s.m_size)
		{
			if ((a.m_capacityAndFlags & 0x80000000) == 0)
				ContainerHeap().bufFree(a.m_data, capacity * int(sizeof(hkQsTransform)));
			int numBytes = s.m_size * int(sizeof(hkQsTransform));
			a.m_data = (hkQsTransform*)ContainerHeap().bufAlloc(numBytes);
			a.m_capacityAndFlags = numBytes / int(sizeof(hkQsTransform));
		}
		a.m_size = s.m_size;
		{
			int n = a.m_size;
			const hkQsTransform* src = s.m_data;
			hkQsTransform* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
	}

	// reference floats (plain data)
	{
		hkArray<float>& a = m_referenceFloats;
		const hkArray<float>& s = skel.m_referenceFloats;
		int capacity = a.getCapacity();
		if (capacity < s.m_size)
		{
			if ((a.m_capacityAndFlags & 0x80000000) == 0)
				ContainerHeap().bufFree(a.m_data, capacity * int(sizeof(float)));
			int numBytes = s.m_size * int(sizeof(float));
			a.m_data = (float*)ContainerHeap().bufAlloc(numBytes);
			a.m_capacityAndFlags = numBytes / int(sizeof(float));
		}
		a.m_size = s.m_size;
		{
			int n = a.m_size;
			const float* src = s.m_data;
			float* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
	}

	// float slot names
	{
		hkArray<hkStringPtr>& a = m_floatSlots;
		const hkArray<hkStringPtr>& s = skel.m_floatSlots;
		int oldSize = a.m_size;
		int newSize = s.m_size;
		int copiedSize = newSize > oldSize ? oldSize : newSize;
		int capacity = a.getCapacity();
		if (capacity < newSize)
		{
			int cap2 = 2 * capacity;
			hkResult res;
			hkArrayUtil_reserve(&res, &ContainerHeap(), &a, newSize < cap2 ? cap2 : newSize, sizeof(hkStringPtr));
		}
		{
			hkStringPtr* p = a.m_data + newSize;
			int n = oldSize - newSize;
			for (int i = n - 1; i >= 0; --i)
				p[i].~hkStringPtr();
		}
		{
			int n = copiedSize;
			const hkStringPtr* src = s.m_data;
			hkStringPtr* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
		{
			const hkStringPtr* src = s.m_data + copiedSize;
			hkStringPtr* p = a.m_data + copiedSize;
			int n = newSize - copiedSize;
			for (int i = 0; i < n; ++i)
				new (&p[i]) hkStringPtr(src[i]);
		}
		a.m_size = newSize;
	}

	// local frames
	{
		hkArray<hkaSkeletonLocalFrameOnBone>& a = m_localFrames;
		const hkArray<hkaSkeletonLocalFrameOnBone>& s = skel.m_localFrames;
		int oldSize = a.m_size;
		int newSize = s.m_size;
		int copiedSize = newSize > oldSize ? oldSize : newSize;
		int capacity = a.getCapacity();
		if (capacity < newSize)
		{
			int cap2 = 2 * capacity;
			hkResult res;
			hkArrayUtil_reserve(&res, &ContainerHeap(), &a, newSize < cap2 ? cap2 : newSize, sizeof(hkaSkeletonLocalFrameOnBone));
		}
		{
			hkaSkeletonLocalFrameOnBone* p = a.m_data + newSize;
			int n = oldSize - newSize;
			for (int i = n - 1; i >= 0; --i)
				p[i].~hkaSkeletonLocalFrameOnBone();
		}
		{
			int n = copiedSize;
			const hkaSkeletonLocalFrameOnBone* src = s.m_data;
			hkaSkeletonLocalFrameOnBone* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
		{
			const hkaSkeletonLocalFrameOnBone* src = s.m_data + copiedSize;
			int n = newSize - copiedSize;
			hkaSkeletonLocalFrameOnBone* p = a.m_data + copiedSize;
			for (int i = 0; i < n; ++i)
				new (&p[i]) hkaSkeletonLocalFrameOnBone(src[i]);
		}
		a.m_size = newSize;
	}

	// partitions
	{
		hkArray<hkaSkeletonPartition>& a = m_partitions;
		const hkArray<hkaSkeletonPartition>& s = skel.m_partitions;
		int oldSize = a.m_size;
		int newSize = s.m_size;
		int copiedSize = newSize > oldSize ? oldSize : newSize;
		int capacity = a.getCapacity();
		if (capacity < newSize)
		{
			int cap2 = 2 * capacity;
			hkResult res;
			hkArrayUtil_reserve(&res, &ContainerHeap(), &a, newSize < cap2 ? cap2 : newSize, sizeof(hkaSkeletonPartition));
		}
		{
			hkaSkeletonPartition* p = a.m_data + newSize;
			int n = oldSize - newSize;
			for (int i = n - 1; i >= 0; --i)
				p[i].~hkaSkeletonPartition();
		}
		{
			int n = copiedSize;
			const hkaSkeletonPartition* src = s.m_data;
			hkaSkeletonPartition* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
		{
			const hkaSkeletonPartition* src = s.m_data + copiedSize;
			int n = newSize - copiedSize;
			hkaSkeletonPartition* p = a.m_data + copiedSize;
			for (int i = 0; i < n; ++i)
				new (&p[i]) hkaSkeletonPartition(src[i]);
		}
		a.m_size = newSize;
	}
}
}   // namespace f4m_141634190

// @f4 0x141634e50
// BSTArray<BShkbUtils::SavedActiveTransitionInfo,BSScrapArrayAllocator>::~BSTArray<BShkbUtils::SavedActiveTransitionInfo,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141634e60 {
// An interned string.  src: RTTI / modding community
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// A 72-byte record with four strings.
struct StringRecord {
    uint64_t unk00;
    BSFixedString unk08;
    uint64_t unk10;
    BSFixedString unk18;
    uint64_t unk20;
    BSFixedString unk28;
    BSFixedString unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// The block of a BSScrapArray, taken from a scrap heap.  src: modding community
struct BSScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

// A scrap-heap array of string records.  src: modding community (BSScrapArray)
struct StringRecordArray : BSScrapArrayAllocator, BSTArrayBase {
    ~StringRecordArray();
};

// src: reasoned name (the destructor of a BSScrapArray of these records)
// Destroys every record, returns the block to the scrap heap and empties the array.
StringRecordArray::~StringRecordArray()
{
    if (data) {
        StringRecord* records = static_cast<StringRecord*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            records[i].~StringRecord();
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_141634e60

// @f4 0x141634ee0
// BSTArray<BShkbUtils::SavedIntervalTransitionInfo,BSScrapArrayAllocator>::~BSTArray<BShkbUtils::SavedIntervalTransitionInfo,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141634ef0 {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamePair {
    BSFixedString first;
    BSFixedString second;
    uint64_t unk10;
};

struct ScrapAllocator;
void BSScrapArrayAllocator_Deallocate(ScrapAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

struct NamePairArray {
    void BSTArray_dtor();

    void* heap;
    NamePair* data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase base;
};

// Destroys every pair and releases the storage.
void NamePairArray::BSTArray_dtor() {
    NamePair* items = data;
    if (items) {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~NamePair();
        }
        BSScrapArrayAllocator_Deallocate(reinterpret_cast<ScrapAllocator*>(this));
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141634ef0

// @f4 0x141635ce0
// BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<BSFixedString,BShkbUtils::SavedLookAtModifierData>,BSTObjectArenaScrap   bstobjectarena.h:149
namespace f4m_141635cf0 {
// src: PC_PDB_2019 0x141635cf0

extern "C" void BSTArrayBase_dtor(BSTArrayBase* self);

class BSFixedString {
public:
    void* data;
    ~BSFixedString();
};

class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* pData;
    uint32_t uiCap;
    void Deallocate();
};

struct BSTArrayBaseWithDtor : public BSTArrayBase {
    __forceinline ~BSTArrayBaseWithDtor() {
        BSTArrayBase_dtor(this);
    }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBaseWithDtor {
public:
    __forceinline ~BSScrapArray() {
        if (pData) {
            Deallocate();
            size = 0;
        }
    }
};

namespace BShkbUtils {
struct SavedLookAtModifierBoneData;
struct SavedLookAtModifierData {
    bool bPrevLookAtTarget;
    bool bTargetOutsideLimitsPrev;
    bool bUseCustomRefPose;
    float fRefPoseGain;
    bool bSnapToTarget;
    BSScrapArray<SavedLookAtModifierBoneData> bonesA;
    BSScrapArray<SavedLookAtModifierBoneData> eyeBonesA;
};
}

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class ScrapHeap {
public:
    void* Allocate(size_t size, size_t align);
    void Deallocate(void* p);
};

class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
    ~BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void* Allocate(uint32_t auiSize) const;
    void Deallocate(void* apMemory) const;
};

template <uint32_t Align>
struct BSTObjectArenaScrapAlignAlloc : public BSTObjectArenaScrapAllocBase {
    __forceinline void Deallocate(void* apMemory) const {
        pScrapHeap->Deallocate(apMemory);
    }
};

struct BSTObjectArenaHeapAlloc {
    void* Allocate(uint32_t auiSize) const;
    void Deallocate(void* apMemory) const;
};

template <class T, class AllocT, uint32_t PageCount>
class BSTObjectArena : public AllocT {
public:
    static const size_t BufferSizeC = PageCount * sizeof(T);

    struct Page {
        char cBuffer[BufferSizeC];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    __forceinline void FreeHeadPage(bool abFreeMemory) {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (abFreeMemory) {
            this->Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    __forceinline void PopFront(bool abFreeMemory = false) {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        char* endBuf = pHead->cBuffer + BufferSizeC;
        if (pCurrHeadPos >= endBuf) {
            FreeHeadPage(abFreeMemory);
        }
        --Size;
    }

    __forceinline void ClearImpl(bool abFreeMemory) {
        while (Size != 0) {
            PopFront(abFreeMemory);
        }
        while (pHead != 0) {
            FreeHeadPage(abFreeMemory);
        }
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        if (abFreeMemory) {
            while (pAvail != 0) {
                Page* next = pAvail->pNext;
                this->Deallocate(pAvail);
                pAvail = next;
            }
        }
    }

    void Clear(bool abFreeMemory = false);

    __forceinline char* ObtainAddPosition() {
        if (!pCurr || pCurrAddPos == pCurr->cBuffer + BufferSizeC) {
            Page* page = pAvail;
            if (page) {
                pAvail = page->pNext;
            } else {
                page = static_cast<Page*>(this->Allocate(sizeof(Page)));
            }
            if (page) {
                page->pNext = 0;
                *ppTail = page;
                ppTail = &page->pNext;
            } else {
                page = 0;
            }
            pCurr = page;
            pCurrAddPos = reinterpret_cast<char*>(page);
            if (!pCurrHeadPos) {
                pCurrHeadPos = reinterpret_cast<char*>(page);
            }
        }
        char* pos = pCurrAddPos;
        ++Size;
        pCurrAddPos = pos + sizeof(T);
        return pos;
    }

    __forceinline void AddInline(const T& arItem) {
        char* pos = ObtainAddPosition();
        if (pos) {
            ::new (pos) T(arItem);
        }
    }

    ~BSTObjectArena();
};

typedef BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData> LookAtTuple;

template <>
BSTObjectArena<LookAtTuple, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena() {
    ClearImpl(true);
}
}   // namespace f4m_141635cf0

// @f4 0x1416367d0
// BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1416367e0 {
// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
// Its base: holds the scrap heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase  // src: PC_PDB_2019 0x141b13890
    ~BSTObjectArenaScrapAllocBase();

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;
};

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // BSFixedString::~BSFixedString  // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();
    void* data;
};

namespace BShkbUtils {
    // A behavior transition saved while it is active (0x48 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
    struct SavedActiveTransitionInfo {
        void* unk00;
        BSFixedString unk08;
        void* unk10;
        BSFixedString unk18;
        void* unk20;
        BSFixedString unk28;
        BSFixedString unk30;
        uint8_t pad38[0x10];
    };
}

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();

    // Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
    void ClearFront(bool freePages)
    {
        front->~T();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }

    // Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
    void Clear(bool freePages)
    {
        while (size) {
            ClearFront(freePages);
        }
        while (head) {
            Page* next = head->next;
            if (head == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(head);
            } else {
                head->next = this->freePages;
                this->freePages = head;
            }
            head = next;
        }
        last = 0;
        back = 0;
        front = 0;
        tail = &head;
        if (freePages) {
            while (this->freePages) {
                Page* next = this->freePages->next;
                this->Deallocate(this->freePages);
                this->freePages = next;
            }
        }
    }

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Frees every item and page.  src: PC_PDB_2019 0x1416367e0
template <>
BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace f4m_1416367e0

// @f4 0x141637540
// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedLookAtModifierData,BSTScatterTableDefaultK   bstscattertable.h:73
namespace f4m_141637550 {
void BSTArrayBase_dtor(BSTArrayBase* base);

// BSTArrayBase with its out-of-line destructor (not declared in the shared header yet).
struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { BSTArrayBase_dtor(this); }
};

class ScrapHeap;

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pAllocator;
    void* data;
    unsigned int capacity;
};

template <class T>
class BSScrapArray
{
public:
    ~BSScrapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBaseOwner base;
};

class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

template <class Key, class Value>
struct BSTTuple
{
    Key first;
    Value second;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    BSTTuple<Key, Value> Value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

namespace BShkbUtils {

struct SavedLookAtModifierData
{
    unsigned __int64 uiModifierKey;
    unsigned __int64 uiTargetKey;
    BSScrapArray<float> TargetGainsA;
    BSScrapArray<float> BoneGainsA;
};

}

// src: PC_PDB_2019 0x141637550
template struct BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedLookAtModifierData, BSTScatterTableDefaultKVStorage>;
}   // namespace f4m_141637550

// @f4 0x141637f90
// hkLocalArray<short>::~hkLocalArray<short>   hklocalarray.h:54
namespace f4m_141637fa0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<short>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace f4m_141637fa0

// @f4 0x141638530
// `anonymous namespace'::GraphPhysicsStepListener::~GraphPhysicsStepListener
namespace f4m_141638540 {

// Tears down a world-step listener that keeps a fixed table of animation-graph references and two arrays.

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Reference-count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefCountPolicy::Release(object);
        }
    }

    T* object;
};

// A Havok behavior graph wrapper.  src: PC_PDB_2019
class BShkbAnimationGraph {
public:
    virtual void DeleteThis(uint32_t flags);

    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();
};

template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = this->size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        this->Deallocate();
        this->size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

// Notified by the physics world on every step.  src: RTTI
class bhkIWorldStepListener {
public:
    virtual ~bhkIWorldStepListener() {}
};

// src: reasoned name (an animation-graph step listener; the class is not identified yet)
class Unknown141638540 {
public:
    ~Unknown141638540();

    bhkIWorldStepListener listener;
    uint64_t unk08;
    uint64_t unk10;
    BSTSmartPointer<BShkbAnimationGraph> graphs[30];
    BSTArray<BSTSmartPointer<BShkbAnimationGraph>, BSTArrayHeapAllocator> graphArray;
    uint64_t unk120;
    BSTArray<uint32_t, BSTArrayHeapAllocator> values;
};

Unknown141638540::~Unknown141638540()
{
}
}   // namespace f4m_141638540

// @f4 0x1416395c0
// hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_1416395d0 {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;
class hkStringPtr{public:const char*data;void hkStringPtr_ctor_2(const hkStringPtr&);void hkStringPtr_dtor();void hkStringPtr_op_assign(const hkStringPtr&);hkStringPtr(const hkStringPtr&o){hkStringPtr_ctor_2(o);}~hkStringPtr(){hkStringPtr_dtor();}hkStringPtr&operator=(const hkStringPtr&o){hkStringPtr_op_assign(o);return *this;}};
class hkaSkeleton{public:struct Partition{hkStringPtr name;unsigned short startBone,numBones;};};struct hkContainerHeapAllocator{};
template<class T,class Alloc>class hkArray{public:T*data;int count,capacity;hkArray&operator=(const hkArray&);};
typedef hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator>PartitionArray;
void hkArrayUtil_reserve(int*,Allocator*,PartitionArray*,int,int);
// src: PC_PDB_2019 0x1416395d0
template<>PartitionArray&PartitionArray::operator=(const PartitionArray&other){
 int n=other.count;int old=count;int common=n>old?old:n;int cap=capacity&0x3fffffff;
 if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;hkArrayUtil_reserve(&status,&hkContainerHeapAllocator_s_alloc,this,next,16);}
 int removed=old-n;hkaSkeleton::Partition*end=data+n;while(--removed>=0)end[removed].~Partition();
 const hkaSkeleton::Partition*copySource=other.data;hkaSkeleton::Partition*copyDest=data;for(int i=0;i<common;++i)copyDest[i]=copySource[i];
 const hkaSkeleton::Partition*source=other.data+common;hkaSkeleton::Partition*first=data+common;
 int added=n-common;for(int i=0;i<added;++i)new(first+i)hkaSkeleton::Partition(source[i]);count=n;return *this;
}
}   // namespace f4m_1416395d0

// @f4 0x141639920
// hkArray<hkaBone,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141639930 {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;
class hkStringPtr{public:const char*data;void hkStringPtr_ctor();hkStringPtr(){hkStringPtr_ctor();}void hkStringPtr_ctor_2(const hkStringPtr&);void hkStringPtr_dtor();void hkStringPtr_op_assign(const hkStringPtr&);hkStringPtr(const hkStringPtr&o){hkStringPtr_ctor_2(o);}~hkStringPtr(){hkStringPtr_dtor();}hkStringPtr&operator=(const hkStringPtr&o){hkStringPtr_op_assign(o);return *this;}};
class hkaBone{public:hkStringPtr name;char lockTranslation;hkaBone(const hkaBone&o){*this=o;}hkaBone&operator=(const hkaBone&o){if(this!=&o){name=o.name;lockTranslation=o.lockTranslation;}return *this;}};struct hkContainerHeapAllocator{};
template<class T,class Alloc>class hkArray{public:T*data;int count,capacity;hkArray&operator=(const hkArray&);};
typedef hkArray<hkaBone,hkContainerHeapAllocator>BoneArray;
void hkArrayUtil_reserve(int*,Allocator*,BoneArray*,int,int);
// src: PC_PDB_2019 0x141639930
template<>BoneArray&BoneArray::operator=(const BoneArray&other){
 int n=other.count;int old=count;int common=n>old?old:n;int cap=capacity&0x3fffffff;
 if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;hkArrayUtil_reserve(&status,&hkContainerHeapAllocator_s_alloc,this,next,16);}
 int removed=old-n;hkaBone*end=data+n;while(--removed>=0)end[removed].~hkaBone();
 const hkaBone*copySource=other.data;hkaBone*copyDest=data;for(int i=0;i<common;++i)copyDest[i]=copySource[i];
 hkaBone*first=data+common;const hkaBone*source=other.data+common;
 int added=n-common;for(int i=0;i<added;++i)new(first+i)hkaBone(source[i]);count=n;return *this;
}
}   // namespace f4m_141639930

// @f4 0x14163f070
// BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14163f080 {
// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // BSFixedString::~BSFixedString  // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();
    void* data;
};

namespace BShkbUtils {
    // A behavior transition saved while it is active (0x48 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
    struct SavedActiveTransitionInfo {
        void* unk00;
        BSFixedString unk08;
        void* unk10;
        BSFixedString unk18;
        void* unk20;
        BSFixedString unk28;
        BSFixedString unk30;
        uint8_t pad38[0x10];
    };
}

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x14163f080
template <>
void BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo, BSTObjectArenaScrapAlloc, 32>::Clear(bool freePages)
{
    while (size) {
        front->~SavedActiveTransitionInfo();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BShkbUtils::SavedActiveTransitionInfo*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace f4m_14163f080

// @f4 0x141640130
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:209
namespace f4m_141640140 {
// A pooled string.  src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct NamedBounds {
    uint32_t values[5];
};

struct NamedBoundsEntry {
    NamedBoundsEntry(void* owner, const BSFixedString& name, const NamedBounds& bounds) : name(name), bounds(bounds), owner(owner) {}

    BSFixedString name;
    NamedBounds bounds;
    void* owner;
};

// Constructs an entry in place.
void BSTScatterTableKernel_ConstructEntry(void* memory, void* owner, const BSFixedString& name, const NamedBounds& bounds) {
    if (memory) {
        new (memory) NamedBoundsEntry(owner, name, bounds);
    }
}
}   // namespace f4m_141640140

// @f4 0x141642580
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::Insert   bstarray.inl:880
namespace f4m_141642590 {
// src: PC_PDB_2019 0x141642590

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the size, 0x18)
class BShkbAnimationGraph
{
public:
    struct PushedSpeedContourInfo
    {
        uint8_t unknown000[0x18];
    };
};

// src: PDB 1.10.155 (members; QBuffer): the buffer is the allocator's own storage while uiUsingInternalBuffer is set,
// else the heap block it points to
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, end, GetIndex and the two Insert
// overloads with their parameters); the inline members with their bodies as the template defines them; an empty array
// gives a null iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    bool Insert(unsigned int aiIndex, const T& aValue);

    BSTArrayIterator<T> Insert(BSTArrayIterator<T> aWhere, const T& aValue);
};

// src: PDB 1.10.155
template <>
BSTArrayIterator<BShkbAnimationGraph::PushedSpeedContourInfo>
BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >::Insert(
    BSTArrayIterator<BShkbAnimationGraph::PushedSpeedContourInfo> aWhere,
    const BShkbAnimationGraph::PushedSpeedContourInfo& aValue)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    if (!Insert(uiIndex, aValue))
        return end();
    return BSTArrayIterator<BShkbAnimationGraph::PushedSpeedContourInfo>(
        static_cast<BShkbAnimationGraph::PushedSpeedContourInfo*>(QBuffer()) + uiIndex);
}
}   // namespace f4m_141642590

// @f4 0x141642630
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,BSTSmallArrayHeapAllocator<24> >::Insert   bstarray.inl:745
namespace f4m_141642640 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

private:
    const char* entry;
};

struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

class BShkbAnimationGraph {
public:
    struct PushedSpeedContourInfo {
        SubgraphIdentifier subgraph;
        BSFixedString contourName;
        bool active;
    };
};

static_assert(sizeof(BShkbAnimationGraph::PushedSpeedContourInfo) == 24, "speed contour element size");

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    void* GetData() { return usesLocalStorage ? local : heap; }
    uint32_t GetCapacity() const { return capacity; }

private:
    uint32_t capacity : 31;
    uint32_t usesLocalStorage : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase& array, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t index, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool Insert(uint32_t index, const T& item);

private:
    bool InsertUninitialized(uint32_t index)
    {
        const uint32_t capacity = this->GetCapacity();
        void* data = this->GetData();
        const BSTArrayAllocatorFunctor<Allocator> allocator(this);
        // The shared array base exposes its sole data member, but not this operation.
        BSTArrayBase& base = reinterpret_cast<BSTArrayBase&>(this->size);
        return BSTArrayBase_InsertUninitialized(base, allocator, data, capacity, index, sizeof(T));
    }
};

// src: PC_PDB_2019 0x141642640
template <>
bool BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >::Insert(
    uint32_t index, const BShkbAnimationGraph::PushedSpeedContourInfo& item)
{
    const bool inserted = InsertUninitialized(index);
    if (inserted)
        new (static_cast<BShkbAnimationGraph::PushedSpeedContourInfo*>(GetData()) + index)
            BShkbAnimationGraph::PushedSpeedContourInfo(item);
    return inserted;
}
}   // namespace f4m_141642640

// @f4 0x1416498a0
// hkArrayBase<hkaSkeleton::Partition>::copyFromArray   hkarray.inl:137
namespace f4m_1416498b0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int32_t numBytes) = 0;
    virtual void blockFree(void* p, int32_t numBytes) = 0;
    virtual void* bufAlloc(int32_t& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int32_t numBytes) = 0;
};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

class hkaSkeleton {
public:
    struct Partition {
        hkStringPtr m_name;
        int16_t m_startBoneIndex;
        int16_t m_numBones;
    };
};

// src: PC_PDB_2019 0x1416498b0
template <>
hkArrayBase<hkaSkeleton::Partition>&
hkArrayBase<hkaSkeleton::Partition>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkaSkeleton::Partition>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkaSkeleton::Partition));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_1416498b0

// @f4 0x141649ad0
// hkArrayBase<hkStringPtr>::copyFromArray   hkarray.inl:137
namespace f4m_141649ae0 {
// Allocator interface used by the array below.
class IMemoryAllocator {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void* Allocate(uint32_t* size);
    virtual void Free(void* data, uint32_t size);
    virtual void* Reallocate(void* data, uint32_t oldSize, uint32_t* size);
};

// Status returned by the array growth helper.
struct ArrayResult {
    ArrayResult() : failed(0) {}
    int32_t failed;
};

struct ArrayStorage {
    void* data;
    int32_t size;
    int32_t capacity;
};

ArrayResult hkArrayUtil_reserve(IMemoryAllocator* allocator, ArrayStorage* array, int32_t capacity, int32_t itemSize);

// Reference-counted string handle; the low bit of the stored pointer is a tag.
// The out-of-line bodies live at the FUN_ addresses below.
struct StringHandle {
    StringHandle(const StringHandle& other) { hkStringPtr_ctor_2(other); }
    ~StringHandle() { hkStringPtr_dtor(); }
    StringHandle& operator=(const StringHandle& other) { return hkStringPtr_op_assign(other); }

    StringHandle* hkStringPtr_ctor_2(const StringHandle& other);
    void hkStringPtr_dtor();
    StringHandle& hkStringPtr_op_assign(const StringHandle& other);

    void* data;
};

template <class T>
void DestroyRange(T* items, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; --i) {
        items[i].~T();
    }
}

template <class T>
void AssignRange(T* dst, const T* src, int32_t count)
{
    for (int32_t i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

template <class T>
void CopyConstructRange(T* dst, const T* src, int32_t count)
{
    for (int32_t i = 0; i < count; ++i) {
        new (&dst[i]) T(src[i]);
    }
}

// Array whose capacity carries flags in its top bits.
template <class T>
struct FlaggedArray {
    int32_t GetCapacity() const { return storage.capacity & 0x3FFFFFFF; }
    T* GetData() const { return static_cast<T*>(storage.data); }

    void Reserve(IMemoryAllocator* allocator, int32_t count)
    {
        int32_t current = GetCapacity();
        if (current < count) {
            int32_t grown = current * 2;
            hkArrayUtil_reserve(allocator, &storage, count < grown ? grown : count, sizeof(T));
        }
    }

    ArrayStorage storage;
};

struct StringHandleArray : FlaggedArray<StringHandle> {
    StringHandleArray& hkArrayBase_copyFromArray(IMemoryAllocator* allocator, const StringHandleArray& other);
};

StringHandleArray& StringHandleArray::hkArrayBase_copyFromArray(IMemoryAllocator* allocator, const StringHandleArray& other)
{
    int32_t newSize = other.storage.size;
    int32_t oldSize = storage.size;
    int32_t common = newSize > oldSize ? oldSize : newSize;
    Reserve(allocator, newSize);
    StringHandle* tail = GetData() + newSize;
    DestroyRange(tail, oldSize - newSize);
    AssignRange(GetData(), other.GetData(), common);
    const StringHandle* src = other.GetData() + common;
    StringHandle* dst = GetData() + common;
    CopyConstructRange(dst, src, newSize - common);
    storage.size = newSize;
    return *this;
}
}   // namespace f4m_141649ae0

// @f4 0x141649be0
// hkArrayBase<hkaBone>::copyFromArray   hkarray.inl:137
namespace f4m_141649bf0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int32_t numBytes) = 0;
    virtual void blockFree(void* p, int32_t numBytes) = 0;
    virtual void* bufAlloc(int32_t& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int32_t numBytes) = 0;
};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

class hkaBone {
public:
    hkStringPtr m_name;
    uint8_t m_lockTranslation;
    __forceinline hkaBone(const hkaBone& other) { *this = other; }
    __forceinline hkaBone& operator=(const hkaBone& other)
    {
        if (this != &other) {
            m_name = other.m_name;
            m_lockTranslation = other.m_lockTranslation;
        }
        return *this;
    }
};

// src: PC_PDB_2019 0x141649bf0
template <>
hkArrayBase<hkaBone>&
hkArrayBase<hkaBone>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkaBone>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkaBone));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141649bf0
