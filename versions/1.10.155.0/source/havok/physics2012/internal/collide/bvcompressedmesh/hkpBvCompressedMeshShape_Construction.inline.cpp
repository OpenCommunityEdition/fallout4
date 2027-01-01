// The inline functions and templates of headers that the original's compiler wrote out for hkpBvCompressedMeshShape_Construction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#endif

#ifdef BETAVERSION
template unsigned __int64 hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::LoadCast<unsigned __int64>(unsigned __int64);
template unsigned __int64 hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::StoreCast<unsigned __int64>(unsigned __int64);
template short * hkMemoryAllocator::_bufAlloc<short>(int &);
template hkStringPtr * hkMemoryAllocator::_bufAlloc<hkStringPtr>(int &);
template unsigned __int64 * hkMemoryAllocator::_bufAlloc<unsigned __int64>(int &);
template void hkMemoryAllocator::_bufFree<unsigned int>(void *, int);
template void hkMemoryAllocator::_bufFree<unsigned __int64>(void *, int);
template void hkArrayUtil::construct<char>(char *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<short>(short *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<unsigned short>(unsigned short *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<int>(int *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkPointerMap<int, int, hkContainerHeapAllocator>>(hkPointerMap<int, int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkStringPtr>(hkStringPtr *, int, hkTrait::TraitBool<0>);
#endif
