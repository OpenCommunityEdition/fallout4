#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141dee8f0
// finishLoadedObjecthkbParticleSystemEventPayload   hkbparticlesystemeventpayloadreflection.cpp:188
namespace f4m_141dee900 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e6ece8;

void finishLoadedObjecthkbParticleSystemEventPayload_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e6ece8;
    }
}
}   // namespace f4m_141dee900

// @f4 0x141dee910
// cleanupLoadedObjecthkbParticleSystemEventPayload   hkbparticlesystemeventpayloadreflection.cpp:194
namespace f4m_141dee920 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbParticleSystemEventPayload_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee920

// @f4 0x141dee920
// getVtablehkbParticleSystemEventPayload   hkbparticlesystemeventpayloadreflection.cpp:198
namespace f4m_141dee930 {
extern unsigned char DAT_142e6ece8[];

void* getVtablehkbParticleSystemEventPayload_f()
{
    return DAT_142e6ece8;
}
}   // namespace f4m_141dee930

// @f4 0x141dee930
// hkEnum<enum hkbParticleSystemEventPayload::SystemType,unsigned char>::hkEnum<enum hkbParticleSystemEventPayload::SystemType,unsigned char>   hkbasetypes.h:749
namespace f4m_141dee940 {
struct Obj_141dee940
{
    void* hkEnum_ctor();
};

void* Obj_141dee940::hkEnum_ctor()
{
    return this;
}
}   // namespace f4m_141dee940

// @f4 0x141dee940
// hkbParticleSystemEventPayload::hkbParticleSystemEventPayload   hkbparticlesystemeventpayload.h:53
namespace f4m_141dee950 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e6ece8[];

Object* hkbParticleSystemEventPayload_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e6ece8;
    return apArg1;
}
}   // namespace f4m_141dee950

// @f4 0x141dee950
// hkbParticleSystemEventPayload::~hkbParticleSystemEventPayload
namespace f4m_141dee960 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbParticleSystemEventPayload_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141dee960

// @f4 0x141dee960
// hkbParticleSystemEventPayload::operator new   hkbparticlesystemeventpayload.h:23
namespace f4m_141dee970 {
// src: PC_PDB_2019 0x141dee970
class hkbParticleSystemEventPayload {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbParticleSystemEventPayload::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dee970

// @f4 0x141dee970
// hkbParticleSystemEventPayload::operator delete   hkbparticlesystemeventpayload.h:23
namespace f4m_141dee980 {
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

void hkbParticleSystemEventPayload_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141dee980

// @f4 0x141dee9c0
// hkbParticleSystemEventPayload::`scalar deleting destructor'
namespace f4m_141dee9d0 {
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

hkObj* target_141dee9d0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141dee9d0

// @f4 0x142b04cd0
// `dynamic initializer for 'hkbParticleSystemEventPayloadClass''   hkbparticlesystemeventpayloadreflection.cpp:178
namespace f4m_142b04ce0 {
extern unsigned char hkbParticleSystemEventPayloadEnums[];
extern unsigned char hkbParticleSystemEventPayload_Default[];
extern unsigned char hkbParticleSystemEventPayloadClass_Members_f[];
extern unsigned char hkbEventPayloadClass[];
extern unsigned char hkbParticleSystemEventPayloadClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbParticleSystemEventPayloadClass()
{
    hkClass_ctor(hkbParticleSystemEventPayloadClass_f, "hkbParticleSystemEventPayload", hkbEventPayloadClass, 80, 0, 0, hkbParticleSystemEventPayloadEnums, 1, hkbParticleSystemEventPayloadClass_Members_f, 6, hkbParticleSystemEventPayload_Default, 0, 0, 0);
}
}   // namespace f4m_142b04ce0

// @f4 0x142b04d50
// `dynamic initializer for 'hkbParticleSystemEventPayloadClass_Members''   hkbparticlesystemeventpayloadreflection.cpp:130
namespace f4m_142b04d60 {
extern void* hkbParticleSystemEventPayloadSystemTypeEnum;
extern void* DAT_14385c290;

void* init_hkbParticleSystemEventPayloadClass_Members()
{
    DAT_14385c290 = hkbParticleSystemEventPayloadSystemTypeEnum;
    return hkbParticleSystemEventPayloadSystemTypeEnum;
}
}   // namespace f4m_142b04d60

// @f4 0x142b04d60
// `dynamic initializer for 'hkbParticleSystemEventPayloadTypeInfo''   hkbparticlesystemeventpayloadreflection.cpp:220
namespace f4m_142b04d70 {
extern const void* hkbParticleSystemEventPayloadTypeInfo_f;
extern const void* DAT_14656cca8;
extern void (*DAT_14656ccb0)();
extern void (*DAT_14656ccb8)();
extern void* DAT_14656ccc0;
extern unsigned __int64 DAT_14656ccc8;
extern char DAT_142e6ed30[];
extern char DAT_142e6ed50[];
void* getVtablehkbParticleSystemEventPayload_f();
void finishLoadedObjecthkbParticleSystemEventPayload_f();
void cleanupLoadedObjecthkbParticleSystemEventPayload_f();

void init_hkbParticleSystemEventPayloadTypeInfo()
{
	void* pResult = getVtablehkbParticleSystemEventPayload_f();
	hkbParticleSystemEventPayloadTypeInfo_f = DAT_142e6ed30;
	DAT_14656cca8 = DAT_142e6ed50;
	DAT_14656ccb0 = finishLoadedObjecthkbParticleSystemEventPayload_f;
	DAT_14656ccb8 = cleanupLoadedObjecthkbParticleSystemEventPayload_f;
	DAT_14656ccc0 = pResult;
	DAT_14656ccc8 = 0x50;
}
}   // namespace f4m_142b04d70
