// The inline functions and templates of headers that the original's compiler wrote out for hkbVdbCommandsReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbAiControlCancelPathCommand;
class __declspec(dllexport) hkbAiControlPathToCommand;
class __declspec(dllexport) hkbAuxiliaryNodeInfo;
class __declspec(dllexport) hkbBehaviorEventsInfo;
class __declspec(dllexport) hkbBehaviorGraphInternalStateInfo;
class __declspec(dllexport) hkbBehaviorInfo;
class __declspec(dllexport) hkbCameraVariablesChangedCommand;
class __declspec(dllexport) hkbCharacterAddedInfo;
class __declspec(dllexport) hkbCharacterControlCommand;
class __declspec(dllexport) hkbCharacterInfo;
class __declspec(dllexport) hkbCharacterSelectedInfo;
class __declspec(dllexport) hkbCharacterSkinInfo;
class __declspec(dllexport) hkbCharacterSteppedInfo;
class __declspec(dllexport) hkbEventRaisedInfo;
class __declspec(dllexport) hkbLinkedSymbolInfo;
class __declspec(dllexport) hkbRaiseEventCommand;
class __declspec(dllexport) hkbRebuildScriptsCommand;
class __declspec(dllexport) hkbSetBehaviorCommand;
class __declspec(dllexport) hkbSetLocalTimeOfClipGeneratorCommand;
class __declspec(dllexport) hkbSetNodePropertyCommand;
class __declspec(dllexport) hkbSetSelectedCharacterCommand;
class __declspec(dllexport) hkbSetWordVariableCommand;
class __declspec(dllexport) hkbSimulationControlCommand;
class __declspec(dllexport) hkbSimulationStateInfo;

#include <new>
#include "havok/behavior/behavior/behaviorgraph/hkbbehaviorgraphinternalstate.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbvdbcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::destruct<hkbBehaviorInfo::IdToNamePair>(hkbBehaviorInfo::IdToNamePair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkbAuxiliaryNodeInfo>>(hkRefPtr<hkbAuxiliaryNodeInfo> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkbBehaviorGraph>>(hkRefPtr<hkbBehaviorGraph> *, int, hkTrait::TraitBool<0>);
template hkArray<hkbBehaviorInfo::IdToNamePair, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbBehaviorInfo::IdToNamePair>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkbAuxiliaryNodeInfo>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hkbCharacterControlCommand::CharacterControlCommand, unsigned char>::hkEnum();
template hkEnum<hkbCharacterInfo::Event, unsigned char>::hkEnum();
template hkEnum<hkbToolNodeType::NodeType, unsigned short>::hkEnum();
template hkEnum<hkbSimulationControlCommand::SimulationControlCommand, unsigned char>::hkEnum();
template hkEnum<hkbWorldEnums::SimulationState, unsigned char>::hkEnum();
template hkEnum<hkbVariableInfo::VariableType, unsigned char>::hkEnum();
template hkRefPtr<hkbBehaviorGraphInternalState>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkArray<hkbBehaviorInfo::IdToNamePair, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbBehaviorInfo::IdToNamePair>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkbAuxiliaryNodeInfo>>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::~hkArrayBase();
template hkRefPtr<hkbAuxiliaryNodeInfo>::~hkRefPtr();
template hkRefPtr<hkbBehaviorGraphInternalState>::~hkRefPtr();
template void hkRefPtr<hkbAuxiliaryNodeInfo>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkbBehaviorInfo::IdToNamePair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkbAuxiliaryNodeInfo>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbBehaviorInfo::IdToNamePair>::clear();
template void hkArrayBase<hkRefPtr<hkbAuxiliaryNodeInfo>>::clear();
template void hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::clear();
template void hkArray<hkbBehaviorInfo::IdToNamePair, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbBehaviorInfo::IdToNamePair>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkbAuxiliaryNodeInfo>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::getCapacity() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbBehaviorInfo::IdToNamePair(a0); }
#pragma inline_depth()
