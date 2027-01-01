#include "f4_common.h"
#include <cstdint>

// @f4 0x141e09890
// cleanupLoadedObjecthknpVehicleInstanceWheelInfo   hknpvehicleinstancereflection.cpp:101
namespace f4m_141e098a0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpVehicleInstanceWheelInfo_f() {
}
}   // namespace f4m_141e098a0

// @f4 0x141e098a0
// finishLoadedObjecthknpVehicleInstance   hknpvehicleinstancereflection.cpp:175
namespace f4m_141e098b0 {
extern uint8_t DAT_142e95528[];

void finishLoadedObjecthknpVehicleInstance_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    argument1[4] = 0;
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e95528);
  }
  return;
}
}   // namespace f4m_141e098b0

// @f4 0x141e098c0
// cleanupLoadedObjecthknpVehicleInstance   hknpvehicleinstancereflection.cpp:181
namespace f4m_141e098d0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleInstance_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e098d0

// @f4 0x141e098d0
// getVtablehknpVehicleInstance   hknpvehicleinstancereflection.cpp:185
namespace f4m_141e098e0 {
extern unsigned char DAT_142e95528[];

void* getVtablehknpVehicleInstance_f()
{
    return DAT_142e95528;
}
}   // namespace f4m_141e098e0

// @f4 0x141e098e0
// hkArrayUtil::destruct<hknpVehicleInstance::WheelInfo>   hkarrayutil.inl:66
namespace f4m_141e098f0 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct() {
}
}   // namespace f4m_141e098f0

// @f4 0x141e098f0
// hkArray<hknpVehicleInstance::WheelInfo,hkContainerHeapAllocator>::hkArray<hknpVehicleInstance::WheelInfo,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141e09900 {
struct Obj_141e09900
{
    void* hkArray_ctor();
};

void* Obj_141e09900::hkArray_ctor()
{
    return this;
}
}   // namespace f4m_141e09900

// @f4 0x141e09900
// hkArrayBase<hknpVehicleInstance::WheelInfo>::hkArrayBase<hknpVehicleInstance::WheelInfo>   hkarray.h:291
namespace f4m_141e09910 {
struct Obj_141e09910
{
    void* hkArrayBase_ctor();
};

void* Obj_141e09910::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141e09910

// @f4 0x141e09910
// hknpAction::hknpAction   hknpaction.h:40
namespace f4m_141e09920 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4c938[];

Object* hknpAction_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4c938;
    return apArg1;
}
}   // namespace f4m_141e09920

// @f4 0x141e09920
// hknpUnaryAction::hknpUnaryAction   hknpaction.h:88
namespace f4m_141e09930 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4c998[];

Object* hknpUnaryAction_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4c998;
    return apArg1;
}
}   // namespace f4m_141e09930

// @f4 0x141e09930
// hknpVehicleInstance::hknpVehicleInstance   hknpvehicleinstance.h:135
namespace f4m_141e09940 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

extern unsigned char DAT_142e95528[];

Object* hknpVehicleInstance_ctor(Object* apArg1)
{
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142e95528;
    return apArg1;
}
}   // namespace f4m_141e09940

// @f4 0x141e09950
// hkArray<hknpVehicleInstance::WheelInfo,hkContainerHeapAllocator>::~hkArray<hknpVehicleInstance::WheelInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e09960 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e09960)

struct hkMemoryAllocator_141e09960 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e09960 {
    uint64_t f[24];
};

template <typename T>
struct hkArray_141e09960 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e09960() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e09960*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e09960<Elem_141e09960>;
}   // namespace f4m_141e09960

// @f4 0x141e099d0
// hknpVehicleInstance::operator delete   hknpvehicleinstance.h:128
namespace f4m_141e099e0 {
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

void hknpVehicleInstance_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e099e0

// @f4 0x141e09a20
// hknpVehicleInstance::`scalar deleting destructor'
namespace f4m_141e09a30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpVehicleInstance_dtor(void* self);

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

hkObj* target_141e09a30(hkObj* self, uint32_t flags) {
    hknpVehicleInstance_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x120 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e09a30

// @f4 0x141e09a80
// hkArrayBase<hknpVehicleInstance::WheelInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e09a90 {
// src: PC_PDB_2019 0x141e09a90

struct hkMemoryAllocator_141e09a90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141e09a90 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141e09a90(hkArrayBase_141e09a90* self, hkMemoryAllocator_141e09a90* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 192u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141e09a90

// @f4 0x141e09ae0
// hkArray<hknpVehicleInstance::WheelInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e09af0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e09af0)

struct hkMemoryAllocator_141e09af0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141e09af0 {
    uint64_t f[24];
};

template <typename T>
struct hkArray_141e09af0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141e09af0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141e09af0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141e09af0<Elem_141e09af0>;
}   // namespace f4m_141e09af0

// @f4 0x142b12b80
// `dynamic initializer for 'hknpVehicleInstanceClass''   hknpvehicleinstancereflection.cpp:165
namespace f4m_142b12b90 {
extern unsigned char hknpVehicleInstanceClass_Members[];
extern unsigned char hknpUnaryActionClass[];
extern unsigned char hknpVehicleInstanceClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleInstanceClass()
{
    hkClass_ctor(hknpVehicleInstanceClass_f, "hknpVehicleInstance", hknpUnaryActionClass, 288, 0, 0, 0, 0, hknpVehicleInstanceClass_Members, 27, 0, 0, 0, 0);
}
}   // namespace f4m_142b12b90

// @f4 0x142b12bf0
// `dynamic initializer for 'hknpVehicleInstanceTypeInfo''   hknpvehicleinstancereflection.cpp:207
namespace f4m_142b12c00 {
extern const void* hknpVehicleInstanceTypeInfo_f;
extern const void* DAT_1465760b8;
extern void (*DAT_1465760c0)();
extern void (*DAT_1465760c8)();
extern void* DAT_1465760d0;
extern unsigned __int64 DAT_1465760d8;
extern char DAT_142e955e8[];
extern char DAT_142e95600[];
void* getVtablehknpVehicleInstance_f();
void finishLoadedObjecthknpVehicleInstance_f();
void cleanupLoadedObjecthknpVehicleInstance_f();

void init_hknpVehicleInstanceTypeInfo()
{
	void* pResult = getVtablehknpVehicleInstance_f();
	hknpVehicleInstanceTypeInfo_f = DAT_142e955e8;
	DAT_1465760b8 = DAT_142e95600;
	DAT_1465760c0 = finishLoadedObjecthknpVehicleInstance_f;
	DAT_1465760c8 = cleanupLoadedObjecthknpVehicleInstance_f;
	DAT_1465760d0 = pResult;
	DAT_1465760d8 = 0x120;
}
}   // namespace f4m_142b12c00

// @f4 0x142b12c50
// `dynamic initializer for 'hknpVehicleInstanceWheelInfoClass''   hknpvehicleinstancereflection.cpp:91
namespace f4m_142b12c60 {
extern unsigned char hknpVehicleInstance_WheelInfoClass_Members[];
extern unsigned char hknpVehicleInstanceWheelInfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleInstanceWheelInfoClass()
{
    hkClass_ctor(hknpVehicleInstanceWheelInfoClass_f, "hknpVehicleInstanceWheelInfo", 0, 192, 0, 0, 0, 0, hknpVehicleInstance_WheelInfoClass_Members, 18, 0, 0, 0, 0);
}
}   // namespace f4m_142b12c60
