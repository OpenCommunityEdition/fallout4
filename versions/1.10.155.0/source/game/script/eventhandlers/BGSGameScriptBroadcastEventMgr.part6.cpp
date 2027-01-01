#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include <atomic>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x1412e9600
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &>   bstarray.inl:1352
namespace f4m_1412e9610 {
namespace BSScript { class Object; }
extern void BSScript_Object_IncRef(BSScript::Object*) throw();

struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(BSScript::Object* object) { BSScript_Object_IncRef(object); }
};

template<class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) {
        if (other.ptr)
            Policy::Acquire(other.ptr);
    }
private:
    T* ptr;
};
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x1412e9610
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<ObjectPtr, BSTArrayHeapAllocator>::ConstructItems<const ObjectPtr&>(
    unsigned, unsigned, const ObjectPtr&);
}   // namespace f4m_1412e9610

// @f4 0x1412e9660
// Find<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPo   bstarrayalg.h:197
namespace f4m_1412e9670 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1412e9670

// @f4 0x1412e96b0
// Find<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> >   bstarrayalg.h:220
namespace f4m_1412e96c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1412e96c0

// @f4 0x1412e9a90
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1412e9aa0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412e9aa0

// @f4 0x1412e9e80
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1412e9e90 {
extern "C" void BSScript_Object_IncRef(void* object);

// A refcounted pointer element.  src: reasoned name
struct RefPtr
{
    void* m_pObject;

    RefPtr& operator=(const RefPtr& rhs)
    {
        m_pObject = rhs.m_pObject;
        if (rhs.m_pObject)
            BSScript_Object_IncRef(rhs.m_pObject);
        return *this;
    }
};

// src: reasoned name — a growable array of refcounted pointers.
class PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: reasoned name — appends a pointer and returns its index, or -1.
uint32_t BSTArray_Add(PtrArray* self, const RefPtr* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    uint32_t index = self->AddUninitialized(functor, self->capacity, 8);
    if (index != (uint32_t)-1)
    {
        RefPtr* slot = (RefPtr*)((char*)self->data + (size_t)index * 8);
        if (slot)
            *slot = *value;
    }
    return index;
}
}   // namespace f4m_1412e9e90

// @f4 0x1412e9f00
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1412e9f10 {
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1412e9f10

// @f4 0x1412ea1f0
// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1412ea200 {
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1412ea200
