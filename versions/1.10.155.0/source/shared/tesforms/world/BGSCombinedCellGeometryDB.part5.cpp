#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <atomic>
#include <cstring>
#include <Windows.h>
#include <emmintrin.h>
#include <windows.h>
#include "BSTEventSource.h"
#include <type_traits>

// @f4 0x14035c280
// BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType::operator=   bgscombinedcellgeometrydb.cpp:2494
namespace f4m_14035c290 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class First_14035c290
{
public:
    virtual void Unused0();
    virtual void Destroy();                 // +8
    volatile long refCount;                 // 0x08
};

class Second_14035c290
{
public:
    virtual void* Delete(uint32_t flags);   // +0
    char pad08[0x28];
    volatile long refCount;                 // 0x30
};

struct Handles_14035c290
{
    First_14035c290* first;
    Second_14035c290* second;

    Handles_14035c290* DBTraits_StorageType_op_assign(Handles_14035c290* other);
};

Handles_14035c290* Handles_14035c290::DBTraits_StorageType_op_assign(Handles_14035c290* other)
{
    First_14035c290* oldFirst = first;
    First_14035c290* newFirst = other->first;
    if (oldFirst != newFirst)
    {
        if (newFirst)
            _InterlockedIncrement(&newFirst->refCount);
        first = newFirst;
        if (oldFirst && AtomicDecrement(&oldFirst->refCount) == 0)
            oldFirst->Destroy();
    }
    Second_14035c290* oldSecond = second;
    Second_14035c290* newSecond = other->second;
    if (oldSecond != newSecond)
    {
        if (newSecond)
            _InterlockedIncrement(&newSecond->refCount);
        second = newSecond;
        if (oldSecond && AtomicDecrement(&oldSecond->refCount) == 0)
            oldSecond->Delete(1);
    }
    return this;
}
}   // namespace f4m_14035c290
