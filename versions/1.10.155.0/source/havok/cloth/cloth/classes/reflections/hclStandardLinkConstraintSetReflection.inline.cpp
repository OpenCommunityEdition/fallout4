// The inline functions and templates of headers that the original's compiler wrote out for hclStandardLinkConstraintSetReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclStandardLinkConstraintSet;
#ifdef BETAVERSION
class __declspec(dllexport) hclConstraintSet;
#endif

#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#ifdef BETAVERSION
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

template void hkArrayUtil::destruct<hclStandardLinkConstraintSet::Link>(hclStandardLinkConstraintSet::Link *, int, hkTrait::TraitBool<0>);
template hkArray<hclStandardLinkConstraintSet::Link, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclStandardLinkConstraintSet::Link>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclStandardLinkConstraintSet::Link, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclStandardLinkConstraintSet::Link>::~hkArrayBase();
template void hkArrayBase<hclStandardLinkConstraintSet::Link>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclStandardLinkConstraintSet::Link>::clear();
template void hkArray<hclStandardLinkConstraintSet::Link, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclStandardLinkConstraintSet::Link>::getCapacity() const;

#ifdef BETAVERSION
template hkEnum<hclConstraintSetType, unsigned int>::hkEnum();
template void hkEnum<hclConstraintSetType, unsigned int>::operator=(hclConstraintSetType);
#endif
