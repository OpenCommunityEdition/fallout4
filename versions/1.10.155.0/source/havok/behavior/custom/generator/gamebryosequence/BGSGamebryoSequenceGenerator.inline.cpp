// The inline functions and templates of headers that the original's compiler wrote out for BGSGamebryoSequenceGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbEvent;
class __declspec(dllexport) hkbEventBase;
class __declspec(dllexport) BGSGamebryoSequenceGenerator;
class __declspec(dllexport) BGSGamebryoSequenceTrigger;
class __declspec(dllexport) IGamebryoSequenceGeneratorHolderSingleton;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/custom/generator/gamebryosequence/bgsgamebryosequencegenerator.h"
#include "havok/source/behavior/custom/generator/gamebryosequence/igamebryosequencegeneratorholdersingleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::destruct<BGSGamebryoSequenceTrigger>(BGSGamebryoSequenceTrigger *, int, hkTrait::TraitBool<0>);
template hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<BGSGamebryoSequenceTrigger>::hkArrayBase();
template hkEnum<BGSGamebryoSequenceGenerator::BlendModeFunction, signed char>::hkEnum(BGSGamebryoSequenceGenerator::BlendModeFunction);
template hkEnum<BGSGamebryoSequenceGenerator::BlendModeFunction, signed char>::hkEnum();
template hkEnum<BGSGamebryoSequenceGenerator::UseTimeVariable, signed char>::hkEnum(BGSGamebryoSequenceGenerator::UseTimeVariable);
template hkEnum<BGSGamebryoSequenceGenerator::UseTimeVariable, signed char>::hkEnum();
template hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<BGSGamebryoSequenceTrigger>::~hkArrayBase();
template hkBool hkEnum<BGSGamebryoSequenceGenerator::UseTimeVariable, signed char>::operator==(BGSGamebryoSequenceGenerator::UseTimeVariable) const;
template BGSGamebryoSequenceTrigger & hkArrayBase<BGSGamebryoSequenceTrigger>::operator[](int);
template struct EmitConversion<hkEnum<BGSGamebryoSequenceGenerator::BlendModeFunction, signed char>, BGSGamebryoSequenceGenerator::BlendModeFunction>;
template void hkArrayBase<BGSGamebryoSequenceTrigger>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<BGSGamebryoSequenceTrigger>::clear();
template void hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<BGSGamebryoSequenceTrigger>::getSize() const;
