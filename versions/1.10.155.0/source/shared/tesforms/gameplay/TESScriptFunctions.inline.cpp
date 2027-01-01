// The inline functions and templates of headers that the original's compiler wrote out for TESScriptFunctions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "game/magic/modelreferenceeffect.h"
#include "game/magic/referenceeffect.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/tesforms/gameplay/tesscriptfunctions.local.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#endif

template unsigned int BSTArray<TESForm *, BSTArrayHeapAllocator>::Add<TESBoundObject *>(TESBoundObject *);
template unsigned int BGSStoryEventManager::AddEvent<BGSRelationshipChangeRankEvent>(BGSRelationshipChangeRankEvent const &);
template unsigned int BGSStoryEventManager::AddEvent<BGSScriptEvent>(BGSScriptEvent const &);
template void BSTArray<TESForm *, BSTArrayHeapAllocator>::ConstructItems<TESBoundObject *>(unsigned int, unsigned int, TESBoundObject *);
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<DisplayInventoryFunctor>(DisplayInventoryFunctor &) const;
template void BGSInventoryList::ForEach<DisplayInventoryFunctor>(DisplayInventoryFunctor &) const;
template void BGSInventoryList::ForEach<GatherDataFunctor>(GatherDataFunctor &) const;
template void TESObjectREFR::ForEachInventoryItem<DisplayInventoryFunctor>(DisplayInventoryFunctor &, bool) const;
template void TESObjectREFR::ForEachInventoryItem<GatherDataFunctor>(GatherDataFunctor &, bool) const;
template ModelReferenceEffect * ReferenceEffect::InstantiateTransientHitEffect<BGSArtObject, ModelReferenceEffect>(TESObjectREFR *, BGSArtObject *, float, TESObjectREFR *, bool, bool, NiAVObject *, bool);
template bool BShkbAnimationGraph::SetVariable<int>(BSFixedString const &, int const &);
template bool BShkbAnimationGraph::SetVariable<float>(BSFixedString const &, float const &);

#ifdef BETAVERSION
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequest *);
#endif
