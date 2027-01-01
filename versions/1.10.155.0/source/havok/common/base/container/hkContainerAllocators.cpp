#include "f4_common.h"
#include <windows.h>
#include <cstdint>

// @f4 0x141505010
// hkContainerHeapAllocator::Allocator::getAllocatedSize   hkcontainerallocators.cpp:36
namespace f4m_141505020 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_getAllocatedSize(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x48)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_141505020

// @f4 0x141505050
// hkContainerDebugAllocator::Allocator::blockAlloc   hkcontainerallocators.cpp:21
namespace f4m_141505060 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_blockAlloc(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141505060

// @f4 0x141505080
// hkContainerDebugAllocator::Allocator::blockFree   hkcontainerallocators.cpp:22
namespace f4m_141505090 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_blockFree(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_141505090

// @f4 0x1415050c0
// hkContainerDebugAllocator::Allocator::bufAlloc   hkcontainerallocators.cpp:23
namespace f4m_1415050d0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_bufAlloc(uint64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x18)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1415050d0

// @f4 0x1415050f0
// hkContainerDebugAllocator::Allocator::bufFree   hkcontainerallocators.cpp:24
namespace f4m_141505100 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_bufFree(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x20)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_141505100

// @f4 0x141505130
// hkContainerDebugAllocator::Allocator::bufRealloc   hkcontainerallocators.cpp:25
namespace f4m_141505140 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*, int, void*);
};

extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int, void*, int, void*);

void hkContainerDebugAllocator_Allocator_bufRealloc(void* apArg1, void* apArg2, int apArg3, void* apArg4)
{
    ((TlsGetValue(hkMemoryRouter_s_memoryRouter, apArg2, apArg3, apArg4))->m60)->vf5(apArg2, apArg3, apArg4);
}
}   // namespace f4m_141505140

// @f4 0x141505180
// hkContainerDebugAllocator::Allocator::getMemoryStatistics   hkcontainerallocators.cpp:26
namespace f4m_141505190 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_getMemoryStatistics(uint64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x40)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141505190

// @f4 0x1415051b0
// hkContainerDebugAllocator::Allocator::getAllocatedSize   hkcontainerallocators.cpp:27
namespace f4m_1415051c0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_getAllocatedSize(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 0x48)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1415051c0

// @f4 0x141505270
// hkContainerDebugAllocator::Allocator::operator delete   hkcontainerallocators.h:60
namespace f4m_141505280 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerDebugAllocator_Allocator_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_141505280

// @f4 0x1415052b0
// hkContainerHeapAllocator::Allocator::operator delete   hkcontainerallocators.h:41
namespace f4m_1415052c0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerHeapAllocator_Allocator_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_1415052c0

// @f4 0x1415052f0
// hkContainerTempAllocator::Allocator::operator delete   hkcontainerallocators.h:22
namespace f4m_141505300 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerTempAllocator_Allocator_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_141505300

// @f4 0x141505340
// hkContainerDebugAllocator::Allocator::`scalar deleting destructor'
namespace f4m_141505350 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkMemoryAllocator_dtor();

struct Reporter_141505350 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData_141505350 {
    void* unk00;    
    void* unk08;    
    void* unk10;    
    void* unk18;    
    void* unk20;    
    void* unk28;    
    void* unk30;    
    void* unk38;    
    void* unk40;    
    void* unk48;    
    void* unk50;    
    Reporter_141505350* reporter;    
};

void* hkContainerDebugAllocator_Allocator_scalar_deleting_destructor(void* object, uint32_t flags)
{
    hkMemoryAllocator_dtor();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData_141505350* data = (ThreadData_141505350*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        data->reporter->unk10(object, 8);
    }
    return object;
}
}   // namespace f4m_141505350

// @f4 0x141505390
// hkContainerHeapAllocator::Allocator::`scalar deleting destructor'
namespace f4m_1415053a0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkMemoryAllocator_dtor();

struct Reporter_1415053a0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData_1415053a0 {
    void* unk00;    
    void* unk08;    
    void* unk10;    
    void* unk18;    
    void* unk20;    
    void* unk28;    
    void* unk30;    
    void* unk38;    
    void* unk40;    
    void* unk48;    
    void* unk50;    
    Reporter_1415053a0* reporter;    
};

void* hkContainerHeapAllocator_Allocator_scalar_deleting_destructor(void* object, uint32_t flags)
{
    hkMemoryAllocator_dtor();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData_1415053a0* data = (ThreadData_1415053a0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        data->reporter->unk10(object, 8);
    }
    return object;
}
}   // namespace f4m_1415053a0

// @f4 0x1415053e0
// hkContainerTempAllocator::Allocator::`scalar deleting destructor'
namespace f4m_1415053f0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkMemoryAllocator_dtor();

struct Reporter_1415053f0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData_1415053f0 {
    void* unk00;    
    void* unk08;    
    void* unk10;    
    void* unk18;    
    void* unk20;    
    void* unk28;    
    void* unk30;    
    void* unk38;    
    void* unk40;    
    void* unk48;    
    void* unk50;    
    Reporter_1415053f0* reporter;    
};

void* hkContainerTempAllocator_Allocator_scalar_deleting_destructor(void* object, uint32_t flags)
{
    hkMemoryAllocator_dtor();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData_1415053f0* data = (ThreadData_1415053f0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        data->reporter->unk10(object, 8);
    }
    return object;
}
}   // namespace f4m_1415053f0

// @f4 0x141505430
// hkMemoryAllocator::`scalar deleting destructor'
namespace f4m_141505440 {
void hkMemoryAllocator_dtor(void*);

void* hkMemoryAllocator_scalar_deleting_destructor(void* apArg1)
{
    hkMemoryAllocator_dtor(apArg1);
    return apArg1;
}
}   // namespace f4m_141505440

// @f4 0x141505460
// hkMemoryAllocator::getExtendedInterface   hkmemoryallocator.h:182
namespace f4m_141505470 {
int hkMemoryAllocator_getExtendedInterface()
{
    return 0;
}
}   // namespace f4m_141505470

// @f4 0x141505470
// hkMemoryAllocator::resetPeakMemoryStatistics   hkmemoryallocator.h:179
namespace f4m_141505480 {
// src: PC_PDB_2019 (hkMemoryAllocator), 8 bytes
class hkMemoryAllocator {
public:
    virtual void resetPeakMemoryStatistics();
};

// src: PC_PDB_2019 0x141505480
void hkMemoryAllocator::resetPeakMemoryStatistics()
{
}
}   // namespace f4m_141505480

// @f4 0x141505480
// hkMemoryRouter::temp   hkmemoryrouter.h:91
namespace f4m_141505490 {
// src: PC_PDB_2019 0x141505490
class hkMemoryAllocator;
class hkMemoryRouter {
public:
    class hkMemoryAllocator & temp();
};

class hkMemoryAllocator & hkMemoryRouter::temp()
{
    return **reinterpret_cast<class hkMemoryAllocator* const*>(reinterpret_cast<const char*>(this) + 0x50);
}
}   // namespace f4m_141505490
