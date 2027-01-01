#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>
#include <windows.h>

// @f4 0x141a8ed00
// hkMemorySnapshotProcess::create   hkmemorysnapshotprocess.cpp:26
namespace f4m_141a8ed10 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkMemorySnapshotProcess_ctor(uint64_t, uint64_t);

int64_t hkMemorySnapshotProcess_create(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x40));
  if (value1 != 0) {
    value1 = hkMemorySnapshotProcess_ctor((uint64_t)(value1), (uint64_t)(argument1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace f4m_141a8ed10

// @f4 0x141a8ed60
// hkMemorySnapshotProcess::registerProcess   hkmemorysnapshotprocess.cpp:21
namespace f4m_141a8ed70 {
extern int hkMemorySnapshotProcess_m_tag;
extern void* hkSingleton_s_instance;
int hkProcessFactory_registerProcess(void*, const char*, void (*)());
void hkMemorySnapshotProcess_create();

void hkMemorySnapshotProcess_registerProcess()
{
    hkMemorySnapshotProcess_m_tag = hkProcessFactory_registerProcess(hkSingleton_s_instance, "* Grab Memory Snapshot", hkMemorySnapshotProcess_create);
}
}   // namespace f4m_141a8ed70

// @f4 0x141a8ee70
// hkMemorySnapshotProcess::hkMemorySnapshotProcess   hkmemorysnapshotprocess.cpp:32
namespace f4m_141a8ee80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142e02868[];
extern unsigned char DAT_142e02898[];

Object* hkMemorySnapshotProcess_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m18 = 1;
    apArg1->m0 = DAT_142e02868;
    apArg1->m10 = DAT_142e02898;
    return apArg1;
}
}   // namespace f4m_141a8ee80

// @f4 0x141a8eea0
// hkMemorySnapshotProcess::~hkMemorySnapshotProcess
namespace f4m_141a8eeb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dd4048[];

void* hkMemorySnapshotProcess_dtor(Object* apArg1)
{
    apArg1->m10 = DAT_142dd4048;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141a8eeb0

// @f4 0x141a8eec0
// hkMemorySnapshotProcess::operator new   hkmemorysnapshotprocess.h:21
namespace f4m_141a8eed0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkMemorySnapshotProcess_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a8eed0

// @f4 0x141a8eef0
// hkMemorySnapshotProcess::operator delete   hkmemorysnapshotprocess.h:21
namespace f4m_141a8ef00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkMemorySnapshotProcess_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a8ef00

// @f4 0x141a8ef50
// hkMemorySnapshotProcess::`scalar deleting destructor'
namespace f4m_141a8ef60 {
extern void* DAT_142dd4048;
extern void* DAT_142c4a7c0;
extern DWORD hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

struct Object2_141a8ef60
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadData_141a8ef60
{
    char pad00[0x58];
    Object2_141a8ef60* allocator58;
};

struct Object_141a8ef60
{
    void* vtable00;      
    uint16_t unk08;
    uint16_t size0a;     
    uint32_t unk0c;
    void* vtable10;      
};

void* hkMemorySnapshotProcess_scalar_deleting_destructor(Object_141a8ef60* object, uint8_t shouldFree)
{
    object->vtable10 = &DAT_142dd4048;
    object->vtable00 = &DAT_142c4a7c0;

    if (shouldFree & 1)
    {
        uint32_t size = 0x40;
        if (object->size0a != 0xffff)
            size = object->size0a;

        ThreadData_141a8ef60* tls = (ThreadData_141a8ef60*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Object2_141a8ef60* allocator = tls->allocator58;
        allocator->unk10(object, size);
    }

    return object;
}
}   // namespace f4m_141a8ef60

// @f4 0x141a8efd0
// hkMemorySnapshotProcess::getProcessTag   hkmemorysnapshotprocess.h:32
namespace f4m_141a8efe0 {
extern unsigned int hkMemorySnapshotProcess_m_tag;
unsigned int hkMemorySnapshotProcess_getProcessTag()
{
    return hkMemorySnapshotProcess_m_tag;
}
}   // namespace f4m_141a8efe0
