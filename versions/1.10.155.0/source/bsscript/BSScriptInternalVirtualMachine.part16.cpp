#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <stdint.h>
#include "BSTArray.h"
#include <type_traits>
#include <stdlib.h>
#include <windows.h>
#include <emmintrin.h>
#include <memory>
#include <functional>
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray_inst.h"
#include <stddef.h>

// @f4 0x14275b0b0
// BSTEventSource<BSScript::StatsEvent>::~BSTEventSource<BSScript::StatsEvent>
namespace f4m_14275b0c0 {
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
}   // namespace f4m_14275b0c0
