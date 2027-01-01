#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include <xutility>
#include <intrin.h>

// @f4 0x1425ed7a0
// ??$Delete@VBaseCallback@bnet@@@Memory@_impl@bnet@@SAXPEAVBaseCallback@2@@Z
namespace f4m_1425ed7b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425ed7b0

// @f4 0x1425ed7d0
// ??1Thread@bnet@@QEAA@XZ
namespace f4m_1425ed7e0 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" void* DAT_1465a34c0;

struct Cls_1425ed7e0 {
    void* unk00;
    void* handle;
};

extern "C" void bnet_Thread_dtor(Cls_1425ed7e0* self)
{
    if (self->handle != nullptr) {
        WaitForSingleObject(self->handle, 0xFFFFFFFFU);
        CloseHandle(self->handle);
        self->handle = nullptr;
    }
    void* obj = self->unk00;
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, int);
        Fn fn = reinterpret_cast<Fn>(vtbl[0]);
        fn(obj, 0);
        typedef void (*Fn2)(void*);
        Fn2 fn2 = reinterpret_cast<Fn2>(DAT_1465a34c0);
        fn2(obj);
    }
}
}   // namespace f4m_1425ed7e0

// @f4 0x1425ed830
// ?Create@Thread@bnet@@AEAA?AW4BNetError@2@XZ
namespace f4m_1425ed840 {
// bnet_Thread_Create: starts the worker thread (2 MB stack) running bnet_Thread_ThreadFunction on this object
// and records its handle and id; returns 0, or the last-error result when either step fails.

extern "C" __declspec(dllimport) void* __stdcall CreateThread(void* a_attributes, unsigned long long a_stackSize,
                                                              unsigned long(__stdcall* a_start)(void*),
                                                              void* a_parameter, unsigned long a_flags,
                                                              unsigned long* a_threadId);
extern "C" __declspec(dllimport) unsigned long __stdcall GetThreadId(void* a_thread);

unsigned long __stdcall bnet_Thread_ThreadFunction(void* a_parameter);
int bnet_WindowsToSDKError_GetLastError();

struct WorkerThread
{
    int bnet_Thread_Create();

    void* unk00;
    void* handle;
    unsigned long id;
};

int WorkerThread::bnet_Thread_Create()
{
    handle = CreateThread(0, 0x200000, bnet_Thread_ThreadFunction, this, 0, 0);
    if (!handle) {
        return bnet_WindowsToSDKError_GetLastError();
    }
    id = GetThreadId(handle);
    if (!id) {
        return bnet_WindowsToSDKError_GetLastError();
    }
    return 0;
}
}   // namespace f4m_1425ed840

// @f4 0x1425ed890
// ?Create@Thread@bnet@@AEAA?AW4BNetError@2@_KH@Z
namespace f4m_1425ed8a0 {
extern "C" {
typedef unsigned long (__stdcall* ThreadStartRoutine)(void*);
__declspec(dllimport) void* __stdcall CreateThread(
    void* threadAttributes,
    size_t stackSize,
    ThreadStartRoutine startAddress,
    void* parameter,
    uint32_t creationFlags,
    uint32_t* threadId);
__declspec(dllimport) uint32_t __stdcall GetThreadId(void* thread);
__declspec(dllimport) size_t __stdcall SetThreadAffinityMask(void* thread, size_t threadAffinityMask);
__declspec(dllimport) int __stdcall SetThreadPriority(void* thread, int priority);
}

extern unsigned long __stdcall bnet_Thread_ThreadFunction(void* arg);
extern uint64_t bnet_WindowsToSDKError_GetLastError();

extern const size_t impl_ThreadType_THREAD_DEFAULT_AFFINITY;
extern const int impl_ThreadType_THREAD_DEFAULT_PRIORITY;

struct ThreadObject {
    uint64_t pad0;
    void* handle;
    uint32_t threadId;

    uint64_t bnet_Thread_Create_2(size_t affinityMask, int priority);
};

uint64_t ThreadObject::bnet_Thread_Create_2(size_t affinityMask, int priority) {
    handle = CreateThread(nullptr, 0x200000, &bnet_Thread_ThreadFunction, this, 0, nullptr);
    if (!handle || (threadId = GetThreadId(handle)) == 0) {
        uint64_t err = bnet_WindowsToSDKError_GetLastError();
        if (err != 0) {
            return err;
        }
    }
    if (handle) {
        if (affinityMask != impl_ThreadType_THREAD_DEFAULT_AFFINITY) {
            if (!SetThreadAffinityMask(handle, affinityMask)) {
                return bnet_WindowsToSDKError_GetLastError();
            }
        }
        if (priority != impl_ThreadType_THREAD_DEFAULT_PRIORITY) {
            if (!SetThreadPriority(handle, priority)) {
                return bnet_WindowsToSDKError_GetLastError();
            }
        }
    }
    return 0;
}
}   // namespace f4m_1425ed8a0

// @f4 0x1425ed950
// ?Shutdown@Thread@bnet@@QEAAXXZ
namespace f4m_1425ed960 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct FUN_1425ed960_Struct {
    uint64_t unk00;
    void* handle;
};

extern "C" void bnet_Thread_Shutdown(FUN_1425ed960_Struct* self)
{
    void* handle = self->handle;
    if (handle != nullptr) {
        WaitForSingleObject(handle, 0xFFFFFFFF);
        CloseHandle(self->handle);
        self->handle = nullptr;
    }
}
}   // namespace f4m_1425ed960

// @f4 0x1425ed990
// ?ThreadFunction@Thread@bnet@@CAKPEAX@Z
namespace f4m_1425ed9a0 {
struct Target_1425ed9a0 {
    virtual void Unused0();
    virtual void Run();
};

// Runs the second virtual function of the object the holder points to; returns 0.
int bnet_Thread_ThreadFunction(Target_1425ed9a0** holder)
{
    (*holder)->Run();
    return 0;
}
}   // namespace f4m_1425ed9a0

// @f4 0x1425ed9b0
// ?join@Thread@bnet@@QEAAXXZ
namespace f4m_1425ed9c0 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct FUN_1425ed960_Struct {
    uint64_t unk00;
    void* handle;
};

extern "C" void bnet_Thread_join(FUN_1425ed960_Struct* self)
{
    void* handle = self->handle;
    if (handle != nullptr) {
        WaitForSingleObject(handle, 0xFFFFFFFF);
        CloseHandle(self->handle);
        self->handle = nullptr;
    }
}
}   // namespace f4m_1425ed9c0
