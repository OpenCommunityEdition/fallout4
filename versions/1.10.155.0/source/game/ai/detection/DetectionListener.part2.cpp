#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140f5f650
// DetectionCollector::DetectionCollector   detectionlistener.cpp:17
namespace f4m_140f5f660 {
// src: PC_PDB_2019 0x140f5f660
// Game/AI/Detection/DetectionListener.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

extern unsigned int NiRefObject_ms_uiObjects;  // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&NiRefObject_ms_uiObjects)); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class ActorKnowledge;

class DetectionListener : public NiRefObject
{
public:
    virtual ~DetectionListener();
};

class DetectionCollector : public DetectionListener
{
public:
    DetectionCollector(unsigned int auiFlags);
    virtual ~DetectionCollector();

    BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> KnowledgeArray;
    unsigned int uiCount;
    unsigned int uiFlags;
};

DetectionCollector::DetectionCollector(unsigned int auiFlags) : uiCount(0), uiFlags(auiFlags)
{
}
}   // namespace f4m_140f5f660
