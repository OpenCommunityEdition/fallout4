// The inline functions and templates of headers that the original's compiler wrote out for hkMemoryMeshTexture.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMeshTexture;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/hkmeshtexture.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::constructWithArray<unsigned char>(unsigned char *, int, unsigned char const *, hkTrait::TraitBool<1>);
template hkEnum<hkMeshTexture::FilterMode, signed char>::hkEnum(hkMeshTexture::FilterMode);
template hkEnum<hkMeshTexture::Format, signed char>::hkEnum(hkMeshTexture::Format);
template hkEnum<hkMeshTexture::TextureUsageType, signed char>::hkEnum(hkMeshTexture::TextureUsageType);
template void hkEnum<hkMeshTexture::FilterMode, signed char>::operator=(hkMeshTexture::FilterMode);
template void hkEnum<hkMeshTexture::Format, signed char>::operator=(hkMeshTexture::Format);
template void hkEnum<hkMeshTexture::TextureUsageType, signed char>::operator=(hkMeshTexture::TextureUsageType);
template hkBool hkEnum<hkMeshTexture::FilterMode, signed char>::operator!=(hkMeshTexture::FilterMode) const;
template hkBool hkEnum<hkMeshTexture::Format, signed char>::operator!=(hkMeshTexture::Format) const;
template hkBool hkEnum<hkMeshTexture::TextureUsageType, signed char>::operator!=(hkMeshTexture::TextureUsageType) const;
template struct EmitConversion<hkEnum<hkMeshTexture::FilterMode, signed char>, hkMeshTexture::FilterMode>;
template struct EmitConversion<hkEnum<hkMeshTexture::Format, signed char>, hkMeshTexture::Format>;
template struct EmitConversion<hkEnum<hkMeshTexture::TextureUsageType, signed char>, hkMeshTexture::TextureUsageType>;
template void hkArrayBase<unsigned char>::_append(hkMemoryAllocator &, unsigned char const *, int);
template void hkArrayBase<unsigned char>::_setData(unsigned char *, int, int, hkTrait::TraitBool<1>);
template void hkArray<unsigned char, hkContainerHeapAllocator>::append(unsigned char const *, int);
template void hkArrayBase<unsigned char>::setDataUserFree(unsigned char *, int, int);
