// The inline functions and templates of headers that the original's compiler wrote out for hkbSkinLoader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDefaultMeshMaterialRegistry;
class __declspec(dllexport) hkMemoryMeshMaterial;
class __declspec(dllexport) hkMemoryMeshSystem;
class __declspec(dllexport) hkMeshMaterialRegistry;
class __declspec(dllexport) hkbSkinLoader;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshmaterial.h"
#include "havok/source/animation/animation/deform/skinning/hkameshbinding.h"
#include "havok/source/animation/animation/rig/hkaboneattachment.h"
#include "havok/source/behavior/behavior/character/hkbcharacterstringdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;



template void hkArrayUtil::constructWithArray<hkbCharacterStringData::FileNameMeshNamePair>(hkbCharacterStringData::FileNameMeshNamePair *, int, hkbCharacterStringData::FileNameMeshNamePair const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hkMemoryMeshMaterial>>(hkRefPtr<hkMemoryMeshMaterial> *, int, hkRefPtr<hkMemoryMeshMaterial> const &, hkTrait::TraitBool<0>);



template void hkArrayUtil::destruct<hkRefPtr<hkMemoryMeshMaterial>>(hkRefPtr<hkMemoryMeshMaterial> *, int, hkTrait::TraitBool<0>);
template hkRefPtr<hkMemoryMeshMaterial> const * hkAddByteOffsetConst<hkRefPtr<hkMemoryMeshMaterial>>(hkRefPtr<hkMemoryMeshMaterial> const *, __int64);


template hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator>::hkArray();

template hkArray<hkRefPtr<hkMemoryMeshMaterial>, hkContainerHeapAllocator>::hkArray();


template hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::hkArrayBase();

template hkArrayBase<hkRefPtr<hkMemoryMeshMaterial>>::hkArrayBase();
template hkRefPtr<hkMemoryMeshMaterial>::hkRefPtr(hkRefPtr<hkMemoryMeshMaterial> const &);
template hkRefPtr<hkMemoryMeshMaterial>::hkRefPtr(hkMemoryMeshMaterial *);



template hkArray<hkRefPtr<hkMemoryMeshMaterial>, hkContainerHeapAllocator>::~hkArray();



template hkArrayBase<hkRefPtr<hkMemoryMeshMaterial>>::~hkArrayBase();
template hkRefPtr<hkMemoryMeshMaterial>::~hkRefPtr();
template void hkRefPtr<hkMemoryMeshMaterial>::operator delete(void *, unsigned __int64);
template hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator> & hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator>::operator=(hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator> const &);


template hkRefPtr<hkaBoneAttachment> & hkArrayBase<hkRefPtr<hkaBoneAttachment>>::operator[](int);
template hkRefPtr<hkaMeshBinding> & hkArrayBase<hkRefPtr<hkaMeshBinding>>::operator[](int);
template struct EmitConversion<hkRefPtr<hkaMeshBinding>, hkaMeshBinding *>;
template hkaMeshBinding * hkRefPtr<hkaMeshBinding>::operator->() const;



template void hkArrayBase<hkRefPtr<hkMemoryMeshMaterial>>::_clearAndDeallocate(hkMemoryAllocator &);


template void hkArrayBase<hkRefPtr<hkMemoryMeshMaterial>>::_pushBack(hkMemoryAllocator &, hkRefPtr<hkMemoryMeshMaterial> const &);
template hkResult hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::_reserve(hkMemoryAllocator &, int);
template hkaMeshBinding::Mapping * hkArrayBase<hkaMeshBinding::Mapping>::begin();



template void hkArrayBase<hkRefPtr<hkMemoryMeshMaterial>>::clear();



template void hkArray<hkRefPtr<hkMemoryMeshMaterial>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::copy(hkbCharacterStringData::FileNameMeshNamePair *, hkbCharacterStringData::FileNameMeshNamePair const *, int);
template hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair> & hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair> const &, hkTrait::TraitBool<0>);





template int hkArrayBase<hkRefPtr<hkMemoryMeshMaterial>>::getCapacity() const;

template int hkArrayBase<hkaMeshBinding::Mapping>::getSize() const;

template int hkArrayBase<hkRefPtr<hkaMeshBinding>>::getSize() const;
template void hkArray<hkRefPtr<hkMemoryMeshMaterial>, hkContainerHeapAllocator>::pushBack(hkRefPtr<hkMemoryMeshMaterial> const &);


template hkaMeshBinding * hkRefPtr<hkaMeshBinding>::val() const;
