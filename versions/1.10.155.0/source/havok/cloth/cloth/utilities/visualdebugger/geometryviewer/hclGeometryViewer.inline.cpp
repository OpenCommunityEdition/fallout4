// The inline functions and templates of headers that the original's compiler wrote out for hclGeometryViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hclClothPickingAction;
class __declspec(dllexport) hclGeometryViewer;
class __declspec(dllexport) hclBufferUtils;
class __declspec(dllexport) hkVector4f;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/cloth/cloth/buffer/utils/hclbufferutils.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/clothpickingaction/hclclothpickingaction.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/geometryviewer/hclgeometryviewer.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template unsigned int hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>::LoadCast<unsigned int>(unsigned __int64);
template unsigned __int64 hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>::StoreCast<unsigned int>(unsigned int);
template unsigned __int64 hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>::StoreCast<hclClothInstance *>(hclClothInstance *);
template hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>::~hkPointerMap();
template unsigned __int64 hkPointerMapCast<hclClothInstance *, unsigned __int64>::StoreCast(hclClothInstance *);
template unsigned int hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>::getWithDefault(hclClothInstance *, unsigned int) const;
template unsigned int hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>::insert(hclClothInstance *, unsigned int);
template hkResult hkPointerMap<hclClothInstance *, unsigned int, hkContainerHeapAllocator>::remove(hclClothInstance *);
#endif
