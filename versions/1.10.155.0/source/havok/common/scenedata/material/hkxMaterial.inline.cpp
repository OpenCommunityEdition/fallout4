// The inline functions and templates of headers that the original's compiler wrote out for hkxMaterial.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/material/hkxmaterial.h"

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkBool hkEnum<hkxMaterial::TextureType, int>::operator==(hkxMaterial::TextureType) const;
template hkBool hkEnum<hkxMaterial::TextureType, int>::operator!=(hkxMaterial::TextureType) const;
template hkBool hkEnum<hkxMaterial::Transparency, unsigned char>::operator!=(hkxMaterial::Transparency) const;
template hkBool hkEnum<hkxMaterial::UVMappingAlgorithm, unsigned int>::operator!=(hkxMaterial::UVMappingAlgorithm) const;
template hkxMaterial::Property const & hkArrayBase<hkxMaterial::Property>::operator[](int) const;
template hkxMaterial::TextureStage const & hkArrayBase<hkxMaterial::TextureStage>::operator[](int) const;
template hkRefPtr<hkxMaterial> const & hkArrayBase<hkRefPtr<hkxMaterial>>::operator[](int) const;
template hkxMaterial * hkRefPtr<hkxMaterial>::operator->() const;
template hkResult hkArrayBase<hkxMaterial::Property>::_reserve(hkMemoryAllocator &, int);
template hkxMaterial::TextureStage * hkArrayBase<hkxMaterial::TextureStage>::begin();
template int hkArrayBase<hkxMaterial::Property>::getSize() const;
template int hkArrayBase<hkxMaterial::TextureStage>::getSize() const;
template int hkArrayBase<hkRefPtr<hkxMaterial>>::getSize() const;
