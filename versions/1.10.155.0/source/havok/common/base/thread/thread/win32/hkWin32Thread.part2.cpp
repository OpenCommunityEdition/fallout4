#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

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
