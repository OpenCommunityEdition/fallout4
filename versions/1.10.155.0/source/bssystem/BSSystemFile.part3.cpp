#include "f4_common.h"
#include <utility>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "MemoryManager.h"
#include <windows.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141b46fa0
// BSSystemFile::SetErrorCallback   bssystemfile.cpp:97
namespace f4m_141b46fb0 {
extern void* BSSystemFile_spErrorCallback;

void BSSystemFile_SetErrorCallback(void* rcx)
{
    BSSystemFile_spErrorCallback = rcx;
}
}   // namespace f4m_141b46fb0

// @f4 0x141b46fb0
// BSSystemFile::InvokeErrorCallback   bssystemfile.cpp:107
namespace f4m_141b46fc0 {
// The process-wide critical section.  src: reasoned name
extern "C" char ErrorCallbackLock_f[];

// The installed dispatch handler, if any.  src: reasoned name
extern "C" bool (*BSSystemFile_spErrorCallback)(void* self, uint32_t first, uint32_t second);

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lock);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lock);

// Runs the installed handler under the process lock; the default is success.
// src: reasoned name
bool Dispatch(void* self, uint32_t first, uint32_t second)
{
    EnterCriticalSection(ErrorCallbackLock_f);

    bool handled;
    if (BSSystemFile_spErrorCallback != NULL)
        handled = BSSystemFile_spErrorCallback(self, first, second);
    else
        handled = true;

    LeaveCriticalSection(ErrorCallbackLock_f);
    return handled;
}
}   // namespace f4m_141b46fc0

// @f4 0x141b472e0
// BSSystemFileAsyncFunctor::`scalar deleting destructor'
namespace f4m_141b472f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSSystemFileAsyncFunctor@@)
class BSSystemFileAsyncFunctor {
public:
    virtual ~BSSystemFileAsyncFunctor() {}
};

// src: RTTI (slot 0 of BSSystemFileAsyncFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSystemFileAsyncFunctor* object, unsigned int flags)
{
    object->BSSystemFileAsyncFunctor::~BSSystemFileAsyncFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b472f0

// @f4 0x142aee040
// `anonymous namespace'::`dynamic initializer for 'ErrorCallbackLock''   bssystemfile.cpp:15
namespace f4m_142aee050 {
extern unsigned char ErrorCallbackLock_f[];
extern unsigned char destroy_ErrorCallbackLock[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_f(void (*)());

void init_ErrorCallbackLock()
{
    InitializeCriticalSection(&ErrorCallbackLock_f);
    atexit_f((void (*)())&destroy_ErrorCallbackLock);
}
}   // namespace f4m_142aee050

// @f4 0x142bfdd40
// `anonymous namespace'::`dynamic atexit destructor for 'ErrorCallbackLock''
namespace f4m_142bfdd50 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION ErrorCallbackLock_f;

void destroy_ErrorCallbackLock_2()
{
    DeleteCriticalSection(&ErrorCallbackLock_f);
}
}   // namespace f4m_142bfdd50
