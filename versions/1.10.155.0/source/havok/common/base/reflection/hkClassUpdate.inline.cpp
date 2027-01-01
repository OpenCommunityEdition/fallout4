// The inline functions and templates of headers that the original's compiler wrote out for hkClassUpdate.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template int hkPointerMap<hkClass const *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template void hkEnum<hkClassMember::Type, unsigned char>::operator=(hkClassMember::Type);
template void hkFlags<hkClassMember::FlagValues, unsigned short>::andWith(unsigned short);
template int hkPointerMap<hkClass const *, int, hkContainerHeapAllocator>::getWithDefault(hkClass const *, int) const;
template void hkFlags<hkClassMember::FlagValues, unsigned short>::orWith(unsigned short);
