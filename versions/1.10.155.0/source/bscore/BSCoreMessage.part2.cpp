#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141b16240
// BSCoreMessage::MessageSource::MessageSource   bscoremessage.cpp:85
namespace f4m_141b16250 {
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

// The message handlers and which kinds are on.  src: reasoned (.data)
extern void* BSCoreMessage_bWarningDisabledA[4];
extern bool DAT_145b5b740[2];
extern bool BSCoreMessage_bMessageEnabledA[10];

namespace BSCoreMessage {
// Sends the engine's core messages.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MessageSource {
public:
    MessageSource();

    BSCriticalSection section;
    BSTArray handlers;
    BSTArray pending;
    BSTArray queued;
    bool sending;
};

// src: modding community (Buffout 4 PDB)
MessageSource::MessageSource() : sending(false)
{
    BSCoreMessage_bWarningDisabledA[0] = 0;
    BSCoreMessage_bWarningDisabledA[1] = 0;
    BSCoreMessage_bWarningDisabledA[2] = 0;
    BSCoreMessage_bWarningDisabledA[3] = 0;
    DAT_145b5b740[0] = false;
    DAT_145b5b740[1] = false;
    for (int i = 0; i < 10; ++i) {
        BSCoreMessage_bMessageEnabledA[i] = true;
    }
}
}
}   // namespace f4m_141b16250
