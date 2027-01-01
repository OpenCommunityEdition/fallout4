// The inline functions and templates of headers that the original's compiler wrote out for hkbStateMachine.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBindable;
class __declspec(dllexport) hkbEvent;
class __declspec(dllexport) hkbEventBase;
class __declspec(dllexport) hkbEventProperty;
class __declspec(dllexport) hkbStateMachine;
class __declspec(dllexport) IStateMachineCallbackSingleton;
class __declspec(dllexport) hkbBehaviorGraph;
class __declspec(dllexport) hkbStateListener;
class __declspec(dllexport) hkbGeneratorSyncInfo;
class __declspec(dllexport) hkStringBuf;
class __declspec(dllexport) hkbTransitionEffect;

#include <new>
#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/behavior/behavior/utils/hkbcustomidselector.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hklocalpointermap.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/behavior/statemachine/istatemachinecallbacksingleton.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template int hkPointerMap<hkbStateMachine::TransitionInfo *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkbStateMachine::TransitionInfo *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkbStateMachine::TransitionInfo *, int, hkContainerHeapAllocator>::StoreCast<hkbStateMachine::TransitionInfo *>(hkbStateMachine::TransitionInfo *);
template hkbStateListener ** hkMemoryAllocator::_bufAlloc<hkbStateListener *>(int &);
template void hkMemoryAllocator::_bufFree<hkbStateListener *>(void *, int);
template void hkArrayUtil::construct<hkbStateListener *>(hkbStateListener **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkbStateMachine::DelayedTransitionInfo>(hkbStateMachine::DelayedTransitionInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkbStateMachine::ProspectiveTransitionInfo>(hkbStateMachine::ProspectiveTransitionInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkbStateMachine::TransitionInfoReference>(hkbStateMachine::TransitionInfoReference *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkbStateMachine::StateInfo *>(hkbStateMachine::StateInfo **, int, hkbStateMachine::StateInfo *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbStateMachine::ProspectiveTransitionInfo>(hkbStateMachine::ProspectiveTransitionInfo *, int, hkbStateMachine::ProspectiveTransitionInfo const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkbStateMachine::TransitionInfo>(hkbStateMachine::TransitionInfo *, int, hkbStateMachine::TransitionInfo const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkbEventProperty>(hkbEventProperty *, int, hkbEventProperty const &, hkTrait::TraitBool<0>);
template void hkbBehaviorGraph::copySyncInfo<1, 1>(hkbGenerator const *, hkbGenerator const *);
template void hkArrayUtil::destruct<hkbStateMachine::StateInfo *>(hkbStateMachine::StateInfo **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbBindable *>(hkbBindable **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbStateMachine::DelayedTransitionInfo>(hkbStateMachine::DelayedTransitionInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbStateMachine::TransitionInfoReference>(hkbStateMachine::TransitionInfoReference *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbStateMachine::TransitionInfo>(hkbStateMachine::TransitionInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbEventProperty>(hkbEventProperty *, int, hkTrait::TraitBool<0>);
template hkbNodeInfo const & hkbBehaviorGraph::getNodeInfo<1>(hkbNode const *) const;
template hkbStateMachine::ProspectiveTransitionInfo const * hkAddByteOffsetConst<hkbStateMachine::ProspectiveTransitionInfo>(hkbStateMachine::ProspectiveTransitionInfo const *, __int64);
template hkbStateMachine::TransitionInfo const * hkAddByteOffsetConst<hkbStateMachine::TransitionInfo>(hkbStateMachine::TransitionInfo const *, __int64);
template hkbEventProperty const * hkAddByteOffsetConst<hkbEventProperty>(hkbEventProperty const *, __int64);
template void hkMemUtil::memCpyOneAligned<16, 4>(void *, void const *);
template void hkMemUtil::memCpyOneAligned<72, 8>(void *, void const *);
template hkArray<hkbStateMachine::StateInfo *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbStateMachine::StateInfo *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbBindable *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbStateMachine::DelayedTransitionInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbStateMachine::TransitionInfoReference, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbStateMachine::TransitionInfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbStateMachine::TransitionInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbEventProperty, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbStateMachine::StateInfo *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbStateMachine::StateInfo *>::hkArrayBase();
template hkArrayBase<hkbBindable *>::hkArrayBase();
template hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::hkArrayBase();
template hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::hkArrayBase();
template hkArrayBase<hkbStateMachine::TransitionInfoReference>::hkArrayBase();
template hkArrayBase<hkbStateMachine::TransitionInfo>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbStateMachine::TransitionInfo>::hkArrayBase();
template hkArrayBase<hkbEventProperty>::hkArrayBase();
template hkEnum<hkbStateMachine::StartStateMode, signed char>::hkEnum(hkbStateMachine::StartStateMode);
template hkEnum<hkbStateMachine::StartStateMode, signed char>::hkEnum();
template hkEnum<hkbStateMachine::StateMachineSelfTransitionMode, signed char>::hkEnum(hkbStateMachine::StateMachineSelfTransitionMode);
template hkEnum<hkbStateMachine::StateMachineSelfTransitionMode, signed char>::hkEnum();
template hkFlags<hkbStateMachine::TransitionInfo::TransitionFlags, short>::hkFlags(short);
template hkLocalPointerMap<hkbStateMachine::TransitionInfo *, int, hkContainerHeapAllocator>::hkLocalPointerMap(int);
template hkPointerMap<hkbStateMachine::TransitionInfo *, int, hkContainerHeapAllocator>::hkPointerMap(hkPointerMap<hkbStateMachine::TransitionInfo *, int, hkContainerHeapAllocator>::InternalInitializer);
template hkRefPtr<hkbStateMachine::EventPropertyArray>::hkRefPtr();
template hkRefPtr<hkbStateMachine::TransitionInfoArray>::hkRefPtr();
template hkRefPtr<hkbCustomIdSelector>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbCustomIdSelector>::hkRefPtr();
template hkRefPtr<hkbVariableBindingSet>::hkRefPtr(hkRefPtr<hkbVariableBindingSet> const &);
template hkRefPtr<hkbVariableBindingSet>::hkRefPtr();
template hkArray<hkbStateMachine::StateInfo *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbBindable *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbStateMachine::DelayedTransitionInfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbStateMachine::TransitionInfoReference, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbStateMachine::TransitionInfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbEventProperty, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbStateMachine::StateInfo *>::~hkArrayBase();
template hkArrayBase<hkbBindable *>::~hkArrayBase();
template hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::~hkArrayBase();
template hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::~hkArrayBase();
template hkArrayBase<hkbStateMachine::TransitionInfoReference>::~hkArrayBase();
template hkArrayBase<hkbStateMachine::TransitionInfo>::~hkArrayBase();
template hkArrayBase<hkbEventProperty>::~hkArrayBase();
template hkLocalPointerMap<hkbStateMachine::TransitionInfo *, int, hkContainerHeapAllocator>::~hkLocalPointerMap();
template hkPointerMap<hkbStateMachine::TransitionInfo *, int, hkContainerHeapAllocator>::~hkPointerMap();
template hkRefPtr<hkbStateMachine::EventPropertyArray>::~hkRefPtr();
template hkRefPtr<hkbStateMachine::TransitionInfoArray>::~hkRefPtr();
template hkRefPtr<hkbCustomIdSelector>::~hkRefPtr();
template hkRefPtr<hkbVariableBindingSet>::~hkRefPtr();
template void * hkPointerMap<int, int, hkContainerHeapAllocator>::operator new(unsigned __int64);
template hkArray<hkbStateListener *, hkContainerHeapAllocator> & hkArray<hkbStateListener *, hkContainerHeapAllocator>::operator=(hkArray<hkbStateListener *, hkContainerHeapAllocator> const &);
template void hkRefPtr<hkbStateMachine::EventPropertyArray>::operator=(hkRefPtr<hkbStateMachine::EventPropertyArray> const &);
template void hkRefPtr<hkbStateMachine::TransitionInfoArray>::operator=(hkRefPtr<hkbStateMachine::TransitionInfoArray> const &);
template void hkRefPtr<hkbCustomIdSelector>::operator=(hkRefPtr<hkbCustomIdSelector> const &);
template hkBool hkEnum<hkbStateMachine::StartStateMode, signed char>::operator==(hkbStateMachine::StartStateMode) const;
template hkBool hkEnum<hkbStateMachine::StateMachineSelfTransitionMode, signed char>::operator==(hkbStateMachine::StateMachineSelfTransitionMode) const;
template hkBool hkEnum<hkbStateMachine::StateMachineSelfTransitionMode, signed char>::operator!=(hkbStateMachine::StateMachineSelfTransitionMode) const;
template hkbStateMachine::ActiveTransitionInfo & hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::operator[](int);
template hkbStateMachine::DelayedTransitionInfo & hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::operator[](int);
template hkbStateMachine::DelayedTransitionInfo const & hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::operator[](int) const;
template hkbStateMachine::TransitionInfoReference & hkArrayBase<hkbStateMachine::TransitionInfoReference>::operator[](int);
template hkbEventProperty const & hkArrayBase<hkbEventProperty>::operator[](int) const;
template struct EmitConversion<hkRefPtr<hkbStateMachine::EventPropertyArray>, hkbStateMachine::EventPropertyArray *>;
template struct EmitConversion<hkRefPtr<hkbCustomIdSelector>, hkbCustomIdSelector *>;
template struct EmitConversion<hkRefPtr<hkbVariableBindingSet>, hkbVariableBindingSet *>;
template hkbStateMachine::EventPropertyArray * hkRefPtr<hkbStateMachine::EventPropertyArray>::operator->() const;
template hkbCustomIdSelector * hkRefPtr<hkbCustomIdSelector>::operator->() const;
template hkbGenerator * hkRefPtr<hkbGenerator>::operator->() const;
template unsigned __int64 hkPointerMapCast<hkbStateMachine::TransitionInfo *, unsigned __int64>::StoreCast(hkbStateMachine::TransitionInfo *);
template void hkArrayBase<hkbStateMachine::StateInfo *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbBindable *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbStateMachine::TransitionInfoReference>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbStateMachine::TransitionInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbEventProperty>::_clearAndDeallocate(hkMemoryAllocator &);
template hkbStateMachine::ProspectiveTransitionInfo & hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::_expandOne(hkMemoryAllocator &);
template hkbStateMachine::TransitionInfoReference & hkArrayBase<hkbStateMachine::TransitionInfoReference>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkbStateMachine::StateInfo *>::_pushBack(hkMemoryAllocator &, hkbStateMachine::StateInfo *const &);
template void hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::_pushBack(hkMemoryAllocator &, hkbStateMachine::ProspectiveTransitionInfo const &);
template void hkArrayBase<hkbStateMachine::TransitionInfo>::_pushBack(hkMemoryAllocator &, hkbStateMachine::TransitionInfo const &);
template hkResult hkArrayBase<hkbStateListener *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<unsigned char>::_reserveExactly(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbStateMachine::StateInfo *>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkbStateListener *>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::_setSize(hkMemoryAllocator &, int);
template hkbStateMachine::TransitionInfo & hkArrayBase<hkbStateMachine::TransitionInfo>::back();
template void hkArrayBase<hkbStateMachine::StateInfo *>::clear();
template void hkArrayBase<hkbBindable *>::clear();
template void hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::clear();
template void hkArrayBase<hkbStateMachine::TransitionInfoReference>::clear();
template void hkArrayBase<hkbStateMachine::TransitionInfo>::clear();
template void hkArrayBase<hkbEventProperty>::clear();
template struct Emit<void (hkbStateMachine::ProspectiveTransitionInfo::*)(), &hkbStateMachine::ProspectiveTransitionInfo::clear>;
template struct Emit<void (hkbStateMachine::TransitionInfoReference::*)(), &hkbStateMachine::TransitionInfoReference::clear>;
template void hkArray<hkbStateMachine::StateInfo *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbBindable *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbStateMachine::DelayedTransitionInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbStateMachine::TransitionInfoReference, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbStateMachine::TransitionInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbEventProperty, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkbStateListener *>::copy(hkbStateListener **, hkbStateListener *const *, int);
template hkArrayBase<hkbStateListener *> & hkArrayBase<hkbStateListener *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbStateListener *> const &, hkTrait::TraitBool<1>);
template hkbStateMachine::ProspectiveTransitionInfo & hkArray<hkbStateMachine::ProspectiveTransitionInfo, hkContainerHeapAllocator>::expandOne();
template hkbStateMachine::TransitionInfoReference & hkArray<hkbStateMachine::TransitionInfoReference, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkbStateMachine::StateInfo *>::getCapacity() const;
template int hkArrayBase<hkbBindable *>::getCapacity() const;
template int hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::getCapacity() const;
template int hkArrayBase<hkbStateMachine::TransitionInfoReference>::getCapacity() const;
template int hkArrayBase<hkbStateMachine::TransitionInfo>::getCapacity() const;
template int hkArrayBase<hkbEventProperty>::getCapacity() const;
template int hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::getSize() const;
template int hkArrayBase<hkbStateMachine::TransitionInfoReference>::getSize() const;
template int hkArrayBase<hkbEventProperty>::getSize() const;
template int hkPointerMap<hkbStateMachine::TransitionInfo *, int, hkContainerHeapAllocator>::getWithDefault(hkbStateMachine::TransitionInfo *, int) const;
template int hkArrayBase<hkbStateListener *>::indexOf(hkbStateListener *const &, int, int) const;
template unsigned int hkLocalPointerMap<hkbStateMachine::TransitionInfo *, int, hkContainerHeapAllocator>::insert(hkbStateMachine::TransitionInfo *, int);
template unsigned int hkPointerMap<hkbStateMachine::TransitionInfo *, int, hkContainerHeapAllocator>::insert(hkbStateMachine::TransitionInfo *, int);
template hkBool hkArrayBase<unsigned char>::isEmpty() const;
template struct Emit<bool (hkbStateMachine::TransitionInfo::*)() const, &hkbStateMachine::TransitionInfo::isInitiateIntervalTimeBounded>;
template struct Emit<bool (hkbStateMachine::TransitionInfo::*)() const, &hkbStateMachine::TransitionInfo::isTriggerIntervalTimeBounded>;
template struct Emit<bool (hkbStateMachine::TransitionInfoReference::*)() const, &hkbStateMachine::TransitionInfoReference::isValid>;
template void hkArray<hkbStateMachine::StateInfo *, hkContainerHeapAllocator>::pushBack(hkbStateMachine::StateInfo *const &);
template void hkArray<hkbStateMachine::ProspectiveTransitionInfo, hkContainerHeapAllocator>::pushBack(hkbStateMachine::ProspectiveTransitionInfo const &);
template void hkArray<hkbStateMachine::TransitionInfo, hkContainerHeapAllocator>::pushBack(hkbStateMachine::TransitionInfo const &);
template void hkPointerMap<int, int, hkContainerHeapAllocator>::remove(Dummy *);
template void hkArrayBase<hkbStateMachine::StateInfo *>::removeAt(int);
template void hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::removeAt(int);
template void hkArrayBase<hkbStateMachine::TransitionInfo>::removeAt(int);
template void hkArrayBase<hkbStateListener *>::removeAtAndCopy(int);
template void hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::removeAtAndCopy(int);
template void hkArrayBase<hkbStateMachine::TransitionInfo>::removeAtAndCopy(int);
template hkResult hkArray<unsigned char, hkContainerHeapAllocator>::reserveExactly(int);
template hkResult hkArray<hkbStateMachine::StateInfo *, hkContainerHeapAllocator>::reserveExactly(int);
template void hkRefPtr<hkbStateMachine::EventPropertyArray>::setAndDontIncrementRefCount(hkbStateMachine::EventPropertyArray *);
template void hkArray<hkbStateListener *, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkbStateMachine::DelayedTransitionInfo, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkbStateMachine::ProspectiveTransitionInfo, hkContainerHeapAllocator>::setSize(int);
template hkbStateMachine::EventPropertyArray * hkRefPtr<hkbStateMachine::EventPropertyArray>::val() const;
template hkbCustomIdSelector * hkRefPtr<hkbCustomIdSelector>::val() const;
template hkbVariableBindingSet * hkRefPtr<hkbVariableBindingSet>::val() const;

template hkbStateMachine * hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::LoadCast<hkbStateMachine *>(unsigned __int64);
template unsigned __int64 hkPointerMap<int, bool, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<int, bool, hkContainerHeapAllocator>::StoreCast<bool>(bool);
template void hkArrayUtil::construct<hkbStateMachine::ActiveTransitionInfo>(hkbStateMachine::ActiveTransitionInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbStateMachine::ActiveTransitionInfo>(hkbStateMachine::ActiveTransitionInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbStateMachine::ProspectiveTransitionInfo>(hkbStateMachine::ProspectiveTransitionInfo *, int, hkTrait::TraitBool<0>);
template hkbStateMachine::ProspectiveTransitionInfo * hkAllocateStack<hkbStateMachine::ProspectiveTransitionInfo>(int, char const *);
template void hkDeallocateStack<hkbStateMachine::ProspectiveTransitionInfo>(hkbStateMachine::ProspectiveTransitionInfo *, int);
template hkArray<hkbStateMachine::ProspectiveTransitionInfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::hkArrayBase();
template hkLocalArray<hkbStateMachine::ProspectiveTransitionInfo>::hkLocalArray(int);
template hkArray<hkbStateMachine::ProspectiveTransitionInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::~hkArrayBase();
template hkLocalArray<hkbStateMachine::ProspectiveTransitionInfo>::~hkLocalArray();
template hkbStateMachine::StateInfo *const & hkArrayBase<hkbStateMachine::StateInfo *>::operator[](int) const;
template hkbStateMachine::ProspectiveTransitionInfo & hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::operator[](int);
template hkbStateMachine * hkPointerMapCast<hkbStateMachine *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<bool, unsigned __int64>::StoreCast(bool);
template void hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::clear();
template void hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::clear();
template void hkArray<hkbStateMachine::ProspectiveTransitionInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::getCapacity() const;
template int hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::getCapacity() const;
template int hkArrayBase<hkbStateMachine::ProspectiveTransitionInfo>::getSize() const;
template struct Emit<hkbStateMachine::TransitionInfoArray * (hkbStateMachine::StateInfo::*)() const, &hkbStateMachine::StateInfo::getTransitions>;
template hkbStateMachine * hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::getWithDefault(unsigned short, hkbStateMachine *) const;
template unsigned int hkPointerMap<int, bool, hkContainerHeapAllocator>::insert(int, bool);
template hkBool hkLocalArray<hkbStateMachine::ProspectiveTransitionInfo>::wasReallocated() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkbStateMachine::DelayedTransitionInfo(); }
void EmitCall2(void *p) { ::new (p) hkbStateMachine::EventPropertyArray(); }
void EmitCall3(void *p) { ::new (p) hkbStateMachine::ActiveTransitionInfo(); }
#pragma inline_depth()
