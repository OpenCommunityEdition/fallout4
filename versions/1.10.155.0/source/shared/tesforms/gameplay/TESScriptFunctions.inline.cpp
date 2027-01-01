// The inline functions and templates of headers that the original's compiler wrote out for TESScriptFunctions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/tesforms/gameplay/tesscriptfunctions.local.h"
#include "shared/tesforms/objects/tesobject.h"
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

#ifdef BETAVERSION
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequest *);
#endif
