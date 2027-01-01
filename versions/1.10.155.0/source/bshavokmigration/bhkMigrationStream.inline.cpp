// The inline functions and templates of headers that the original's compiler wrote out for bhkMigrationStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace hkSerializeUtil { struct __declspec(dllexport) ErrorDetails; }
class __declspec(dllexport) hkpMoppCode;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/serialize/util/hkserializeutil.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

#ifdef BETAVERSION
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkEnum<hkSerializeUtil::ErrorDetails::ErrorID, int>::hkEnum(hkSerializeUtil::ErrorDetails::ErrorID);
template hkFixedArray<char>::hkFixedArray();
template hkLocalBuffer<char>::hkLocalBuffer(int, char const *);
template hkPadSpu<char *>::hkPadSpu();
template hkLocalBuffer<char>::~hkLocalBuffer();
template hkBool hkEnum<hkSerializeUtil::ErrorDetails::ErrorID, int>::operator!=(hkSerializeUtil::ErrorDetails::ErrorID) const;
template struct EmitConversion<hkPadSpu<char *>, char *>;
template char * hkFixedArray<char>::begin();
#endif
