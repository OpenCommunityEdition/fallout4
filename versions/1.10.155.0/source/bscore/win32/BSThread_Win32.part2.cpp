#include "f4_common.h"


// @f4 0x141b15960
// SetThreadName   bsthread_win32.cpp:56
namespace f4m_141b15970 {
// Does nothing (an empty override or callback).
void SetThreadName_f()
{
}
}   // namespace f4m_141b15970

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

// @f4 0x141b159b0
// BSThread::~BSThread   bsthread_win32.cpp:69
namespace f4m_141b159c0 {
extern "C" void* DAT_142e0ae68;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* cs);

struct BSThread_141b159c0 {
    void* vtable;
    uint8_t unk08[0x28];
    void* handle;
    uint8_t unk38[0x10];
    uint8_t flag48;
};

extern "C" void BSThread_dtor(BSThread_141b159c0* self)
{
    self->vtable = &DAT_142e0ae68;
    if (self->handle != nullptr) {
        self->flag48 = 0;
        EnterCriticalSection(&self->unk08);
        CloseHandle(self->handle);
        self->handle = nullptr;
        LeaveCriticalSection(&self->unk08);
    }
    DeleteCriticalSection(&self->unk08);
}
}   // namespace f4m_141b159c0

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

// @f4 0x141b15b10
// BSThread::Close   bsthread_win32.cpp:124
namespace f4m_141b15b20 {
// A critical section, as the Windows API lays it out.  src: Win32
struct CriticalSection {
    void* debugInfo;               // 0x00
    long lockCount;                // 0x08
    long recursionCount;           // 0x0c
    void* owningThread;            // 0x10
    void* lockSemaphore;           // 0x18
    unsigned long long spinCount;  // 0x20
};

// Takes the critical section.  src: Win32
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* section);

// Releases the critical section.  src: Win32
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* section);

// Closes the handle.  src: Win32
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

// The object that owns a lock and a handle.  src: reasoned name
struct LockedHandle {
    uint8_t pad00[0x08];       // 0x00
    CriticalSection section;   // 0x08
    void* handle;              // 0x30
    uint8_t pad38[0x10];       // 0x38
    uint8_t field48;           // 0x48
};

// Closes the handle under the lock when one is open.
// src: reasoned name
void LockedHandle_Close(LockedHandle* self)
{
    if (self->handle != NULL) {
        self->field48 = 0;

        EnterCriticalSection(&self->section);
        CloseHandle(self->handle);
        self->handle = NULL;
        LeaveCriticalSection(&self->section);
    }
}
}   // namespace f4m_141b15b20

// @f4 0x141b15b60
// BSThread::Exit   bsthread_win32.cpp:166
namespace f4m_141b15b70 {
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitThread(unsigned long exitCode);

// src: Windows import (ExitThread); ends the calling thread with the code. Name unknown.
void BSThread_Exit(void* unused, unsigned long exitCode)
{
    ExitThread(exitCode);
}
}   // namespace f4m_141b15b70

// @f4 0x141b15b80
// BSThread::SetThreadProcessor   bsthread_win32.cpp:149
namespace f4m_141b15b90 {
// Does nothing (an empty override or callback).
void BSThread_SetThreadProcessor()
{
}
}   // namespace f4m_141b15b90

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

// @f4 0x141b15bb0
// BSThread::SetName   bsthread_win32.cpp:141
namespace f4m_141b15bc0 {
// Does nothing (an empty override or callback).
void BSThread_SetName()
{
}
}   // namespace f4m_141b15bc0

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

// @f4 0x141b15bd0
// BSThread::`scalar deleting destructor'
namespace f4m_141b15be0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x27];
    void* m30; // +0x30
    uint8_t pad38[0x10];
    unsigned char m48; // +0x48
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e0ae68[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);

Object* BSThread_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e0ae68;
    if (apArg1->m30 != 0)
    {
        apArg1->m48 = 0;
        EnterCriticalSection(&apArg1->m8);
        CloseHandle(apArg1->m30);
        apArg1->m30 = 0;
        LeaveCriticalSection(&apArg1->m8);
    }
    DeleteCriticalSection(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b15be0
