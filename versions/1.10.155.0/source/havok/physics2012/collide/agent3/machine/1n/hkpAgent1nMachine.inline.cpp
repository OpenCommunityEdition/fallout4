// The inline functions and templates of headers that the original's compiler wrote out for hkpAgent1nMachine.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpAgent1nSector;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<hkpAgent1nSector *>(hkpAgent1nSector **, int, hkTrait::TraitBool<1>);

template hkpAgent1nSector *& hkArrayBase<hkpAgent1nSector *>::operator[](int);
template hkpAgent1nSector ** hkArrayBase<hkpAgent1nSector *>::_expandAt(hkMemoryAllocator &, int, int);
template hkpAgent1nSector *& hkArrayBase<hkpAgent1nSector *>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<hkpAgent1nSector *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkpAgent1nSector *>::_setSize(hkMemoryAllocator &, int);
template hkpAgent1nSector ** hkArrayBase<hkpAgent1nSector *>::begin();
template hkpAgent1nSector ** hkArray<hkpAgent1nSector *, hkContainerHeapAllocator>::expandAt(int, int);
template hkpAgent1nSector *& hkArray<hkpAgent1nSector *, hkContainerHeapAllocator>::expandOne();
template hkResult hkArray<hkpAgent1nSector *, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hkpAgent1nSector *, hkContainerHeapAllocator>::setSize(int);
