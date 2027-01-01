#include "f4_common.h"
#include <cstdint>

// @f4 0x141e093f0
// finishLoadedObjecthknpVehicleDefaultTransmission   hknpvehicledefaulttransmissionreflection.cpp:73
namespace f4m_141e09400 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e94918;

void finishLoadedObjecthknpVehicleDefaultTransmission_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e94918;
    }
}
}   // namespace f4m_141e09400

// @f4 0x141e09410
// cleanupLoadedObjecthknpVehicleDefaultTransmission   hknpvehicledefaulttransmissionreflection.cpp:79
namespace f4m_141e09420 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultTransmission_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e09420

// @f4 0x141e09420
// getVtablehknpVehicleDefaultTransmission   hknpvehicledefaulttransmissionreflection.cpp:83
namespace f4m_141e09430 {
extern unsigned char DAT_142e94918[];

void* getVtablehknpVehicleDefaultTransmission_f()
{
    return DAT_142e94918;
}
}   // namespace f4m_141e09430

// @f4 0x141e09430
// hknpVehicleDefaultTransmission::hknpVehicleDefaultTransmission   hknpvehicledefaulttransmission.h:30
namespace f4m_141e09440 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e94918[];

Object* hknpVehicleDefaultTransmission_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e94918;
    return apArg1;
}
}   // namespace f4m_141e09440

// @f4 0x141e09440
// hknpVehicleTransmission::hknpVehicleTransmission   hknpvehicletransmission.h:62
namespace f4m_141e09450 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e948e0[];

Object* hknpVehicleTransmission_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e948e0;
    return apArg1;
}
}   // namespace f4m_141e09450

// @f4 0x141e09450
// hknpVehicleDefaultTransmission::~hknpVehicleDefaultTransmission
namespace f4m_141e09460 {
// src: reasoned 0x141e09460
class hkMemoryAllocator {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void* p, int size);
};
extern char hkContainerHeapAllocator_s_alloc[];
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) {}
    hkBaseObject() {}
};
struct hkArrayRaw { void* data; int size; int capAndFlags; };
struct hkbBlenderGeneratorInternalState_x {
    void* vt; int ref; int pad; char pad2[0x18];
    hkArrayRaw children;
    hkArrayRaw weights;
};
static void hkArrayClear(hkArrayRaw& a, int elemSize)
{
    a.size = 0;
    if (a.capAndFlags >= 0)
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(a.data, (a.capAndFlags & 0x3fffffff) * elemSize);
    a.data = 0;
    a.capAndFlags = 0x80000000;
}
void hknpVehicleDefaultTransmission_dtor(hkbBlenderGeneratorInternalState_x* self)
{
    hkArrayClear(self->weights, 4);
    hkArrayClear(self->children, 4);
    new ((void*)self) hkBaseObject();
}
}   // namespace f4m_141e09460

// @f4 0x141e09510
// hknpVehicleDefaultTransmission::operator delete   hknpvehicledefaulttransmission.h:22
namespace f4m_141e09520 {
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

void hknpVehicleDefaultTransmission_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e09520

// @f4 0x141e09560
// hknpVehicleTransmission::operator delete   hknpvehicletransmission.h:58
namespace f4m_141e09570 {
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

void hknpVehicleTransmission_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e09570

// @f4 0x141e095b0
// hknpVehicleDefaultTransmission::`scalar deleting destructor'
namespace f4m_141e095c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpVehicleDefaultTransmission_dtor(void* self);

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

hkObj* target_141e095c0(hkObj* self, uint32_t flags) {
    hknpVehicleDefaultTransmission_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e095c0

// @f4 0x141e09610
// hknpVehicleTransmission::`scalar deleting destructor'
namespace f4m_141e09620 {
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

hkObj* target_141e09620(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e09620

// @f4 0x142b129e0
// `dynamic initializer for 'hknpVehicleDefaultTransmissionClass''   hknpvehicledefaulttransmissionreflection.cpp:63
namespace f4m_142b129f0 {
extern unsigned char hknpVehicleDefaultTransmissionClass_Members[];
extern unsigned char hknpVehicleTransmissionClass[];
extern unsigned char hknpVehicleDefaultTransmissionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultTransmissionClass()
{
    hkClass_ctor(hknpVehicleDefaultTransmissionClass_f, "hknpVehicleDefaultTransmission", hknpVehicleTransmissionClass, 72, 0, 0, 0, 0, hknpVehicleDefaultTransmissionClass_Members, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142b129f0

// @f4 0x142b12a50
// `dynamic initializer for 'hknpVehicleDefaultTransmissionTypeInfo''   hknpvehicledefaulttransmissionreflection.cpp:105
namespace f4m_142b12a60 {
extern const void* hknpVehicleDefaultTransmissionTypeInfo_f;
extern const void* DAT_146575f68;
extern void (*DAT_146575f70)();
extern void (*DAT_146575f78)();
extern void* DAT_146575f80;
extern unsigned __int64 DAT_146575f88;
extern char DAT_142e94968[];
extern char DAT_142e94988[];
void* getVtablehknpVehicleDefaultTransmission_f();
void finishLoadedObjecthknpVehicleDefaultTransmission_f();
void cleanupLoadedObjecthknpVehicleDefaultTransmission_f();

void init_hknpVehicleDefaultTransmissionTypeInfo()
{
	void* pResult = getVtablehknpVehicleDefaultTransmission_f();
	hknpVehicleDefaultTransmissionTypeInfo_f = DAT_142e94968;
	DAT_146575f68 = DAT_142e94988;
	DAT_146575f70 = finishLoadedObjecthknpVehicleDefaultTransmission_f;
	DAT_146575f78 = cleanupLoadedObjecthknpVehicleDefaultTransmission_f;
	DAT_146575f80 = pResult;
	DAT_146575f88 = 0x48;
}
}   // namespace f4m_142b12a60
