#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4e00
// finishLoadedObjecthkbLayerGeneratorInternalState   hkblayergeneratorinternalstatereflection.cpp:71
namespace f4m_141de4e10 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e57660;

void finishLoadedObjecthkbLayerGeneratorInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e57660;
    }
}
}   // namespace f4m_141de4e10

// @f4 0x141de4e20
// cleanupLoadedObjecthkbLayerGeneratorInternalState   hkblayergeneratorinternalstatereflection.cpp:77
namespace f4m_141de4e30 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbLayerGeneratorInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de4e30

// @f4 0x141de4e30
// getVtablehkbLayerGeneratorInternalState   hkblayergeneratorinternalstatereflection.cpp:81
namespace f4m_141de4e40 {
extern unsigned char DAT_142e57660[];

void* getVtablehkbLayerGeneratorInternalState_f()
{
    return DAT_142e57660;
}
}   // namespace f4m_141de4e40

// @f4 0x141de4e40
// hkArrayUtil::destruct<hkbLayerGenerator::LayerInternalState>   hkarrayutil.inl:61
namespace f4m_141de4e50 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct() {
}
}   // namespace f4m_141de4e50

// @f4 0x141de4e50
// hkArray<hkbLayerGenerator::LayerInternalState,hkContainerHeapAllocator>::hkArray<hkbLayerGenerator::LayerInternalState,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141de4e60 {
struct Obj_141de4e60
{
    void* hkArray_ctor();
};

void* Obj_141de4e60::hkArray_ctor()
{
    return this;
}
}   // namespace f4m_141de4e60

// @f4 0x141de4e60
// hkArrayBase<hkbLayerGenerator::LayerInternalState>::hkArrayBase<hkbLayerGenerator::LayerInternalState>   hkarray.h:291
namespace f4m_141de4e70 {
struct Obj_141de4e70
{
    void* hkArrayBase_ctor();
};

void* Obj_141de4e70::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141de4e70

// @f4 0x141de4e70
// hkbLayerGeneratorInternalState::hkbLayerGeneratorInternalState   hkblayergeneratorinternalstate.h:30
namespace f4m_141de4e80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e57660[];

Object* hkbLayerGeneratorInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e57660;
    return apArg1;
}
}   // namespace f4m_141de4e80

// @f4 0x141de4e80
// hkArray<hkbLayerGenerator::LayerInternalState,hkContainerHeapAllocator>::~hkArray<hkbLayerGenerator::LayerInternalState,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141de4e90 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de4e90)

struct hkMemoryAllocator_141de4e90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de4e90 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141de4e90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de4e90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de4e90<Elem_141de4e90>;
}   // namespace f4m_141de4e90

// @f4 0x141de4f60
// hkbLayerGeneratorInternalState::operator delete   hkblayergeneratorinternalstate.h:24
namespace f4m_141de4f70 {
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

void hkbLayerGeneratorInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de4f70

// @f4 0x141de5050
// hkArrayBase<hkbLayerGenerator::LayerInternalState>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141de5060 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141de5060)

struct hkMemoryAllocator_141de5060 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141de5060 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141de5060 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141de5060& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141de5060<Elem_141de5060>;
}   // namespace f4m_141de5060

// @f4 0x141de50c0
// hkArray<hkbLayerGenerator::LayerInternalState,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141de50d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de50d0)

struct hkMemoryAllocator_141de50d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de50d0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141de50d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de50d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de50d0<Elem_141de50d0>;
}   // namespace f4m_141de50d0

// @f4 0x142afd770
// `dynamic initializer for 'hkbLayerGeneratorInternalStateClass''   hkblayergeneratorinternalstatereflection.cpp:61
namespace f4m_142afd780 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkbLayerGeneratorInternalStateClass_f;
extern const hkClass hkReferencedObjectClass_f;
extern const hkClassMember hkbLayerGeneratorInternalStateClass_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkbLayerGeneratorInternalStateClass()
{
    hkClass_ctor(&hkbLayerGeneratorInternalStateClass_f, "hkbLayerGeneratorInternalState", &hkReferencedObjectClass_f, 0x30,
        0, 0, 0, 0, hkbLayerGeneratorInternalStateClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142afd780

// @f4 0x142afd7e0
// `dynamic initializer for 'hkbLayerGeneratorInternalStateTypeInfo''   hkblayergeneratorinternalstatereflection.cpp:103
namespace f4m_142afd7f0 {
extern const char* hkbLayerGeneratorInternalStateTypeInfo_f;
extern const char* DAT_146567ff8;
extern void* DAT_146568000;
extern void* DAT_146568008;
extern void* DAT_146568010;
extern unsigned __int64 DAT_146568018;
void* getVtablehkbLayerGeneratorInternalState_f();
void finishLoadedObjecthkbLayerGeneratorInternalState_f(void* apObject);
void cleanupLoadedObjecthkbLayerGeneratorInternalState_f(void* apObject);

void init_hkbLayerGeneratorInternalStateTypeInfo()
{
	void* pType = getVtablehkbLayerGeneratorInternalState_f();
	hkbLayerGeneratorInternalStateTypeInfo_f = "hkbLayerGeneratorInternalState";
	DAT_146567ff8 = "!hkbLayerGeneratorInternalState";
	DAT_146568000 = finishLoadedObjecthkbLayerGeneratorInternalState_f;
	DAT_146568008 = cleanupLoadedObjecthkbLayerGeneratorInternalState_f;
	DAT_146568010 = pType;
	DAT_146568018 = 0x30;
}
}   // namespace f4m_142afd7f0
