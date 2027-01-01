// The inline functions and templates of headers that the original's compiler wrote out for BGSGamebryoSequenceGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbEvent;
class __declspec(dllexport) hkbEventBase;
class __declspec(dllexport) BGSGamebryoSequenceGenerator;
class __declspec(dllexport) BGSGamebryoSequenceTrigger;
class __declspec(dllexport) IGamebryoSequenceGeneratorHolderSingleton;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/custom/generator/gamebryosequence/bgsgamebryosequencegenerator.h"
#include "havok/source/behavior/custom/generator/gamebryosequence/igamebryosequencegeneratorholdersingleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator>::hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator>();
template hkArrayBase<BGSGamebryoSequenceTrigger>::hkArrayBase<BGSGamebryoSequenceTrigger>();
template hkEnum<BGSGamebryoSequenceGenerator::BlendModeFunction, signed char>::hkEnum(BGSGamebryoSequenceGenerator::BlendModeFunction);
template hkEnum<BGSGamebryoSequenceGenerator::BlendModeFunction, signed char>::hkEnum<BGSGamebryoSequenceGenerator::BlendModeFunction, signed char>();
template hkEnum<BGSGamebryoSequenceGenerator::UseTimeVariable, signed char>::hkEnum(BGSGamebryoSequenceGenerator::UseTimeVariable);
template hkEnum<BGSGamebryoSequenceGenerator::UseTimeVariable, signed char>::hkEnum<BGSGamebryoSequenceGenerator::UseTimeVariable, signed char>();
template hkArrayBase<BGSGamebryoSequenceTrigger>::~hkArrayBase<BGSGamebryoSequenceTrigger>();
template hkBool hkEnum<BGSGamebryoSequenceGenerator::UseTimeVariable, signed char>::operator==(BGSGamebryoSequenceGenerator::UseTimeVariable) const;
template BGSGamebryoSequenceTrigger & hkArrayBase<BGSGamebryoSequenceTrigger>::operator[](int);
template int hkArrayBase<BGSGamebryoSequenceTrigger>::getSize() const;
