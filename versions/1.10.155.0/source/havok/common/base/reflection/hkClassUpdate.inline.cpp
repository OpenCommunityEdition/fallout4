// The inline functions and templates of headers that the original's compiler wrote out for hkClassUpdate.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkClassMember;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template int hkPointerMap<hkClass const *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template void hkEnum<hkClassMember::Type, unsigned char>::operator=(hkClassMember::Type);
template void hkFlags<hkClassMember::FlagValues, unsigned short>::andWith(unsigned short);
template struct Emit<hkFlags<hkClassMember::FlagValues, unsigned short> & (hkClassMember::*)(), &hkClassMember::getFlags>;
template int hkPointerMap<hkClass const *, int, hkContainerHeapAllocator>::getWithDefault(hkClass const *, int) const;
template void hkFlags<hkClassMember::FlagValues, unsigned short>::orWith(unsigned short);
