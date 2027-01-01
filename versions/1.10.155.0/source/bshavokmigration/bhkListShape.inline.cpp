// The inline functions and templates of headers that the original's compiler wrote out for bhkListShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkListShape;
class __declspec(dllexport) hkListShapeCinfo;
class __declspec(dllexport) hkpListShape;
#endif

#ifdef BETAVERSION
#include "bshavokmigration/bhkmigrationconvert.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
// template void hkArrayUtil::construct<hkpShape *>(hkpShape **, int, hkTrait::TraitBool<1>);
#ifndef BETAVERSION
template void hkArrayUtil::constructWithCopy<hkpShape *>(hkpShape **, int, hkpShape *const &, hkTrait::TraitBool<1>);
#endif
#ifndef BETAVERSION
template void hkArrayUtil::destruct<hkpShape *>(hkpShape **, int, hkTrait::TraitBool<1>);
#endif
#ifndef BETAVERSION
template hkArray<hkpShape *, hkContainerHeapAllocator>::hkArray();
#endif
#ifndef BETAVERSION
template hkArrayBase<hkpShape *>::hkArrayBase();
#endif
#ifndef BETAVERSION
template hkArray<hkpShape *, hkContainerHeapAllocator>::~hkArray();
#endif
#ifndef BETAVERSION
template hkArrayBase<hkpShape *>::~hkArrayBase();
#endif
#ifndef BETAVERSION
template hkpShape *& hkArrayBase<hkpShape *>::operator[](int);
#endif
#ifndef BETAVERSION
template hkpShape *const & hkArrayBase<hkpShape *>::operator[](int) const;
#endif
#ifndef BETAVERSION
template void hkArrayBase<hkpShape *>::_clearAndDeallocate(hkMemoryAllocator &);
#endif
#ifndef BETAVERSION
template void hkArrayBase<hkpShape *>::_pushBack(hkMemoryAllocator &, hkpShape *const &);
#endif
#ifndef BETAVERSION
template hkResult hkArrayBase<hkpShape *>::_reserve(hkMemoryAllocator &, int);
#endif
#ifndef BETAVERSION
template void hkArrayBase<hkpShape *>::_setSize(hkMemoryAllocator &, int);
#endif
#ifndef BETAVERSION
template hkpShape *const * hkArrayBase<hkpShape *>::begin() const;
#endif
#ifndef BETAVERSION
template void hkArrayBase<hkpShape *>::clear();
#endif
#ifndef BETAVERSION
template void hkArray<hkpShape *, hkContainerHeapAllocator>::clearAndDeallocate();
#endif
#ifndef BETAVERSION
template int hkArrayBase<hkpShape *>::getCapacity() const;
#endif
#ifndef BETAVERSION
template int hkArrayBase<hkpShape *>::getCapacityAndFlags() const;
#endif
#ifndef BETAVERSION
template int hkArrayBase<hkpShape *>::getSize() const;
#endif
#ifndef BETAVERSION
template void hkArray<hkpShape *, hkContainerHeapAllocator>::pushBack(hkpShape *const &);
#endif
#ifndef BETAVERSION
template hkResult hkArray<hkpShape *, hkContainerHeapAllocator>::reserve(int);
#endif
#ifndef BETAVERSION
template void hkArray<hkpShape *, hkContainerHeapAllocator>::setSize(int);
#endif
#ifndef BETAVERSION
template void hkArray<hkpShape *, hkContainerHeapAllocator>::swap(hkArray<hkpShape *, hkContainerHeapAllocator> &);
#endif
#endif
