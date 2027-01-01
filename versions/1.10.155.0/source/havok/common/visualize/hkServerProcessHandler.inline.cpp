// The inline functions and templates of headers that the original's compiler wrote out for hkServerProcessHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkProcessContext ** hkMemoryAllocator::_bufAlloc<hkProcessContext *>(int &);
template void hkMemoryAllocator::_bufFree<hkProcessContext *>(void *, int);
template void hkArrayUtil::constructWithCopy<hkProcess *>(hkProcess **, int, hkProcess *const &, hkTrait::TraitBool<1>);
template hkArray<hkProcessContext *, hkContainerHeapAllocator> & hkArray<hkProcessContext *, hkContainerHeapAllocator>::operator=(hkArray<hkProcessContext *, hkContainerHeapAllocator> const &);
template hkProcessFactory::ProcessIdPair const & hkArrayBase<hkProcessFactory::ProcessIdPair>::operator[](int) const;
template void hkArrayBase<hkProcess *>::_pushBack(hkMemoryAllocator &, hkProcess *const &);
template void hkArrayBase<hkProcessContext *>::copy(hkProcessContext **, hkProcessContext *const *, int);
template hkArrayBase<hkProcessContext *> & hkArrayBase<hkProcessContext *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkProcessContext *> const &, hkTrait::TraitBool<1>);
template void hkArray<hkProcess *, hkContainerHeapAllocator>::pushBack(hkProcess *const &);
template void hkArrayBase<hkProcess *>::removeAt(int);
