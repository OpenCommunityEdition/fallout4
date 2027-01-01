#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x140c05000
// PipboyDataGroup::PipboyDataGroup   pipboydatagroup.cpp:26
namespace f4m_140c05010 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Sends events of one type to the sinks registered for them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class Event>
class BSTEventSource {
public:
    BSTEventSource() : notifying(false) {}

    BSReadWriteLock lock;
    BSTArray sinks;
    BSTArray pendingRegisters;
    BSTArray pendingUnregisters;
    bool notifying;
};

// The Windows critical section, as the Windows SDK defines it.  src: public documentation
struct _RTL_CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);

// A critical section owned by an object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSCriticalSection {
    BSCriticalSection() { InitializeCriticalSection(&section); }

    CRITICAL_SECTION section;
};

class PipboyThrottleManager;
class PipboyValue;
// A change to a Pipboy value.  src: modding community (Buffout 4 PDB, name)
struct PipboyValueChangedEvent;

// A group of Pipboy values that sends their changes together.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class PipboyDataGroup : public BSTEventSource<PipboyValueChangedEvent> {
public:
    PipboyDataGroup(PipboyThrottleManager& throttleManager, PipboyValue& value);
    virtual ~PipboyDataGroup();

    BSCriticalSection section;
    PipboyThrottleManager* throttleManager;
    PipboyValue* value;
};

// src: modding community (Buffout 4 PDB)
PipboyDataGroup::PipboyDataGroup(PipboyThrottleManager& throttleManager, PipboyValue& value)
    : throttleManager(&throttleManager), value(&value)
{
}
}   // namespace f4m_140c05010
