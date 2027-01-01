// The inline functions and templates of headers that the original's compiler wrote out for AnimationSystemUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiQuaternion;
struct __declspec(dllexport) SubgraphIdentifier;
class __declspec(dllexport) BSILimbIKModifierSingleton;
class __declspec(dllexport) IGamebryoSequenceGeneratorHolderSingleton;
class __declspec(dllexport) IStateMachineCallbackSingleton;
class __declspec(dllexport) IiStateTaggingListenerSingleton;

#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/bsanimationgraphdata.h"
#include "bsanimation/bsbehaviorgraphswapsingleton.h"
#include "bsanimation/bsistatetagginglistenersingleton.h"
#include "bsanimation/bslinearinterpolator.h"
#include "bsanimation/bsstatemachinecallbacksingleton.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "havok/source/behavior/behavior/statemachine/istatemachinecallbacksingleton.h"
#include "havok/source/behavior/custom/generator/bsistatetagging/iistatetagginglistenersingleton.h"
#include "havok/source/behavior/custom/generator/gamebryosequence/igamebryosequencegeneratorholdersingleton.h"
#include "havok/source/behavior/custom/modifier/bslimbik/bsilimbikmodifiersingleton.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/animation/bgsgamebryosequencegeneratorholdersingleton.h"
#include "shared/animation/bslimbikmodifierutility.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/tesidleform.h"

template void BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>::ConstructItems<BSFixedString const &>(unsigned int, unsigned int, BSFixedString const &);
template TESIdleForm * GetFormAsTypeChecked<TESIdleForm>(TESForm *);
template BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::BSTArray(BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>> const &);
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>::BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>();
template BSTBTree<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTHashMapBase<BSTHashMapTraits<SubgraphIdentifier, SubgraphIdentifier, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase<BSTHashMapTraits<SubgraphIdentifier, SubgraphIdentifier, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>();
template BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>();
template BSTScrapSet<SubgraphIdentifier>::BSTScrapSet<SubgraphIdentifier>();
template BSTSmallArray<SubgraphHandle, 2>::BSTSmallArray(BSTSmallArray<SubgraphHandle, 2> const &);
template BSTSmallArray<BSFixedString, 4>::BSTSmallArray<BSFixedString, 4>();
template BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTTuple<BSFixedString, float> *, BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(AnimationGraphData::WeightedClipData *, BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>::~BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>();
template BSTBTree<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTHashMapBase<BSTHashMapTraits<SubgraphIdentifier, SubgraphIdentifier, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase<BSTHashMapTraits<SubgraphIdentifier, SubgraphIdentifier, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>();
template BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>();
template BSTScrapSet<SubgraphIdentifier>::~BSTScrapSet<SubgraphIdentifier>();
template bool BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSFixedString & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>::operator[](unsigned int);
template BSTTuple<BSFixedString, float> * BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator->();
template AnimationGraphData::WeightedClipData & BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSContainer::ForEachResult BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(SubgraphIdentifier const &, SubgraphIdentifier const &);
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>::Add(BSFixedString const &);
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();
template BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>::Clear(bool);
template void BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template AnimationClipDataSingleton * BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>::Create();
template BGSAnimationSubGraphDataSingleton * BSTSingletonSDMOpStaticBuffer<BGSAnimationSubGraphDataSingleton>::Create();
template BGSGamebryoSequenceGeneratorHolderSingleton * BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>::Create();
template BSLimbIKModifierUtility * BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>::Create();
template BSStateMachineCallbackSingleton * BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>::Create();
template BSiStateTaggingListenerSingleton * BSTSingletonSDMOpStaticBuffer<BSiStateTaggingListenerSingleton>::Create();
template void BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>::Destroy(AnimationClipDataSingleton *);
template void BSTSingletonSDMOpStaticBuffer<BGSAnimationSubGraphDataSingleton>::Destroy(BGSAnimationSubGraphDataSingleton *);
template void BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>::Destroy(BGSGamebryoSequenceGeneratorHolderSingleton *);
template void BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>::Destroy(BSLimbIKModifierUtility *);
template void BSTSingletonSDMOpStaticBuffer<BSiStateTaggingListenerSingleton>::Destroy(BSiStateTaggingListenerSingleton *);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::End() const;
template NiQuaternion const * BSTInterpolatorData<NiQuaternion>::GetItemData() const;
template NiQuaternion * BSTInterpolatorData<NiQuaternion>::GetItemDataRW() const;
template unsigned short const * BSTInterpolatorData<NiPoint3>::GetTimeData() const;
template unsigned short * BSTInterpolatorData<NiPoint3>::GetTimeDataRW() const;
template void BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSLimbIKModifierUtility, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSiStateTaggingListenerSingleton, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer<BGSAnimationSubGraphDataSingleton>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSLimbIKModifierUtility, BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSiStateTaggingListenerSingleton, BSTSingletonSDMOpStaticBuffer<BSiStateTaggingListenerSingleton>>>::InitSDM();
template bool BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::InitialReserve(unsigned int);
template bool BSTInterpolatorData<NiQuaternion>::IsValid() const;
template bool BSTInterpolatorData<NiQuaternion>::IsZeroBased() const;
template void BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSLimbIKModifierUtility, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSiStateTaggingListenerSingleton, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer<BGSAnimationSubGraphDataSingleton>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSLimbIKModifierUtility, BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSiStateTaggingListenerSingleton, BSTSingletonSDMOpStaticBuffer<BSiStateTaggingListenerSingleton>>>::KillSDM();
template void BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::MoveItems(unsigned int, unsigned int, unsigned int);
template char const * BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple<BSFixedString, float> const * BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template AnimationGraphData::WeightedClipData const * BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Page const *);
template void * BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSAnimationSubGraphDataSingleton>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSiStateTaggingListenerSingleton>::QBuffer();
template bool BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>>>::QInitialized();
template BGSGamebryoSequenceGeneratorHolderSingleton & BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSBehaviorGraphSwapSingleton & BSTSingletonSDM<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSLimbIKModifierUtility & BSTSingletonSDM<BSLimbIKModifierUtility, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSStateMachineCallbackSingleton & BSTSingletonSDM<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSiStateTaggingListenerSingleton & BSTSingletonSDM<BSiStateTaggingListenerSingleton, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSGamebryoSequenceGeneratorHolderSingleton & BSTSingletonSDMBase<BSTSDMTraits<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>>>::QInstance();
template BSBehaviorGraphSwapSingleton & BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>>>::QInstance();
template BSLimbIKModifierUtility & BSTSingletonSDMBase<BSTSDMTraits<BSLimbIKModifierUtility, BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>>>::QInstance();
template BSStateMachineCallbackSingleton & BSTSingletonSDMBase<BSTSDMTraits<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>>>::QInstance();
template BSiStateTaggingListenerSingleton & BSTSingletonSDMBase<BSTSDMTraits<BSiStateTaggingListenerSingleton, BSTSingletonSDMOpStaticBuffer<BSiStateTaggingListenerSingleton>>>::QInstance();
template BGSGamebryoSequenceGeneratorHolderSingleton *& BSTSingletonSDMBase<BSTSDMTraits<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>>>::QInstancePtr();
template BSBehaviorGraphSwapSingleton *& BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>>>::QInstancePtr();
template BSLimbIKModifierUtility *& BSTSingletonSDMBase<BSTSDMTraits<BSLimbIKModifierUtility, BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>>>::QInstancePtr();
template BSStateMachineCallbackSingleton *& BSTSingletonSDMBase<BSTSDMTraits<BSStateMachineCallbackSingleton, BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>>>::QInstancePtr();
template BSiStateTaggingListenerSingleton *& BSTSingletonSDMBase<BSTSDMTraits<BSiStateTaggingListenerSingleton, BSTSingletonSDMOpStaticBuffer<BSiStateTaggingListenerSingleton>>>::QInstancePtr();
template char * BSTInterpolatorData<NiQuaternion>::QPtr() const;
template unsigned int BSTInterpolatorData<NiPoint3>::QSize() const;
template void BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template BSTArrayConstIterator<SubgraphHandle> BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::begin() const;
template BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayConstIterator<SubgraphHandle> BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::end() const;
template BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::end() const;
