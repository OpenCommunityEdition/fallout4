#include "f4_common.h"
#include "BSTEventSource.h"
#include <intrin.h>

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
