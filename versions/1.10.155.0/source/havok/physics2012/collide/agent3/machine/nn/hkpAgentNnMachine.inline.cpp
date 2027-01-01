// The inline functions and templates of headers that the original's compiler wrote out for hkpAgentNnMachine.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpAgent3Input;
class __declspec(dllexport) hkpCdBody;
class __declspec(dllexport) hkpAgentNnTrack;
class __declspec(dllexport) hkpTransformShape;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;


template hkPadSpu<unsigned char>::hkPadSpu(unsigned char);


template hkPadSpu<hkpCdBody const *>::hkPadSpu(hkpCdBody const *);
template hkPadSpu<hkpCdBody const *>::hkPadSpu();
template void hkPadSpu<unsigned char>::operator=(unsigned char);


template void hkPadSpu<hkpCdBody const *>::operator=(hkpCdBody const *);


template struct EmitConversion<hkPadSpu<hkpCdBody const *>, hkpCdBody const *>;

template hkpCdBody const * hkPadSpu<hkpCdBody const *>::operator->() const;














