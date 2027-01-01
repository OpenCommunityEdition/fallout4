#include "f4_common.h"
#include <new>
#include <string.h>
#include <atomic>
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <math.h>
#include <stdarg.h>
#include "BSTArray.h"

// @f4 0x1421ed1d0
// Scaleform::Ptr<Scaleform::GFx::MovieDefImpl::BindTaskData>::Ptr<Scaleform::GFx::MovieDefImpl::BindTaskData><Scaleform::GFx::MovieDefImpl::BindTaskData>   sf_refcount.h:409
namespace f4m_1421ed1e0 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1421ed1e0

// @f4 0x1421f0200
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2>,Scaleform::ArrayDefaultPolicy> >::ArrayB   sf_array.h:434
namespace f4m_1421f0210 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void Scaleform_ArrayDataDH_Append(Object*, void*, void*);

void* Scaleform_ArrayBase_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = apArg2->m18;
    Scaleform_ArrayDataDH_Append(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_1421f0210

// @f4 0x1421f0260
// Scaleform::ArrayDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2,Scaleform::ArrayDefaultPolicy>::ArrayDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2,Scaleform::ArrayDefaultPolicy>   sf_array.h:922
namespace f4m_1421f0270 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void Scaleform_ArrayDataDH_Append(Object*, void*, void*);

void* Scaleform_ArrayDH_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = apArg2->m18;
    Scaleform_ArrayDataDH_Append(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_1421f0270

// @f4 0x1421f0440
// Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2>,Scaleform::ArrayDefaultPolicy>::ArrayDataDH<Scaleform::GFx::M   sf_array.h:290
namespace f4m_1421f0450 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void Scaleform_ArrayDataDH_Append(Object*, void*, void*);

void* Scaleform_ArrayDataDH_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = apArg2->m18;
    Scaleform_ArrayDataDH_Append(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_1421f0450

// @f4 0x1421f0ed0
// Scaleform::Ptr<Scaleform::GFx::LoadUpdateSync>::Ptr<Scaleform::GFx::LoadUpdateSync>   sf_refcount.h:397
namespace f4m_1421f0ee0 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_3(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1421f0ee0

// @f4 0x1421f0f30
// Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates>::Ptr<Scaleform::GFx::MovieDefBindStates>   sf_refcount.h:397
namespace f4m_1421f0f40 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_4(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1421f0f40

// @f4 0x1421f24d0
// Scaleform::GFx::MovieDataDef::SceneInfo::SceneInfo
namespace f4m_1421f24e0 {
void Scaleform_StringDH_CopyConstructHelper(void* dest, void* src, void* arg);
void Scaleform_ArrayDataDH_Append(void* dest, void* src, void* arg);

struct Source_1421f24e0 {
    uint64_t unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Dest_1421f24e0 {
    uint64_t unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

Dest_1421f24e0* MovieDataDef_SceneInfo_ctor(Dest_1421f24e0* dest, Source_1421f24e0* src)
{
    Scaleform_StringDH_CopyConstructHelper(dest, src, src->unk08);
    dest->unk10 = src->unk10;
    dest->unk14 = src->unk14;
    uint64_t* slot = &dest->unk18;
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = src->unk30;
    Scaleform_ArrayDataDH_Append(&dest->unk18, src->unk18, src->unk20);
    return dest;
}
}   // namespace f4m_1421f24e0

// @f4 0x1421f2740
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MovieDataDef::SceneInfo,Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo,2>,Scaleform::ArrayDefaultPolicy> >::~ArrayBase<Scalefo
namespace f4m_1421f2750 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray(void*, void*);

void Scaleform_ArrayBase_dtor(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_1421f2750

// @f4 0x1421f2770
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy> >::~Array
namespace f4m_1421f2780 {
void GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor_2(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_1421f2780

// @f4 0x1421f27e0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy> >::~Array
namespace f4m_1421f27f0 {
class Allocator_1421f27f0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_1421f27f0* Scaleform_Memory_pGlobalHeap;
inline Allocator_1421f27f0& GetAllocator_1421f27f0() { return *Scaleform_Memory_pGlobalHeap; }

namespace Scaleform { namespace GFx { class Resource { public: void Release(); }; } }

struct ArrayBase_1421f27f0
{
    Scaleform::GFx::Resource** Data;
    uint64_t Size;
    uint64_t Policy;
    uint64_t Pad;

    ~ArrayBase_1421f27f0() throw();
};

// src: PC_PDB_2019 0x1421f27f0
ArrayBase_1421f27f0::~ArrayBase_1421f27f0() throw()
{
    Scaleform::GFx::Resource** p = Data + Size - 1;
    for (uint64_t i = Size; i > 0; i--)
    {
        if (*p)
            (*p)->Release();
        p--;
    }
    GetAllocator_1421f27f0().Free(Data);
}
}   // namespace f4m_1421f27f0

// @f4 0x1421f28a0
// Scaleform::ArrayData<Scaleform::GFx::MovieDataDef::SceneInfo,Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo,2>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::GFx::MovieDataDef::
namespace f4m_1421f28b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray(void*, void*);

void Scaleform_ArrayData_dtor(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_1421f28b0

// @f4 0x1421f28d0
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::Ptr<Sca
namespace f4m_1421f28e0 {
void GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor_2(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_1421f28e0

// @f4 0x1421f2940
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::Ptr<Sca
namespace f4m_1421f2950 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform {
namespace GFx {
class Resource { public: void Release(); };
class MovieDefImpl : public Resource {};
}
template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* pObject;
};
template <class T, int SID>
struct AllocatorLH {
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, size_t count) {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~T();
    }
};
struct ArrayDefaultPolicy { size_t Capacity; };
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    ~ArrayDataBase() {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    ~ArrayData();
};
}

using namespace Scaleform;

// src: PC_PDB_2019 0x1421f2950
template <>
ArrayData<Ptr<GFx::MovieDefImpl>, AllocatorLH<Ptr<GFx::MovieDefImpl>, 264>, ArrayDefaultPolicy>::~ArrayData() {
}
}   // namespace f4m_1421f2950

// @f4 0x1421f29e0
// Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::FrameLabelInfo,Scaleform::AllocatorDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::G   sf_array.h:94
namespace f4m_1421f29f0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern "C" long _InterlockedDecrement(long* value);

struct FrameLabelInfo
{
    void* allocation;
    uint8_t unknown008[0x10];
};

struct ArrayDataBase
{
    FrameLabelInfo* elements;
    uint64_t count;
};

struct AllocationHeader
{
    uint8_t unknown000[8];
    long refCount;
};

class VirtualObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor(ArrayDataBase* object)
{
    uint64_t count = object->count;
    FrameLabelInfo* current = object->elements + (count - 1);
    if (count != 0)
    {
        do
        {
            void* header = (void*)((uint64_t)current->allocation & 0xfffffffffffffffcULL);
            if (_InterlockedDecrement(&((AllocationHeader*)header)->refCount) == 0)
                Scaleform_Memory_pGlobalHeap->unknown060(header);
            --count;
            --current;
        } while (count != 0);
    }
    Scaleform_Memory_pGlobalHeap->unknown060(object->elements);
}
}   // namespace f4m_1421f29f0

// @f4 0x1421f2a60
// Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::SceneInfo,Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::GFx::MovieD   sf_array.h:94
namespace f4m_1421f2a70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray(void*, void*);

void Scaleform_ArrayDataBase_dtor_2(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_1421f2a70

// @f4 0x1421f2a90
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform:   sf_array.h:94
namespace f4m_1421f2aa0 {
void GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_3(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_1421f2aa0

// @f4 0x1421f2b00
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform:   sf_array.h:94
namespace f4m_1421f2b10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void GFx_Resource_Release(void*);

void Scaleform_ArrayDataBase_dtor_4(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            GFx_Resource_Release(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_1421f2b10

// @f4 0x1421f2b90
// Scaleform::ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo,2,Scaleform::ArrayDefaultPolicy>::~ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo,2,Scaleform::ArrayDefaultPolicy>
namespace f4m_1421f2ba0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray(void*, void*);

void Scaleform_ArrayLH_dtor(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_1421f2ba0

// @f4 0x1421f2c20
// Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo,2,Scaleform::ArrayDefaultPolicy> >::~AutoPtr<Scaleform::ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo,2,Scaleform::Array   sf_autoptr.h:43
namespace f4m_1421f2c30 {
// src: reasoned name unknown; kept as the placeholder (AutoPtr<ArrayLH<MovieDataDef::SceneInfo>>'s destructor).
// Deletes the owned scene array (destroying its elements and freeing its buffer) and clears the pointer.

struct SceneInfo1421f2c30;

void Scaleform_ConstructorMov_DestructArray(SceneInfo1421f2c30* data, size_t count);   // ConstructorMov<SceneInfo>::DestructArray

class MemoryHeap1421f2c30
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* p);
};

extern MemoryHeap1421f2c30* Scaleform_Memory_pGlobalHeap;   // Scaleform's global heap

struct SceneArray1421f2c30
{
    ~SceneArray1421f2c30()
    {
        Scaleform_ConstructorMov_DestructArray(Data, Size);
        Scaleform_Memory_pGlobalHeap->Free(Data);
    }

    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

    SceneInfo1421f2c30* Data;
    size_t Size;
};

struct ScenesPtr1421f2c30
{
    void Scaleform_AutoPtr_dtor();

    SceneArray1421f2c30* pObject;
    bool Owner;
};

void ScenesPtr1421f2c30::Scaleform_AutoPtr_dtor()
{
    if (pObject)
    {
        if (Owner)
        {
            Owner = false;
            delete pObject;
        }
        pObject = 0;
    }
    Owner = false;
}
}   // namespace f4m_1421f2c30

// @f4 0x1421f4070
// Scaleform::GFx::MovieDataDef::SceneInfo::~SceneInfo
namespace f4m_1421f4080 {
struct Allocator_1421f4080
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Allocator_1421f4080* Scaleform_Memory_pGlobalHeap;

struct Block_1421f4080
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct Owner_1421f4080
{
    uintptr_t tagged;
    uint8_t unk08[0x10];
    uint8_t sub18;
};

void Scaleform_ArrayDataBase_dtor(void* sub);

void MovieDataDef_SceneInfo_dtor(Owner_1421f4080* owner)
{
    Scaleform_ArrayDataBase_dtor(&owner->sub18);

    Block_1421f4080* block = (Block_1421f4080*)(owner->tagged & ~(uintptr_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->unk60(block);
}
}   // namespace f4m_1421f4080

// @f4 0x1421f4500
// Scaleform::Ptr<Scaleform::GFx::MovieDefImpl::BindTaskData>::operator=   sf_refcount.h:462
namespace f4m_1421f4510 {
// src: PC_PDB_2019 0x1421f4510
namespace Scaleform
{
	namespace GFx
	{
		namespace MovieDefImpl
		{
			class BindTaskData;
		}
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::MovieDefImpl::BindTaskData>;
}
}   // namespace f4m_1421f4510

// @f4 0x1421f4540
// Scaleform::Ptr<Scaleform::GFx::MovieDefImpl::BindTaskData>::operator=   sf_refcount.h:455
namespace f4m_1421f4550 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421f4550

// @f4 0x1421f4680
// Scaleform::Ptr<Scaleform::GFx::ImagePacker>::operator=   sf_refcount.h:462
namespace f4m_1421f4690 {
// src: PC_PDB_2019 0x1421f4690
namespace Scaleform
{
	namespace GFx
	{
		class ImagePacker;
	}
	void Scaleform_RefCountNTSImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountNTSImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::ImagePacker>;
}
}   // namespace f4m_1421f4690

// @f4 0x1421f46c0
// Scaleform::Ptr<Scaleform::GFx::ImagePacker>::operator=   sf_refcount.h:455
namespace f4m_1421f46d0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_op_assign_6(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_1421f46d0

// @f4 0x1421f4710
// Scaleform::Ptr<Scaleform::GFx::MovieDataDef::LoadTaskData>::operator=   sf_refcount.h:462
namespace f4m_1421f4720 {
// src: PC_PDB_2019 0x1421f4720
namespace Scaleform
{
	class Unnamed_1421f4720;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_1421f4720>;
}
}   // namespace f4m_1421f4720

// @f4 0x1421f4750
// Scaleform::Ptr<Scaleform::GFx::LoadUpdateSync>::operator=   sf_refcount.h:462
namespace f4m_1421f4760 {
// src: PC_PDB_2019 0x1421f4760
namespace Scaleform
{
	class Unnamed_1421f4760;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_1421f4760>;
}
}   // namespace f4m_1421f4760

// @f4 0x1421f47d0
// Scaleform::Ptr<Scaleform::GFx::MovieDefBindStates>::operator=   sf_refcount.h:455
namespace f4m_1421f47e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_8(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421f47e0

// @f4 0x1421f56b0
// Scaleform::ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo,2,Scaleform::ArrayDefaultPolicy>::`scalar deleting destructor'
namespace f4m_1421f56c0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_ConstructorMov_DestructArray(uint64_t, uint64_t);

uint64_t * Scaleform_ArrayLH_scalar_deleting_destructor(uint64_t *argument1,uint32_t argument2)
{
  Scaleform_ConstructorMov_DestructArray((uint64_t)(*argument1), (uint64_t)(argument1[1]));
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*argument1));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_1421f56c0

// @f4 0x1421f5820
// Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>::`scalar deleting destructor'
namespace f4m_1421f5830 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void op_delete(void*);
void GFx_Resource_Release(void*, int);

void* Scaleform_Ptr_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        GFx_Resource_Release(apArg1->m0, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5830

// @f4 0x1421f5860
// Scaleform::RefCountBase<Scaleform::GFx::MovieDefImpl::BindTaskData,2>::`scalar deleting destructor'
namespace f4m_1421f5870 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5870

// @f4 0x1421f5920
// Scaleform::RefCountBase<Scaleform::GFx::MovieDataDef::LoadTaskDataBase,264>::`scalar deleting destructor'
namespace f4m_1421f5930 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5930

// @f4 0x1421f5960
// Scaleform::RefCountBase<Scaleform::GFx::LoadUpdateSync,264>::`scalar deleting destructor'
namespace f4m_1421f5970 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor_5(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f5970

// @f4 0x1421f60d0
// Scaleform::GFx::MovieDataDef::SceneInfo::`scalar deleting destructor'
namespace f4m_1421f60e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object2*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;
void op_delete(void*);
void Scaleform_ArrayDataBase_dtor(void*, int);

void* MovieDataDef_SceneInfo_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor(&apArg1->m18, apArg2);
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f60e0

// @f4 0x1421f8050
// Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::SceneInfo>::Construct   sf_allocator.h:326
namespace f4m_1421f8060 {
struct Source_1421f8060
{
    uint64_t unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    void* unk30;
};

struct Dest_1421f8060
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};
void Scaleform_StringDH_CopyConstructHelper(void*,void*,void*);
void Scaleform_ArrayDataDH_Append(void* dest, void* src, void* count);

void Scaleform_ConstructorMov_Construct(Dest_1421f8060* dest, Source_1421f8060* source)
{
    if (dest == 0)
        return;

    Scaleform_StringDH_CopyConstructHelper((void*)dest, (void*)source, source->unk08);
    dest->unk10 = source->unk10;
    dest->unk14 = source->unk14;
    void** slot = &dest->unk18;
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = source->unk30;
    Scaleform_ArrayDataDH_Append(slot, source->unk18, source->unk20);
}
}   // namespace f4m_1421f8060

// @f4 0x1421f8120
// Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::FrameLabelInfo>::ConstructArray   sf_allocator.h:352
namespace f4m_1421f8130 {
void Scaleform_StringDH_CopyConstructHelper(void* dest, void* src, void* extra);

struct Item_1421f8130
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

void Scaleform_ConstructorMov_ConstructArray(Item_1421f8130* dest, uint64_t count, Item_1421f8130* src)
{
    for (uint64_t i = 0; i < count; ++i)
    {
        if (dest != 0)
        {
            Scaleform_StringDH_CopyConstructHelper(dest, src, *(void**)((uint8_t*)src + 8));
            dest->unk10 = src->unk10;
        }
        ++dest;
        ++src;
    }
}
}   // namespace f4m_1421f8130

// @f4 0x1421f85d0
// Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::SceneInfo>::Destruct   sf_allocator.h:359
namespace f4m_1421f85e0 {
// src: PC_PDB_2019 0x1421f85e0
class MemoryHeap {
public:
  virtual void VS0(); virtual void VS1(); virtual void VS2(); virtual void VS3(); virtual void VS4(); virtual void VS5();
  virtual void VS6(); virtual void VS7(); virtual void VS8(); virtual void VS9(); virtual void VS10(); virtual void VS11();
  virtual void Free(void* p);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor(void* arr);
struct StrData { __int64 Size; long RefCount; };
struct SceneInfo { unsigned __int64 Name; unsigned __int64 Pad8; unsigned int Offset; unsigned int NumFrames; char Labels[16]; };
void Scaleform_ConstructorMov_Destruct_3(SceneInfo* self)
{
  Scaleform_ArrayDataBase_dtor(self->Labels);
  StrData* d = (StrData*)(self->Name & ~3ULL);
  if (_InterlockedDecrement(&d->RefCount) == 0)
    Scaleform_Memory_pGlobalHeap->Free(d);
}
}   // namespace f4m_1421f85e0

// @f4 0x1421f8720
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl> >::DestructArray   sf_allocator.h:365
namespace f4m_1421f8730 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x1421f8730
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    namespace GFx
    {
        class Resource
        {
        public:
            virtual ~Resource();
            void Release();
        };
    }

    namespace GFx { 
    class MovieDefImpl : public GFx::Resource
    {
    };
    } 

    template void ConstructorMov<Ptr<GFx::MovieDefImpl> >::DestructArray(Ptr<GFx::MovieDefImpl>* p, UPInt count);
}
}   // namespace f4m_1421f8730

// @f4 0x1421f95b0
// Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::SceneInfo,Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1421f95c0 {
// Scaleform_ArrayDataBase_GetCapacity_3: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_3(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1421f95c0

// @f4 0x1421f95c0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1421f95d0 {
// Scaleform_ArrayDataBase_GetCapacity_4: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_4(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1421f95d0

// @f4 0x1421f95d0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1421f95e0 {
// Scaleform_ArrayDataBase_GetCapacity_5: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_5(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1421f95e0

// @f4 0x1421f95e0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1421f95f0 {
// Scaleform_ArrayDataBase_GetCapacity_6: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity_6(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1421f95f0

// @f4 0x1421fc030
// Scaleform::AtomicOps<Scaleform::GFx::FrameBindData *>::Load_Acquire   sf_atomic.h:722
namespace f4m_1421fc040 {
struct Obj_1421fc040
{
    void* f;
};

void* Scaleform_AtomicOps_Load_Acquire_3(Obj_1421fc040* p)
{
    return p->f;
}
}   // namespace f4m_1421fc040

// @f4 0x1421fc040
// Scaleform::AtomicOps<Scaleform::GFx::ResourceDataNode *>::Load_Acquire   sf_atomic.h:722
namespace f4m_1421fc050 {
struct Obj_1421fc050
{
    void* f;
    void* Scaleform_AtomicOps_Load_Acquire_4();
};

void* Obj_1421fc050::Scaleform_AtomicOps_Load_Acquire_4()
{
    return f;
}
}   // namespace f4m_1421fc050

// @f4 0x1421fc050
// Scaleform::AtomicOps<Scaleform::GFx::ImportData *>::Load_Acquire   sf_atomic.h:722
namespace f4m_1421fc060 {
struct Obj_1421fc060
{
    void* f;
};

void* Scaleform_AtomicOps_Load_Acquire_5(Obj_1421fc060* p)
{
    return p->f;
}
}   // namespace f4m_1421fc060

// @f4 0x1421fc080
// Scaleform::AtomicValueBase<Scaleform::GFx::FrameBindData *>::Load_Acquire   sf_atomic.h:755
namespace f4m_1421fc090 {
namespace Scaleform {
namespace GFx {
struct FrameBindData;
}

// Atomic value holder; the stored pointer is read with acquire semantics.
// src: PC_PDB_2019 0x1421fc090
template <class T>
class AtomicValueBase {
public:
    T Load_Acquire() const { return Value; }

    T Value;
};

} // namespace Scaleform

template class Scaleform::AtomicValueBase<Scaleform::GFx::FrameBindData*>;
}   // namespace f4m_1421fc090

// @f4 0x1421fc090
// Scaleform::AtomicValueBase<Scaleform::GFx::ResourceDataNode *>::Load_Acquire   sf_atomic.h:755
namespace f4m_1421fc0a0 {
struct Obj_1421fc0a0
{
    void* f;
    void* Scaleform_AtomicValueBase_Load_Acquire_2();
};

void* Obj_1421fc0a0::Scaleform_AtomicValueBase_Load_Acquire_2()
{
    return f;
}
}   // namespace f4m_1421fc0a0

// @f4 0x1421fc0a0
// Scaleform::AtomicValueBase<Scaleform::GFx::ImportData *>::Load_Acquire   sf_atomic.h:755
namespace f4m_1421fc0b0 {
struct Obj_1421fc0b0
{
    void* f;
    void* Scaleform_AtomicValueBase_Load_Acquire_3();
};

void* Obj_1421fc0b0::Scaleform_AtomicValueBase_Load_Acquire_3()
{
    return f;
}
}   // namespace f4m_1421fc0b0

// @f4 0x1421fc540
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy> >::PushBa   sf_array.h:503
namespace f4m_1421fc550 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_3(Object* object, Object* target, uint64_t count);
void GFx_Resource_AddRef(void* source);

void Scaleform_ArrayBase_PushBack_2(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_3(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            GFx_Resource_AddRef(source);
        *last = source;
    }
}
}   // namespace f4m_1421fc550

// @f4 0x1421fc6d0
// Scaleform::ArrayData<Scaleform::GFx::MovieDataDef::SceneInfo,Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421fc6e0 {
// Scaleform types (not in shared headers; Q5 flagged, accepted)

namespace Scaleform {

template <class T, uint32_t N>
struct AllocatorLH {
    T stackData[N];
    T* pHeap;
};

struct ArrayDefaultPolicy {
    uint64_t Capacity;
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    uint64_t Size;
    Allocator Allocator_;
    Policy Policy_;
};

template <class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy> {
    void PushBack(const T& val);
};

struct AllocatorDHBase {
    void* pHeap;
};

template <class T, uint32_t N>
struct AllocatorDH : AllocatorDHBase {
    T stackData[N];
};

// ArrayDataDH - the inner data of ArrayDH (32 bytes total)
template <class T, class Pol>
struct ArrayDataDH {
    T* Data;
    uint64_t Size;
    Pol Policy;
    void* pHeap;
};

template <class T, uint32_t N, class Pol>
struct ArrayDH {
    ArrayDataDH<T, Pol> Data;
};

struct StringDH {
    uint16_t* Data;
    void* pHeap;
};

namespace GFx {

namespace MovieDataDef {

struct FrameLabelInfo {
    uint16_t* Name;
    unsigned int Frame;
};

struct SceneInfo {
    StringDH Name;
    unsigned int Offset;
    unsigned int NumFrames;
    ArrayDH<FrameLabelInfo, 2, ArrayDefaultPolicy> Labels;
};

} // namespace MovieDataDef

} // namespace GFx

} // namespace Scaleform

// External declarations (callees by FUN_ address)
void __fastcall Scaleform_ArrayDataBase_ResizeNoConstruct_5(
    Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::SceneInfo,
        Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo, 2>,
        Scaleform::ArrayDefaultPolicy>* pThis,
    void* pArr,
    uint64_t newSize);

void __fastcall Scaleform_StringDH_CopyConstructHelper(
    Scaleform::StringDH* dst,
    const Scaleform::StringDH* src,
    void* heap);

void __fastcall Scaleform_ArrayDataDH_Append(
    Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,
        Scaleform::ArrayDefaultPolicy>* pThis,
    void* srcData,
    uint64_t srcSize);

// PushBack implementation
template <>
void Scaleform::ArrayData<
    Scaleform::GFx::MovieDataDef::SceneInfo,
    Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo, 2>,
    Scaleform::ArrayDefaultPolicy>::PushBack(
    const Scaleform::GFx::MovieDataDef::SceneInfo& val) // src: PC_PDB_2019 0x1421fc6e0
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_5(this, this, this->Size + 1);

    Scaleform::GFx::MovieDataDef::SceneInfo* pNew =
        &this->Data[this->Size - 1];

    if (pNew != nullptr) {
        Scaleform_StringDH_CopyConstructHelper(&pNew->Name, &val.Name, val.Name.pHeap);
        pNew->Offset = val.Offset;
        pNew->NumFrames = val.NumFrames;
        Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,
            Scaleform::ArrayDefaultPolicy>* pLabels = &pNew->Labels.Data;
        pLabels->Data = nullptr;
        pLabels->Size = 0;
        pLabels->Policy.Capacity = 0;
        pLabels->pHeap = val.Labels.Data.pHeap;
        Scaleform_ArrayDataDH_Append(pLabels, val.Labels.Data.Data, val.Labels.Data.Size);
    }
}
}   // namespace f4m_1421fc6e0

// @f4 0x1421fc7b0
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421fc7c0 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_3(Object* object, Object* target, uint64_t count);
void GFx_Resource_AddRef(void* source);

void Scaleform_ArrayData_PushBack_2(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_3(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            GFx_Resource_AddRef(source);
        *last = source;
    }
}
}   // namespace f4m_1421fc7c0

// @f4 0x1421fced0
// Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::SceneInfo,Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421fcee0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace GFx { namespace MovieDataDef { struct SceneInfo { char pad[56]; }; }}}
namespace Scaleform {

// src: PC_PDB_2019 0x1421fcee0
template void ArrayDataBase<GFx::MovieDataDef::SceneInfo, AllocatorLH<GFx::MovieDataDef::SceneInfo, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_1421fcee0

// @f4 0x1421fcf70
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421fcf80 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class MovieDefImpl;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fcf80
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421fcf80

// @f4 0x1421fd010
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421fd020 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class MovieDefImpl;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fd020
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421fd020

// @f4 0x1421fd0b0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421fd0c0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421fd0c0
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>, 264> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421fd0c0

// @f4 0x1421fd3e0
// Scaleform::ArrayDataBase<Scaleform::GFx::MovieDataDef::SceneInfo,Scaleform::AllocatorLH<Scaleform::GFx::MovieDataDef::SceneInfo,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421fd3f0 {
namespace Scaleform {

typedef size_t UPInt;

template <class T> class ConstructorMov {
public:
    static void DestructArray(T* p, UPInt count);
};

template <class T, int SID> struct AllocatorLH : ConstructorMov<T> {};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity; // +0x00
};

namespace GFx {
class MovieDataDef {
public:
    struct SceneInfo {
        void* Name;        // +0x00
        uint32_t Offset;   // +0x08
        uint32_t NumFrames; // +0x0C
        void* Labels;      // +0x10
        UPInt LabelCount;  // +0x18
        UPInt LabelPolicy; // +0x20
        void* unk28;       // +0x28
        void* unk30;       // +0x30
    };
};
} // namespace GFx

template <class T, class Allocator, class SizePolicy> struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;           // +0x00
    UPInt Size;        // +0x08
    SizePolicy Policy; // +0x10
};

// Changes the element count without constructing new elements: destroys the cut-off tail (shrinking the buffer when it
// drops below half its capacity) or grows the capacity by a quarter beyond the new size.
template <>
void ArrayDataBase<GFx::MovieDataDef::SceneInfo, AllocatorLH<GFx::MovieDataDef::SceneInfo, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, UPInt newSize) // src: PC_PDB_2019 0x1421fd3f0
{
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        AllocatorLH<GFx::MovieDataDef::SceneInfo, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1)) {
            Reserve(pheapAddr, newSize);
        }
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

} // namespace Scaleform
}   // namespace f4m_1421fd3f0

// @f4 0x1421fd480
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421fd490 {
namespace Scaleform
{
namespace GFx
{
class Resource
{
public:
    __declspec(nothrow) void Release();
};

class MovieDefImpl : public Resource {};
}

template <class T>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

private:
    T* pObject;
};

template <class T, int Stat>
struct AllocatorGH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + (count - 1) * sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

typedef Ptr<GFx::MovieDefImpl> MovieDefPtr;

// src: PC_PDB_2019 0x1421fd490
template <>
void ArrayDataBase<MovieDefPtr, AllocatorGH<MovieDefPtr, 2>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorGH<MovieDefPtr, 2>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace f4m_1421fd490

// @f4 0x1421fd5e0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::MovieDefImpl>,264>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421fd5f0 {
namespace Scaleform
{
namespace GFx
{
class Resource
{
public:
    __declspec(nothrow) void Release();
};

class MovieDefImpl : public Resource {};
}

template <class T>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

private:
    T* pObject;
};

template <class T, int Stat>
struct AllocatorLH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + (count - 1) * sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

typedef Ptr<GFx::MovieDefImpl> MovieDefPtr;

// src: PC_PDB_2019 0x1421fd5f0
template <>
void ArrayDataBase<MovieDefPtr, AllocatorLH<MovieDefPtr, 264>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorLH<MovieDefPtr, 264>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace f4m_1421fd5f0
