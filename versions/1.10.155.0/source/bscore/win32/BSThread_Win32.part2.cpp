#include "f4_common.h"


// @f4 0x141b15970
// BSThread::BSThread   bsthread_win32.cpp:60
namespace f4m_141b15980 {
extern "C" void* DAT_142e0ae68;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* section);

struct BSThread_141b15980 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

extern "C" BSThread_141b15980* BSThread_ctor(BSThread_141b15980* self)
{
    self->vtable = &DAT_142e0ae68;
    InitializeCriticalSection(&self->unk08);
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk40 = 0;
    self->unk48 = 0;
    return self;
}
}   // namespace f4m_141b15980

// @f4 0x141b15a20
// BSThread::Initialize   bsthread_win32.cpp:92
namespace f4m_141b15a30 {
extern "C" __declspec(dllimport) void* __stdcall GetCurrentThread(void);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void* __stdcall CreateThread(void* attrs, unsigned long long stackSize, unsigned long (__stdcall* start)(void*), void* param, unsigned long flags, unsigned long* threadId);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* thread, int priority);
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void* thread);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

unsigned long __stdcall cThreadProc_f(void* param);

struct ScopedMemoryContext_141b15a30
{
    explicit ScopedMemoryContext_141b15a30(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141b15a30() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSCriticalSection_141b15a30
{
    char data[0x28];
};

class BSThread
{
public:
    enum StackSize { STACK_DEFAULT = 0 };

    virtual ~BSThread();

    // src: PC_PDB_2019 0x141b15a30
    bool Initialize(StackSize aeStackSize, const char* apName);

    BSCriticalSection_141b15a30 CriticalSection;    // 0x08
    void* m_ThreadHandle;                           // 0x30
    void* m_ParentHandle;                           // 0x38
    unsigned int m_ThreadID;                        // 0x40
    unsigned int m_ParentID;                        // 0x44
    volatile bool bThreadIsActive;                  // 0x48
};

bool BSThread::Initialize(StackSize aeStackSize, const char* apName)
{
    ScopedMemoryContext_141b15a30 context(0);
    bool result = m_ThreadHandle == 0;
    if (result)
    {
        m_ParentHandle = GetCurrentThread();
        m_ParentID = GetCurrentThreadId();
        m_ThreadHandle = CreateThread(0, aeStackSize, cThreadProc_f, this, 4, (unsigned long*)&m_ThreadID);
        EnterCriticalSection(&CriticalSection);
        if (m_ThreadHandle)
            SetThreadPriority(m_ThreadHandle, -1);
        bThreadIsActive = true;
        ResumeThread(m_ThreadHandle);
        LeaveCriticalSection(&CriticalSection);
    }
    return result;
}
}   // namespace f4m_141b15a30

// @f4 0x141b15b90
// BSThread::SetThreadPriority   bsthread_win32.cpp:159
namespace f4m_141b15ba0 {
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* thread, int priority);

// src: reasoned layout: the thread handle at +0x30
struct Thread_141b15ba0 {
    char unk00[0x30];
    void* handle;  // 30
};

// src: Windows import (SetThreadPriority); sets the thread priority when the thread exists. Name unknown.
void BSThread_SetThreadPriority(const Thread_141b15ba0* thread, int priority)
{
    void* handle = thread->handle;
    if (handle) {
        SetThreadPriority(handle, priority);
    }
}
}   // namespace f4m_141b15ba0

// @f4 0x141b15bc0
// cThreadProc   bsthread_win32.cpp:80
namespace f4m_141b15bd0 {
void BSThread_CallThreadProc();

void cThreadProc_f(void)
{
    BSThread_CallThreadProc();
    return;
}
}   // namespace f4m_141b15bd0
