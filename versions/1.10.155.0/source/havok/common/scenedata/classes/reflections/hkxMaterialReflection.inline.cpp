// The inline functions and templates of headers that the original's compiler wrote out for hkxMaterialReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkxMaterial;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/scenedata/material/hkxmaterial.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/material/hkxmaterial.h"

template void hkArrayUtil::destruct<hkxMaterial::Property>(hkxMaterial::Property *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkxMaterial::TextureStage>(hkxMaterial::TextureStage *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkxMaterial>>(hkRefPtr<hkxMaterial> *, int, hkTrait::TraitBool<0>);
template hkArray<hkxMaterial::Property, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkxMaterial::TextureStage, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkxMaterial>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkxMaterial::Property>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkxMaterial::TextureStage>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkxMaterial>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hkxMaterial::TextureType, int>::hkEnum();
template hkEnum<hkxMaterial::Transparency, unsigned char>::hkEnum();
template hkEnum<hkxMaterial::UVMappingAlgorithm, unsigned int>::hkEnum();
template hkArray<hkxMaterial::Property, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkxMaterial::TextureStage, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkxMaterial>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkxMaterial::Property>::~hkArrayBase();
template hkArrayBase<hkxMaterial::TextureStage>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkxMaterial>>::~hkArrayBase();
template void hkRefPtr<hkxMaterial>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkxMaterial::Property>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkxMaterial::TextureStage>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkxMaterial>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkxMaterial::Property>::clear();
template void hkArrayBase<hkxMaterial::TextureStage>::clear();
template void hkArrayBase<hkRefPtr<hkxMaterial>>::clear();
template void hkArray<hkxMaterial::Property, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkxMaterial::TextureStage, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkxMaterial>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkxMaterial::Property>::getCapacity() const;
template int hkArrayBase<hkxMaterial::TextureStage>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkxMaterial>>::getCapacity() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkxMaterial::Property(a0); }
void EmitCall2(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkxMaterial::TextureStage(a0); }
#pragma inline_depth()
