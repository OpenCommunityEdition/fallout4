#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <float.h>
#include <new>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140f5f700
// DetectionCollector::Start   detectionlistener.cpp:28
namespace f4m_140f5f710 {
struct Object_140f5f710
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void Refresh(); // slot 5

    void DetectionCollector_Start();

    uint8_t  unk08[0x18];
    uint32_t current; // 0x20
    uint32_t unk24;
    uint32_t target;  // 0x28
    uint32_t flags;   // 0x2c
};

void Object_140f5f710::DetectionCollector_Start()
{
    uint32_t f;
    if (current == target || (f = flags, ((uint8_t)(f >> 2) & 1) && ((uint8_t)(f >> 3) & 1)))
    {
        flags |= 2;
        Refresh();
    }
    flags |= 1;
}
}   // namespace f4m_140f5f710

// @f4 0x140f5f7a0
// DetectionCollector::DetectionUpdated   detectionlistener.cpp:54
namespace f4m_140f5f7b0 {
// src: PC_PDB_2019 0x140f5f7b0

// Which detection priority the collector reports.
enum DETECTION_PRIORITY
{
    DEPRIORITY_NONE = 0,
    DEPRIORITY_LOW = 1,
    DEPRIORITY_HIGH = 2
};

class ActorKnowledge;
class DetectionState;

// The per-target detection state.  Only the two values this function reads are modelled.
class DetectionState
{
public:
    virtual void Unmodelled();
    void* m_pData;              // 0x08
    void* m_pData2;             // 0x10
    uint8_t m_unk18[0x34];      // 0x18
    uint16_t usDetectionValue;  // 0x4C
    uint16_t usPendingValue;    // 0x4E
};

// A counted reference to an engine object.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* pObject) : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
    T* get() const { return m_pObject; }

private:
    T* m_pObject;
};

// The reference-counted base of the detection objects.
class NiRefObject
{
public:
    virtual void Unmodelled();
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount() { _InterlockedDecrement((long*)&m_uiRefCount); }

    uint32_t m_uiRefCount;      // 0x08
};

// What one actor knows about another one.
class ActorKnowledge : public NiRefObject
{
public:
    uint8_t m_unk10[0x18];              // 0x10
    NiPointer<DetectionState> spDetectionState;  // 0x28
};

// The array of knowledge this collector holds.  The engine's BSTArray keeps the allocator first.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    uint32_t Add(U* pObject)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != (uint32_t)-1)
        {
            T* pItem = (T*)data + index;
            if (pItem)
                new (pItem) T(pObject);
        }
        return index;
    }
};

typedef BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> ActorKnowledgeNiPtrArray;

// A listener of detection updates.
class DetectionListener
{
public:
    virtual ~DetectionListener();
    virtual void DeleteThis();
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge* apKnowledge) = 0;
    virtual void MarkDetected(void* apTarget);
    virtual void ClearDetected(void* apTarget);

    uint32_t m_uiRefCount;      // 0x08
    uint32_t m_uiUnk0C;         // 0x0C
};

// Collects what one observer knows about every actor it looks at.
class DetectionCollector : public DetectionListener
{
public:
    virtual void DetectionFinished() = 0;

protected:
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge* apKnowledge);

    ActorKnowledgeNiPtrArray KnowledgeArray;    // 0x10
    uint32_t uiCount;                           // 0x28
    uint32_t uiFlags;                           // 0x2C
};

DETECTION_PRIORITY DetectionCollector::DetectionUpdated(ActorKnowledge* apKnowledge)
{
    bool bSkip = (uiFlags >> 1) & 1;
    if (bSkip)
        return DEPRIORITY_NONE;

    KnowledgeArray.Add(apKnowledge);

    short sValue = (short)apKnowledge->spDetectionState->usDetectionValue;
    short sPending = (short)apKnowledge->spDetectionState->usPendingValue;
    if (sValue > sPending)
        sPending = sValue;
    if (sPending > 0)
        uiFlags |= 4;

    bool bUpdated = (uiFlags & 1) != 0;
    if (!bUpdated)
        return DEPRIORITY_NONE;

    if (KnowledgeArray.size != uiCount)
    {
        bool bAdd = (uiFlags >> 2) & 1;
        bool bCount = (uiFlags >> 3) & 1;
        if (!bAdd)
            return DEPRIORITY_NONE;
        if (!bCount)
            return DEPRIORITY_NONE;
    }

    uiFlags |= 2;
    DetectionFinished();

    return DEPRIORITY_NONE;
}
}   // namespace f4m_140f5f7b0

// @f4 0x140f5f870
// DetectionCollector::DetectionListenerAdded   detectionlistener.cpp:74
namespace f4m_140f5f880 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
};
void DetectionCollector_DetectionListenerAdded(UnknownRecord* record)
{
    ++record->unk28;
}
}   // namespace f4m_140f5f880

// @f4 0x140f5f880
// DetectionCollector::`scalar deleting destructor'
namespace f4m_140f5f890 {
extern "C" void BSTArray_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d4b678;
extern "C" void* DAT_142c4cc38;
extern "C" volatile long NiRefObject_ms_uiObjects;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct DetectionCollector_140f5f890 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" DetectionCollector_140f5f890* DetectionCollector_scalar_deleting_destructor(DetectionCollector_140f5f890* self, int flags)
{
    self->vtable = &DAT_142d4b678;
    BSTArray_dtor(&self->unk10);
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140f5f890

// @f4 0x142ab2880
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab2890 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ab2890

// @f4 0x142be6d30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be6d40 {
extern "C" long _InterlockedDecrement(long volatile * Addend);

// BSHandleRefObject // src: PDB 1.10.155
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

extern unsigned char DAT_1458cd038[];

// dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries' // src: PDB 1.10.155
void destroy_HandleEntries()
{
    int count = 0x1FFFFF;
    unsigned char* entry = DAT_1458cd038;
    do
    {
        entry -= 0x10;
        BSHandleRefObject* obj = *(BSHandleRefObject**)entry;
        if (obj != nullptr)
        {
            if ((_InterlockedDecrement(&obj->refCount) & 0x3FF) == 0)
            {
                obj->DeleteThis();
            }
        }
    } while (--count >= 0);
}
}   // namespace f4m_142be6d40
