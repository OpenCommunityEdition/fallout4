// The inline functions and templates of headers that the original's compiler wrote out for hkSkinnedMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSkinnedMeshShape;
class __declspec(dllexport) hkStorageSkinnedMeshShape;

#include <new>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinnedmeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

short (*phkMath_min2_short_short)(short, short) = &hkMath::min2<short, short>;
short (*phkMath_max2_short_short)(short, short) = &hkMath::max2<short, short>;
template void hkArrayUtil::construct<hkMeshShape const *>(hkMeshShape const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkSkinnedMeshShape::BoneSection>(hkSkinnedMeshShape::BoneSection *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkSkinnedMeshShape::BoneSet>(hkSkinnedMeshShape::BoneSet *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkSkinnedMeshShape::Part>(hkSkinnedMeshShape::Part *, int, hkSkinnedMeshShape::Part const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkMeshShape const *>(hkMeshShape const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkSkinnedMeshShape::BoneSection>(hkSkinnedMeshShape::BoneSection *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkSkinnedMeshShape::BoneSet>(hkSkinnedMeshShape::BoneSet *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkSkinnedMeshShape::Part>(hkSkinnedMeshShape::Part *, int, hkTrait::TraitBool<0>);
template hkSkinnedMeshShape::Part const * hkAddByteOffsetConst<hkSkinnedMeshShape::Part>(hkSkinnedMeshShape::Part const *, __int64);
template void hkAlgorithm::quickSort<hkSkinnedMeshShape::Part, bool (*)(hkSkinnedMeshShape::Part const &, hkSkinnedMeshShape::Part const &)>(hkSkinnedMeshShape::Part *, int, bool (*)(hkSkinnedMeshShape::Part const &, hkSkinnedMeshShape::Part const &));
template void hkAlgorithm::quickSortRecursive<hkSkinnedMeshShape::Part, bool (*)(hkSkinnedMeshShape::Part const &, hkSkinnedMeshShape::Part const &)>(hkSkinnedMeshShape::Part *, int, int, bool (*)(hkSkinnedMeshShape::Part const &, hkSkinnedMeshShape::Part const &));
template hkArray<hkMeshShape const *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkSkinnedMeshShape::BoneSection, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkSkinnedMeshShape::BoneSection, hkContainerHeapAllocator>::hkArray();
template hkArray<hkSkinnedMeshShape::BoneSet, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkSkinnedMeshShape::BoneSet, hkContainerHeapAllocator>::hkArray();
template hkArray<hkSkinnedMeshShape::Part, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkSkinnedMeshShape::Part, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkMeshShape const *>::hkArrayBase();
template hkArrayBase<hkSkinnedMeshShape::BoneSection>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkSkinnedMeshShape::BoneSection>::hkArrayBase();
template hkArrayBase<hkSkinnedMeshShape::BoneSet>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkSkinnedMeshShape::BoneSet>::hkArrayBase();
template hkArrayBase<hkSkinnedMeshShape::Part>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkSkinnedMeshShape::Part>::hkArrayBase();
template hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant>::hkHandle(int);
template hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant>::hkHandle();
template hkRefPtr<hkMeshShape>::hkRefPtr(hkMeshShape *);
template hkRefPtr<hkMeshShape>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkArray<hkMeshShape const *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkSkinnedMeshShape::BoneSection, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkSkinnedMeshShape::BoneSet, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkSkinnedMeshShape::Part, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkMeshShape const *>::~hkArrayBase();
template hkArrayBase<hkSkinnedMeshShape::BoneSection>::~hkArrayBase();
template hkArrayBase<hkSkinnedMeshShape::BoneSet>::~hkArrayBase();
template hkArrayBase<hkSkinnedMeshShape::Part>::~hkArrayBase();
template hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant> & hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant>::operator=(hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant>);
template void hkRefPtr<hkMeshShape>::operator=(hkRefPtr<hkMeshShape> const &);
template void hkRefPtr<hkMeshShape>::operator=(hkMeshShape *);
template hkBool hkEnum<hkMeshSection::MeshSectionIndexType, unsigned char>::operator==(hkMeshSection::MeshSectionIndexType) const;
template hkMeshShape const *& hkArrayBase<hkMeshShape const *>::operator[](int);
template hkSkinnedMeshShape::BoneSection const & hkArrayBase<hkSkinnedMeshShape::BoneSection>::operator[](int) const;
template hkSkinnedMeshShape::BoneSet const & hkArrayBase<hkSkinnedMeshShape::BoneSet>::operator[](int) const;
template hkSkinnedMeshShape::Part const & hkArrayBase<hkSkinnedMeshShape::Part>::operator[](int) const;
template struct EmitConversion<hkRefPtr<hkMeshShape>, hkMeshShape *>;
template bool hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant>::operator<(hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant>) const;
template bool hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant>::operator>=(hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant>) const;
template void hkArrayBase<hkMeshShape const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkSkinnedMeshShape::BoneSection>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkSkinnedMeshShape::BoneSet>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkSkinnedMeshShape::Part>::_clearAndDeallocate(hkMemoryAllocator &);
template hkSkinnedMeshShape::BoneSection & hkArrayBase<hkSkinnedMeshShape::BoneSection>::_expandOne(hkMemoryAllocator &);
template hkSkinnedMeshShape::BoneSet & hkArrayBase<hkSkinnedMeshShape::BoneSet>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkSkinnedMeshShape::Part>::_pushBack(hkMemoryAllocator &, hkSkinnedMeshShape::Part const &);
template hkResult hkArrayBase<hkMeshShape const *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkMeshShape const *>::_setSize(hkMemoryAllocator &, int);
template hkSkinnedMeshShape::Part * hkArrayBase<hkSkinnedMeshShape::Part>::begin();
template void hkArrayBase<hkMeshShape const *>::clear();
template void hkArrayBase<hkSkinnedMeshShape::BoneSection>::clear();
template void hkArrayBase<hkSkinnedMeshShape::BoneSet>::clear();
template void hkArrayBase<hkSkinnedMeshShape::Part>::clear();
template void hkArray<hkMeshShape const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkSkinnedMeshShape::BoneSection, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkSkinnedMeshShape::BoneSet, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkSkinnedMeshShape::Part, hkContainerHeapAllocator>::clearAndDeallocate();
template hkSkinnedMeshShape::BoneSection & hkArray<hkSkinnedMeshShape::BoneSection, hkContainerHeapAllocator>::expandOne();
template hkSkinnedMeshShape::BoneSet & hkArray<hkSkinnedMeshShape::BoneSet, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkMeshShape const *>::getCapacity() const;
template int hkArrayBase<hkSkinnedMeshShape::BoneSection>::getCapacity() const;
template int hkArrayBase<hkSkinnedMeshShape::BoneSet>::getCapacity() const;
template int hkArrayBase<hkSkinnedMeshShape::Part>::getCapacity() const;
template int hkArrayBase<hkSkinnedMeshShape::BoneSection>::getSize() const;
template int hkArrayBase<hkSkinnedMeshShape::BoneSet>::getSize() const;
template int hkArrayBase<hkSkinnedMeshShape::Part>::getSize() const;
template hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant> hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant>::invalid();
template struct Emit<bool (*)(const hkSkinnedMeshShape::Part &, const hkSkinnedMeshShape::Part &), &hkSkinnedMeshShape::Part::less>;
template void hkArray<hkSkinnedMeshShape::Part, hkContainerHeapAllocator>::pushBack(hkSkinnedMeshShape::Part const &);
template void hkArray<hkMeshShape const *, hkContainerHeapAllocator>::setSize(int);
template hkMeshShape * hkRefPtr<hkMeshShape>::val() const;
template unsigned short hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant>::value() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkMeshVertexBuffer::LockInput(); }
#pragma inline_depth()
