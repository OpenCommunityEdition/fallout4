// The inline functions and templates of headers that the original's compiler wrote out for hclBufferDefinition.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hclBufferUsage;

#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/hclbufferlayout.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

unsigned int (*phkMath_max2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::max2<unsigned int, unsigned int>;
template struct EmitConversion<hkEnum<hclBufferLayout::TriangleFormat, unsigned char>, hclBufferLayout::TriangleFormat>;
