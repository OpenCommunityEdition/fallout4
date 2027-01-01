// The inline functions and templates of headers that the original's compiler wrote out for hkbCustomTestGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbCustomTestGeneratorHiddenTypes;
struct __declspec(dllexport) hkbCustomTestGeneratorNestedTypesBase;
struct __declspec(dllexport) hkbCustomTestGeneratorSimpleTypes;
class __declspec(dllexport) hkbCustomTestGenerator;
struct __declspec(dllexport) hkbCustomTestGeneratorAnnotatedTypes;
struct __declspec(dllexport) hkbCustomTestGeneratorBoneTypes;
struct __declspec(dllexport) hkbCustomTestGeneratorComplexTypes;
struct __declspec(dllexport) hkbCustomTestGeneratorNestedTypes;

#include "havok/behavior/behavior/utils/hkbcustomidselector.h"
#include "havok/behavior/utilities/generator/customtest/hkbcustomtestgenerator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkbBindable ** hkMemoryAllocator::_bufAlloc<hkbBindable *>(int &);
template hkbCustomIdSelector ** hkMemoryAllocator::_bufAlloc<hkbCustomIdSelector *>(int &);
template bool * hkMemoryAllocator::_bufAlloc<bool>(int &);
template void hkMemoryAllocator::_bufFree<signed char>(void *, int);
template void hkMemoryAllocator::_bufFree<hkbBindable *>(void *, int);
template void hkMemoryAllocator::_bufFree<hkbCustomIdSelector *>(void *, int);
template void hkMemoryAllocator::_bufFree<hkBool>(void *, int);
template void hkMemoryAllocator::_bufFree<bool>(void *, int);
template void hkArrayUtil::constructWithArray<hkbCustomTestGeneratorNestedTypesBase>(hkbCustomTestGeneratorNestedTypesBase *, int, hkbCustomTestGeneratorNestedTypesBase const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkRefPtr<hkbCustomIdSelector>>(hkRefPtr<hkbCustomIdSelector> *, int, hkRefPtr<hkbCustomIdSelector> const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkRefPtr<hkbModifier>>(hkRefPtr<hkbModifier> *, int, hkRefPtr<hkbModifier> const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbCustomIdSelector *>(hkbCustomIdSelector **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbCustomTestGeneratorNestedTypesBase>(hkbCustomTestGeneratorNestedTypesBase *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkbCustomIdSelector>>(hkRefPtr<hkbCustomIdSelector> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkbModifier>>(hkRefPtr<hkbModifier> *, int, hkTrait::TraitBool<0>);
template hkArray<signed char, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator>::hkArray();
template hkArray<char const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbCustomTestGeneratorNestedTypesBase, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbCustomTestGeneratorNestedTypesBase, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::hkArray();
template hkArray<bool, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<signed char>::hkArrayBase();
template hkArrayBase<hkbCustomIdSelector *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbCustomIdSelector *>::hkArrayBase();
template hkArrayBase<char const *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkbModifier>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkbModifier>>::hkArrayBase();
template hkArrayBase<bool>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, signed char>::hkEnum(hkbCustomTestGeneratorComplexTypes::CustomEnum);
template hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, signed char>::hkEnum();
template hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, unsigned char>::hkEnum(hkbCustomTestGeneratorComplexTypes::CustomEnum);
template hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, unsigned char>::hkEnum();
template hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, short>::hkEnum(hkbCustomTestGeneratorComplexTypes::CustomEnum);
template hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, short>::hkEnum();
template hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, unsigned short>::hkEnum(hkbCustomTestGeneratorComplexTypes::CustomEnum);
template hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, unsigned short>::hkEnum();
template hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, int>::hkEnum(hkbCustomTestGeneratorComplexTypes::CustomEnum);
template hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, int>::hkEnum();
template hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, unsigned int>::hkEnum(hkbCustomTestGeneratorComplexTypes::CustomEnum);
template hkEnum<hkbCustomTestGeneratorComplexTypes::CustomEnum, unsigned int>::hkEnum();
template hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, signed char>::hkFlags(signed char);
template hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, signed char>::hkFlags();
template hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, unsigned char>::hkFlags(unsigned char);
template hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, unsigned char>::hkFlags();
template hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, short>::hkFlags(short);
template hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, short>::hkFlags();
template hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, unsigned short>::hkFlags(unsigned short);
template hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, unsigned short>::hkFlags();
template hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, int>::hkFlags(int);
template hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, int>::hkFlags();
template hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, unsigned int>::hkFlags(unsigned int);
template hkFlags<hkbCustomTestGeneratorComplexTypes::CustomFlag, unsigned int>::hkFlags();
template hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbCustomTestGeneratorNestedTypesBase, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbCustomIdSelector *>::~hkArrayBase();
template hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkbModifier>>::~hkArrayBase();
template void hkRefPtr<hkbCustomIdSelector>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkbModifier>::operator delete(void *, unsigned __int64);
template hkArray<signed char, hkContainerHeapAllocator> & hkArray<signed char, hkContainerHeapAllocator>::operator=(hkArray<signed char, hkContainerHeapAllocator> const &);
template hkArray<hkbBindable *, hkContainerHeapAllocator> & hkArray<hkbBindable *, hkContainerHeapAllocator>::operator=(hkArray<hkbBindable *, hkContainerHeapAllocator> const &);
template hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator> & hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator>::operator=(hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator> const &);
template hkArray<hkbCustomTestGeneratorNestedTypesBase, hkContainerHeapAllocator> & hkArray<hkbCustomTestGeneratorNestedTypesBase, hkContainerHeapAllocator>::operator=(hkArray<hkbCustomTestGeneratorNestedTypesBase, hkContainerHeapAllocator> const &);
template hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator> & hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>::operator=(hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator> const &);
template hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator> & hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::operator=(hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator> const &);
template hkArray<hkBool, hkContainerHeapAllocator> & hkArray<hkBool, hkContainerHeapAllocator>::operator=(hkArray<hkBool, hkContainerHeapAllocator> const &);
template hkArray<bool, hkContainerHeapAllocator> & hkArray<bool, hkContainerHeapAllocator>::operator=(hkArray<bool, hkContainerHeapAllocator> const &);
template void hkRefPtr<hkbModifier>::operator=(hkRefPtr<hkbModifier> const &);
template void hkRefPtr<hkbVariableBindingSet>::operator=(hkRefPtr<hkbVariableBindingSet> const &);
template void hkArrayBase<hkbCustomIdSelector *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkbModifier>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkRefPtr<hkbModifier>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbCustomIdSelector *>::clear();
template void hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::clear();
template void hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::clear();
template void hkArrayBase<hkRefPtr<hkbModifier>>::clear();
template void hkArray<hkbCustomIdSelector *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbCustomTestGeneratorNestedTypesBase, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<signed char>::copy(signed char *, signed char const *, int);
template void hkArrayBase<hkbBindable *>::copy(hkbBindable **, hkbBindable *const *, int);
template void hkArrayBase<hkbCustomIdSelector *>::copy(hkbCustomIdSelector **, hkbCustomIdSelector *const *, int);
template void hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::copy(hkbCustomTestGeneratorNestedTypesBase *, hkbCustomTestGeneratorNestedTypesBase const *, int);
template void hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::copy(hkRefPtr<hkbCustomIdSelector> *, hkRefPtr<hkbCustomIdSelector> const *, int);
template void hkArrayBase<hkRefPtr<hkbModifier>>::copy(hkRefPtr<hkbModifier> *, hkRefPtr<hkbModifier> const *, int);
template void hkArrayBase<hkBool>::copy(hkBool *, hkBool const *, int);
template void hkArrayBase<bool>::copy(bool *, bool const *, int);
template hkArrayBase<signed char> & hkArrayBase<signed char>::copyFromArray(hkMemoryAllocator &, hkArrayBase<signed char> const &, hkTrait::TraitBool<1>);
template hkArrayBase<hkbBindable *> & hkArrayBase<hkbBindable *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbBindable *> const &, hkTrait::TraitBool<1>);
template hkArrayBase<hkbCustomIdSelector *> & hkArrayBase<hkbCustomIdSelector *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbCustomIdSelector *> const &, hkTrait::TraitBool<1>);
template hkArrayBase<hkbCustomTestGeneratorNestedTypesBase> & hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbCustomTestGeneratorNestedTypesBase> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hkRefPtr<hkbCustomIdSelector>> & hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkRefPtr<hkbCustomIdSelector>> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hkRefPtr<hkbModifier>> & hkArrayBase<hkRefPtr<hkbModifier>>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkRefPtr<hkbModifier>> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hkBool> & hkArrayBase<hkBool>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkBool> const &, hkTrait::TraitBool<1>);
template hkArrayBase<bool> & hkArrayBase<bool>::copyFromArray(hkMemoryAllocator &, hkArrayBase<bool> const &, hkTrait::TraitBool<1>);
template int hkArrayBase<hkbCustomIdSelector *>::getCapacity() const;
template int hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkbModifier>>::getCapacity() const;
template int hkArrayBase<signed char>::getSize() const;
template int hkArrayBase<hkbCustomIdSelector *>::getSize() const;
template int hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::getSize() const;
template int hkArrayBase<hkRefPtr<hkbCustomIdSelector>>::getSize() const;
template int hkArrayBase<hkRefPtr<hkbModifier>>::getSize() const;
template int hkArrayBase<hkBool>::getSize() const;
template int hkArrayBase<bool>::getSize() const;
