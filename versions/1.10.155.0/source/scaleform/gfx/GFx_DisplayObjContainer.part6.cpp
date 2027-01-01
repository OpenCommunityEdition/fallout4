#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142208710
// Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>::Ptr<Scaleform::AmpMovieObjectDesc>   sf_refcount.h:402
namespace f4m_142208720 {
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
}   // namespace f4m_142208720

// @f4 0x142208930
// Scaleform::Ptr<Scaleform::GFx::FontManager>::operator=   sf_refcount.h:462
namespace f4m_142208940 {
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); void Scaleform_RefCountImpl_Release(); /* Release */ };
template <class C>
class Ptr {
public:
    const Ptr<C>& operator=(C& robj) {
        if (pObject)
            pObject->Scaleform_RefCountImpl_Release();
        pObject = &robj;
        return *this;
    }
    C* pObject;
};
namespace GFx { class FontManager : public RefCountVImpl {}; }
}

using namespace Scaleform;

// src: PC_PDB_2019 0x142208940
template const Ptr<GFx::FontManager>& Ptr<GFx::FontManager>::operator=(GFx::FontManager& robj);
}   // namespace f4m_142208940

// @f4 0x142208d70
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc> >::Construct   sf_allocator.h:326
namespace f4m_142208d80 {
void Scaleform_RefCountImpl_AddRef(void* value);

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
        Scaleform_RefCountImpl_AddRef(value);
    object->unknown000 = source->unknown000;
}
}   // namespace f4m_142208d80

// @f4 0x142209090
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_1422090a0 {
// Scaleform_ArrayDataBase_GetCapacity: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422090a0

// @f4 0x14220a590
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>,2>,Scaleform::ArrayDefaultPolicy> >::PushBa   sf_array.h:503
namespace f4m_14220a5a0 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(Object* object, Object* target, uint64_t count);
void Scaleform_RefCountImpl_AddRef(void* source);

void Scaleform_ArrayBase_PushBack(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            Scaleform_RefCountImpl_AddRef(source);
        *last = source;
    }
}
}   // namespace f4m_14220a5a0

// @f4 0x14220a5f0
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_14220a600 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(Object* object, Object* target, uint64_t count);
void Scaleform_RefCountImpl_AddRef(void* source);

void Scaleform_ArrayData_PushBack(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            Scaleform_RefCountImpl_AddRef(source);
        *last = source;
    }
}
}   // namespace f4m_14220a600

// @f4 0x14220a7a0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_14220a7b0 {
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
class AmpMovieObjectDesc;
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14220a7b0
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, AllocatorLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, 2> Allocator;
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
            Data = (Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14220a7b0

// @f4 0x14220a8d0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_14220a8e0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

class AmpMovieObjectDesc;
}
void Scaleform_RefCountImpl_Release(Scaleform::AmpMovieObjectDesc* p);
namespace Scaleform {
class AmpMovieObjectDesc
{
};

template <class T>
class Ptr
{
public:
    T* pObject;
    ~Ptr() { if (pObject) Scaleform_RefCountImpl_Release(pObject); }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

// src: PC_PDB_2019 0x14220a8e0
template <>
void ArrayDataBase<Ptr<AmpMovieObjectDesc>, AllocatorLH<Ptr<AmpMovieObjectDesc>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    UPInt oldSize = Size;
    if (newSize < oldSize)
    {
        UPInt count = oldSize - newSize;
        Ptr<AmpMovieObjectDesc>* p = Data + newSize + count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~Ptr();
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}


}
}   // namespace f4m_14220a8e0
