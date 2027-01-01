// The inline functions and templates of headers that the original's compiler wrote out for hkClassMember.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkEnum<hkClassMember::Type, unsigned char>::hkEnum(hkClassMember::Type);
template bool hkFlags<hkClassMember::FlagValues, unsigned short>::allAreSet(unsigned short) const;
template unsigned int hkFlags<hkClassMember::FlagValues, unsigned short>::anyIsSet(unsigned short) const;
