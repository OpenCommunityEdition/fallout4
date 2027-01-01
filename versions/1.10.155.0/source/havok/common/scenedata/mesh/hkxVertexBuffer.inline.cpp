// The inline functions and templates of headers that the original's compiler wrote out for hkxVertexBuffer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkxVertexBuffer;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/scenedata/mesh/hkxvertexbuffer.h"
#include "havok/common/scenedata/mesh/hkxvertexdescription.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/scenedata/mesh/hkxvertexbuffer.h"
#include "havok/source/common/scenedata/mesh/hkxvertexdescription.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
template hkEnum<hkxVertexDescription::DataType, unsigned short>::hkEnum(hkxVertexDescription::DataType);
template hkEnum<hkxVertexDescription::DataUsage, unsigned short>::hkEnum(hkxVertexDescription::DataUsage);
template hkBool hkEnum<hkxVertexDescription::DataType, unsigned short>::operator==(hkxVertexDescription::DataType) const;
template hkxVertexDescription::ElementDecl const & hkArrayBase<hkxVertexDescription::ElementDecl>::operator[](int) const;
template struct EmitConversion<hkEnum<hkxVertexDescription::DataType, unsigned short>, hkxVertexDescription::DataType>;
template struct EmitConversion<hkEnum<hkxVertexDescription::DataUsage, unsigned short>, hkxVertexDescription::DataUsage>;
template unsigned short * hkArrayBase<unsigned short>::_expandBy(hkMemoryAllocator &, int);
template unsigned short * hkArray<unsigned short, hkContainerHeapAllocator>::expandBy(int);
