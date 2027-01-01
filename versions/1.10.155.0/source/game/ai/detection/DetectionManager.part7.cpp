#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <float.h>
#include <new>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140f5fa70
// DetectionManager::Create   detectionmanager.cpp:51
namespace f4m_140f5fa80 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
struct MemoryScope {
    explicit MemoryScope(uint32_t value) throw() : saved(etMemContextS) { etMemContextS = value; }
    ~MemoryScope() throw() { etMemContextS = saved; }
    uint32_t saved;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Object_140f5fa80;
Object_140f5fa80* DetectionManager_ctor(void* memory) throw();
extern Object_140f5fa80* pDetectionManager;

void DetectionManager_Create()
{
    Object_140f5fa80* object;
    {
        MemoryScope scope(0x56);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x50, 0, false);
        object = memory ? DetectionManager_ctor(memory) : 0;
    }
    pDetectionManager = object;
}
}   // namespace f4m_140f5fa80

// @f4 0x140f5fb10
// DetectionManager::Destroy   detectionmanager.cpp:59
namespace f4m_140f5fb20 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern uint64_t pDetectionManager;
void BSTArray_dtor(uint64_t);
void BSTArray_dtor_2(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void DetectionManager_Destroy(void)

{
  int64_t value1;
  
  value1 = pDetectionManager;
  if (pDetectionManager != 0) {
    BSTArray_dtor((uint64_t)(pDetectionManager + 0x38));
    BSTArray_dtor((uint64_t)(value1 + 0x20));
    BSTArray_dtor_2((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  pDetectionManager = 0;
  return;
}
}   // namespace f4m_140f5fb20

// @f4 0x140f5ff30
// DetectionManager::Clear   detectionmanager.cpp:66
namespace f4m_140f5ff40 {
// Reference-counted pointer to a NiRefObject.
template <class T>
class NiPointer
{
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    T* m_pObject;   // 0x0
};

namespace Detection
{
// The engine's dynamic array on the shared allocator and base; only Clear is needed here.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys every element and frees the block.
    void Clear()
    {
        if (data)
        {
            T* pItems = static_cast<T*>(data);
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            Deallocate();
            size = 0;
        }
    }
};
}

class ActorKnowledge : public NiRefObject
{
};

class DetectionState : public NiRefObject
{
};

class DetectionManager
{
public:
    void Clear();

    Detection::BSTArray<NiPointer<ActorKnowledge> > DetectionQueue;           // 0x00 (the heap of the priority queue)
    BSSpinLock DetectionQueueLock;                                            // 0x18
    Detection::BSTArray<NiPointer<DetectionState> > UpdatedDetectionStates;   // 0x20
    Detection::BSTArray<NiPointer<DetectionState> > DetectionStateCache;      // 0x38
};

// src: PC_PDB_2019 0x140f5ff40
void DetectionManager::Clear()
{
    DetectionQueue.Clear();
    UpdatedDetectionStates.Clear();
    DetectionStateCache.Clear();
}
}   // namespace f4m_140f5ff40

// @f4 0x140f60030
// DetectionManager::CheckLightVisibility   detectionmanager.cpp:243
namespace f4m_140f60040 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

struct NiLight {
    char pad00[0x70];
    NiPoint3 worldDirection;
    char pad7C[0x24];
    NiPoint3 worldTranslate;
    char padAC[0x8C];
    float radius;
};

struct BSLight {
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc28() = 0;
    virtual bool IsDirectional() = 0;

    char pad08[0xB0];
    NiLight* niLight;
};

struct TESObjectREFR;
struct NiAVObject;
struct TES;

struct CFilter {
    uint16_t flags;
    uint16_t systemGroup;
};

struct hkBaseObject {
    virtual ~hkBaseObject() {}
};

struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void DeleteThisReferencedObject();

    union {
        struct {
            uint16_t refCount16;
            uint16_t memSizeAndFlags16;
        };
        long refCountAndFlags;
    };

    void RemoveReference() {
        if (memSizeAndFlags16 != 0) {
            uint32_t oldVal;
            uint32_t newVal;
            do {
                oldVal = static_cast<uint32_t>(refCountAndFlags);
                newVal = (oldVal & 0xFFFF0000u) | ((oldVal - 1u) & 0xFFFFu);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(
                         &refCountAndFlags, static_cast<long>(newVal), static_cast<long>(oldVal))) != oldVal);
            if ((newVal & 0xFFFFu) == 0) {
                DeleteThisReferencedObject();
            }
        }
    }
};

struct __declspec(align(16)) SpecificItemCollector {
    void* vftable;
    char pad08[0x98];

    ~SpecificItemCollector() {
        reinterpret_cast<hkBaseObject*>(this)->hkBaseObject::~hkBaseObject();
    }
};

struct __declspec(align(16)) bhkPickData {
    char pad00[0xC0];
    hkReferencedObject* hitObject;
    char padC8[0x8];
    SpecificItemCollector* collector;
    uint32_t pickType;
    char padDC[0x4];

    ~bhkPickData() {
        if (hitObject) {
            hitObject->RemoveReference();
        }
    }
};

extern "C" {
extern TES* tes_f;
CFilter* Actor_GetCollisionFilter(TESObjectREFR* ref, CFilter* outFilter);
bhkPickData* bhkPickData_ctor(bhkPickData* self, uint32_t filterInfo, const NiPoint3* from, const NiPoint3* to);
SpecificItemCollector* SpecificItemCollector_ctor(SpecificItemCollector* self, TESObjectREFR* target);
NiAVObject* TES_Pick(TES* tes, bhkPickData* pickData);
TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* obj);
}

// Checks whether a BSLight reaches targetPos on target without physics occlusion.
// src: reasoned name
bool CheckLightLineOfSight(void* self, BSLight* light, TESObjectREFR* target, const NiPoint3* targetPos) {
    (void)self;
    bool result;
    NiLight* niLight = light->niLight;
    if (!niLight) {
        result = true;
    } else {
        result = true;
        float radius = FLT_MAX;
        NiPoint3 lightPos;
        if (light->IsDirectional()) {
            NiPoint3 dir = niLight->worldDirection;
            lightPos = *targetPos - dir * 4096.0f;
        } else {
            lightPos = niLight->worldTranslate;
            radius = niLight->radius;
        }

        if ((*targetPos - lightPos).SqrLength() > radius * radius) {
            return false;
        }

        CFilter filter;
        CFilter* filterPtr = Actor_GetCollisionFilter(target, &filter);
        bhkPickData pickData;
        bhkPickData_ctor(&pickData, (static_cast<uint32_t>(filterPtr->systemGroup) << 16) | 0x29u, &lightPos, targetPos);
        SpecificItemCollector collector;
        SpecificItemCollector_ctor(&collector, target);
        pickData.collector = &collector;
        pickData.pickType = 1;

        NiAVObject* hitObj = TES_Pick(tes_f, &pickData);
        TESObjectREFR* hitRef = hitObj ? TESObjectREFR_FindReferenceFor3D(hitObj) : nullptr;
        if (hitRef != target && hitObj != nullptr) {
            result = false;
        }
    }
    return result;
}
}   // namespace f4m_140f60040

// @f4 0x140f60240
// DetectionManager::DetectionManager   detectionmanager.cpp:45
namespace f4m_140f60250 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f60250Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140f60250Functor& functor, uint32_t count, uint32_t itemSize);

class ActorKnowledge;
class DetectionState;

// A BSTArray<NiPointer<T>, BSTArrayHeapAllocator>.
class Unknown140f60250Array {
public:
    Unknown140f60250Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown140f60250Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(void*));
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTPriorityQueue<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTDefaultBinaryHeap>: a heap kept in an array.
class Unknown140f60250Queue : public Unknown140f60250Array {
public:
    Unknown140f60250Queue()
    {
        Unknown140f60250Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, 0, sizeof(void*));
        functor.vtable = DAT_142c496c8;
    }
};

// A BSSpinLock that starts unlocked.
struct Unknown140f60250Lock : BSSpinLock {
    Unknown140f60250Lock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// The queue of actor knowledge waiting for a detection update and the detection states.
// src: PC_PDB_2019 DetectionManager (layout)
class DetectionManager {
public:
    // src: PC_PDB_2019 0x140f60250
    DetectionManager();

    Unknown140f60250Queue DetectionQueue;
    Unknown140f60250Lock DetectionQueueLock;
    Unknown140f60250Array UpdatedDetectionStates;
    Unknown140f60250Array DetectionStateCache;
};

DetectionManager::DetectionManager()
{
    DetectionStateCache.InitialReserve(128);
}
}   // namespace f4m_140f60250

// @f4 0x140f60610
// DetectionManager::CanRunDetection   detectionmanager.cpp:205
namespace f4m_140f60620 {
class Actor;
class TESObjectREFR;
extern Actor* TESObjectREFR_pPlayerRefr;
extern TESObjectREFR* pPlayer;
extern float DAT_142c48d60;
extern float DAT_1437198d8;
extern Setting* pMaxDetectionDistanceArray[2][2];

class TESForm {
public:
    virtual ~TESForm();
    char formHeader[0x8];
    bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }
    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
    unsigned formFlags;
};

class BGSWorldLocation {
public:
    float GetDistanceSquared(const BGSWorldLocation& arWorldLocation) const throw();
    NiPoint3 Point;
    TESForm* pSpace;
};

class TESObjectREFR : public TESForm {
public:
    BGSWorldLocation GetWorldLocation() const throw();
    char referenceState[0x130 - 0x18];
};

class Actor : public TESObjectREFR {
public:
    volatile unsigned stateFlags;
    char actorData[0x484 - 0x134];
    unsigned nVisFlags;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    BGSObjectInstance(TESForm*, TBO_InstanceData*) throw();
    ~BGSObjectInstance()
    {
        TBO_InstanceData* p = spInstanceData;
        if (p && !_InterlockedDecrement(&p->refCount))
            delete p;
    }
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT : int;
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...) throw();
};

class DetectionManager {
public:
    bool CanRunDetection(Actor& arActor, Actor& arTarget) const;
    char detectionData[0x50];
};

static inline bool IsStillOrSleeping(const Actor& arActor)
{
    unsigned state = (arActor.stateFlags >> 14) & 7;
    return state == 0 || state == 5;
}

// src: PC_PDB_2019 0x140f60620
bool DetectionManager::CanRunDetection(Actor& arActor, Actor& arTarget) const
{
    if ((arActor.stateFlags & 0x1e0000) == 0x60000 || arTarget.IsDisabled() || arTarget.IsDeleted())
        return false;
    bool bFlag = (arActor.nVisFlags & 7) == 7 || (arTarget.nVisFlags & 7) == 7;
    bool bPlayer = &arActor == TESObjectREFR_pPlayerRefr || &arTarget == TESObjectREFR_pPlayerRefr;
    float fRange = (IsStillOrSleeping(arActor) && IsStillOrSleeping(arTarget)) ? DAT_142c48d60 : DAT_1437198d8;
    float fActorRange = fRange * pMaxDetectionDistanceArray[bFlag][bPlayer]->uValue.f;
    float fPlayerRange = fRange * pMaxDetectionDistanceArray[bFlag][1]->uValue.f;
    BGSWorldLocation actorLocation = arActor.GetWorldLocation();
    if (actorLocation.GetDistanceSquared(pPlayer->GetWorldLocation()) > fPlayerRange * fPlayerRange)
        return false;
    if (actorLocation.GetDistanceSquared(arTarget.GetWorldLocation()) > fActorRange * fActorRange)
        return false;
    float fundetectable = 0.0f;
    BGSObjectInstance actorInstance(&arActor, 0);
    BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x80), &arTarget, &actorInstance, &fundetectable);
    return !(fundetectable > 0.0f);
}
}   // namespace f4m_140f60620

// @f4 0x140f612a0
// DetectionManager::~DetectionManager
namespace f4m_140f612b0 {
struct Member20
{
	char data[0x18];
};

struct Member38
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20 k20;
	Member38 k38;
};
void BSTArray_dtor(void* apThis);
void BSTArray_dtor_2(Object* apThis);

void DetectionManager_dtor(Object* apThis)
{
	BSTArray_dtor(&apThis->k38);
	BSTArray_dtor(&apThis->k20);
	BSTArray_dtor_2(apThis);
}
}   // namespace f4m_140f612b0

// @f4 0x140f61410
// DetectionManager::`scalar deleting destructor'
namespace f4m_140f61420 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x18];
};

struct Member38
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20 k20;
	Member38 k38;
};
void BSTArray_dtor(void* apThis);
void BSTArray_dtor_2(Object* apThis);

Object* DetectionManager_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSTArray_dtor(&apThis->k38);
	BSTArray_dtor(&apThis->k20);
	BSTArray_dtor_2(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140f61420

// @f4 0x140f61950
// BSTBinaryHeap<NiPointer<ActorKnowledge>,ActorKnowledgeCompare,BSTArrayHeapAllocator>::MoveUp   bstbinaryheap.inl:313
namespace f4m_140f61960 {
// src: PC_PDB_2019 0x140f61960

// An entry's ordering key, at offset 0x4C of ActorKnowledge.  The heap orders entries by the float value.
union ActorKnowledgeKey
{
    float fValue;
    unsigned int uBits;
};

// One piece of actor knowledge held by the detection manager.
class ActorKnowledge
{
public:
    char m_pad[0x4C];
    ActorKnowledgeKey m_key;
};

// A reference counted pointer to an ActorKnowledge.  Only the raw pointer is modelled.
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pPointer; }

    T* m_pPointer;
};

// Orders two knowledge entries by their key: both keys are copied whole, then their values compared.
class ActorKnowledgeCompare
{
public:
    bool operator()(const NiPointer<ActorKnowledge>& aLHS, const NiPointer<ActorKnowledge>& aRHS) const
    {
        ActorKnowledgeKey lhsKey;
        ActorKnowledgeKey rhsKey;
        lhsKey.uBits = aLHS->m_key.uBits;
        rhsKey.uBits = aRHS->m_key.uBits;
        return lhsKey.fValue > rhsKey.fValue;
    }
};

// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex)
    {
        return reinterpret_cast<T*>(data)[auiIndex];
    }
};

// A binary heap over BSTArray, ordered by its Compare base.  src: PC_PDB_2019 0x140f61960
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare
{
protected:
    unsigned int MoveUp(unsigned int aiIndex);

public:
    BSTArray<T, Allocator> HeapArray;
};

// Moves the entry at aiIndex up while its key orders before its parent's, and returns its new index.
template <class T, class Compare, class Allocator>
unsigned int BSTBinaryHeap<T, Compare, Allocator>::MoveUp(unsigned int aiIndex)
{
    if (aiIndex == 0)
    {
        return 0;
    }

    T tempBuffer;
    memcpy_s(&tempBuffer, sizeof(tempBuffer), &HeapArray[aiIndex], sizeof(tempBuffer));

    unsigned int uiOriginalIndex = aiIndex;

    while (aiIndex > 0)
    {
        unsigned int uiParentIndex = (aiIndex - 1) >> 1;
        if (!Compare()(HeapArray[uiParentIndex], tempBuffer))
        {
            break;
        }

        memcpy_s(&HeapArray[aiIndex], sizeof(T), &HeapArray[uiParentIndex], sizeof(T));
        aiIndex = uiParentIndex;
    }

    if (aiIndex != uiOriginalIndex)
    {
        memcpy_s(&HeapArray[aiIndex], sizeof(T), &tempBuffer, sizeof(T));
    }

    return aiIndex;
}

template class BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>;
}   // namespace f4m_140f61960

// @f4 0x142ab28e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab28f0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab28f0
