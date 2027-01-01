// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorClient.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkRemoteObjectClientSideListener;
class __declspec(dllexport) hkbAiControlCancelPathCommand;
class __declspec(dllexport) hkbAiControlPathToCommand;
class __declspec(dllexport) hkbCameraVariablesChangedCommand;
class __declspec(dllexport) hkbCharacterControlCommand;
class __declspec(dllexport) hkbRaiseEventCommand;
class __declspec(dllexport) hkbRebuildScriptsCommand;
class __declspec(dllexport) hkbSetBehaviorCommand;
class __declspec(dllexport) hkbSetLocalTimeOfClipGeneratorCommand;
class __declspec(dllexport) hkbSetNodePropertyCommand;
class __declspec(dllexport) hkbSetSelectedCharacterCommand;
class __declspec(dllexport) hkbSetWordVariableCommand;
class __declspec(dllexport) hkbSimulationControlCommand;
class __declspec(dllexport) hkbClientCharacterState;
class __declspec(dllexport) hkbBehaviorClient;
class __declspec(dllexport) hkbVariableInfo;

#include <xmmintrin.h>
#include "havok/behavior/behavior/behaviorgraph/hkbbehaviorgraphinternalstate.h"
#include "havok/behavior/utilities/visualdebugger/client/hkbbehaviorclient.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/visualize/process/hkremoteobjectprocess.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbvdbcommands.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkReferencedObject * hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::LoadCast<hkReferencedObject *>(unsigned __int64);
template unsigned __int64 hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::StoreCast<unsigned short>(unsigned short);
template unsigned __int64 hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::StoreCast<hkReferencedObject *>(hkReferencedObject *);
template void hkArrayUtil::constructWithArray<hkRefPtr<hkbAuxiliaryNodeInfo>>(hkRefPtr<hkbAuxiliaryNodeInfo> *, int, hkRefPtr<hkbAuxiliaryNodeInfo> const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkbBehaviorClientListener *>(hkbBehaviorClientListener **, int, hkbBehaviorClientListener *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hkbBehaviorGraph>>(hkRefPtr<hkbBehaviorGraph> *, int, hkRefPtr<hkbBehaviorGraph> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hkbClientCharacterState>>(hkRefPtr<hkbClientCharacterState> *, int, hkRefPtr<hkbClientCharacterState> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbBehaviorClientListener *>(hkbBehaviorClientListener **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRefPtr<hkbClientCharacterState>>(hkRefPtr<hkbClientCharacterState> *, int, hkTrait::TraitBool<0>);
template hkRefPtr<hkbBehaviorGraph> const * hkAddByteOffsetConst<hkRefPtr<hkbBehaviorGraph>>(hkRefPtr<hkbBehaviorGraph> const *, __int64);
template hkRefPtr<hkbClientCharacterState> const * hkAddByteOffsetConst<hkRefPtr<hkbClientCharacterState>>(hkRefPtr<hkbClientCharacterState> const *, __int64);
template hkArray<hkbBehaviorClientListener *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkbClientCharacterState>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbBehaviorClientListener *>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkbAuxiliaryNodeInfo>>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkbClientCharacterState>>::hkArrayBase();
template hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::hkPointerMap();
template hkRefPtr<hkbLinkedSymbolInfo const>::hkRefPtr();
template hkRefPtr<hkbAuxiliaryNodeInfo>::hkRefPtr(hkRefPtr<hkbAuxiliaryNodeInfo> const &);
template hkRefPtr<hkbBehaviorGraphData>::hkRefPtr();
template hkRefPtr<hkbBehaviorGraphInternalState>::hkRefPtr(hkRefPtr<hkbBehaviorGraphInternalState> const &);
template hkRefPtr<hkbBehaviorGraphInternalState>::hkRefPtr();
template hkRefPtr<hkbClientCharacterState>::hkRefPtr(hkRefPtr<hkbClientCharacterState> const &);
template hkRefPtr<hkbClientCharacterState>::hkRefPtr(hkbClientCharacterState *);
template hkArray<hkbBehaviorClientListener *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkbClientCharacterState>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbBehaviorClientListener *>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkbClientCharacterState>>::~hkArrayBase();
template hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::~hkPointerMap();
template hkRefPtr<hkbLinkedSymbolInfo const>::~hkRefPtr();
template hkRefPtr<hkbClientCharacterState>::~hkRefPtr();
template void * hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkbClientCharacterState>::operator delete(void *, unsigned __int64);
template hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator> & hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>::operator=(hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator> const &);
template void hkEnum<hkbCharacterControlCommand::CharacterControlCommand, unsigned char>::operator=(hkbCharacterControlCommand::CharacterControlCommand);
template void hkEnum<hkbSimulationControlCommand::SimulationControlCommand, unsigned char>::operator=(hkbSimulationControlCommand::SimulationControlCommand);
template void hkEnum<hkbVariableInfo::VariableType, unsigned char>::operator=(hkbVariableInfo::VariableType);
template void hkRefPtr<hkbLinkedSymbolInfo const>::operator=(hkbLinkedSymbolInfo const *);
template void hkRefPtr<hkaSkeleton>::operator=(hkRefPtr<hkaSkeleton> const &);
template void hkRefPtr<hkbAuxiliaryNodeInfo>::operator=(hkRefPtr<hkbAuxiliaryNodeInfo> const &);
template void hkRefPtr<hkbBehaviorGraphData>::operator=(hkRefPtr<hkbBehaviorGraphData> const &);
template void hkRefPtr<hkbBehaviorGraphInternalState>::operator=(hkRefPtr<hkbBehaviorGraphInternalState> const &);
template void hkRefPtr<hkbBehaviorGraphInternalState>::operator=(hkbBehaviorGraphInternalState *);
template hkbBehaviorClientListener *& hkArrayBase<hkbBehaviorClientListener *>::operator[](int);
template hkbBehaviorInfo::IdToNamePair const & hkArrayBase<hkbBehaviorInfo::IdToNamePair>::operator[](int) const;
template hkRefPtr<hkbAuxiliaryNodeInfo> const & hkArrayBase<hkRefPtr<hkbAuxiliaryNodeInfo>>::operator[](int) const;
template hkRefPtr<hkbClientCharacterState> & hkArrayBase<hkRefPtr<hkbClientCharacterState>>::operator[](int);
template hkRefPtr<hkbClientCharacterState> const & hkArrayBase<hkRefPtr<hkbClientCharacterState>>::operator[](int) const;
template hkRefPtr<hkbNodeInternalStateInfo> & hkArrayBase<hkRefPtr<hkbNodeInternalStateInfo>>::operator[](int);
template struct EmitConversion<hkEnum<hkbCharacterInfo::Event, unsigned char>, hkbCharacterInfo::Event>;
template struct EmitConversion<hkEnum<hkbWorldEnums::SimulationState, unsigned char>, hkbWorldEnums::SimulationState>;
template struct EmitConversion<hkRefPtr<hkbLinkedSymbolInfo const>, hkbLinkedSymbolInfo const *>;
template struct EmitConversion<hkRefPtr<hkbAuxiliaryNodeInfo>, hkbAuxiliaryNodeInfo *>;
template struct EmitConversion<hkRefPtr<hkbBehaviorGraphInternalState>, hkbBehaviorGraphInternalState *>;
template struct EmitConversion<hkRefPtr<hkbClientCharacterState>, hkbClientCharacterState *>;
template hkbLinkedSymbolInfo const * hkRefPtr<hkbLinkedSymbolInfo const>::operator->() const;
template hkbBehaviorGraphInternalState * hkRefPtr<hkbBehaviorGraphInternalState>::operator->() const;
template hkbClientCharacterState * hkRefPtr<hkbClientCharacterState>::operator->() const;
template hkbNodeInternalStateInfo * hkRefPtr<hkbNodeInternalStateInfo>::operator->() const;
template hkReferencedObject * hkPointerMapCast<hkReferencedObject *, unsigned __int64>::LoadCast(unsigned __int64);
template void hkArrayBase<hkStringPtr>::_append(hkMemoryAllocator &, hkStringPtr const *, int);
template void hkArrayBase<hkbBehaviorClientListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkbClientCharacterState>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbBehaviorClientListener *>::_pushBack(hkMemoryAllocator &, hkbBehaviorClientListener *const &);
template void hkArrayBase<hkRefPtr<hkbBehaviorGraph>>::_pushBack(hkMemoryAllocator &, hkRefPtr<hkbBehaviorGraph> const &);
template void hkArrayBase<hkRefPtr<hkbClientCharacterState>>::_pushBack(hkMemoryAllocator &, hkRefPtr<hkbClientCharacterState> const &);
template hkResult hkArrayBase<hkRefPtr<hkbAuxiliaryNodeInfo>>::_reserve(hkMemoryAllocator &, int);
template void hkArray<hkStringPtr, hkContainerHeapAllocator>::append(hkStringPtr const *, int);
template void hkArrayBase<hkbBehaviorClientListener *>::clear();
template void hkArrayBase<hkRefPtr<hkbClientCharacterState>>::clear();
template void hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::clear();
template void hkArray<hkbBehaviorClientListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkbClientCharacterState>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkRefPtr<hkbAuxiliaryNodeInfo>>::copy(hkRefPtr<hkbAuxiliaryNodeInfo> *, hkRefPtr<hkbAuxiliaryNodeInfo> const *, int);
template hkArrayBase<hkRefPtr<hkbAuxiliaryNodeInfo>> & hkArrayBase<hkRefPtr<hkbAuxiliaryNodeInfo>>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkRefPtr<hkbAuxiliaryNodeInfo>> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkbBehaviorClientListener *>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkbClientCharacterState>>::getCapacity() const;
template int hkArrayBase<hkbBehaviorClientListener *>::getSize() const;
template int hkArrayBase<hkbBehaviorInfo::IdToNamePair>::getSize() const;
template int hkArrayBase<hkRefPtr<hkbAuxiliaryNodeInfo>>::getSize() const;
template int hkArrayBase<hkRefPtr<hkbClientCharacterState>>::getSize() const;
template hkReferencedObject * hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::getWithDefault(unsigned short, hkReferencedObject *) const;
template int hkArrayBase<hkbBehaviorClientListener *>::indexOf(hkbBehaviorClientListener *const &, int, int) const;
template int hkArrayBase<hkRefPtr<hkbClientCharacterState>>::indexOf(hkRefPtr<hkbClientCharacterState> const &, int, int) const;
template unsigned int hkPointerMap<unsigned short, hkReferencedObject *, hkContainerHeapAllocator>::insert(unsigned short, hkReferencedObject *);
template void hkArray<hkbBehaviorClientListener *, hkContainerHeapAllocator>::pushBack(hkbBehaviorClientListener *const &);
template void hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>::pushBack(hkRefPtr<hkbBehaviorGraph> const &);
template void hkArray<hkRefPtr<hkbClientCharacterState>, hkContainerHeapAllocator>::pushBack(hkRefPtr<hkbClientCharacterState> const &);
template void hkArrayBase<hkbBehaviorClientListener *>::removeAt(int);
template void hkArrayBase<hkRefPtr<hkbClientCharacterState>>::removeAt(int);
template hkbLinkedSymbolInfo const * hkRefPtr<hkbLinkedSymbolInfo const>::val() const;
template hkbAuxiliaryNodeInfo * hkRefPtr<hkbAuxiliaryNodeInfo>::val() const;
template hkbBehaviorGraphInternalState * hkRefPtr<hkbBehaviorGraphInternalState>::val() const;
template hkbClientCharacterState * hkRefPtr<hkbClientCharacterState>::val() const;
