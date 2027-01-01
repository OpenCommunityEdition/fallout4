#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <new>
#include <stdint.h>
#include <Windows.h>

// @f4 0x14211e2d0
// Scaleform::Lock::Lock   sf_atomic.cpp:40
namespace f4m_14211e2e0 {
// Win32 entry points used for the one-time lookup.  src: reasoned name
extern "C" __declspec(dllimport) void* __stdcall LoadLibraryA(const char* name);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* module, const char* name);
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* criticalSection);

// The one-time kernel32 lookup state and function pointer.  src: reasoned name
extern "C" uint8_t initTried;
extern "C" void* pInitFn;

typedef void (__stdcall *InitializeCriticalSectionAndSpinCountFn)(void* criticalSection, unsigned long spinCount);

// src: reasoned name — initialises a critical section with a spin count, using
// the kernel32 entry point when it is available.
void* Scaleform_Lock_ctor(void* criticalSection, unsigned long spinCount)
{
    InitializeCriticalSectionAndSpinCountFn initialize;

    if (initTried == 0)
    {
        void* module = LoadLibraryA("kernel32.dll");
        initialize = (InitializeCriticalSectionAndSpinCountFn)GetProcAddress(module, "InitializeCriticalSectionAndSpinCount");
        initTried = 1;
        pInitFn = (void*)initialize;
    }
    else
    {
        initialize = (InitializeCriticalSectionAndSpinCountFn)pInitFn;
    }

    if (initialize != NULL)
    {
        initialize(criticalSection, spinCount);
        return criticalSection;
    }

    InitializeCriticalSection(criticalSection);
    return criticalSection;
}
}   // namespace f4m_14211e2e0

// @f4 0x14211e350
// Scaleform::Lock::~Lock   sf_atomic.cpp:72
namespace f4m_14211e360 {
namespace Scaleform
{
    // src: PC_PDB_2019 0x14211e360
    class Lock
    {
    public:
        ~Lock();

    private:
        CRITICAL_SECTION cs;
    };

    // src: PC_PDB_2019 0x14211e360
    Lock::~Lock()
    {
        DeleteCriticalSection(&cs);
    }
}
}   // namespace f4m_14211e360
