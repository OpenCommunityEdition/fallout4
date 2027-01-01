// The inline functions and templates of headers that the original's compiler wrote out for hclGeometryViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#endif

#ifdef BETAVERSION
template unsigned int hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>::LoadCast<unsigned int>(unsigned __int64);
template unsigned __int64 hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>::StoreCast<unsigned int>(unsigned int);
template unsigned __int64 hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>::StoreCast<hclClothInstance *>(hclClothInstance *);
template hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>::hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>();
template hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>::~hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>();
template unsigned __int64 hkPointerMapCast<hclClothInstance *, unsigned __int64>::StoreCast(hclClothInstance *);
template unsigned int hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>::getWithDefault(hclClothInstance *, unsigned int) const;
template unsigned int hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>::insert(hclClothInstance *, unsigned int);
template hkResult hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>::remove(hclClothInstance *);
#endif
