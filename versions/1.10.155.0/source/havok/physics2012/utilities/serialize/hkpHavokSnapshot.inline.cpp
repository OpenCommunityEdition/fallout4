// The inline functions and templates of headers that the original's compiler wrote out for hkpHavokSnapshot.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkRootLevelContainer;
#endif

#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/resource/hkresource.h"
#include "havok/common/serialize/util/hkrootlevelcontainer.h"
#include "havok/common/serialize/util/hkserializeutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/serialize/util/hkrootlevelcontainer.h"
#include "havok/source/common/serialize/util/hkserializeutil.h"
#endif

#ifdef BETAVERSION
template hkArray<hkRootLevelContainer::NamedVariant, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkRootLevelContainer::NamedVariant>::hkArrayBase();
template hkArray<hkRootLevelContainer::NamedVariant, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkRootLevelContainer::NamedVariant>::~hkArrayBase();
template hkReferencedObject *& hkArrayBase<hkReferencedObject *>::operator[](int);
template void hkArrayBase<hkRootLevelContainer::NamedVariant>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkFlags<hkSerializeUtil::SaveOptionBits, int>::andWith(int);
template void hkArrayBase<hkRootLevelContainer::NamedVariant>::clear();
template void hkArray<hkRootLevelContainer::NamedVariant, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkFlags<hkSerializeUtil::SaveOptionBits, int>::orWith(int);
#endif
