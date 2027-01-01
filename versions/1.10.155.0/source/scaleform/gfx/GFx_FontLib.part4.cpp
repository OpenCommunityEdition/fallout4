#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1422e84b0
// Scaleform::Ptr<Scaleform::GFx::MovieDataDef>::Ptr<Scaleform::GFx::MovieDataDef>   sf_refcount.h:402
namespace f4m_1422e84c0 {
void GFx_Resource_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        GFx_Resource_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1422e84c0

// @f4 0x1422e8d50
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::MovieDataDef> >::Construct   sf_allocator.h:326
namespace f4m_1422e8d60 {
void GFx_Resource_AddRef(void* value);

struct ReferenceHolder
{
    void* unknown000;
};

void Scaleform_ConstructorMov_Construct(ReferenceHolder* object, ReferenceHolder* source)
{
    if (object == NULL)
        return;
    void* value = source->unknown000;
    if (value != NULL)
        GFx_Resource_AddRef(value);
    object->unknown000 = source->unknown000;
}
}   // namespace f4m_1422e8d60

// @f4 0x1422e9580
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,2>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1422e9590 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(Object* object, Object* target, uint64_t count);
void GFx_Resource_AddRef(void* source);

void Scaleform_ArrayBase_PushBack(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            GFx_Resource_AddRef(source);
        *last = source;
    }
}
}   // namespace f4m_1422e9590

// @f4 0x1422e95e0
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1422e95f0 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(Object* object, Object* target, uint64_t count);
void GFx_Resource_AddRef(void* source);

void Scaleform_ArrayData_PushBack(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            GFx_Resource_AddRef(source);
        *last = source;
    }
}
}   // namespace f4m_1422e95f0

// @f4 0x1422e9640
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1422e9650 {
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
class MovieDataDef;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422e9650
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>, 2> Allocator;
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
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDataDef>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDataDef>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDataDef>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDataDef>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422e9650

// @f4 0x1422e96e0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1422e96f0 {
namespace Scaleform {

typedef size_t UPInt;

namespace GFx {
class Resource {
public:
    void Release();
};
class MovieDataDef : public Resource {
};
} // namespace GFx

template <class C>
class Ptr {
public:
    ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }

    C* pObject;
};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorGH {
    static void DestructArray(T* first, UPInt count) {
        first += count - 1;
        for (UPInt i = 0; i < count; ++i, --first) {
            first->~T();
        }
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

// src: PC_PDB_2019 0x1422e96f0
template void ArrayDataBase<Ptr<GFx::MovieDataDef>, AllocatorGH<Ptr<GFx::MovieDataDef>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, UPInt newSize);

} // namespace Scaleform
}   // namespace f4m_1422e96f0
