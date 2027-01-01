#include "f4_common.h"
#include <cstdint>

// @f4 0x141e09680
// finishLoadedObjecthknpVehicleDefaultVelocityDamper   hknpvehicledefaultvelocitydamperreflection.cpp:69
namespace f4m_141e09690 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e94aa8;

void finishLoadedObjecthknpVehicleDefaultVelocityDamper_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e94aa8;
    }
}
}   // namespace f4m_141e09690

// @f4 0x141e096a0
// cleanupLoadedObjecthknpVehicleDefaultVelocityDamper   hknpvehicledefaultvelocitydamperreflection.cpp:75
namespace f4m_141e096b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultVelocityDamper_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e096b0

// @f4 0x141e096b0
// getVtablehknpVehicleDefaultVelocityDamper   hknpvehicledefaultvelocitydamperreflection.cpp:79
namespace f4m_141e096c0 {
extern unsigned char DAT_142e94aa8[];

void* getVtablehknpVehicleDefaultVelocityDamper_f()
{
    return DAT_142e94aa8;
}
}   // namespace f4m_141e096c0

// @f4 0x141e096c0
// hknpVehicleDefaultVelocityDamper::hknpVehicleDefaultVelocityDamper   hknpvehicledefaultvelocitydamper.h:29
namespace f4m_141e096d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e94aa8[];

Object* hknpVehicleDefaultVelocityDamper_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e94aa8;
    return apArg1;
}
}   // namespace f4m_141e096d0

// @f4 0x141e096d0
// hknpVehicleVelocityDamper::hknpVehicleVelocityDamper   hknpvehiclevelocitydamper.h:25
namespace f4m_141e096e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e94a78[];

Object* hknpVehicleVelocityDamper_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e94a78;
    return apArg1;
}
}   // namespace f4m_141e096e0

// @f4 0x141e096e0
// hknpVehicleDefaultVelocityDamper::~hknpVehicleDefaultVelocityDamper
namespace f4m_141e096f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hknpVehicleDefaultVelocityDamper_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e096f0

// @f4 0x141e096f0
// hknpVehicleVelocityDamper::~hknpVehicleVelocityDamper
namespace f4m_141e09700 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hknpVehicleVelocityDamper_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e09700

// @f4 0x141e09700
// hknpVehicleDefaultVelocityDamper::operator new   hknpvehicledefaultvelocitydamper.h:22
namespace f4m_141e09710 {
// src: PC_PDB_2019 0x141e09710
class hknpVehicleDefaultVelocityDamper {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleDefaultVelocityDamper::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e09710

// @f4 0x141e09710
// hknpVehicleDefaultVelocityDamper::operator delete   hknpvehicledefaultvelocitydamper.h:22
namespace f4m_141e09720 {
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

void hknpVehicleDefaultVelocityDamper_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e09720

// @f4 0x141e09760
// hknpVehicleVelocityDamper::operator delete   hknpvehiclevelocitydamper.h:22
namespace f4m_141e09770 {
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

void hknpVehicleVelocityDamper_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e09770

// @f4 0x141e097b0
// hknpVehicleDefaultVelocityDamper::`scalar deleting destructor'
namespace f4m_141e097c0 {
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

hkObj* target_141e097c0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e097c0

// @f4 0x141e09810
// hknpVehicleVelocityDamper::`scalar deleting destructor'
namespace f4m_141e09820 {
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

hkObj* target_141e09820(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e09820

// @f4 0x142b12ab0
// `dynamic initializer for 'hknpVehicleDefaultVelocityDamperClass''   hknpvehicledefaultvelocitydamperreflection.cpp:59
namespace f4m_142b12ac0 {
extern unsigned char hknpVehicleDefaultVelocityDamperClass_Members[];
extern unsigned char hknpVehicleVelocityDamperClass[];
extern unsigned char hknpVehicleDefaultVelocityDamperClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultVelocityDamperClass()
{
    hkClass_ctor(hknpVehicleDefaultVelocityDamperClass_f, "hknpVehicleDefaultVelocityDamper", hknpVehicleVelocityDamperClass, 32, 0, 0, 0, 0, hknpVehicleDefaultVelocityDamperClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b12ac0

// @f4 0x142b12b20
// `dynamic initializer for 'hknpVehicleDefaultVelocityDamperTypeInfo''   hknpvehicledefaultvelocitydamperreflection.cpp:101
namespace f4m_142b12b30 {
extern const char* hknpVehicleDefaultVelocityDamperTypeInfo_f;
extern const char* DAT_146575fe8;
extern void* DAT_146575ff0;
extern void* DAT_146575ff8;
extern void* DAT_146576000;
extern unsigned __int64 DAT_146576008;
void* getVtablehknpVehicleDefaultVelocityDamper_f();
void finishLoadedObjecthknpVehicleDefaultVelocityDamper_f(void* apObject);
void cleanupLoadedObjecthknpVehicleDefaultVelocityDamper_f(void* apObject);

void init_hknpVehicleDefaultVelocityDamperTypeInfo()
{
	void* pType = getVtablehknpVehicleDefaultVelocityDamper_f();
	hknpVehicleDefaultVelocityDamperTypeInfo_f = "hknpVehicleDefaultVelocityDamper";
	DAT_146575fe8 = "!hknpVehicleDefaultVelocityDamper";
	DAT_146575ff0 = finishLoadedObjecthknpVehicleDefaultVelocityDamper_f;
	DAT_146575ff8 = cleanupLoadedObjecthknpVehicleDefaultVelocityDamper_f;
	DAT_146576000 = pType;
	DAT_146576008 = 0x20;
}
}   // namespace f4m_142b12b30
