#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include <windows.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x141cf4470
// `anonymous namespace'::LogWriteThread::LogWriteThread   bslog.cpp:49
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141cf4480 {
#define BSTARRAY_SPECIAL_MEMBERS

// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class BSThread
{
public:
    enum StackSize
    {
        STACK_16K = 0x4000
    };
    BSThread();
    virtual ~BSThread();
    bool Initialize(StackSize aeStackSize, const char* apName);
    void SetThreadPriority(int aiPriority);
    // the thread's debug name
    void BSThread_SetName(const char* apName);
    // the thread's processor
    void BSThread_SetThreadProcessor(int aiProcessor);
    char cUnk08[0x48];
};

class BSLog;

struct WriteFlags
{
    WriteFlags() : bUnk00(true), bUnk01(true) {}
    bool bUnk00;
    bool bUnk01;
};

namespace
{
class LogWriteThread : public BSThread
{
public:
    LogWriteThread();
    virtual ~LogWriteThread();

    HANDLE hWriteEvent;                 // +0x50
    WriteFlags kFlags;
    InitializedSpinLock kLock;          // +0x5C
    BSTArray<BSLog*, BSTArrayHeapAllocator> kLogs;   // +0x68
};

// src: PC_PDB_2019 0x141cf4480
LogWriteThread::LogWriteThread() : hWriteEvent(CreateEventA(0, FALSE, FALSE, 0))
{
    Initialize(STACK_16K, "BSLogWriteThread");
    BSThread_SetName("BSLogWriteThread");
    BSThread_SetThreadProcessor(5);
    SetThreadPriority(-2);
}
}
}   // namespace f4m_141cf4480
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
