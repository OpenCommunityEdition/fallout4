// The inline functions and templates of headers that the original's compiler wrote out for hclOperatorDispatcherCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclOperator;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hclBuffer *& hkArrayBase<hclBuffer *>::operator[](int);
template struct EmitConversion<hkEnum<hclOperatorType, unsigned int>, hclOperatorType>;
