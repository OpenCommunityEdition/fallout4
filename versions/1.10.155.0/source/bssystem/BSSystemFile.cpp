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

// @f4 0x141b46f40
// BSSystemFile::BSSystemFile   bssystemfile.cpp:63
namespace f4m_141b46f50 {
struct Packed_141b46f50
{
    uint32_t flags;         // 0x00

    Packed_141b46f50* BSSystemFile_ctor(void* a, uint32_t b, uint32_t c, uint8_t hi, void* d, uint8_t lo);
};

uint32_t BSSystemFile_DoOpen(Packed_141b46f50* self, void* a, uint32_t b, uint32_t c, void* d);

Packed_141b46f50* Packed_141b46f50::BSSystemFile_ctor(void* a, uint32_t b, uint32_t c, uint8_t hi, void* d, uint8_t lo)
{
    flags = ((hi << 1) | lo) << 30;
    uint32_t value = BSSystemFile_DoOpen(this, a, b, c, d);
    flags = (flags & 0x80000000) | value;
    return this;
}
}   // namespace f4m_141b46f50

// @f4 0x141b46f90
// BSSystemFile::~BSSystemFile   bssystemfile.cpp:71
namespace f4m_141b46fa0 {
void BSSystemFile_DoClose();

void BSSystemFile_dtor(void)
{
    BSSystemFile_DoClose();
    return;
}
}   // namespace f4m_141b46fa0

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

// @f4 0x141b47020
// BSSystemFile::DoTruncate   bssystemfile.cpp:78
namespace f4m_141b47030 {
// Moves the file pointer.  src: traced callee (SetFilePointerEx wrapper)
extern "C" int32_t BSSystemFile_DoSeek(void* pFile, int64_t iDistance,
                                 uint32_t uMethod, int64_t* pNewPosition);

// Truncates the file at the current position.  src: traced callee
extern "C" int32_t BSSystemFile_DoSetEndOfFile(void* pFile);

// Seeks the given distance back from the end and truncates there.
// src: reasoned name
//
// Keeping the result in a local makes cl reuse eax across the second call:
// `test eax, eax; jne done; ... call BSSystemFile_DoSetEndOfFile; done: ret`.  The unused
// out-parameter lives in the second parameter's home slot.
int32_t BSSystemFile_DoTruncate(void* self, int64_t iDistance)
{
    int64_t iNewPosition;

    int32_t iResult = BSSystemFile_DoSeek(self, -iDistance, 2, &iNewPosition);
    if (iResult == 0)
        iResult = BSSystemFile_DoSetEndOfFile(self);

    return iResult;
}
}   // namespace f4m_141b47030

// @f4 0x141b47060
// BSSystemFile::Invalidate   bssystemfile.cpp:119
namespace f4m_141b47070 {
struct Object
{
	unsigned int u0;
};
void BSSystemFile_InvalidateFile(Object* apThis);

void BSSystemFile_Invalidate(Object* apThis)
{
	apThis->u0 = 1;
	BSSystemFile_InvalidateFile(apThis);
}
}   // namespace f4m_141b47070

// @f4 0x141b47080
// BSSystemFileAsyncFunctor::~BSSystemFileAsyncFunctor   bssystemfile.cpp:20
namespace f4m_141b47090 {
// The destructor of BSSystemFileAsyncFunctor: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSSystemFileAsyncFunctor {
public:
    virtual ~BSSystemFileAsyncFunctor();
};

BSSystemFileAsyncFunctor::~BSSystemFileAsyncFunctor()
{
}
}   // namespace f4m_141b47090

// @f4 0x141b470a0
// BSSystemFileAsyncFunctor::operator()   bssystemfile.cpp:25
namespace f4m_141b470b0 {
class BSSystemFileAsyncFunctor;

void BSSystemFileAsyncFunctor_op_call(BSSystemFileAsyncFunctor*)
{
}
}   // namespace f4m_141b470b0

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

// @f4 0x141b47330
// BSSystemFile::ReadAsync   bssystemfile.h:144
namespace f4m_141b47340 {
// Async file-read request object.  The high bit of status marks a usable handle,
// the remaining bits carry the result of the most recent read.  src: reasoned name
// from the ReadFileEx call in the callee at 0x141b47b80.
struct AsyncFileRead {
    uint32_t status;      // +0x00
    uint32_t reserved;    // +0x04
    void* handle;         // +0x08
};

// Overlapped I/O block used with ReadFileEx; the extra tail fields are request
// bookkeeping written by the callee.  src: reasoned name from the ReadFileEx call.
struct ReadOverlapped {
    uintptr_t internal;        // +0x00
    uintptr_t internalHigh;    // +0x08
    uint32_t offset;           // +0x10
    uint32_t offsetHigh;       // +0x14
    void* hEvent;              // +0x18
    uint32_t bytesTransferred; // +0x20
    uint32_t offsetTail;       // +0x24
    ReadOverlapped* self;      // +0x28
};

uint32_t BSSystemFile_DoReadAsync(AsyncFileRead* request, void* buffer, uint32_t bytes, uint64_t offset, ReadOverlapped* overlapped);

uint32_t BSSystemFile_ReadAsync(AsyncFileRead* request, void* buffer, uint32_t bytes, uint64_t offset, ReadOverlapped* overlapped) {
    uint32_t result = BSSystemFile_DoReadAsync(request, buffer, bytes, offset, overlapped);
    request->status = (request->status & 0x80000000u) | result;
    return result;
}
}   // namespace f4m_141b47340

// @f4 0x141b47360
// BSSystemFile::WriteAsync   bssystemfile.h:146
namespace f4m_141b47370 {
struct Object;

struct Object
{
	unsigned int u0;
};

unsigned __int64 BSSystemFile_DoWriteAsync(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSSystemFile_WriteAsync(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	unsigned __int64 r0 = BSSystemFile_DoWriteAsync(apThis, auiArg1, auiArg2, auiArg3, auiArg4);
	unsigned __int64 v0 = r0;
	apThis->u0 = apThis->u0 & 0x80000000;
	apThis->u0 = apThis->u0 | (unsigned int)v0;
}
}   // namespace f4m_141b47370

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
