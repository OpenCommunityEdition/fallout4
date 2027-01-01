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

template hkFlags<hkClass::FlagValues, unsigned int>::hkFlags(unsigned int);
template void hkEnum<hkClassMember::Type, int>::operator=(hkClassMember::Type);
template hkEnum<hkClassMember::Type, unsigned char>::operator hkClassMember::Type() const;
