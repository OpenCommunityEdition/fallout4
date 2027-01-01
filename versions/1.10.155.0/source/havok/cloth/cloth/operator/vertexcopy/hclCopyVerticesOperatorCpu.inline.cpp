// The inline functions and templates of headers that the original's compiler wrote out for hclCopyVerticesOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkPadSpu<unsigned char *>::hkPadSpu();
template hkPadSpu<unsigned char const *>::hkPadSpu();
template void hkPadSpu<unsigned char *>::operator=(unsigned char *);
template void hkPadSpu<unsigned char const *>::operator=(unsigned char const *);
template struct EmitConversion<hkPadSpu<unsigned char *>, unsigned char *>;
template struct EmitConversion<hkPadSpu<unsigned char const *>, unsigned char const *>;
