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
