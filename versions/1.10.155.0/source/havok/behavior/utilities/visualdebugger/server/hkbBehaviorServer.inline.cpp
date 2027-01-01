// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorServer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBehaviorEventsInfo;
class __declspec(dllexport) hkbBehaviorGraphInternalState;
class __declspec(dllexport) hkbBehaviorGraphInternalStateInfo;
class __declspec(dllexport) hkbBehaviorInfo;
class __declspec(dllexport) hkbCharacterAddedInfo;
class __declspec(dllexport) hkbCharacterInfo;
class __declspec(dllexport) hkbCharacterSelectedInfo;
class __declspec(dllexport) hkbCharacterSteppedInfo;
class __declspec(dllexport) hkbEventRaisedInfo;
class __declspec(dllexport) hkbLinkedSymbolInfo;
class __declspec(dllexport) hkbSimulationStateInfo;
class __declspec(dllexport) hkbAuxiliaryNodeInfo;
class __declspec(dllexport) hkbBehaviorServer;
class __declspec(dllexport) hkbActiveSelfTransitions;
class __declspec(dllexport) hkbWorld;
class __declspec(dllexport) hkaPredictiveCompressedAnimation;
class __declspec(dllexport) hkbEvent;

#include "havok/animation/animation/animation/predictivecompressed/hkapredictivecompressedanimation.h"
#include "havok/behavior/behavior/behaviorgraph/hkbbehaviorgraphinternalstate.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "havok/source/behavior/behavior/project/hkbprojectstringdata.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbvdbcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

bool (*phkMath_clamp_bool_bool_bool)(bool, bool, bool) = &hkMath::clamp<bool, bool, bool>;
signed char (*phkMath_clamp_signed_char_signed_char_signed_char)(signed char, signed char, signed char) = &hkMath::clamp<signed char, signed char, signed char>;
short (*phkMath_clamp_short_short_short)(short, short, short) = &hkMath::clamp<short, short, short>;
int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
template void hkArrayUtil::construct<hkbActiveSelfTransitions>(hkbActiveSelfTransitions *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkbClipGenerator *>(hkbClipGenerator **, int, hkbClipGenerator *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hkbAuxiliaryNodeInfo>>(hkRefPtr<hkbAuxiliaryNodeInfo> *, int, hkRefPtr<hkbAuxiliaryNodeInfo> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbClipGenerator *>(hkbClipGenerator **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbActiveSelfTransitions>(hkbActiveSelfTransitions *, int, hkTrait::TraitBool<0>);
template hkRefPtr<hkbAuxiliaryNodeInfo> const * hkAddByteOffsetConst<hkRefPtr<hkbAuxiliaryNodeInfo>>(hkRefPtr<hkbAuxiliaryNodeInfo> const *, __int64);
template hkArray<hkbClipGenerator *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbBehaviorInfo::IdToNamePair, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkbNodeInternalStateInfo>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbActiveSelfTransitions, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbClipGenerator *>::hkArrayBase();
template hkArrayBase<hkbBehaviorInfo::IdToNamePair>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkbNodeInternalStateInfo>>::hkArrayBase();
template hkArrayBase<hkbActiveSelfTransitions>::hkArrayBase();
template hkEnum<hkbToolNodeType::NodeType, unsigned short>::hkEnum(hkbToolNodeType::NodeType);
template hkRefPtr<hkbAuxiliaryNodeInfo>::hkRefPtr(hkbAuxiliaryNodeInfo *);
template hkRefPtr<hkbProjectStringData>::hkRefPtr(hkRefPtr<hkbProjectStringData> const &);
template hkRefPtr<hkbProjectStringData>::hkRefPtr(hkbProjectStringData *);
template hkArray<hkbClipGenerator *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbActiveSelfTransitions, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbClipGenerator *>::~hkArrayBase();
template hkArrayBase<hkbActiveSelfTransitions>::~hkArrayBase();
template void hkEnum<hkbWorldEnums::AccumulateMotionState, unsigned char>::operator=(hkbWorldEnums::AccumulateMotionState);
template void hkEnum<hkbCharacterInfo::Event, unsigned char>::operator=(hkbCharacterInfo::Event);
template void hkEnum<hkbToolNodeType::NodeType, unsigned short>::operator=(hkbToolNodeType::NodeType);
template void hkRefPtr<hkaSkeleton>::operator=(hkaSkeleton *);
template hkBool hkEnum<hkbSimulationControlCommand::SimulationControlCommand, unsigned char>::operator==(hkbSimulationControlCommand::SimulationControlCommand) const;
template hkbClipGenerator *& hkArrayBase<hkbClipGenerator *>::operator[](int);
template hkbBehaviorInfo::IdToNamePair & hkArrayBase<hkbBehaviorInfo::IdToNamePair>::operator[](int);
template hkRefPtr<hkbAuxiliaryNodeInfo> & hkArrayBase<hkRefPtr<hkbAuxiliaryNodeInfo>>::operator[](int);
template hkRefPtr<hkbBehaviorGraph> & hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::operator[](int);
template hkbActiveSelfTransitions & hkArrayBase<hkbActiveSelfTransitions>::operator[](int);
template struct EmitConversion<hkEnum<hkbSimulationControlCommand::SimulationControlCommand, unsigned char>, hkbSimulationControlCommand::SimulationControlCommand>;
template struct EmitConversion<hkEnum<hkbVariableInfo::VariableType, unsigned char>, hkbVariableInfo::VariableType>;
template hkbAuxiliaryNodeInfo * hkRefPtr<hkbAuxiliaryNodeInfo>::operator->() const;
template void hkArrayBase<hkbClipGenerator *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbActiveSelfTransitions>::_clearAndDeallocate(hkMemoryAllocator &);
template hkbActiveSelfTransitions & hkArrayBase<hkbActiveSelfTransitions>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkbClipGenerator *>::_pushBack(hkMemoryAllocator &, hkbClipGenerator *const &);
template void hkArrayBase<hkRefPtr<hkbAuxiliaryNodeInfo>>::_pushBack(hkMemoryAllocator &, hkRefPtr<hkbAuxiliaryNodeInfo> const &);
template hkResult hkArrayBase<hkbBehaviorInfo::IdToNamePair>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbClipGenerator *>::clear();
template void hkArrayBase<hkbActiveSelfTransitions>::clear();
template void hkArray<hkbClipGenerator *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbActiveSelfTransitions, hkContainerHeapAllocator>::clearAndDeallocate();
template hkbActiveSelfTransitions & hkArray<hkbActiveSelfTransitions, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkbClipGenerator *>::getCapacity() const;
template int hkArrayBase<hkbActiveSelfTransitions>::getCapacity() const;
template int hkArrayBase<hkbClipGenerator *>::getSize() const;
template int hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::getSize() const;
template int hkArrayBase<hkbActiveSelfTransitions>::getSize() const;
template void hkArray<hkbClipGenerator *, hkContainerHeapAllocator>::pushBack(hkbClipGenerator *const &);
template void hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>::pushBack(hkRefPtr<hkbAuxiliaryNodeInfo> const &);
template void hkArrayBase<hkbActiveSelfTransitions>::removeAt(int);
template void hkRefPtr<hkbBehaviorGraphInternalState>::setAndDontIncrementRefCount(hkbBehaviorGraphInternalState *);
