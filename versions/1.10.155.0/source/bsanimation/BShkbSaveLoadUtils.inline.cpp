// The inline functions and templates of headers that the original's compiler wrote out for BShkbSaveLoadUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbPoseMatchingGeneratorInternalState;
class __declspec(dllexport) hkBool;
class __declspec(dllexport) hkbManualSelectorGenerator;
class __declspec(dllexport) BGSGamebryoSequenceGenerator;
class __declspec(dllexport) hkbGeneratorTransitionEffect;
class __declspec(dllexport) hkbEventDrivenModifier;
class __declspec(dllexport) hkbTransitionEffect;
class __declspec(dllexport) hkaAnimationControl;

#include "bscore/bstobjectarena.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/playback/control/hkaanimationcontrol.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayer.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayergenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/manualselector/hkbmanualselectorgenerator.h"
#include "havok/source/behavior/behavior/generator/posematching/hkbposematchinggeneratorinternalstate.h"
#include "havok/source/behavior/behavior/modifier/eventdriven/hkbeventdrivenmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/behavior/transitioneffect/generator/hkbgeneratortransitioneffect.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/behavior/custom/generator/gamebryosequence/bgsgamebryosequencegenerator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Add<BSFixedString const &, short>(BSFixedString const &, short);
template void hkArrayUtil::construct<hkbStateMachine::ActiveTransitionInfo>(hkbStateMachine::ActiveTransitionInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbStateMachine::ActiveTransitionInfo>(hkbStateMachine::ActiveTransitionInfo *, int, hkTrait::TraitBool<0>);
template BSTTuple<BSFixedString, short>::BSTTuple(BSFixedString const &, short const &);
template BSTTuple<BSFixedString, float>::BSTTuple(BSTTuple<BSFixedString, float> const &);
template hkRefPtr<hkbBehaviorGraph::GlobalTransitionData const>::hkRefPtr(hkbBehaviorGraph::GlobalTransitionData const *);
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template hkRefPtr<hkbBehaviorGraph::GlobalTransitionData const>::~hkRefPtr();
template void hkEnum<hkbLayerGenerator::LayerInternalState::FadingState, signed char>::operator=(hkbLayerGenerator::LayerInternalState::FadingState);
template void hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char>::operator=(hkbTransitionEffect::SelfTransitionMode);
template hkBool hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char>::operator!=(hkbTransitionEffect::SelfTransitionMode) const;
template unsigned char const & hkArrayBase<unsigned char>::operator[](int) const;
template hkbGenerator *const & hkArrayBase<hkbGenerator *>::operator[](int) const;
template hkbLayer *const & hkArrayBase<hkbLayer *>::operator[](int) const;
template hkbLayerGenerator::LayerInternalState const & hkArrayBase<hkbLayerGenerator::LayerInternalState>::operator[](int) const;
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, float> const &);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, bool> const &);
template struct Emit<hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator> & (hkbManualSelectorGenerator::*)(), &hkbManualSelectorGenerator::QActiveTransitions>;
template struct Emit<const hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator> & (hkbManualSelectorGenerator::*)() const, &hkbManualSelectorGenerator::QActiveTransitions>;
template void * BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template hkbStateMachine::ActiveTransitionInfo & hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::_expandOne(hkMemoryAllocator &);
template hkbStateMachine::ActiveTransitionInfo & hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::back();
template hkbNodeInfo ** hkArrayBase<hkbNodeInfo *>::begin();
template void hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::clear();
template hkbNodeInfo ** hkArrayBase<hkbNodeInfo *>::end();
template hkbStateMachine::ActiveTransitionInfo & hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::getCapacity() const;
template hkBool hkArrayBase<hkbStateMachine::TransitionInfo>::isEmpty() const;
template hkbBehaviorGraph::GlobalTransitionData const * hkRefPtr<hkbBehaviorGraph::GlobalTransitionData const>::val() const;

#ifdef BETAVERSION
template hkBool hkEnum<hkbLayerGenerator::LayerInternalState::FadingState, signed char>::operator!=(hkbLayerGenerator::LayerInternalState::FadingState) const;
template bool hkFlags<hkbStateMachine::TransitionInfo::TransitionFlags, short>::allAreSet(short) const;
#endif
