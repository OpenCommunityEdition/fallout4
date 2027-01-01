// The inline functions and templates of headers that the original's compiler wrote out for hkClass.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkCrc32StreamWriter;
class __declspec(dllexport) hkClassEnum;
class __declspec(dllexport) hkClassMember;
class __declspec(dllexport) hkTypedUnion;

#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/system/io/writer/crc/hkcrcstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktypedunion.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkCrcStreamWriter<unsigned int, 3988292384>::hkCrcStreamWriter(unsigned int);
template hkFlags<hkClass::FlagValues, unsigned int>::hkFlags(unsigned int);
template hkCrcStreamWriter<unsigned int, 3988292384>::~hkCrcStreamWriter();
template void hkEnum<hkClassMember::Type, int>::operator=(hkClassMember::Type);
template struct EmitConversion<hkEnum<hkClassMember::Type, unsigned char>, hkClassMember::Type>;
template unsigned int hkCrcStreamWriter<unsigned int, 3988292384>::calcPermute(unsigned int);
template unsigned int hkCrcStreamWriter<unsigned int, 3988292384>::getCrc() const;
template int hkCrcStreamWriter<unsigned int, 3988292384>::write(void const *, int);
