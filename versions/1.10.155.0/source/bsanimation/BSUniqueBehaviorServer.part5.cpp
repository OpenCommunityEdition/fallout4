#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"

// @f4 0x141719730
// BSTArray<LoadedBehavior,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_141719740 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
struct hkRefPtr_1418843d0 {
public:
    // src: PC_PDB_2019
    hkRefPtr_1418843d0(const hkRefPtr_1418843d0& other);

    uint64_t unk00;
};

// src: PC_PDB_2019
struct LoadedBehavior {
public:
    hkRefPtr_1418843d0 value;
};

// src: PC_PDB_2019 0x141719740
template <>
uint32_t BSTArray<LoadedBehavior, BSScrapArrayAllocator>::Add(const LoadedBehavior& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(LoadedBehavior));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<LoadedBehavior*>(data) + index) LoadedBehavior(value);
    }
    return index;
}
}   // namespace f4m_141719740
