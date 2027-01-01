#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141e07cd0
// finishLoadedObjecthknpVehicleDefaultAerodynamics   hknpvehicledefaultaerodynamicsreflection.cpp:71
namespace f4m_141e07ce0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e92f48;

void finishLoadedObjecthknpVehicleDefaultAerodynamics_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e92f48;
    }
}
}   // namespace f4m_141e07ce0

// @f4 0x141e07cf0
// cleanupLoadedObjecthknpVehicleDefaultAerodynamics   hknpvehicledefaultaerodynamicsreflection.cpp:77
namespace f4m_141e07d00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultAerodynamics_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e07d00

// @f4 0x141e07d00
// getVtablehknpVehicleDefaultAerodynamics   hknpvehicledefaultaerodynamicsreflection.cpp:81
namespace f4m_141e07d10 {
extern unsigned char DAT_142e92f48[];

void* getVtablehknpVehicleDefaultAerodynamics_f()
{
    return DAT_142e92f48;
}
}   // namespace f4m_141e07d10

// @f4 0x141e07d10
// hknpVehicleAerodynamics::hknpVehicleAerodynamics   hknpvehicleaerodynamics.h:41
namespace f4m_141e07d20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e92f10[];

Object* hknpVehicleAerodynamics_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e92f10;
    return apArg1;
}
}   // namespace f4m_141e07d20

// @f4 0x141e07d20
// hknpVehicleDefaultAerodynamics::hknpVehicleDefaultAerodynamics   hknpvehicledefaultaerodynamics.h:31
namespace f4m_141e07d30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e92f48[];

Object* hknpVehicleDefaultAerodynamics_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e92f48;
    return apArg1;
}
}   // namespace f4m_141e07d30

// @f4 0x141e07d30
// hknpVehicleAerodynamics::~hknpVehicleAerodynamics
namespace f4m_141e07d40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hknpVehicleAerodynamics_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e07d40

// @f4 0x141e07d40
// hknpVehicleDefaultAerodynamics::~hknpVehicleDefaultAerodynamics
namespace f4m_141e07d50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hknpVehicleDefaultAerodynamics_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e07d50

// @f4 0x141e07d50
// hknpVehicleDefaultAerodynamics::operator new   hknpvehicledefaultaerodynamics.h:24
namespace f4m_141e07d60 {
// src: PC_PDB_2019 0x141e07d60
class hknpVehicleDefaultAerodynamics {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleDefaultAerodynamics::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e07d60

// @f4 0x141e07d60
// hknpVehicleAerodynamics::operator delete   hknpvehicleaerodynamics.h:37
namespace f4m_141e07d70 {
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

void hknpVehicleAerodynamics_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e07d70

// @f4 0x141e07db0
// hknpVehicleDefaultAerodynamics::operator delete   hknpvehicledefaultaerodynamics.h:24
namespace f4m_141e07dc0 {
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

void hknpVehicleDefaultAerodynamics_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e07dc0

// @f4 0x141e07e00
// hknpVehicleAerodynamics::`scalar deleting destructor'
namespace f4m_141e07e10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141e07e10(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e07e10

// @f4 0x141e07e60
// hknpVehicleDefaultAerodynamics::`scalar deleting destructor'
namespace f4m_141e07e70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141e07e70(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e07e70

// @f4 0x142b11e80
// `dynamic initializer for 'hknpVehicleDefaultAerodynamicsClass''   hknpvehicledefaultaerodynamicsreflection.cpp:61
namespace f4m_142b11e90 {
extern unsigned char hknpVehicleDefaultAerodynamicsClass_Members[];
extern unsigned char hknpVehicleAerodynamicsClass[];
extern unsigned char hknpVehicleDefaultAerodynamicsClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultAerodynamicsClass()
{
    hkClass_ctor(hknpVehicleDefaultAerodynamicsClass_f, "hknpVehicleDefaultAerodynamics", hknpVehicleAerodynamicsClass, 48, 0, 0, 0, 0, hknpVehicleDefaultAerodynamicsClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b11e90

// @f4 0x142b11ef0
// `dynamic initializer for 'hknpVehicleDefaultAerodynamicsTypeInfo''   hknpvehicledefaultaerodynamicsreflection.cpp:103
namespace f4m_142b11f00 {
extern const char DAT_142e92f80[];  // "hknpVehicleDefaultAerodynamics"
extern const char DAT_142e92fa0[];  // "!hknpVehicleDefaultAerodynamics"
extern unsigned __int64 hknpVehicleDefaultAerodynamicsTypeInfo_f;
extern unsigned __int64 DAT_146575738;
extern unsigned __int64 DAT_146575740;
extern unsigned __int64 DAT_146575748;
extern unsigned __int64 DAT_146575750;
extern unsigned __int64 DAT_146575758;

extern void *getVtablehknpVehicleDefaultAerodynamics_f(void);
extern void finishLoadedObjecthknpVehicleDefaultAerodynamics_f(void *obj, int size);
extern void cleanupLoadedObjecthknpVehicleDefaultAerodynamics_f(void *obj);

void *init_hknpVehicleDefaultAerodynamicsTypeInfo(void)
{
  void *vtable = getVtablehknpVehicleDefaultAerodynamics_f();
  DAT_146575758 = 0x30;
  hknpVehicleDefaultAerodynamicsTypeInfo_f = (unsigned __int64)DAT_142e92f80;
  DAT_146575750 = (unsigned __int64)vtable;
  DAT_146575738 = (unsigned __int64)DAT_142e92fa0;
  DAT_146575740 = (unsigned __int64)finishLoadedObjecthknpVehicleDefaultAerodynamics_f;
  DAT_146575748 = (unsigned __int64)cleanupLoadedObjecthknpVehicleDefaultAerodynamics_f;
  return vtable;
}
}   // namespace f4m_142b11f00
