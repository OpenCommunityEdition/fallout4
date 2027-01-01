// The inline functions and templates of headers that the original's compiler wrote out for BSBoneSwitchGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSBoneSwitchGenerator;
class __declspec(dllexport) BSBoneSwitchGeneratorBoneData;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/custom/generator/bsboneswitch/bsboneswitchgenerator.h"
#include "havok/source/behavior/custom/generator/bsboneswitch/bsboneswitchgeneratorbonedata.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<bool>(bool *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<BSBoneSwitchGeneratorBoneData *>(BSBoneSwitchGeneratorBoneData **, int, BSBoneSwitchGeneratorBoneData *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<BSBoneSwitchGeneratorBoneData *>(BSBoneSwitchGeneratorBoneData **, int, hkTrait::TraitBool<1>);
template hkArray<BSBoneSwitchGeneratorBoneData *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<BSBoneSwitchGeneratorBoneData *, hkContainerHeapAllocator>::hkArray<BSBoneSwitchGeneratorBoneData *, hkContainerHeapAllocator>();
template hkArrayBase<BSBoneSwitchGeneratorBoneData *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<BSBoneSwitchGeneratorBoneData *>::hkArrayBase<BSBoneSwitchGeneratorBoneData *>();
template hkArray<BSBoneSwitchGeneratorBoneData *, hkContainerHeapAllocator>::~hkArray<BSBoneSwitchGeneratorBoneData *, hkContainerHeapAllocator>();
template hkArrayBase<BSBoneSwitchGeneratorBoneData *>::~hkArrayBase<BSBoneSwitchGeneratorBoneData *>();
template BSBoneSwitchGeneratorBoneData *const & hkArrayBase<BSBoneSwitchGeneratorBoneData *>::operator[](int) const;
template void hkArrayBase<BSBoneSwitchGeneratorBoneData *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<BSBoneSwitchGeneratorBoneData *>::_pushBack(hkMemoryAllocator &, BSBoneSwitchGeneratorBoneData *const &);
template hkResult hkArrayBase<BSBoneSwitchGeneratorBoneData *>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<bool>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<BSBoneSwitchGeneratorBoneData *>::clear();
template void hkArray<BSBoneSwitchGeneratorBoneData *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<BSBoneSwitchGeneratorBoneData *>::getCapacity() const;
template void hkArray<BSBoneSwitchGeneratorBoneData *, hkContainerHeapAllocator>::pushBack(BSBoneSwitchGeneratorBoneData *const &);
template hkResult hkArray<BSBoneSwitchGeneratorBoneData *, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArray<bool, hkContainerHeapAllocator>::setSize(int);
