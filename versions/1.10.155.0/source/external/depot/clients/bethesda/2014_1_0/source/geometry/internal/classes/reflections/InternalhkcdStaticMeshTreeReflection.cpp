#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141dee330
// hkcdStaticMeshTreeBase::staticClass   internalhkcdstaticmeshtreereflection.cpp:373
namespace f4m_141dee340 {
extern unsigned char hkcdStaticMeshTreeBaseClass_f[];

void* hkcdStaticMeshTreeBase_staticClass()
{
    return hkcdStaticMeshTreeBaseClass_f;
}
}   // namespace f4m_141dee340

// @f4 0x141dee340
// hkcdStaticMeshTreeBase::Section::staticClass   internalhkcdstaticmeshtreereflection.cpp:253
namespace f4m_141dee350 {
extern unsigned char hkcdStaticMeshTreeBaseSectionClass_f[];

void* hkcdStaticMeshTreeBase_Section_staticClass()
{
    return hkcdStaticMeshTreeBaseSectionClass_f;
}
}   // namespace f4m_141dee350

// @f4 0x141dee350
// hkcdStaticMeshTreeBase::Section::SharedVertices::staticClass   internalhkcdstaticmeshtreereflection.cpp:105
namespace f4m_141dee360 {
extern unsigned char hkcdStaticMeshTreeBaseSectionSharedVerticesClass_f[];

void* Section_SharedVertices_staticClass()
{
    return hkcdStaticMeshTreeBaseSectionSharedVerticesClass_f;
}
}   // namespace f4m_141dee360

// @f4 0x141dee360
// hkcdStaticMeshTreeBase::Section::Primitives::staticClass   internalhkcdstaticmeshtreereflection.cpp:150
namespace f4m_141dee370 {
extern unsigned char hkcdStaticMeshTreeBaseSectionPrimitivesClass_f[];

void* Section_Primitives_staticClass()
{
    return hkcdStaticMeshTreeBaseSectionPrimitivesClass_f;
}
}   // namespace f4m_141dee370

// @f4 0x141dee370
// hkcdStaticMeshTreeBase::Section::DataRuns::staticClass   internalhkcdstaticmeshtreereflection.cpp:195
namespace f4m_141dee380 {
extern unsigned char hkcdStaticMeshTreeBaseSectionDataRunsClass_f[];

void* Section_DataRuns_staticClass()
{
    return hkcdStaticMeshTreeBaseSectionDataRunsClass_f;
}
}   // namespace f4m_141dee380

// @f4 0x141dee380
// hkcdStaticMeshTreeBase::Primitive::staticClass   internalhkcdstaticmeshtreereflection.cpp:320
namespace f4m_141dee390 {
extern unsigned char hkcdStaticMeshTreeBasePrimitiveClass_f[];

void* hkcdStaticMeshTreeBase_Primitive_staticClass()
{
    return hkcdStaticMeshTreeBasePrimitiveClass_f;
}
}   // namespace f4m_141dee390

// @f4 0x141dee390
// hkcdStaticMeshTreeDefaultDataRun::staticClass   internalhkcdstaticmeshtreereflection.cpp:471
namespace f4m_141dee3a0 {
extern unsigned char hkcdStaticMeshTreeDefaultDataRunClass_f[];

void* hkcdStaticMeshTreeDefaultDataRun_staticClass()
{
    return hkcdStaticMeshTreeDefaultDataRunClass_f;
}
}   // namespace f4m_141dee3a0

// @f4 0x141dee3a0
// cleanupLoadedObjecthkcdStaticMeshTreeBaseSectionSharedVertices   internalhkcdstaticmeshtreereflection.cpp:112
namespace f4m_141dee3b0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticMeshTreeBaseSectionSharedVertices_f() {
}
}   // namespace f4m_141dee3b0

// @f4 0x141dee3b0
// cleanupLoadedObjecthkcdStaticMeshTreeBaseSectionPrimitives   internalhkcdstaticmeshtreereflection.cpp:157
namespace f4m_141dee3c0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticMeshTreeBaseSectionPrimitives_f() {
}
}   // namespace f4m_141dee3c0

// @f4 0x141dee3c0
// cleanupLoadedObjecthkcdStaticMeshTreeBaseSectionDataRuns   internalhkcdstaticmeshtreereflection.cpp:202
namespace f4m_141dee3d0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticMeshTreeBaseSectionDataRuns_f() {
}
}   // namespace f4m_141dee3d0

// @f4 0x141dee3d0
// finishLoadedObjecthkcdStaticMeshTreeBaseSection   internalhkcdstaticmeshtreereflection.cpp:260
namespace f4m_141dee3e0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkcdStaticMeshTreeBaseSection_f() {
}
}   // namespace f4m_141dee3e0

// @f4 0x141dee3e0
// cleanupLoadedObjecthkcdStaticMeshTreeBaseSection   internalhkcdstaticmeshtreereflection.cpp:266
namespace f4m_141dee3f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141dee3f0)

struct hkMemoryAllocator_141dee3f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141dee3f0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141dee3f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141dee3f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141dee3f0<Elem_141dee3f0>;
}   // namespace f4m_141dee3f0

// @f4 0x141dee450
// cleanupLoadedObjecthkcdStaticMeshTreeBasePrimitive   internalhkcdstaticmeshtreereflection.cpp:327
namespace f4m_141dee460 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticMeshTreeBasePrimitive_f() {
}
}   // namespace f4m_141dee460

// @f4 0x141dee460
// finishLoadedObjecthkcdStaticMeshTreeBase   internalhkcdstaticmeshtreereflection.cpp:380
namespace f4m_141dee470 {
void hkcdStaticMeshTreeBase_ctor(void* object);

void finishLoadedObjecthkcdStaticMeshTreeBase_f(void* object)
{
    if (object != 0)
        hkcdStaticMeshTreeBase_ctor(object);
}
}   // namespace f4m_141dee470

// @f4 0x141dee480
// cleanupLoadedObjecthkcdStaticMeshTreeBase   internalhkcdstaticmeshtreereflection.cpp:386
namespace f4m_141dee490 {
void hkcdStaticMeshTreeBase_dtor();

void cleanupLoadedObjecthkcdStaticMeshTreeBase_f(void)
{
    hkcdStaticMeshTreeBase_dtor();
    return;
}
}   // namespace f4m_141dee490

// @f4 0x141dee490
// cleanupLoadedObjecthkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshort   internalhkcdstaticmeshtreereflection.cpp:435
namespace f4m_141dee4a0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshort_f() {
}
}   // namespace f4m_141dee4a0

// @f4 0x141dee4a0
// cleanupLoadedObjecthkcdStaticMeshTreeDefaultDataRun   internalhkcdstaticmeshtreereflection.cpp:478
namespace f4m_141dee4b0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticMeshTreeDefaultDataRun_f() {
}
}   // namespace f4m_141dee4b0

// @f4 0x141dee4b0
// hkcdStaticMeshTreeBase::Section::Section   hkcdstaticmeshtree.h:143
namespace f4m_141dee4c0 {
struct Obj_141dee4c0
{
    void* hkcdStaticMeshTreeBase_Section_ctor();
};

void* Obj_141dee4c0::hkcdStaticMeshTreeBase_Section_ctor()
{
    return this;
}
}   // namespace f4m_141dee4c0

// @f4 0x141dee4c0
// hkcdStaticMeshTreeBase::Section::operator new   hkcdstaticmeshtree.h:127
namespace f4m_141dee4d0 {
// src: PC_PDB_2019 0x141dee4d0
namespace hkcdStaticMeshTreeBase {
class Section {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hkcdStaticMeshTreeBase::Section::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dee4d0

// @f4 0x141dee4d0
// hkcdStaticMeshTreeBase::operator new   hkcdstaticmeshtree.h:43
namespace f4m_141dee4e0 {
// src: PC_PDB_2019 0x141dee4e0
class hkcdStaticMeshTreeBase {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkcdStaticMeshTreeBase::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dee4e0

// @f4 0x141dee4e0
// hkcdStaticMeshTreeBase::operator delete   hkcdstaticmeshtree.h:43
namespace f4m_141dee4f0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadContext_141dee4f0
{
    uint8_t unk00[0x58];
    void* allocator;
};

struct AllocatorVtable_141dee4f0
{
    void* unk00;
    void* unk08;
    void (*unk10)(void* allocator, void* object, uint32_t size);
};

void hkcdStaticMeshTreeBase_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadContext_141dee4f0* context = (ThreadContext_141dee4f0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = context->allocator;
        AllocatorVtable_141dee4f0* vtable = *(AllocatorVtable_141dee4f0**)allocator;
        vtable->unk10(allocator, object, 0x70);
    }
}
}   // namespace f4m_141dee4f0

// @f4 0x141dee520
// hkcdStaticMeshTreeBase::`scalar deleting destructor'
namespace f4m_141dee530 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdStaticMeshTreeBase_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141dee530(void* self, uint32_t flags) {
    hkcdStaticMeshTreeBase_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x70);
    }
    return self;
}
}   // namespace f4m_141dee530

// @f4 0x142b04740
// `dynamic initializer for 'hkcdStaticMeshTreeBaseClass''   internalhkcdstaticmeshtreereflection.cpp:370
namespace f4m_142b04750 {
extern unsigned char hkcdStaticMeshTreeBaseEnums[];
extern unsigned char hkcdStaticMeshTreeBaseClass_Members[];
extern unsigned char hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class[];
extern unsigned char hkcdStaticMeshTreeBaseClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeBaseClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBaseClass_f, "hkcdStaticMeshTreeBase", hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class, 112, 0, 0, hkcdStaticMeshTreeBaseEnums, 1, hkcdStaticMeshTreeBaseClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b04750

// @f4 0x142b047b0
// `dynamic initializer for 'hkcdStaticMeshTreeBasePrimitiveClass''   internalhkcdstaticmeshtreereflection.cpp:317
namespace f4m_142b047c0 {
extern unsigned char hkcdStaticMeshTreeBasePrimitiveEnums[];
extern unsigned char hkcdStaticMeshTreeBase_PrimitiveClass_Members[];
extern unsigned char hkcdStaticMeshTreeBasePrimitiveClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeBasePrimitiveClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBasePrimitiveClass_f, "hkcdStaticMeshTreeBasePrimitive", 0, 4, 0, 0, hkcdStaticMeshTreeBasePrimitiveEnums, 1, hkcdStaticMeshTreeBase_PrimitiveClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b047c0

// @f4 0x142b04820
// `dynamic initializer for 'hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass''   internalhkcdstaticmeshtreereflection.cpp:429
namespace f4m_142b04830 {
extern unsigned char hkcdStaticMeshTreeBase_PrimitiveDataRunBase_Members[];
extern unsigned char hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass_f, "hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshort", 0, 4, 0, 0, 0, 0, hkcdStaticMeshTreeBase_PrimitiveDataRunBase_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b04830

// @f4 0x142b04880
// `dynamic initializer for 'hkcdStaticMeshTreeBaseSectionClass''   internalhkcdstaticmeshtreereflection.cpp:250
namespace f4m_142b04890 {
extern unsigned char hkcdStaticMeshTreeBaseSectionEnums[];
extern unsigned char hkcdStaticMeshTreeBase_SectionClass_Members[];
extern unsigned char hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class[];
extern unsigned char hkcdStaticMeshTreeBaseSectionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkcdStaticMeshTreeBaseSectionClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBaseSectionClass_f, "hkcdStaticMeshTreeBaseSection", hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class, 96, 0, 0, hkcdStaticMeshTreeBaseSectionEnums, 1, hkcdStaticMeshTreeBase_SectionClass_Members, 12, 0, 0, 0, 3);
}
}   // namespace f4m_142b04890

// @f4 0x142b048f0
// `dynamic initializer for 'hkcdStaticMeshTreeBaseSectionDataRunsClass''   internalhkcdstaticmeshtreereflection.cpp:192
namespace f4m_142b04900 {
extern unsigned char Section_DataRuns_Members[];
extern unsigned char hkcdStaticMeshTreeBaseSectionDataRunsClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeBaseSectionDataRunsClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBaseSectionDataRunsClass_f, "hkcdStaticMeshTreeBaseSectionDataRuns", 0, 4, 0, 0, 0, 0, Section_DataRuns_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b04900

// @f4 0x142b04950
// `dynamic initializer for 'hkcdStaticMeshTreeBaseSectionPrimitivesClass''   internalhkcdstaticmeshtreereflection.cpp:147
namespace f4m_142b04960 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkcdStaticMeshTreeBaseSectionPrimitivesClass_f;
extern const hkClassMember Section_Primitives_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkcdStaticMeshTreeBaseSectionPrimitivesClass()
{
    hkClass_ctor(&hkcdStaticMeshTreeBaseSectionPrimitivesClass_f, "hkcdStaticMeshTreeBaseSectionPrimitives", 0, 4,
        0, 0, 0, 0, &Section_Primitives_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b04960

// @f4 0x142b049b0
// `dynamic initializer for 'hkcdStaticMeshTreeBaseSectionSharedVerticesClass''   internalhkcdstaticmeshtreereflection.cpp:102
namespace f4m_142b049c0 {
extern unsigned char Section_SharedVertices_Members[];
extern unsigned char hkcdStaticMeshTreeBaseSectionSharedVerticesClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeBaseSectionSharedVerticesClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBaseSectionSharedVerticesClass_f, "hkcdStaticMeshTreeBaseSectionSharedVertices", 0, 4, 0, 0, 0, 0, Section_SharedVertices_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b049c0

// @f4 0x142b04a10
// `dynamic initializer for 'hkcdStaticMeshTreeDefaultDataRunClass''   internalhkcdstaticmeshtreereflection.cpp:468
namespace f4m_142b04a20 {
extern unsigned char hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass_f[];
extern unsigned char hkcdStaticMeshTreeDefaultDataRunClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeDefaultDataRunClass()
{
    hkClass_ctor(hkcdStaticMeshTreeDefaultDataRunClass_f, "hkcdStaticMeshTreeDefaultDataRun", hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass_f, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b04a20
