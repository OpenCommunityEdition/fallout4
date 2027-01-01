// The inline functions and templates of headers that the original's compiler wrote out for BSiStateManagerModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSIStateManagerModifier;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/custom/modifier/bsistatemanager/bsistatemanagermodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkArrayUtil::constructWithArray<BSIStateManagerModifier::BSiStateData>(BSIStateManagerModifier::BSiStateData *, int, BSIStateManagerModifier::BSiStateData const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<BSIStateManagerModifier::BSiStateData>(BSIStateManagerModifier::BSiStateData *, int, hkTrait::TraitBool<0>);
template hkArray<BSIStateManagerModifier::BSiStateData, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<BSIStateManagerModifier::BSiStateData, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<BSIStateManagerModifier::BSiStateData>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<BSIStateManagerModifier::BSiStateData>::hkArrayBase();
template hkArray<BSIStateManagerModifier::BSiStateData, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<BSIStateManagerModifier::BSiStateData>::~hkArrayBase();
template hkArray<BSIStateManagerModifier::BSiStateData, hkContainerHeapAllocator> & hkArray<BSIStateManagerModifier::BSiStateData, hkContainerHeapAllocator>::operator=(hkArray<BSIStateManagerModifier::BSiStateData, hkContainerHeapAllocator> const &);
template BSIStateManagerModifier::BSiStateData & hkArrayBase<BSIStateManagerModifier::BSiStateData>::operator[](int);
template BSIStateManagerModifier::BSiStateData const & hkArrayBase<BSIStateManagerModifier::BSiStateData>::operator[](int) const;
template struct Emit<void (BSIStateManagerModifier::BSIStateManagerStateListener::*)(BSIStateManagerModifier &), &BSIStateManagerModifier::BSIStateManagerStateListener::SetStateManager>;
template void hkArrayBase<BSIStateManagerModifier::BSiStateData>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<BSIStateManagerModifier::BSiStateData>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<BSIStateManagerModifier::BSiStateData>::clear();
template void hkArray<BSIStateManagerModifier::BSiStateData, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<BSIStateManagerModifier::BSiStateData>::copy(BSIStateManagerModifier::BSiStateData *, BSIStateManagerModifier::BSiStateData const *, int);
template hkArrayBase<BSIStateManagerModifier::BSiStateData> & hkArrayBase<BSIStateManagerModifier::BSiStateData>::copyFromArray(hkMemoryAllocator &, hkArrayBase<BSIStateManagerModifier::BSiStateData> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<BSIStateManagerModifier::BSiStateData>::getCapacity() const;
template int hkArrayBase<BSIStateManagerModifier::BSiStateData>::getSize() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSIStateManagerModifier::BSIStateManagerStateListener(); }
#pragma inline_depth()
