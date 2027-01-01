// The inline functions and templates of headers that the original's compiler wrote out for hkxMaterial.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/scenedata/material/hkxmaterial.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/material/hkxmaterial.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkArrayUtil::construct<hkxMaterial::Property>(hkxMaterial::Property *, int, hkTrait::TraitBool<0>);
template hkBool hkEnum<hkxMaterial::TextureType, int>::operator==(hkxMaterial::TextureType) const;
template hkBool hkEnum<hkxMaterial::TextureType, int>::operator!=(hkxMaterial::TextureType) const;
template hkBool hkEnum<hkxMaterial::Transparency, unsigned char>::operator!=(hkxMaterial::Transparency) const;
template hkBool hkEnum<hkxMaterial::UVMappingAlgorithm, unsigned int>::operator!=(hkxMaterial::UVMappingAlgorithm) const;
template hkxMaterial::Property const & hkArrayBase<hkxMaterial::Property>::operator[](int) const;
template hkxMaterial::TextureStage const & hkArrayBase<hkxMaterial::TextureStage>::operator[](int) const;
template hkRefPtr<hkxMaterial> const & hkArrayBase<hkRefPtr<hkxMaterial>>::operator[](int) const;
template struct EmitConversion<hkEnum<hkxMaterial::TextureType, int>, hkxMaterial::TextureType>;
template struct EmitConversion<hkEnum<hkxMaterial::Transparency, unsigned char>, hkxMaterial::Transparency>;
template struct EmitConversion<hkEnum<hkxMaterial::UVMappingAlgorithm, unsigned int>, hkxMaterial::UVMappingAlgorithm>;
template hkxMaterial * hkRefPtr<hkxMaterial>::operator->() const;
template hkxMaterial::Property * hkArrayBase<hkxMaterial::Property>::_expandBy(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkxMaterial::Property>::_reserve(hkMemoryAllocator &, int);
template hkxMaterial::TextureStage * hkArrayBase<hkxMaterial::TextureStage>::begin();
template hkxMaterial::Property * hkArray<hkxMaterial::Property, hkContainerHeapAllocator>::expandBy(int);
template int hkArrayBase<hkxMaterial::Property>::getSize() const;
template int hkArrayBase<hkxMaterial::TextureStage>::getSize() const;
template int hkArrayBase<hkRefPtr<hkxMaterial>>::getSize() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkxMaterial::Property(); }
#pragma inline_depth()
