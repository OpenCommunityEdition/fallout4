#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14174e190
// hkThread::hkThread   hkwin32thread.cpp:19
namespace f4m_14174e1a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkThread_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_14174e1a0

// @f4 0x14174e1b0
// hkThread::~hkThread   hkwin32thread.cpp:23
namespace f4m_14174e1c0 {
void hkThread_joinThread();

void hkThread_dtor(void)
{
    hkThread_joinThread();
    return;
}
}   // namespace f4m_14174e1c0

// @f4 0x14174e1c0
// hkThread::startThread   hkwin32thread.cpp:47
namespace f4m_14174e1d0 {
struct ThreadState_14174e1d0
{
    void* handle;           
    uint64_t threadId;      
};

struct ThreadStatus_14174e1d0
{
    int32_t code;           
};

ThreadStatus_14174e1d0* hkThread_startThread(ThreadState_14174e1d0* state, ThreadStatus_14174e1d0* status, LPTHREAD_START_ROUTINE startAddress, void* parameter, uint32_t reserved, int32_t stackSize)
{
    HANDLE handle = CreateThread(0, (SIZE_T)stackSize, startAddress, parameter, 0, (LPDWORD)&stackSize);
    state->handle = handle;
    if (handle == 0)
    {
        status->code = 1;
    }
    else
    {
        status->code = 0;
        state->threadId = (uint32_t)stackSize;
    }
    return status;
}
}   // namespace f4m_14174e1d0

// @f4 0x14174e230
// hkThread::joinThread   hkwin32thread.cpp:28
namespace f4m_14174e240 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void *, uint32_t);

void hkThread_joinThread(int64_t *argument1)
{
  if (*argument1 != 0) {
    WaitForSingleObject((void *)(*argument1), (uint32_t)(0xffffffff));
    CloseHandle((void *)(*argument1));
    *argument1 = 0;
  }
  return;
}
}   // namespace f4m_14174e240

// @f4 0x14174e270
// hkThread::getStatus   hkwin32thread.cpp:88
namespace f4m_14174e280 {
struct ThreadState_14174e280
{
    void* handle;                    
};

uint32_t hkThread_getStatus(ThreadState_14174e280* state)
{
    void* handle = state->handle;
    if (handle == 0)
        return (uint32_t)handle + 2;

    DWORD exitCode;
    GetExitCodeThread(handle, &exitCode);

    return exitCode == 0x103;
}
}   // namespace f4m_14174e280

// @f4 0x14174e2d0
// hkThread::getMyThreadId   hkwin32thread.cpp:104
namespace f4m_14174e2e0 {
// src: PC_PDB_2019 0x14174e2e0

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// Thread utilities of the engine.
class hkThread
{
public:
    static size_t getMyThreadId();
};

// src: PC_PDB_2019 0x14174e2e0
size_t hkThread::getMyThreadId()
{
    return static_cast<size_t>(GetCurrentThreadId());
}
}   // namespace f4m_14174e2e0
