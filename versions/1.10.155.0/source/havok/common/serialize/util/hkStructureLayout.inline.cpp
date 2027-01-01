// The inline functions and templates of headers that the original's compiler wrote out for hkStructureLayout.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template unsigned __int64 hkPointerMap<hkClass const *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkClass const *, int, hkContainerHeapAllocator>::StoreCast<hkClass const *>(hkClass const *);
template void hkArrayUtil::constructWithArray<hkClass *>(hkClass **, int, hkClass *const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkClass *>(hkClass **, int, hkTrait::TraitBool<1>);
template hkArray<hkClass *, hkContainerTempAllocator>::hkArray<hkClass *, hkContainerTempAllocator>();
template hkArrayBase<hkClass *>::hkArrayBase<hkClass *>();
template hkArray<hkClass *, hkContainerTempAllocator>::~hkArray<hkClass *, hkContainerTempAllocator>();
template hkArrayBase<hkClass *>::~hkArrayBase<hkClass *>();
template hkClass *& hkArrayBase<hkClass *>::operator[](int);
template void hkArrayBase<hkClass *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkClass *>::_insertAt(hkMemoryAllocator &, int, hkClass *const &);
template void hkArrayBase<hkClass *>::_insertAt(hkMemoryAllocator &, int, hkClass *const *, int);
template hkResult hkArrayBase<hkClass *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkClass *>::_spliceInto(hkMemoryAllocator &, int, int, hkClass *const *, int);
template void hkArrayBase<hkClass *>::clear();
template void hkArray<hkClass *, hkContainerTempAllocator>::clearAndDeallocate();
template unsigned short hkFlags<hkClassMember::FlagValues, unsigned short>::get(unsigned short) const;
template int hkArrayBase<hkClass *>::getCapacity() const;
template int hkArrayBase<hkClass *>::getSize() const;
template hkBool hkPointerMap<hkClass const *, int, hkContainerHeapAllocator>::hasKey(hkClass const *) const;
template unsigned int hkPointerMap<hkClass const *, int, hkContainerHeapAllocator>::insert(hkClass const *, int);
template hkResult hkArray<hkClass *, hkContainerTempAllocator>::reserve(int);
