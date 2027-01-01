#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e09f60
// hknpVehicleRayCastWheelCollide::staticClass   hknpvehicleraycastwheelcollidereflection.cpp:56
namespace f4m_141e09f70 {
extern unsigned char hknpVehicleRayCastWheelCollideClass_f[];

void* hknpVehicleRayCastWheelCollide_staticClass()
{
    return hknpVehicleRayCastWheelCollideClass_f;
}
}   // namespace f4m_141e09f70

// @f4 0x141e09f70
// finishLoadedObjecthknpVehicleRayCastWheelCollide   hknpvehicleraycastwheelcollidereflection.cpp:63
namespace f4m_141e09f80 {
extern uint8_t DAT_142e957c8[];
extern uint8_t DAT_142e95958[];

void finishLoadedObjecthknpVehicleRayCastWheelCollide_f(uint64_t *argument1,int argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e957c8);
    if (argument2 != 0) {
      *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
    }
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e95958);
    if (argument2 != 0) {
      *(uint8_t *)((int64_t)argument1 + 0x11) = 1;
    }
  }
  return;
}
}   // namespace f4m_141e09f80

// @f4 0x141e09fb0
// cleanupLoadedObjecthknpVehicleRayCastWheelCollide   hknpvehicleraycastwheelcollidereflection.cpp:69
namespace f4m_141e09fc0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleRayCastWheelCollide_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e09fc0

// @f4 0x141e09fc0
// getVtablehknpVehicleRayCastWheelCollide   hknpvehicleraycastwheelcollidereflection.cpp:73
namespace f4m_141e09fd0 {
extern unsigned char DAT_142e95958[];

void* getVtablehknpVehicleRayCastWheelCollide_f()
{
    return DAT_142e95958;
}
}   // namespace f4m_141e09fd0

// @f4 0x141e09fd0
// hknpVehicleRayCastWheelCollide::hknpVehicleRayCastWheelCollide   hknpvehicleraycastwheelcollide.h:38
namespace f4m_141e09fe0 {
extern uint8_t DAT_142e957c8[];
extern uint8_t DAT_142e95958[];

uint64_t * hknpVehicleRayCastWheelCollide_ctor(uint64_t *argument1,int argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e957c8);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
  }
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e95958);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 1;
  }
  return argument1;
}
}   // namespace f4m_141e09fe0

// @f4 0x141e0a000
// hknpVehicleRayCastWheelCollide::operator new   hknpvehicleraycastwheelcollide.h:30
namespace f4m_141e0a010 {
// src: PC_PDB_2019 0x141e0a010
class hknpVehicleRayCastWheelCollide {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleRayCastWheelCollide::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e0a010

// @f4 0x141e0a010
// hknpVehicleRayCastWheelCollide::operator delete   hknpvehicleraycastwheelcollide.h:30
namespace f4m_141e0a020 {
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

void hknpVehicleRayCastWheelCollide_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e0a020

// @f4 0x141e0a060
// hknpVehicleRayCastWheelCollide::`scalar deleting destructor'
namespace f4m_141e0a070 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpVehicleRayCastWheelCollide_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141e0a070(hkObj* self, uint32_t flags) {
    hknpVehicleRayCastWheelCollide_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e0a070

// @f4 0x142b12de0
// `dynamic initializer for 'hknpVehicleRayCastWheelCollideClass''   hknpvehicleraycastwheelcollidereflection.cpp:53
namespace f4m_142b12df0 {
extern unsigned char hknpVehicleWheelCollideClass[];
extern unsigned char hknpVehicleRayCastWheelCollideClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void init_hknpVehicleRayCastWheelCollideClass()
{
    hkClass_ctor(hknpVehicleRayCastWheelCollideClass_f, "hknpVehicleRayCastWheelCollide", hknpVehicleWheelCollideClass, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
}
}   // namespace f4m_142b12df0

// @f4 0x142b12e40
// `dynamic initializer for 'hknpVehicleRayCastWheelCollideTypeInfo''   hknpvehicleraycastwheelcollidereflection.cpp:95
namespace f4m_142b12e50 {
extern const char* hknpVehicleRayCastWheelCollideTypeInfo_f;
extern const char* DAT_146576208;
extern void* DAT_146576210;
extern void* DAT_146576218;
extern void* DAT_146576220;
extern unsigned __int64 DAT_146576228;
void* getVtablehknpVehicleRayCastWheelCollide_f();
void finishLoadedObjecthknpVehicleRayCastWheelCollide_f(void* apObject);
void cleanupLoadedObjecthknpVehicleRayCastWheelCollide_f(void* apObject);

void init_hknpVehicleRayCastWheelCollideTypeInfo()
{
	void* pType = getVtablehknpVehicleRayCastWheelCollide_f();
	hknpVehicleRayCastWheelCollideTypeInfo_f = "hknpVehicleRayCastWheelCollide";
	DAT_146576208 = "!hknpVehicleRayCastWheelCollide";
	DAT_146576210 = finishLoadedObjecthknpVehicleRayCastWheelCollide_f;
	DAT_146576218 = cleanupLoadedObjecthknpVehicleRayCastWheelCollide_f;
	DAT_146576220 = pType;
	DAT_146576228 = 0x18;
}
}   // namespace f4m_142b12e50
