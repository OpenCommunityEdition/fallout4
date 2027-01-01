// The inline functions and templates of headers that the original's compiler wrote out for hclSkinSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::construct<char const *>(char const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<signed char>(signed char *, int, signed char const &, hkTrait::TraitBool<1>);
template hkLocalArray<bool>::hkLocalArray(int);
template hkLocalArray<bool>::~hkLocalArray<bool>();
template void hkArrayBase<signed char>::_setSize(hkMemoryAllocator &, int, signed char const &);
template void hkArray<signed char, hkContainerHeapAllocator>::setSize(int, signed char const &);
template void hkArrayBase<unsigned short>::setSizeUnchecked(int);
template void hkArrayBase<char const *>::setSizeUnchecked(int);
template hkBool hkLocalArray<bool>::wasReallocated() const;
#endif
