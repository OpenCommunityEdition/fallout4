#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140f5c090
// Trespass::`anonymous namespace'::QEventSource   trespasspackage.cpp:29
namespace f4m_140f5c0a0 {
union U4860 {
    uint64_t q;
    struct { uint32_t lo; uint32_t hi; } d;
};

extern int DAT_145ad48b8;
extern volatile U4860 evtSource_f;
extern char DAT_145ad4868;
extern char DAT_145ad4878;
extern char DAT_145ad4880;
extern char DAT_145ad4890;
extern char DAT_145ad4898;
extern char DAT_145ad48a8;
extern char DAT_145ad48b0;

extern void BSTArrayHeapAllocator_ctor(void*);
extern void BSTArrayBase_ctor(void*);
extern void atexit_f(void*);
extern void QEventSource_2_destroy_evtSource();

void* Trespass_QEventSource()
{
    int guard = DAT_145ad48b8;
    if (!(guard & 1)) {
        DAT_145ad48b8 = guard | 1;
        evtSource_f.d.lo = 0;
        evtSource_f.d.hi = 0;
        (void)evtSource_f.q;
        BSTArrayHeapAllocator_ctor(&DAT_145ad4868);
        BSTArrayBase_ctor(&DAT_145ad4878);
        BSTArrayHeapAllocator_ctor(&DAT_145ad4880);
        BSTArrayBase_ctor(&DAT_145ad4890);
        BSTArrayHeapAllocator_ctor(&DAT_145ad4898);
        BSTArrayBase_ctor(&DAT_145ad48a8);
        DAT_145ad48b0 = 0;
        atexit_f((void*)&QEventSource_2_destroy_evtSource);
    }
    return (void*)&evtSource_f;
}
}   // namespace f4m_140f5c0a0

// @f4 0x140f5c710
// BSTEventSource<Trespass::Event>::~BSTEventSource<Trespass::Event>
namespace f4m_140f5c720 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140f5c720

// @f4 0x142be6b20
// `Trespass::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142be6b30 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ad4898;
extern ElementArray DAT_145ad4880;
extern ElementArray DAT_145ad4868;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_145ad4898);
    DestroyArray(&DAT_145ad4880);
    DestroyArray(&DAT_145ad4868);
}
}   // namespace f4m_142be6b30
