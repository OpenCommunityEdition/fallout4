// The inline functions and templates of headers that the original's compiler wrote out for hkbJigglerModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbJigglerGroup;

#include "havok/behavior/behavior/modifier/jiggler/hkbjigglergroup.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithCopy<hkbJigglerGroup *>(hkbJigglerGroup **, int, hkbJigglerGroup *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbJigglerGroup *>(hkbJigglerGroup **, int, hkTrait::TraitBool<1>);
template hkArray<hkbJigglerGroup *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbJigglerGroup *, hkContainerHeapAllocator>::hkArray<hkbJigglerGroup *, hkContainerHeapAllocator>();
template hkArrayBase<hkbJigglerGroup *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbJigglerGroup *>::hkArrayBase<hkbJigglerGroup *>();
template hkArray<hkbJigglerGroup *, hkContainerHeapAllocator>::~hkArray<hkbJigglerGroup *, hkContainerHeapAllocator>();
template hkArrayBase<hkbJigglerGroup *>::~hkArrayBase<hkbJigglerGroup *>();
template hkbJigglerGroup *& hkArrayBase<hkbJigglerGroup *>::operator[](int);
template hkbJigglerGroup *const & hkArrayBase<hkbJigglerGroup *>::operator[](int) const;
template void hkArrayBase<hkbJigglerGroup *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbJigglerGroup *>::_pushBack(hkMemoryAllocator &, hkbJigglerGroup *const &);
template void hkArrayBase<hkbJigglerGroup *>::clear();
template void hkArray<hkbJigglerGroup *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbJigglerGroup *>::getCapacity() const;
template int hkArrayBase<hkbJigglerGroup *>::getSize() const;
template void hkArray<hkbJigglerGroup *, hkContainerHeapAllocator>::pushBack(hkbJigglerGroup *const &);
