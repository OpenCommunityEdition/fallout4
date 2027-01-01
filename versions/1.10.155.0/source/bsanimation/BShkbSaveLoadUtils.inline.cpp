// The inline functions and templates of headers that the original's compiler wrote out for BShkbSaveLoadUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BShkbUtils { struct __declspec(dllexport) ClipGeneratorSaveData; }
namespace BShkbUtils { struct __declspec(dllexport) SavedHavokQsTransformData; }
namespace BShkbUtils { struct __declspec(dllexport) SavedHavokQuaternionData; }
namespace BShkbUtils { struct __declspec(dllexport) SavedHavokVectorData; }
namespace BShkbUtils { struct __declspec(dllexport) SavedLayerData; }
namespace BShkbUtils { struct __declspec(dllexport) SavedLayerGeneratorData; }
namespace BShkbUtils { struct __declspec(dllexport) SavedManualSelectorGeneratorData; }
namespace BShkbUtils { struct __declspec(dllexport) SavedPoseMatchingGenData; }
class __declspec(dllexport) hkbPoseMatchingGeneratorInternalState;
class __declspec(dllexport) hkBool;
class __declspec(dllexport) hkbBlendingTransitionEffect;
class __declspec(dllexport) hkbGeneratorTransitionEffect;
class __declspec(dllexport) hkbManualSelectorGenerator;
class __declspec(dllexport) hkbEventDrivenModifier;
class __declspec(dllexport) BGSGamebryoSequenceGenerator;
class __declspec(dllexport) hkbLayerGenerator;
class __declspec(dllexport) hkbStateMachine;
class __declspec(dllexport) hkbBehaviorGraph;
class __declspec(dllexport) hkQsTransformf;
class __declspec(dllexport) hkbTransitionEffect;
class __declspec(dllexport) hkaAnimationControl;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bshkbsaveloadutils.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "havok/behavior/behavior/transitioneffect/blending/hkbblendingtransitioneffect.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/playback/control/default/hkadefaultanimationcontrol.h"
#include "havok/source/animation/animation/playback/control/hkaanimationcontrol.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayer.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayergenerator.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/manualselector/hkbmanualselectorgenerator.h"
#include "havok/source/behavior/behavior/generator/posematching/hkbposematchinggenerator.h"
#include "havok/source/behavior/behavior/generator/posematching/hkbposematchinggeneratorinternalstate.h"
#include "havok/source/behavior/behavior/modifier/eventdriven/hkbeventdrivenmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/behavior/transitioneffect/blending/hkbblendingtransitioneffect.h"
#include "havok/source/behavior/behavior/transitioneffect/generator/hkbgeneratortransitioneffect.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/behavior/custom/generator/gamebryosequence/bgsgamebryosequencegenerator.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifierbonedata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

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

template unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLayerGeneratorData>, BSTObjectArenaScrapAlloc, 32>::Add<BSFixedString const &, BShkbUtils::SavedLayerGeneratorData const &>(BSFixedString const &, BShkbUtils::SavedLayerGeneratorData const &);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Add<BSFixedString const &, short>(BSFixedString const &, short);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>, BSTObjectArenaScrapAlloc, 32>::Add<BSFixedString const &, BShkbUtils::SavedManualSelectorGeneratorData>(BSFixedString const &, BShkbUtils::SavedManualSelectorGeneratorData);
template unsigned int BSTObjectArena<BShkbUtils::SavedLayerData, BSTObjectArenaScrapAlloc, 32>::Add<BSFixedString, float, unsigned char>(BSFixedString, float, unsigned char);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedLayerGeneratorData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedLayerGeneratorData, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BShkbUtils::SavedLayerGeneratorData>(BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedLayerGeneratorData, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, BShkbUtils::SavedLayerGeneratorData &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BShkbUtils::SavedManualSelectorGeneratorData>(BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, BShkbUtils::SavedManualSelectorGeneratorData &) const;
template void hkArrayUtil::construct<hkbStateMachine::ActiveTransitionInfo>(hkbStateMachine::ActiveTransitionInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbStateMachine::ActiveTransitionInfo>(hkbStateMachine::ActiveTransitionInfo *, int, hkTrait::TraitBool<0>);
template BSScrapArray<BShkbUtils::SavedLookAtModifierBoneData>::BSScrapArray(unsigned int);
template BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTTuple<BSFixedString, short>::BSTTuple(BSFixedString const &, short const &);
template BSTTuple<BSFixedString, float>::BSTTuple(BSTTuple<BSFixedString, float> const &);
template BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>::BSTTuple(BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData> const &);
template BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>::BSTTuple(BSFixedString const &, BShkbUtils::ClipGeneratorSaveData const &);
template BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>::BSTTuple(BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData> const &);
template BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>::BSTTuple(BSFixedString const &, BShkbUtils::SavedDirectAtModifierData const &);
template BSTTuple<BSFixedString, BShkbUtils::SavedLayerGeneratorData>::BSTTuple(BSFixedString const &, BShkbUtils::SavedLayerGeneratorData const &);
template BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>::BSTTuple(BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData> const &);
template BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>::BSTTuple(BSFixedString const &, BShkbUtils::SavedLookAtModifierData const &);
template BSTTuple<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>::BSTTuple(BSFixedString const &, BShkbUtils::SavedManualSelectorGeneratorData const &);
template BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>::BSTTuple(BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData> const &);
template BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>::BSTTuple(BSFixedString const &, BShkbUtils::SavedPoseMatchingGenData const &);
template BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData>::BSTTuple(BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData> const &);
template BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData>::BSTTuple(BSFixedString const &, BShkbUtils::SavedStateMachineData const &);
template BSTTuple<BSFixedString, BShkbUtils::SavedTweenerModifierData>::BSTTuple(BSTTuple<BSFixedString, BShkbUtils::SavedTweenerModifierData> const &);
template BSTTuple<BSFixedString, BShkbUtils::SavedTweenerModifierData>::BSTTuple(BSFixedString const &, BShkbUtils::SavedTweenerModifierData const &);
template hkRefPtr<hkbBehaviorGraph::GlobalTransitionData const>::hkRefPtr(hkbBehaviorGraph::GlobalTransitionData const *);
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLayerGeneratorData>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLayerGeneratorData>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedTweenerModifierData>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedTweenerModifierData>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BShkbUtils::SavedLayerData, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BShkbUtils::SavedLayerData, BSTObjectArenaScrapAlloc, 32>::Page **&);
template hkRefPtr<hkbBehaviorGraph::GlobalTransitionData const>::~hkRefPtr();
template void hkEnum<hkbLayerGenerator::LayerInternalState::FadingState, signed char>::operator=(hkbLayerGenerator::LayerInternalState::FadingState);
template void hkEnum<hkbPoseMatchingGenerator::Mode, signed char>::operator=(hkbPoseMatchingGenerator::Mode);
template void hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char>::operator=(hkbTransitionEffect::SelfTransitionMode);
template hkBool hkEnum<hkbClipGenerator::PlaybackMode, signed char>::operator!=(hkbClipGenerator::PlaybackMode) const;
template hkBool hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char>::operator!=(hkbTransitionEffect::SelfTransitionMode) const;
template BShkbUtils::SavedActiveTransitionInfo const & BSTArray<BShkbUtils::SavedActiveTransitionInfo, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BShkbUtils::SavedIntervalTransitionInfo const & BSTArray<BShkbUtils::SavedIntervalTransitionInfo, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BShkbUtils::SavedLayerData const & BSTArray<BShkbUtils::SavedLayerData, BSScrapArrayAllocator>::operator[](unsigned int) const;
template unsigned char const & hkArrayBase<unsigned char>::operator[](int) const;
template hkbGenerator *const & hkArrayBase<hkbGenerator *>::operator[](int) const;
template hkbLayer *const & hkArrayBase<hkbLayer *>::operator[](int) const;
template BSLookAtModifierBoneData & hkArrayBase<BSLookAtModifierBoneData>::operator[](int);
template hkbLayerGenerator::LayerInternalState const & hkArrayBase<hkbLayerGenerator::LayerInternalState>::operator[](int) const;
template struct EmitConversion<hkEnum<hkbLayerGenerator::LayerInternalState::FadingState, signed char>, hkbLayerGenerator::LayerInternalState::FadingState>;
template struct EmitConversion<hkEnum<hkbPoseMatchingGenerator::Mode, signed char>, hkbPoseMatchingGenerator::Mode>;
template struct EmitConversion<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData const>, hkbBehaviorGraph::GlobalTransitionData const *>;
template hkbBehaviorGraph::GlobalTransitionData const * hkRefPtr<hkbBehaviorGraph::GlobalTransitionData const>::operator->() const;
template hkaDefaultAnimationControl * hkRefPtr<hkaDefaultAnimationControl>::operator->() const;
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, float> const &);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData> const &);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData> const &);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData> const &);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData> const &);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData> const &);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedTweenerModifierData>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, BShkbUtils::SavedTweenerModifierData> const &);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, bool> const &);
template unsigned int BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo, BSTObjectArenaScrapAlloc, 32>::Add(BShkbUtils::SavedActiveTransitionInfo const &);
template unsigned int BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo, BSTObjectArenaScrapAlloc, 32>::Add(BShkbUtils::SavedIntervalTransitionInfo const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BShkbUtils::SavedLayerGeneratorData, BSTDefaultScrapScatterTable<BSFixedString, BShkbUtils::SavedLayerGeneratorData>>>::GetAt(BSFixedString const &, BShkbUtils::SavedLayerGeneratorData &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTDefaultScrapScatterTable<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>>>::GetAt(BSFixedString const &, BShkbUtils::SavedManualSelectorGeneratorData &) const;
template BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedLayerGeneratorData, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedLayerGeneratorData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedLayerGeneratorData, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedLayerGeneratorData, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedLayerGeneratorData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedLayerGeneratorData, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, BShkbUtils::SavedLayerGeneratorData &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, BShkbUtils::SavedManualSelectorGeneratorData &) const;
template BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedLayerGeneratorData, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedLayerGeneratorData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedLayerGeneratorData, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedLayerGeneratorData, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template struct Emit<hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator> & (hkbManualSelectorGenerator::*)(), &hkbManualSelectorGenerator::QActiveTransitions>;
template struct Emit<const hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator> & (hkbManualSelectorGenerator::*)() const, &hkbManualSelectorGenerator::QActiveTransitions>;
template void * BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLayerGeneratorData>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedTweenerModifierData>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BShkbUtils::SavedLayerData, BSTObjectArenaScrapAlloc, 32>::Reserve();
template hkbStateMachine::ActiveTransitionInfo & hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::_expandOne(hkMemoryAllocator &);
template struct Emit<hkArray<unsigned char, hkContainerHeapAllocator> & (hkbStateMachine::*)(), &hkbStateMachine::accessTransitionFlags>;
template struct Emit<hkArray<unsigned char, hkContainerHeapAllocator> & (hkbStateMachine::*)(), &hkbStateMachine::accessWildcardTransitionFlags>;
template hkbStateMachine::ActiveTransitionInfo & hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::back();
template hkbNodeInfo ** hkArrayBase<hkbNodeInfo *>::begin();
template void hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::clear();
template hkbNodeInfo ** hkArrayBase<hkbNodeInfo *>::end();
template hkbStateMachine::ActiveTransitionInfo & hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::getCapacity() const;
template int hkArrayBase<BSLookAtModifierBoneData>::getSize() const;
template struct Emit<const hkArray<unsigned char, hkContainerHeapAllocator> & (hkbStateMachine::*)() const, &hkbStateMachine::getTransitionFlags>;
template struct Emit<const hkArray<unsigned char, hkContainerHeapAllocator> & (hkbStateMachine::*)() const, &hkbStateMachine::getWildcardTransitionFlags>;
template hkBool hkArrayBase<hkbStateMachine::TransitionInfo>::isEmpty() const;
template hkbBehaviorGraph::GlobalTransitionData const * hkRefPtr<hkbBehaviorGraph::GlobalTransitionData const>::val() const;

#ifdef BETAVERSION
template hkBool hkEnum<hkbLayerGenerator::LayerInternalState::FadingState, signed char>::operator!=(hkbLayerGenerator::LayerInternalState::FadingState) const;
template bool hkFlags<hkbStateMachine::TransitionInfo::TransitionFlags, short>::allAreSet(short) const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkbStateMachine::ActiveTransitionInfo(); }
void EmitCall2(void *p) { ::new (p) hkbStateMachine::ProspectiveTransitionInfo(); }
void EmitCall3(void *p) { ::new (p) hkbStateMachine::TransitionInfoReference(); }
#pragma inline_depth()
