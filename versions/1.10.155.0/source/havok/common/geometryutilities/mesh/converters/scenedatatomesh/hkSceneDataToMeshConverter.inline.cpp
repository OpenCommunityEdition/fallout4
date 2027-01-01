// The inline functions and templates of headers that the original's compiler wrote out for hkSceneDataToMeshConverter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSkinBinding;
class __declspec(dllexport) hkMeshSectionBuilder;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinbinding.h"
#include "havok/common/geometryutilities/mesh/utils/meshsectionlockset/hkmeshsectionlockset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/mesh/hkxmeshsection.h"
#include "havok/source/common/scenedata/mesh/hkxvertexbuffer.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkMeshVertexBuffer * hkPointerMap<hkxVertexBuffer *, hkMeshVertexBuffer *, hkContainerHeapAllocator>::LoadCast<hkMeshVertexBuffer *>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkxVertexBuffer *, hkMeshVertexBuffer *, hkContainerHeapAllocator>::StoreCast<hkMeshVertexBuffer *>(hkMeshVertexBuffer *);
template unsigned __int64 hkPointerMap<hkxVertexBuffer *, hkMeshVertexBuffer *, hkContainerHeapAllocator>::StoreCast<hkxVertexBuffer *>(hkxVertexBuffer *);
template void hkArrayUtil::destruct<hkMeshSection>(hkMeshSection *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkMeshSectionCinfo>(hkMeshSectionCinfo *, int, hkTrait::TraitBool<0>);
template hkArray<hkMeshVertexBuffer *, hkContainerHeapAllocator>::hkArray(hkMeshVertexBuffer **, int, int);
template hkArray<hkMeshSection, hkContainerHeapAllocator>::hkArray();
template hkArray<hkMeshSectionCinfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkMeshVertexBuffer *>::hkArrayBase(hkMeshVertexBuffer **, int, int);
template hkArrayBase<hkMeshSection>::hkArrayBase();
template hkArrayBase<hkMeshSectionCinfo>::hkArrayBase();
template hkInplaceArray<hkMeshVertexBuffer *, 16, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkPointerMap<hkxVertexBuffer *, hkMeshVertexBuffer *, hkContainerHeapAllocator>::hkPointerMap();
template hkArray<hkMeshSection, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkMeshSectionCinfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkMeshSection>::~hkArrayBase();
template hkArrayBase<hkMeshSectionCinfo>::~hkArrayBase();
template hkInplaceArray<hkMeshVertexBuffer *, 16, hkContainerHeapAllocator>::~hkInplaceArray();
template hkPointerMap<hkxVertexBuffer *, hkMeshVertexBuffer *, hkContainerHeapAllocator>::~hkPointerMap();
template hkMeshSection const & hkArrayBase<hkMeshSection>::operator[](int) const;
template hkMeshVertexBuffer * hkPointerMapCast<hkMeshVertexBuffer *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hkMeshVertexBuffer *, unsigned __int64>::StoreCast(hkMeshVertexBuffer *);
template unsigned __int64 hkPointerMapCast<hkxVertexBuffer *, unsigned __int64>::StoreCast(hkxVertexBuffer *);
template void hkArrayBase<hkMeshSection>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMeshSectionCinfo>::_clearAndDeallocate(hkMemoryAllocator &);
template hkMeshSectionCinfo const * hkArrayBase<hkMeshSectionCinfo>::begin() const;
template hkRefPtr<hkxMeshSection> * hkArrayBase<hkRefPtr<hkxMeshSection>>::begin();
template void hkArrayBase<hkMeshSection>::clear();
template void hkArrayBase<hkMeshSectionCinfo>::clear();
template void hkArray<hkMeshSection, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkMeshSectionCinfo, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkMeshSection>::getCapacity() const;
template int hkArrayBase<hkMeshSectionCinfo>::getCapacity() const;
template int hkArrayBase<hkMeshSection>::getSize() const;
template int hkArrayBase<hkMeshSectionCinfo>::getSize() const;
template hkMeshVertexBuffer * hkPointerMap<hkxVertexBuffer *, hkMeshVertexBuffer *, hkContainerHeapAllocator>::getWithDefault(hkxVertexBuffer *, hkMeshVertexBuffer *) const;
template unsigned int hkPointerMap<hkxVertexBuffer *, hkMeshVertexBuffer *, hkContainerHeapAllocator>::insert(hkxVertexBuffer *, hkMeshVertexBuffer *);
