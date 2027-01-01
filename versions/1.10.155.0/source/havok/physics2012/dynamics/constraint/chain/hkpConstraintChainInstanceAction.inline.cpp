// The inline functions and templates of headers that the original's compiler wrote out for hkpConstraintChainInstanceAction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics2012/dynamics/constraint/chain/hkpconstraintchaininstanceaction.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkpEntity ** hkMemoryAllocator::_bufAlloc<hkpEntity *>(int &);
template void hkMemoryAllocator::_bufFree<hkpEntity *>(void *, int);
template hkArray<hkpEntity *, hkContainerHeapAllocator> & hkArray<hkpEntity *, hkContainerHeapAllocator>::operator=(hkArray<hkpEntity *, hkContainerHeapAllocator> const &);
template void hkArrayBase<hkpEntity *>::copy(hkpEntity **, hkpEntity *const *, int);
template hkArrayBase<hkpEntity *> & hkArrayBase<hkpEntity *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkpEntity *> const &, hkTrait::TraitBool<1>);
