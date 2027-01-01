// The inline functions and templates of headers that the original's compiler wrote out for DebugTextAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace AnimationSystemUtils { struct __declspec(dllexport) GetMotionStateFunctor; }
struct __declspec(dllexport) IMovementState;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) BSAnimationGraphManager;
namespace BSAnimGraphVisit { class __declspec(dllexport) BShkbVisitor; }
class __declspec(dllexport) IMovementQueryState;
class __declspec(dllexport) AnimationObjects;
class __declspec(dllexport) hkbBlendingTransitionEffect;
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) Actor;
class __declspec(dllexport) hkbEventDrivenModifier;
class __declspec(dllexport) BShkbAnimationGraph;
class __declspec(dllexport) hkbStateMachine;
#endif

#ifdef BETAVERSION
#include <functional>
#include <new>
#include <xmemory0>
#include <xtr1common>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationgraphdata.h"
#include "bsanimation/bsanimationgraphevent.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsanimationgraphvisitation.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/imovementquerydesireddeltas.h"
#include "bspathfinding/imovementquerystate.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementcontrollerai.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstpointerandflags.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/animation/animationobjects.h"
#include "game/debug/debugtextpages/debugtextanimation.h"
#include "game/debug/debugtextpages/debugtextanimation.local.h"
#include "havok/behavior/behavior/transitioneffect/blending/hkbblendingtransitioneffect.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/eventdriven/hkbeventdrivenmodifier.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/behavior/transitioneffect/blending/hkbblendingtransitioneffect.h"
#include "havok/source/behavior/behavior/utils/hkbblendcurveutils.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/animation/animationsystemmanagerutils.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/animation/animationsystemutils_visitor.h"
#include "shared/animation/bgsbehaviorrootdata.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#endif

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

#ifdef BETAVERSION
template unsigned int Find<BGSBehaviorRootData, ArrayEqualFunctor<BGSBehaviorRootData, BGSBehaviorRootData>, BSScrapArrayAllocator, BGSBehaviorRootData>(BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator> const &, BGSBehaviorRootData const &, unsigned int, ArrayEqualFunctor<BGSBehaviorRootData, BGSBehaviorRootData> const &);
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<std::function<BSContainer::ForEachResult (BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>)>>(std::function<BSContainer::ForEachResult (BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>)> const &) const;
template bool AnimationSystemUtils::GetEventSourcePointersFromGraph<BSAnimationGraphEvent>(TESObjectREFR const &, BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *> &);
template IMovementQueryDesiredDeltas * MovementControllerAI::GetInterface<IMovementQueryDesiredDeltas>();
template IMovementQueryState * MovementControllerAI::GetInterface<IMovementQueryState>();
template bool IsInArray<BGSBehaviorRootData, ArrayEqualFunctor<BGSBehaviorRootData, BGSBehaviorRootData>, BSScrapArrayAllocator, BGSBehaviorRootData>(BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator> const &, BGSBehaviorRootData const &, ArrayEqualFunctor<BGSBehaviorRootData, BGSBehaviorRootData> const &);
template bool IsInArray<BGSBehaviorRootData, BSScrapArrayAllocator, BGSBehaviorRootData>(BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator> const &, BGSBehaviorRootData const &);
template bool IsInObjectArena<BSFixedString, ArrayEqualFunctor<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, BSFixedString, 32>(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const &, BSFixedString const &, ArrayEqualFunctor<BSFixedString, BSFixedString> const &);
template bool IsInObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, BSFixedString, 32>(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const &, BSFixedString const &);
template BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> && std::forward<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> &);
template DebugTextAnimation::AnimEventSink::EventData && std::move<DebugTextAnimation::AnimEventSink::EventData &>(DebugTextAnimation::AnimEventSink::EventData &);
template BSScrapArray<BSTTuple<BSFixedString, float>>::BSScrapArray();
template BSScrapArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>>::BSScrapArray();
template BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<VariableVisitor::Info, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<DebugTextAnimation::AnimEventSink::EventData, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayConstIterator<DebugTextAnimation::AnimEventSink::EventData>::BSTArrayConstIterator(DebugTextAnimation::AnimEventSink::EventData const *);
template BSTArrayConstIterator<DebugTextAnimation::AnimEventSink::EventData>::BSTArrayConstIterator(BSTArrayConstIterator<DebugTextAnimation::AnimEventSink::EventData> const &);
template BSTArrayIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData>::BSTArrayIterator(DebugTextAnimation::AnimEventSink::EventData *);
template BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData>::BSTArrayIterator(BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData> const &);
template BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount> &&);
template AnimationSystemUtils::VisithkbGraphFunctor<RenderBehaviorVariableInfoFunctor>::VisithkbGraphFunctor(RenderBehaviorVariableInfoFunctor &);
template AnimationSystemUtils::VisithkbGraphFunctor<RenderClipVariableInfo>::VisithkbGraphFunctor(RenderClipVariableInfo &);
template AnimationSystemUtils::VisithkbGraphFunctor<RenderNodeInfoFunctor>::VisithkbGraphFunctor(RenderNodeInfoFunctor &);
template AnimationSystemUtils::VisithkbGraphFunctor<RenderPoppingDebugInfoFunctor>::VisithkbGraphFunctor(RenderPoppingDebugInfoFunctor &);
template std::allocator<std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<VariableVisitor::Info, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<DebugTextAnimation::AnimEventSink::EventData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<DebugTextAnimation::AnimEventSink::EventData>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData>::~BSTArrayIterator();
template BSTTuple<BSFixedString, float>::~BSTTuple();
template std::_Func_base<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::function<BSContainer::ForEachResult (BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>)>::~function();
template BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData> const & BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData>::operator=(BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData> const &);
template bool BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>::operator==(AnimationObject const *) const;
template bool BSTArrayConstIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTArrayConstIterator<DebugTextAnimation::AnimEventSink::EventData>::operator!=(BSTArrayConstIterator<DebugTextAnimation::AnimEventSink::EventData> const &) const;
template bool BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>::operator!=(AnimationObject const *) const;
template BSTEventSource<BSAnimationGraphEvent> *& BSTArray<BSTEventSource<BSAnimationGraphEvent> *, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<BSFixedString, float> & BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::operator[](unsigned int);
template VariableVisitor::Info const & BSTArray<VariableVisitor::Info, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSAnimationGraphManager::DependentManagerSmartPtr const & BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template DebugTextAnimation::AnimEventSink::EventData const & BSTArray<DebugTextAnimation::AnimEventSink::EventData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template hkbStateMachine::ActiveTransitionInfo const & hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::operator[](int) const;
template hkbEventProperty & hkArrayBase<hkbEventProperty>::operator[](int);
template struct EmitConversion<hkEnum<hkbBlendCurveUtils::BlendCurve, signed char>, hkbBlendCurveUtils::BlendCurve>;
template struct EmitConversion<hkRefPtr<hkbStateMachine::EventPropertyArray>, hkbStateMachine::EventPropertyArray *>;
template BSAnimationGraphManager * BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>, 1>::operator->() const;
template AnimationObject * BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template hkbStateMachine::EventPropertyArray * hkRefPtr<hkbStateMachine::EventPropertyArray>::operator->() const;
template AnimationGraphData::WeightedClipData * BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator->();
template BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template DebugTextAnimation::AnimEventSink::EventData & BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData>::operator*() const;
template BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData> & BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData>::operator++();
template bool ArrayEqualFunctor<BGSBehaviorRootData, BGSBehaviorRootData>::operator()(BGSBehaviorRootData const &, BGSBehaviorRootData const &) const;
template BSContainer::ForEachResult AnimationSystemUtils::VisithkbGraphFunctor<RenderBehaviorVariableInfoFunctor>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> &);
template BSContainer::ForEachResult AnimationSystemUtils::VisithkbGraphFunctor<RenderClipVariableInfo>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> &);
template BSContainer::ForEachResult AnimationSystemUtils::VisithkbGraphFunctor<RenderNodeInfoFunctor>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BSContainer::ForEachResult AnimationSystemUtils::VisithkbGraphFunctor<RenderPoppingDebugInfoFunctor>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BSContainer::ForEachResult std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>) const;
template unsigned int BSTArray<VariableVisitor::Info, BSTArrayHeapAllocator>::Add(VariableVisitor::Info &&);
template unsigned int BSTArray<DebugTextAnimation::AnimEventSink::EventData, BSTArrayHeapAllocator>::Add(DebugTextAnimation::AnimEventSink::EventData &&);
template unsigned int BSTArray<VariableVisitor::Info, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<DebugTextAnimation::AnimEventSink::EventData, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<VariableVisitor::Info, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<DebugTextAnimation::AnimEventSink::EventData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<VariableVisitor::Info, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<DebugTextAnimation::AnimEventSink::EventData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSFixedString, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSFixedString>);
template unsigned int BSTArray<DebugTextAnimation::AnimEventSink::EventData, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData>);
template void BSTArray<BSFixedString, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<DebugTextAnimation::AnimEventSink::EventData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<const BSTArray<DebugTextAnimation::AnimEventSink::EventData, BSTArrayHeapAllocator> & (DebugTextAnimation::AnimEventSink::*)() const, &DebugTextAnimation::AnimEventSink::QEventA>;
template struct Emit<const BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator> & (BSAnimationGraphManager::*)() const, &BSAnimationGraphManager::QSubGraphManagers>;
template struct Emit<const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & (DebugTextAnimation::AnimEventSink::*)() const, &DebugTextAnimation::AnimEventSink::QTargetedRefr>;
template void BSTArray<BSFixedString, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<DebugTextAnimation::AnimEventSink::EventData, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSFixedString> BSTArray<BSFixedString, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSFixedString>);
template BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData> BSTArray<DebugTextAnimation::AnimEventSink::EventData, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData>);
template BSTArrayIterator<BSFixedString> BSTArray<BSFixedString, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSFixedString>);
template void BSTArray<BSFixedString, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData> BSTArray<DebugTextAnimation::AnimEventSink::EventData, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData>);
template void BSTArray<DebugTextAnimation::AnimEventSink::EventData, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template BSTArrayIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData> BSTArray<DebugTextAnimation::AnimEventSink::EventData, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<AnimationObject, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<DebugTextAnimation::AnimEventSink::EventData> BSTArray<DebugTextAnimation::AnimEventSink::EventData, BSTArrayHeapAllocator>::end();
template struct Emit<const hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator> & (hkbStateMachine::*)(), &hkbStateMachine::getActiveTransitionInfo>;
template int hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::getSize() const;
template int hkArrayBase<hkbEventProperty>::getSize() const;
template hkbStateMachine::EventPropertyArray * hkRefPtr<hkbStateMachine::EventPropertyArray>::val() const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(void *p, const BSAnimationGraphEvent & a0, bool a1, bool a2) { ::new (p) DebugTextAnimation::AnimEventSink::EventData(a0, a1, a2); }
#endif
#pragma inline_depth()
