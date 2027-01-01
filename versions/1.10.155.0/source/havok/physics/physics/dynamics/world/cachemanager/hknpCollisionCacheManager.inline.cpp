// The inline functions and templates of headers that the original's compiler wrote out for hknpCollisionCacheManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"

template void hkArrayUtil::construct<hkBlockStreamBase::Range>(hkBlockStreamBase::Range *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkBlockStreamBase::Range>(hkBlockStreamBase::Range *, int, hkTrait::TraitBool<0>);
template hknpBodyIdPair * hkBlockStream<hknpBodyIdPair>::Writer::reserve<hknpBodyIdPair>();
template hkArray<hkBlockStreamBase::Range, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkBlockStreamBase::Range>::hkArrayBase();
template hknpGrid<hkBlockStreamBase::Range>::hknpGrid();
template hkArray<hkBlockStreamBase::Range, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkBlockStreamBase::Range>::~hkArrayBase();
template hknpBodyIdPair const & hkArrayBase<hknpBodyIdPair>::operator[](int) const;
template void hkArrayBase<hkBlockStreamBase::Range>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkBlockStreamBase::Range>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkBlockStreamBase::Range>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkBlockStreamBase::Range>::clear();
template void hkArray<hkBlockStreamBase::Range, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkBlockStreamBase::Range>::getCapacity() const;
template void hkArray<hkBlockStreamBase::Range, hkContainerHeapAllocator>::setSize(int);
template void hknpGrid<hkBlockStreamBase::Range>::setSize(int);
