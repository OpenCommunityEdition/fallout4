#include "f4_common.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141504d10
// hkContainerTempAllocator::Allocator::blockAlloc   hkcontainerallocators.cpp:12
namespace f4m_141504d20 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerTempAllocator_Allocator_blockAlloc(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x50) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x50)), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141504d20

// @f4 0x141504d40
// hkContainerTempAllocator::Allocator::blockFree   hkcontainerallocators.cpp:13
namespace f4m_141504d50 {
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;                                    // the TLS index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok's memory allocator interface.  src: reasoned
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void blockFree(void* p, int numBytes);                        // slot 2 (0x10)
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);                          // slot 4 (0x20)
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int getAllocatedSize(void const* obj, int numBytes) const;    // slot 9 (0x48)
};

// The per-thread Havok context.  src: reasoned
struct ThreadContext
{
    char m_pad000[0x50];
    hkMemoryAllocator* m_p0050;    // 0x50
};

// src: PC_PDB_2019 0x141504d50
extern "C" void hkContainerTempAllocator_Allocator_blockFree(void* pThis, void* p, int numBytes)
{
    ThreadContext* pContext = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    pContext->m_p0050->blockFree(p, numBytes);
}
}   // namespace f4m_141504d50

// @f4 0x141504d80
// hkContainerTempAllocator::Allocator::bufAlloc   hkcontainerallocators.cpp:14
namespace f4m_141504d90 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

// Thread-local holder: slot +0x50 points at the allocator reached through a
// four-entry virtual interface (the call uses vtable slot 3).
class ThreadHolder_141504d90 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void* v03(int& reqNumBytesInOut);
};

class hkMemoryAllocator {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
};

namespace hkContainerTempAllocator {
class Allocator : public hkMemoryAllocator {
public:
    virtual void* bufAlloc(int& reqNumBytesInOut);
};
}

// src: PC_PDB_2019 0x141504d90
void* hkContainerTempAllocator::Allocator::bufAlloc(int& reqNumBytesInOut)
{
    void* block = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadHolder_141504d90** holder = (ThreadHolder_141504d90**)((char*)block + 0x50);
    return (*holder)->v03(reqNumBytesInOut);
}
}   // namespace f4m_141504d90

// @f4 0x141504db0
// hkContainerTempAllocator::Allocator::bufFree   hkcontainerallocators.cpp:15
namespace f4m_141504dc0 {
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;                                    // the TLS index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok's memory allocator interface.  src: reasoned
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void blockFree(void* p, int numBytes);                        // slot 2 (0x10)
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);                          // slot 4 (0x20)
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int getAllocatedSize(void const* obj, int numBytes) const;    // slot 9 (0x48)
};

// The per-thread Havok context.  src: reasoned
struct ThreadContext
{
    char m_pad000[0x50];
    hkMemoryAllocator* m_p0050;    // 0x50
};

// src: PC_PDB_2019 0x141504dc0
extern "C" void hkContainerTempAllocator_Allocator_bufFree(void* pThis, void* p, int numBytes)
{
    ThreadContext* pContext = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    pContext->m_p0050->bufFree(p, numBytes);
}
}   // namespace f4m_141504dc0

// @f4 0x141504df0
// hkContainerTempAllocator::Allocator::bufRealloc   hkcontainerallocators.cpp:16
namespace f4m_141504e00 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadContext_141504e00
{
    uint8_t unk00[0x50];
    void* dispatcher;
};

struct DispatchVtbl_141504e00
{
    uint8_t unk00[0x28];
    void* (*dispatch)(void* self, void* arg1, uint32_t arg2, void* arg3);
};

struct DispatchObject_141504e00
{
    DispatchVtbl_141504e00* vtbl;
};

void* hkContainerTempAllocator_Allocator_bufRealloc(void* arg1, void* arg2, uint32_t arg3, void* arg4)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext_141504e00* context = (ThreadContext_141504e00*)tls;
    DispatchObject_141504e00* object = (DispatchObject_141504e00*)context->dispatcher;
    return object->vtbl->dispatch(object, arg2, arg3, arg4);
}
}   // namespace f4m_141504e00

// @f4 0x141504e40
// hkContainerTempAllocator::Allocator::getMemoryStatistics   hkcontainerallocators.cpp:17
namespace f4m_141504e50 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerTempAllocator_Allocator_getMemoryStatistics(uint64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x50) + 0x40)))((uint64_t)(*(int64_t **)(value1 + 0x50)), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141504e50

// @f4 0x141504e70
// hkContainerTempAllocator::Allocator::getAllocatedSize   hkcontainerallocators.cpp:18
namespace f4m_141504e80 {
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;                                    // the TLS index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok's memory allocator interface.  src: reasoned
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void blockFree(void* p, int numBytes);                        // slot 2 (0x10)
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);                          // slot 4 (0x20)
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int getAllocatedSize(void const* obj, int numBytes) const;    // slot 9 (0x48)
};

// The per-thread Havok context.  src: reasoned
struct ThreadContext
{
    char m_pad000[0x50];
    hkMemoryAllocator* m_p0050;    // 0x50
};

// src: PC_PDB_2019 0x141504e80
extern "C" int hkContainerTempAllocator_Allocator_getAllocatedSize(void* pThis, void const* obj, int nbytes)
{
    ThreadContext* pContext = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return pContext->m_p0050->getAllocatedSize(obj, nbytes);
}
}   // namespace f4m_141504e80

// @f4 0x141504eb0
// hkContainerHeapAllocator::Allocator::blockAlloc   hkcontainerallocators.cpp:30
namespace f4m_141504ec0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_blockAlloc(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141504ec0

// @f4 0x141504ee0
// hkContainerHeapAllocator::Allocator::blockFree   hkcontainerallocators.cpp:31
namespace f4m_141504ef0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_blockFree(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_141504ef0

// @f4 0x141504f20
// hkContainerHeapAllocator::Allocator::bufAlloc   hkcontainerallocators.cpp:32
namespace f4m_141504f30 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

// Thread-local holder: slot +0x58 points at the allocator reached through a
// four-entry virtual interface (the call uses vtable slot 3).
class ThreadHolder_141504f30 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void* v03(int& reqNumBytesInOut);
};

class hkMemoryAllocator {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
};

namespace hkContainerHeapAllocator {
class Allocator : public hkMemoryAllocator {
public:
    virtual void* bufAlloc(int& reqNumBytesInOut);
};
}

// src: PC_PDB_2019 0x141504f30
void* hkContainerHeapAllocator::Allocator::bufAlloc(int& reqNumBytesInOut)
{
    void* block = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadHolder_141504f30** holder = (ThreadHolder_141504f30**)((char*)block + 0x58);
    return (*holder)->v03(reqNumBytesInOut);
}
}   // namespace f4m_141504f30

// @f4 0x141504f50
// hkContainerHeapAllocator::Allocator::bufFree   hkcontainerallocators.cpp:33
namespace f4m_141504f60 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_bufFree(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x20)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_141504f60

// @f4 0x141504f90
// hkContainerHeapAllocator::Allocator::bufRealloc   hkcontainerallocators.cpp:34
namespace f4m_141504fa0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_141504fa0
{
    uint8_t unk00[0x58];            
    void* object;                   
};

struct ForwardVtbl_141504fa0
{
    uint8_t unk00[0x28];            
    void* (*dispatch)(void* self, void* arg2, uint32_t arg3, void* arg4); 
};

struct ForwardObject_141504fa0
{
    ForwardVtbl_141504fa0* vtbl;    
};

void* hkContainerHeapAllocator_Allocator_bufRealloc(void* unused, void* arg2, uint32_t arg3, void* arg4)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ForwardObject_141504fa0* object = (ForwardObject_141504fa0*)((ThreadData_141504fa0*)tls)->object;
    return object->vtbl->dispatch(object, arg2, arg3, arg4);
}
}   // namespace f4m_141504fa0

// @f4 0x141504fe0
// hkContainerHeapAllocator::Allocator::getMemoryStatistics   hkcontainerallocators.cpp:35
namespace f4m_141504ff0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_getMemoryStatistics(uint64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x40)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141504ff0
