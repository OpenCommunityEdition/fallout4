// The inline functions and templates of headers that the original's compiler wrote out for bhkMigrationStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace hkSerializeUtil { struct __declspec(dllexport) ErrorDetails; }
#endif

#ifdef BETAVERSION
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/serialize/util/hkserializeutil.h"
#endif

#ifdef BETAVERSION
template hkEnum<hkSerializeUtil::ErrorDetails::ErrorID, int>::hkEnum(hkSerializeUtil::ErrorDetails::ErrorID);
template hkFixedArray<char>::hkFixedArray();
template hkLocalBuffer<char>::hkLocalBuffer(int, char const *);
template hkPadSpu<char *>::hkPadSpu();
template hkLocalBuffer<char>::~hkLocalBuffer();
template hkBool hkEnum<hkSerializeUtil::ErrorDetails::ErrorID, int>::operator!=(hkSerializeUtil::ErrorDetails::ErrorID) const;
template hkPadSpu<char *>::operator char *() const;
template char * hkFixedArray<char>::begin();
#endif
