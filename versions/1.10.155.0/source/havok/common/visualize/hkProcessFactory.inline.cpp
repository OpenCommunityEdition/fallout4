// The inline functions and templates of headers that the original's compiler wrote out for hkProcessFactory.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkProcessFactory;
#ifdef BETAVERSION
class __declspec(dllexport) hkCriticalSectionLock;
#endif

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#ifdef BETAVERSION
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#endif

template void hkArrayUtil::construct<hkProcessFactory::ProcessIdPair>(hkProcessFactory::ProcessIdPair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkProcessFactory::ProcessIdPair>(hkProcessFactory::ProcessIdPair *, int, hkTrait::TraitBool<0>);
template hkArray<hkProcessFactory::ProcessIdPair, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkProcessFactory::ProcessIdPair>::hkArrayBase();
template hkSingleton<hkProcessFactory>::hkSingleton();
template hkArray<hkProcessFactory::ProcessIdPair, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkProcessFactory::ProcessIdPair>::~hkArrayBase();
template hkProcessFactory::ProcessIdPair & hkArrayBase<hkProcessFactory::ProcessIdPair>::operator[](int);
template void hkArrayBase<hkProcessFactory::ProcessIdPair>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkProcessFactory::ProcessIdPair>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkProcessFactory::ProcessIdPair>::clear();
template void hkArray<hkProcessFactory::ProcessIdPair, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkProcessFactory::ProcessIdPair>::getCapacity() const;
template int hkArrayBase<hkProcessFactory::ProcessIdPair>::getSize() const;
