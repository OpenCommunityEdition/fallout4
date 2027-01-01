#include "f4_common.h"
#include <stdint.h>
#include <utility>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdlib.h>
#include "BSSpinLock.h"

// @f4 0x1404c2ac0
// BSTArray<BSResource::ID,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1404c2ad0 {
// vtable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>.  src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

// An entry of a resource identifier list: file, extension and directory indices.
// BSResource::ID  src: PDB 1.10.155
namespace BSResource {
    struct ID {
        unsigned int uiFile;   // +0x00
        unsigned int uiExt;    // +0x04
        unsigned int uiDir;    // +0x08
    };
}

// BSTArray<BSResource::ID, BSTArrayHeapAllocator>  src: PDB 1.10.155
struct IDArray : BSTArrayHeapAllocator {
    BSTArrayBase base;  // size and the shared add logic
};

// The allocator callback value BSTArrayBase::AddUninitialized works through; it points
// back at the array whose element block it grows.  src: PDB 1.10.155
struct IDArrayFunctor {
    const void* vftable;
    IDArray* allocator;
};

// Appends one entry at the end of the array and returns its index.
// BSTArray<BSResource::ID, BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add(IDArray* array, BSResource::ID* amValue)
{
    unsigned int iAllocSize = array->capacity;

    IDArrayFunctor arFunctor;
    arFunctor.allocator = array;
    arFunctor.vftable = DAT_142c4a948;

    uint32_t result = array->base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), iAllocSize,
        sizeof(BSResource::ID));

    BSResource::ID* entry = static_cast<BSResource::ID*>(array->data) + result;
    if (entry != nullptr) {
        entry->uiFile = amValue->uiFile;
        entry->uiExt = amValue->uiExt;
        entry->uiDir = amValue->uiDir;
    }
    return result;
}
}   // namespace f4m_1404c2ad0

// @f4 0x1404c2b30
// BSTArray<BSAudioMonitor::Request,BSTSmallArrayHeapAllocator<24> >::Add   bstarray.inl:602
namespace f4m_1404c2b40 {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* Data() {
        return (capacityFlags & 0x80000000) ? static_cast<void*>(&storage) : storage.heap;
    }

    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        void* heap;
        uint8_t local[Size];
    } storage;
};

class TESForm;

struct FormSmallArray : BSTSmallArrayHeapAllocator<0x18>, BSTArrayBase {
    uint32_t BSTArray_Add_2(TESForm* const& form);
};

// Appends form; returns its index.
uint32_t FormSmallArray::BSTArray_Add_2(TESForm* const& form) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    uint32_t index = AddUninitialized(functor, capacityFlags & 0x7fffffff, sizeof(TESForm*));
    new (&static_cast<TESForm**>(Data())[index]) TESForm*(form);
    return index;
}
}   // namespace f4m_1404c2b40
