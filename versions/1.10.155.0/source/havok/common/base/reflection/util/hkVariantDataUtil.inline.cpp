// The inline functions and templates of headers that the original's compiler wrote out for hkVariantDataUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkStringPtr;
class __declspec(dllexport) hkTypeInfo;

#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/hkbasetypes.h"

template unsigned char * hkAddByteOffset<unsigned char>(unsigned char *, __int64);
template unsigned short * hkAddByteOffset<unsigned short>(unsigned short *, __int64);
template unsigned int * hkAddByteOffset<unsigned int>(unsigned int *, __int64);
template hkIntVector * hkAddByteOffset<hkIntVector>(hkIntVector *, __int64);
template unsigned __int64 * hkAddByteOffset<unsigned __int64>(unsigned __int64 *, __int64);
template unsigned char const * hkAddByteOffsetConst<unsigned char>(unsigned char const *, __int64);
template unsigned short const * hkAddByteOffsetConst<unsigned short>(unsigned short const *, __int64);
template hkIntVector const * hkAddByteOffsetConst<hkIntVector>(hkIntVector const *, __int64);
template unsigned __int64 const * hkAddByteOffsetConst<unsigned __int64>(unsigned __int64 const *, __int64);
