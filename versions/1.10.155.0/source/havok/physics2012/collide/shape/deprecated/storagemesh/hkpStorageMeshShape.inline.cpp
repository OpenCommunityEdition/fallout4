// The inline functions and templates of headers that the original's compiler wrote out for hkpStorageMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::construct<float>(float *, int, hkTrait::TraitBool<1>);
template unsigned short * hkAddByteOffset<unsigned short>(unsigned short *, __int64);
template unsigned int * hkAddByteOffset<unsigned int>(unsigned int *, __int64);
template unsigned char const * hkAddByteOffsetConst<unsigned char>(unsigned char const *, __int64);
template unsigned short const * hkAddByteOffsetConst<unsigned short>(unsigned short const *, __int64);
template hkArray<float, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<float, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<float>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<float>::hkArrayBase();
template unsigned short * hkArrayBase<unsigned short>::_expandBy(hkMemoryAllocator &, int);
template float * hkArrayBase<float>::_expandBy(hkMemoryAllocator &, int);
template hkResult hkArrayBase<float>::_reserve(hkMemoryAllocator &, int);
template unsigned char & hkArrayBase<unsigned char>::back();
template float * hkArrayBase<float>::begin();
template unsigned short * hkArray<unsigned short, hkContainerHeapAllocator>::expandBy(int);
template float * hkArray<float, hkContainerHeapAllocator>::expandBy(int);
#endif
