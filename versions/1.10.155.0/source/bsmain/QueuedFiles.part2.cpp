#include "f4_common.h"
#include "BSTEventSource.h"
#include <intrin.h>

// @f4 0x141ca7bc0
// QueuedFile::QueuedFile   queuedfiles.cpp:64
namespace f4m_141ca7bd0 {
// src: PDB 1.10.155
enum IO_TASK_PRIORITY : __int32
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
};

// src: PDB 1.10.155
enum BS_TASK_STATE : __int32
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
};

// src: PDB 1.10.155
enum MEM_CONTEXT : __int32
{
    MC_CORE_SYSTEM = 0,
    MC_CORE_STATICVARS = 1,
    MC_CORE_UNKNOWN = 2,
    MC_CORE_POOL = 3,
    MC_CORE_TASK = 4,
    MC_CORE_SMALL_BLOCK = 5,
    MC_CORE_STRING = 6,
    MC_FILE_SYSTEM = 9,
    MC_FILE_STREAM = 0xA,
    MEM_CONTEXT_COUNT = 0x7F,
};

// The current memory context lives in the thread-local storage block.
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155
class QueuedFile;

// src: PDB 1.10.155
class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }

    void DecRefCount()
    {
        unsigned int uiRefCountLeft = _InterlockedDecrement((long*)&iRefCount);
        if (uiRefCountLeft == 0)
            delete this;
    }

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}

    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: PDB 1.10.155
class QueuedFile : public IOTask
{
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);
    virtual ~QueuedFile();

protected:
    void AddChild(QueuedFile* apChild);

public:
    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    void* pChildren;
    volatile unsigned int uiState;
};

// src: PC_PDB_2019 0x141ca7bd0
QueuedFile::QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable)
    : IOTask(aePriority, abPausable)
    , pChildren(nullptr)
    , uiState(0)
{
    spParent = apParent;

    if (spParent.m_pObject)
        spParent.m_pObject->AddChild(this);

    eContext = etMemContextS;
}
}   // namespace f4m_141ca7bd0

// @f4 0x141ca7c60
// QueuedFile::~QueuedFile   queuedfiles.cpp:78
namespace f4m_141ca7c70 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class Counted_141ca7c70
{
public:
    virtual void DeleteThis(uint32_t flags);
    char pad[0x28];
    volatile long refCount;   // 0x30
};

class Inner_141ca7c70
{
public:
    void BSTArray_dtor() throw();
};

class Heap_141ca7c70
{
public:
    char pad[8];
    Inner_141ca7c70 inner;    // 0x08

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }
};

class QueuedFileBase_FUN_141ca4c30
{
public:
    virtual ~QueuedFileBase_FUN_141ca4c30() throw();
    char pad[0x40];
};

class QueuedFile : public QueuedFileBase_FUN_141ca4c30
{
public:
    virtual ~QueuedFile();

    Counted_141ca7c70* counted;   // 0x48
    Heap_141ca7c70* heap;         // 0x50
};

QueuedFile::~QueuedFile()
{
    Heap_141ca7c70* h = heap;
    if (h)
    {
        h->inner.BSTArray_dtor();
        delete h;
    }
    Counted_141ca7c70* c = counted;
    if (c && AtomicDecrement(&c->refCount) == 0)
        c->DeleteThis(1);
}
}   // namespace f4m_141ca7c70
