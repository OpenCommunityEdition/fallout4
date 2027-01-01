// The inline functions and templates of headers that the original's compiler wrote out for hkIndexedTransformSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkIndexedTransformSet;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkArrayUtil::construct<hkMatrix4f>(hkMatrix4f *, int, hkTrait::TraitBool<1>);
template hkMatrix4f & hkArrayBase<hkMatrix4f>::operator[](int);
template hkResult hkArrayBase<hkMatrix4f>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkMeshBoneIndexMapping>::_reserveExactly(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkMatrix4f>::_reserveExactly(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkStringPtr>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkMatrix4f>::_setSize(hkMemoryAllocator &, int);
template hkMatrix4f * hkArrayBase<hkMatrix4f>::begin();
template hkMatrix4f const * hkArrayBase<hkMatrix4f>::begin() const;
template int hkArrayBase<hkMatrix4f>::getSize() const;
template hkResult hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator>::reserveExactly(int);
template hkResult hkArray<hkMatrix4f, hkContainerHeapAllocator>::reserveExactly(int);
template hkResult hkArray<hkStringPtr, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArray<hkMatrix4f, hkContainerHeapAllocator>::setSize(int);
template void hkArrayBase<short>::setSizeUnchecked(int);
template void hkArrayBase<hkMeshBoneIndexMapping>::setSizeUnchecked(int);
template void hkArrayBase<hkMatrix4f>::setSizeUnchecked(int);
template void hkArrayBase<hkStringPtr>::setSizeUnchecked(int);
