// The inline functions and templates of headers that the original's compiler wrote out for hkpHavokSnapshot.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/serialize/util/hkrootlevelcontainer.h"
#include "havok/source/common/serialize/util/hkserializeutil.h"
#endif

#ifdef BETAVERSION
template hkArray<hkRootLevelContainer::NamedVariant, hkContainerHeapAllocator>::hkArray<hkRootLevelContainer::NamedVariant, hkContainerHeapAllocator>();
template hkArrayBase<hkRootLevelContainer::NamedVariant>::hkArrayBase<hkRootLevelContainer::NamedVariant>();
template hkArray<hkRootLevelContainer::NamedVariant, hkContainerHeapAllocator>::~hkArray<hkRootLevelContainer::NamedVariant, hkContainerHeapAllocator>();
template hkArrayBase<hkRootLevelContainer::NamedVariant>::~hkArrayBase<hkRootLevelContainer::NamedVariant>();
template hkReferencedObject *& hkArrayBase<hkReferencedObject *>::operator[](int);
template void hkArrayBase<hkRootLevelContainer::NamedVariant>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkFlags<hkSerializeUtil::SaveOptionBits, int>::andWith(int);
template void hkArrayBase<hkRootLevelContainer::NamedVariant>::clear();
template void hkArray<hkRootLevelContainer::NamedVariant, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkFlags<hkSerializeUtil::SaveOptionBits, int>::orWith(int);
#endif
