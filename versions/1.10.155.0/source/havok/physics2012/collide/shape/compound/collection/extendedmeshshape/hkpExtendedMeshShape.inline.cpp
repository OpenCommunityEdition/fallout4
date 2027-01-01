// The inline functions and templates of headers that the original's compiler wrote out for hkpExtendedMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpConvexTranslateShape;
class __declspec(dllexport) hkpExtendedMeshShape;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics2012/collide/shape/compound/collection/extendedmeshshape/hkpextendedmeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkArrayUtil::construct<hkpExtendedMeshShape::TrianglesSubpart>(hkpExtendedMeshShape::TrianglesSubpart *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkRefPtr<hkpConvexShape>>(hkRefPtr<hkpConvexShape> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkpExtendedMeshShape::TrianglesSubpart>(hkpExtendedMeshShape::TrianglesSubpart *, int, hkTrait::TraitBool<1>);
template void hkMemUtil::memCpyOneAligned<144, 16>(void *, void const *);
template hkArray<hkpExtendedMeshShape::ShapesSubpart, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkpExtendedMeshShape::ShapesSubpart, hkContainerHeapAllocator>::hkArray();
template hkArray<hkpExtendedMeshShape::TrianglesSubpart, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkpExtendedMeshShape::TrianglesSubpart, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkpConvexShape>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkpConvexShape>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkpExtendedMeshShape::ShapesSubpart>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkpExtendedMeshShape::ShapesSubpart>::hkArrayBase();
template hkArrayBase<hkpExtendedMeshShape::TrianglesSubpart>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkpExtendedMeshShape::TrianglesSubpart>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkpConvexShape>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkpConvexShape>>::hkArrayBase();
template hkRefPtr<hkpConvexShape>::hkRefPtr();
template hkArray<hkpExtendedMeshShape::TrianglesSubpart, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkpConvexShape>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkpExtendedMeshShape::ShapesSubpart>::~hkArrayBase();
template hkArrayBase<hkpExtendedMeshShape::TrianglesSubpart>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkpConvexShape>>::~hkArrayBase();
template void hkRefPtr<hkpConvexShape>::operator=(hkpConvexShape *);
template hkRefPtr<hkpConvexShape> const & hkArrayBase<hkRefPtr<hkpConvexShape>>::operator[](int) const;
template struct EmitConversion<hkEnum<hkpExtendedMeshShape::IndexStridingType, signed char>, hkpExtendedMeshShape::IndexStridingType>;

template hkpConvexShape * hkRefPtr<hkpConvexShape>::operator->() const;
template void hkArrayBase<hkpExtendedMeshShape::TrianglesSubpart>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkpConvexShape>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkpExtendedMeshShape::TrianglesSubpart * hkArrayBase<hkpExtendedMeshShape::TrianglesSubpart>::_expandBy(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkpExtendedMeshShape::ShapesSubpart>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkpExtendedMeshShape::TrianglesSubpart>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkpExtendedMeshShape::TrianglesSubpart>::_setData(hkpExtendedMeshShape::TrianglesSubpart *, int, int, hkTrait::TraitBool<1>);
template void hkArrayBase<hkpExtendedMeshShape::TrianglesSubpart>::_setDataUnchecked(hkpExtendedMeshShape::TrianglesSubpart *, int, int);
template void hkArrayBase<hkpExtendedMeshShape::TrianglesSubpart>::_setSize(hkMemoryAllocator &, int);
template hkpExtendedMeshShape::ShapesSubpart const * hkArrayBase<hkpExtendedMeshShape::ShapesSubpart>::begin() const;
template hkpExtendedMeshShape::TrianglesSubpart * hkArrayBase<hkpExtendedMeshShape::TrianglesSubpart>::begin();
template hkpExtendedMeshShape::TrianglesSubpart const * hkArrayBase<hkpExtendedMeshShape::TrianglesSubpart>::begin() const;
template hkRefPtr<hkpConvexShape> * hkArrayBase<hkRefPtr<hkpConvexShape>>::begin();
template void hkArrayBase<hkpExtendedMeshShape::TrianglesSubpart>::clear();
template void hkArrayBase<hkRefPtr<hkpConvexShape>>::clear();
template void hkArray<hkpExtendedMeshShape::TrianglesSubpart, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkpConvexShape>, hkContainerHeapAllocator>::clearAndDeallocate();
template hkpExtendedMeshShape::TrianglesSubpart * hkArray<hkpExtendedMeshShape::TrianglesSubpart, hkContainerHeapAllocator>::expandBy(int);
template int hkArrayBase<hkpExtendedMeshShape::ShapesSubpart>::getCapacity() const;
template int hkArrayBase<hkpExtendedMeshShape::TrianglesSubpart>::getCapacity() const;
template void hkArrayBase<hkpExtendedMeshShape::TrianglesSubpart>::setDataUserFree(hkpExtendedMeshShape::TrianglesSubpart *, int, int);
template void hkArray<hkpExtendedMeshShape::TrianglesSubpart, hkContainerHeapAllocator>::setSize(int);
