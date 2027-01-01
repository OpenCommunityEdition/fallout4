// The inline functions and templates of headers that the original's compiler wrote out for hkMemoryMeshMaterial.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMeshMaterial;
class __declspec(dllexport) hkMemoryMeshMaterial;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/hkmeshtexture.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshmaterial.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::append<hkRefPtr<hkMeshTexture>>(hkArrayBase<hkRefPtr<hkMeshTexture>> const &);
template void hkArrayUtil::construct<hkRefPtr<hkMeshTexture>>(hkRefPtr<hkMeshTexture> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkRefPtr<hkMeshTexture>>(hkRefPtr<hkMeshTexture> *, int, hkRefPtr<hkMeshTexture> const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hkMeshTexture>>(hkRefPtr<hkMeshTexture> *, int, hkRefPtr<hkMeshTexture> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkMeshTexture>>(hkRefPtr<hkMeshTexture> *, int, hkTrait::TraitBool<0>);
template hkRefPtr<hkMeshTexture> const * hkAddByteOffsetConst<hkRefPtr<hkMeshTexture>>(hkRefPtr<hkMeshTexture> const *, __int64);
template void hkVector4f::setConstant<32>();
template hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkRefPtr<hkMeshTexture>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkMeshTexture>>::hkArrayBase();
template hkRefPtr<hkMeshTexture>::hkRefPtr(hkRefPtr<hkMeshTexture> const &);
template hkRefPtr<hkMeshTexture>::hkRefPtr(hkMeshTexture *);
template hkRefPtr<hkMeshTexture>::hkRefPtr();
template hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkRefPtr<hkMeshTexture>>::~hkArrayBase();
template hkRefPtr<hkMeshTexture>::~hkRefPtr();
template void hkRefPtr<hkMeshTexture>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkMeshTexture>::operator=(hkMeshTexture *);
template hkRefPtr<hkMeshTexture> & hkArrayBase<hkRefPtr<hkMeshTexture>>::operator[](int);
template hkRefPtr<hkMeshTexture> const & hkArrayBase<hkRefPtr<hkMeshTexture>>::operator[](int) const;
template struct EmitConversion<hkRefPtr<hkMeshTexture>, hkMeshTexture *>;
template hkMeshTexture * hkRefPtr<hkMeshTexture>::operator->() const;
template void hkArrayBase<hkRefPtr<hkMeshTexture>>::_append(hkMemoryAllocator &, hkRefPtr<hkMeshTexture> const *, int);
template void hkArrayBase<hkRefPtr<hkMeshTexture>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkMeshTexture>>::_insertAt(hkMemoryAllocator &, int, hkRefPtr<hkMeshTexture> const &);
template void hkArrayBase<hkRefPtr<hkMeshTexture>>::_insertAt(hkMemoryAllocator &, int, hkRefPtr<hkMeshTexture> const *, int);
template hkResult hkArrayBase<hkRefPtr<hkMeshTexture>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkRefPtr<hkMeshTexture>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkRefPtr<hkMeshTexture>>::_setSize(hkMemoryAllocator &, int, hkRefPtr<hkMeshTexture> const &);
template void hkArrayBase<hkRefPtr<hkMeshTexture>>::_spliceInto(hkMemoryAllocator &, int, int, hkRefPtr<hkMeshTexture> const *, int);
template void hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::append(hkRefPtr<hkMeshTexture> const *, int);
template hkRefPtr<hkMeshTexture> const * hkArrayBase<hkRefPtr<hkMeshTexture>>::begin() const;
template void hkArrayBase<hkRefPtr<hkMeshTexture>>::clear();
template void hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkRefPtr<hkMeshTexture>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkMeshTexture>>::getSize() const;
template void hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::setSize(int, hkRefPtr<hkMeshTexture> const &);
template hkMeshTexture * hkRefPtr<hkMeshTexture>::val() const;
