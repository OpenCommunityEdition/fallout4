// The inline functions and templates of headers that the original's compiler wrote out for hclInputConvertOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkVector4f;

#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/operator/convert/hclruntimeconversioninfo.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template struct EmitConversion<hkEnum<hclRuntimeConversionInfo::VectorConversion, unsigned char>, hclRuntimeConversionInfo::VectorConversion>;
