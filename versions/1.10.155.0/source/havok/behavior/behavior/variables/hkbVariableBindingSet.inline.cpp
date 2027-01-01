// The inline functions and templates of headers that the original's compiler wrote out for hkbVariableBindingSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbVariableBindingSet;
class __declspec(dllexport) hkbBehaviorGraph;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#ifdef BETAVERSION
#include "havok/common/base/reflection/hkclassmember.h"
#endif

template void hkArrayUtil::constructWithCopy<hkbVariableBindingSet::Binding>(hkbVariableBindingSet::Binding *, int, hkbVariableBindingSet::Binding const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbVariableBindingSet::Binding>(hkbVariableBindingSet::Binding *, int, hkTrait::TraitBool<0>);
template hkbVariableBindingSet::Binding const * hkAddByteOffsetConst<hkbVariableBindingSet::Binding>(hkbVariableBindingSet::Binding const *, __int64);
template void hkMemUtil::memCpyOneAligned<40, 8>(void *, void const *);
template hkEnum<hkbVariableBindingSet::Binding::BindingType, signed char>::hkEnum(hkbVariableBindingSet::Binding::BindingType);
template hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags, signed char>::hkFlags(signed char);
template hkArray<hkbVariableBindingSet::Binding, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbVariableBindingSet::Binding>::~hkArrayBase();
template hkbVariableBindingSet::Binding const & hkArrayBase<hkbVariableBindingSet::Binding>::operator[](int) const;
template void hkArrayBase<hkbVariableBindingSet::Binding>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbVariableBindingSet::Binding>::_pushBack(hkMemoryAllocator &, hkbVariableBindingSet::Binding const &);
template void hkArrayBase<hkbVariableBindingSet::Binding>::clear();
template void hkArray<hkbVariableBindingSet::Binding, hkContainerHeapAllocator>::clearAndDeallocate();
template short hkFlags<hkbRoleAttribute::RoleFlags, short>::get() const;
template int hkArrayBase<hkbVariableBindingSet::Binding>::getCapacity() const;
template void hkArray<hkbVariableBindingSet::Binding, hkContainerHeapAllocator>::pushBack(hkbVariableBindingSet::Binding const &);
template void hkArrayBase<hkbVariableBindingSet::Binding>::removeAt(int);

#ifdef BETAVERSION
template void hkEnum<hkClassMember::Type, unsigned char>::operator=(hkClassMember::Type);
#endif
