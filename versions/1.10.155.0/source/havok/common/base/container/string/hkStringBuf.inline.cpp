// The inline functions and templates of headers that the original's compiler wrote out for hkStringBuf.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkArrayUtil::constructWithArray<char>(char *, int, char const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<char>(char *, int, char const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<char const *>(char const **, int, char const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<char const *>(char const **, int, hkTrait::TraitBool<1>);
template hkArray<char const *, hkContainerTempAllocator>::hkArray();
template hkArrayBase<char const *>::hkArrayBase();
template hkArray<char const *, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<char const *>::~hkArrayBase();
template hkArray<char, hkContainerTempAllocator> & hkArray<char, hkContainerTempAllocator>::operator=(hkArray<char, hkContainerTempAllocator> const &);
template hkArray<char, hkContainerTempAllocator> & hkInplaceArray<char, 128, hkContainerTempAllocator>::operator=(hkInplaceArray<char, 128, hkContainerTempAllocator> const &);
template char const *& hkArrayBase<char const *>::operator[](int);
template void hkArrayBase<char>::_append(hkMemoryAllocator &, char const *, int);
template void hkArrayBase<char const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<char>::_insertAt(hkMemoryAllocator &, int, char const *, int);
template void hkArrayBase<char>::_pushBack(hkMemoryAllocator &, char const &);
template void hkArrayBase<char const *>::_pushBack(hkMemoryAllocator &, char const *const &);
template void hkArrayBase<char>::_spliceInto(hkMemoryAllocator &, int, int, char const *, int);
template void hkArray<char, hkContainerTempAllocator>::append(char const *, int);
template char & hkArrayBase<char>::back();
template void hkArrayBase<char const *>::clear();
template void hkArray<char const *, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArrayBase<char>::copy(char *, char const *, int);
template hkArrayBase<char> & hkArrayBase<char>::copyFromArray(hkMemoryAllocator &, hkArrayBase<char> const &, hkTrait::TraitBool<1>);
template int hkArrayBase<char const *>::getCapacity() const;
template int hkArrayBase<char const *>::getSize() const;
template void hkArray<char, hkContainerTempAllocator>::insertAt(int, char const *, int);
template void hkArrayBase<char>::popBack(int);
template void hkArrayBase<char const *>::popBack(int);
template void hkArray<char, hkContainerTempAllocator>::pushBack(char const &);
template void hkArray<char const *, hkContainerTempAllocator>::pushBack(char const *const &);
template void hkArrayBase<char>::pushBackUnchecked(char const &);
