// The inline functions and templates of headers that the original's compiler wrote out for hkClassMember.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template hkEnum<hkClassMember::Type, unsigned char>::hkEnum(hkClassMember::Type);
template bool hkFlags<hkClassMember::FlagValues, unsigned short>::allAreSet(unsigned short) const;
template unsigned int hkFlags<hkClassMember::FlagValues, unsigned short>::anyIsSet(unsigned short) const;
template struct Emit<const hkFlags<hkClassMember::FlagValues, unsigned short> & (hkClassMember::*)() const, &hkClassMember::getFlags>;
