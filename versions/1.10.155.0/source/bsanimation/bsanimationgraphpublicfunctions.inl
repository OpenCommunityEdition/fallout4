#pragma once
#include "bsanimation/bshkbanimationgraph.h"

inline bool BShkbAnimationGraph::Init(const char * apFilename) { return InitImpl(apFilename); }

inline bool BShkbAnimationGraph::Activate() { return ActivateImpl(); }

inline const BSFixedString & BShkbAnimationGraph::GetProjectName() const { return GetProjectNameImpl(); }

inline void BShkbAnimationGraph::Update(const BSAnimationUpdateData & arUpdateData) { UpdateImpl(arUpdateData); }

inline void BShkbAnimationGraph::BroadcastQueuedEvents(const BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > & arEvents) {
    BroadcastQueuedEventsImpl(arEvents);
}

inline void BShkbAnimationGraph::Generate(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > * apEventQueue) {
    GenerateImpl(apEventQueue);
}

inline void BShkbAnimationGraph::ReceiveChannels(const BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> & arChannelA) {
    ReceiveChannelsImpl(arChannelA);
}

inline bool BShkbAnimationGraph::ReceiveRequest(const BSFixedString & arRequest, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > * apEventQueue) {
    return ReceiveRequestImpl(arRequest, apEventQueue);
}

inline bool BShkbAnimationGraph::ClearCachedEvent(const BSFixedString & arg0) { return ClearCachedEventImpl(arg0); }

inline void BShkbAnimationGraph::PublishChannels(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arChannels) {
    PublishChannelsImpl(arChannels);
}

inline bool BShkbAnimationGraph::QueryAnimations(float afDeltaTime, BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32> & arAnimationsA) const {
    return QueryAnimationsImpl(afDeltaTime, arAnimationsA);
}

inline void BShkbAnimationGraph::SetTarget(NiAVObject & arRoot, const bool abMapBonesC) { SetTargetImpl(arRoot, abMapBonesC); }

inline NiAVObject * BShkbAnimationGraph::GetTarget() const { return GetTargetImpl(); }

inline bool BShkbAnimationGraph::GetState(BSFixedString & arState) const { return GetStateImpl(arState); }

inline bool BShkbAnimationGraph::Save(IAnimationStreamWrite & arWriteTo, bool abSaveClipInfo) const {
    return SaveImpl(arWriteTo, abSaveClipInfo);
}

inline bool BShkbAnimationGraph::Load(IAnimationStreamRead & arReadFrom) { return LoadImpl(arReadFrom); }

inline bool BShkbAnimationGraph::Deactivate(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > * apEventQueue) {
    return DeactivateImpl(apEventQueue);
}

inline const BSFixedString & BShkbAnimationGraph::GetGraphType() const { return GetGraphTypeImpl(); }

inline void BShkbAnimationGraph::SceneGraphChanged() { SceneGraphChangedImpl(); }

inline bool BShkbAnimationGraph::GetRootTransform(NiTransform & arTransf) const { return GetRootTransformImpl(arTransf); }

inline void BShkbAnimationGraph::SyncFromTarget() { SyncFromTargetImpl(); }

inline unsigned __int64 BShkbAnimationGraph::GetHolderID() const { return GetHolderIDImpl(); }

template <class T>
inline bool BShkbAnimationGraph::SetVariable(const BSFixedString &arVarName, const T &arVal) { return SetVariableImpl(arVarName, arVal); }

template <class T>
inline bool BShkbAnimationGraph::GetVariable(const BSFixedString &arVarName, T &arVal) const { return GetVariableImpl(arVarName, arVal); }
