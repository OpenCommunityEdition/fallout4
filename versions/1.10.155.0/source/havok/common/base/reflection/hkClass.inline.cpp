// The inline functions and templates of headers that the original's compiler wrote out for hkClass.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkCrc32StreamWriter;
class __declspec(dllexport) hkClassMember;

#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/system/io/writer/crc/hkcrcstreamwriter.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkFlags<hkClass::FlagValues, unsigned int>::hkFlags(unsigned int);
template void hkEnum<hkClassMember::Type, int>::operator=(hkClassMember::Type);
