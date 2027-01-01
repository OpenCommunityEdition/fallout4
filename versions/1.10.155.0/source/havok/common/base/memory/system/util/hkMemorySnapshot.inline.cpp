// The inline functions and templates of headers that the original's compiler wrote out for hkMemorySnapshot.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/memory/system/util/hkmemorysnapshot.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::construct<hkMemorySnapshot::Allocation>(hkMemorySnapshot::Allocation *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkMemorySnapshot::Provider>(hkMemorySnapshot::Provider *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkMemorySnapshot::Allocation>(hkMemorySnapshot::Allocation *, int, hkMemorySnapshot::Allocation const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkMemorySnapshot::Allocation>(hkMemorySnapshot::Allocation *, int, hkMemorySnapshot::Allocation const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkMemorySnapshot::Allocation>(hkMemorySnapshot::Allocation *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkMemorySnapshot::Provider>(hkMemorySnapshot::Provider *, int, hkTrait::TraitBool<0>);
template hkMemorySnapshot::Allocation const * hkAddByteOffsetConst<hkMemorySnapshot::Allocation>(hkMemorySnapshot::Allocation const *, __int64);
template void hkAlgorithm::quickSort<hkMemorySnapshot::Allocation, unsigned int (*)(hkMemorySnapshot::Allocation const &, hkMemorySnapshot::Allocation const &)>(hkMemorySnapshot::Allocation *, int, unsigned int (*)(hkMemorySnapshot::Allocation const &, hkMemorySnapshot::Allocation const &));
template void hkAlgorithm::quickSortRecursive<hkMemorySnapshot::Allocation, unsigned int (*)(hkMemorySnapshot::Allocation const &, hkMemorySnapshot::Allocation const &)>(hkMemorySnapshot::Allocation *, int, int, unsigned int (*)(hkMemorySnapshot::Allocation const &, hkMemorySnapshot::Allocation const &));
template hkArrayBase<hkMemorySnapshot::Allocation>::hkArrayBase();
template hkArrayBase<hkMemorySnapshot::Provider>::hkArrayBase();
template hkEnum<hkMemorySnapshot::StatusBits, signed char>::hkEnum();
template hkArrayBase<hkMemorySnapshot::Allocation>::~hkArrayBase();
template hkArrayBase<hkMemorySnapshot::Provider>::~hkArrayBase();
template hkMemorySnapshot::Allocation & hkArrayBase<hkMemorySnapshot::Allocation>::operator[](int);
template hkMemorySnapshot::Provider & hkArrayBase<hkMemorySnapshot::Provider>::operator[](int);
template hkMemorySnapshot::Provider const & hkArrayBase<hkMemorySnapshot::Provider>::operator[](int) const;
template struct EmitConversion<hkEnum<hkMemorySnapshot::StatusBits, signed char>, hkMemorySnapshot::StatusBits>;
template void hkArrayBase<hkMemorySnapshot::Allocation>::_append(hkMemoryAllocator &, hkMemorySnapshot::Allocation const *, int);
template void hkArrayBase<hkMemorySnapshot::Allocation>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMemorySnapshot::Provider>::_clearAndDeallocate(hkMemoryAllocator &);
template hkMemorySnapshot::Allocation & hkArrayBase<hkMemorySnapshot::Allocation>::_expandOne(hkMemoryAllocator &);
template hkMemorySnapshot::Provider & hkArrayBase<hkMemorySnapshot::Provider>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkMemorySnapshot::Allocation>::_pushBack(hkMemoryAllocator &, hkMemorySnapshot::Allocation const &);
template hkResult hkArrayBase<hkMemorySnapshot::Allocation>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkMemorySnapshot::Allocation>::_setDataUnchecked(hkMemorySnapshot::Allocation *, int, int);
template void hkArrayBase<hkMemorySnapshot::Provider>::_setDataUnchecked(hkMemorySnapshot::Provider *, int, int);
template hkMemorySnapshot::Allocation * hkArrayBase<hkMemorySnapshot::Allocation>::begin();
template hkMemorySnapshot::Allocation const * hkArrayBase<hkMemorySnapshot::Allocation>::begin() const;
template hkMemorySnapshot::Provider * hkArrayBase<hkMemorySnapshot::Provider>::begin();
template void hkArrayBase<hkMemorySnapshot::Allocation>::clear();
template void hkArrayBase<hkMemorySnapshot::Provider>::clear();
template hkMemorySnapshot::Allocation const * hkArrayBase<hkMemorySnapshot::Allocation>::end() const;
template int hkArrayBase<hkMemorySnapshot::Allocation>::getCapacity() const;
template int hkArrayBase<hkMemorySnapshot::Provider>::getCapacity() const;
template int hkArrayBase<hkMemorySnapshot::Allocation>::getCapacityAndFlags() const;
template int hkArrayBase<hkMemorySnapshot::Provider>::getCapacityAndFlags() const;
template int hkArrayBase<hkMemorySnapshot::Allocation>::getSize() const;
template int hkArrayBase<hkMemorySnapshot::Provider>::getSize() const;
template void hkArray<hkMemorySnapshot::Allocation, hkContainerHeapAllocator>::pushBack(hkMemorySnapshot::Allocation const &);
