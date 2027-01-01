// The inline functions and templates of headers that the original's compiler wrote out for hkRootLevelContainer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkRefVariant;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/util/hkrootlevelcontainer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/serialize/hkcontentpredicate.h"
#include "havok/source/common/serialize/util/hkrootlevelcontainer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkArrayUtil::destruct<hkRootLevelContainer::NamedVariant>(hkRootLevelContainer::NamedVariant *, int, hkTrait::TraitBool<0>);
template hkArray<hkRootLevelContainer::NamedVariant, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRootLevelContainer::NamedVariant>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short>::hkEnum(hkContentPredicate::PredicateIdEnum);
template hkRefPtr<hkReferencedObject>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkArray<hkRootLevelContainer::NamedVariant, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkRootLevelContainer::NamedVariant>::~hkArrayBase();
template hkRootLevelContainer::NamedVariant const & hkArrayBase<hkRootLevelContainer::NamedVariant>::operator[](int) const;
template void hkArrayBase<hkRootLevelContainer::NamedVariant>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRootLevelContainer::NamedVariant>::clear();
template void hkArray<hkRootLevelContainer::NamedVariant, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkRootLevelContainer::NamedVariant>::getCapacity() const;
template struct Emit<const char * (hkRootLevelContainer::NamedVariant::*)() const, &hkRootLevelContainer::NamedVariant::getName>;
template struct Emit<void * (hkRootLevelContainer::NamedVariant::*)() const, &hkRootLevelContainer::NamedVariant::getObject>;
template int hkArrayBase<hkRootLevelContainer::NamedVariant>::getSize() const;
