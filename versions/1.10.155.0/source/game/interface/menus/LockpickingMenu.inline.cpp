// The inline functions and templates of headers that the original's compiler wrote out for LockpickingMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSPickLockEvent;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) NiControllerSequence;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/lockpickingmenu.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/misc/lipsynchanimdb.h"

template unsigned int BGSStoryEventManager::AddEvent<BGSPickLockEvent>(BGSPickLockEvent const &);
template void BSTArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<LocksPicked::Event> *const &>(unsigned int, unsigned int, BSTEventSink<LocksPicked::Event> *const &);
template unsigned int Find<BSTEventSink<LocksPicked::Event> *, ArrayEqualFunctor<BSTEventSink<LocksPicked::Event> *, BSTEventSink<LocksPicked::Event> *>, BSTArrayHeapAllocator, BSTEventSink<LocksPicked::Event> *>(BSTArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LocksPicked::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<LocksPicked::Event> *, BSTEventSink<LocksPicked::Event> *> const &);
template unsigned int Find<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator, BSTEventSink<LocksPicked::Event> *>(BSTArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LocksPicked::Event> *const &);
template bool IsInArray<BSTEventSink<LocksPicked::Event> *, ArrayEqualFunctor<BSTEventSink<LocksPicked::Event> *, BSTEventSink<LocksPicked::Event> *>, BSTArrayHeapAllocator, BSTEventSink<LocksPicked::Event> *>(BSTArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LocksPicked::Event> *const &, ArrayEqualFunctor<BSTEventSink<LocksPicked::Event> *, BSTEventSink<LocksPicked::Event> *> const &);
template bool IsInArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator, BSTEventSink<LocksPicked::Event> *>(BSTArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LocksPicked::Event> *const &);
template BSTArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<LocksPicked::Event> *>::BSTArrayConstIterator(BSTEventSink<LocksPicked::Event> *const *);
template BSTArrayIterator<BSTEventSink<LocksPicked::Event> *>::BSTArrayIterator(BSTEventSink<LocksPicked::Event> **);
template BSTEventSource<LocksPicked::Event>::BSTEventSource();
template TMenuFactory<LockpickingMenu, g_pLockpickingMenuNameA>::TMenuFactory(void (*)());
template BSTArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<LocksPicked::Event> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<LocksPicked::Event> *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTEventSink<LocksPicked::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<LocksPicked::Event> *> const &) const;
template bool BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>::operator!=(BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> const *);
template BSTEventSink<LocksPicked::Event> *const & BSTArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<LocksPicked::Event> *& BSTArrayIterator<BSTEventSink<LocksPicked::Event> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<LocksPicked::Event> *> & BSTArrayIterator<BSTEventSink<LocksPicked::Event> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<LocksPicked::Event> *, BSTEventSink<LocksPicked::Event> *>::operator()(BSTEventSink<LocksPicked::Event> *const &, BSTEventSink<LocksPicked::Event> *const &) const;
template unsigned int BSTArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<LocksPicked::Event> *const &);
template unsigned int BSTArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template IMenu * TMenuFactory<LockpickingMenu, g_pLockpickingMenuNameA>::CreateMenu(UIMessage const &);
template void BSTArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<LocksPicked::Event>::Notify(LocksPicked::Event const &);
template void BSTEventSource<LocksPicked::Event>::RegisterSink(BSTEventSink<LocksPicked::Event> *);
template void BSTArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<LocksPicked::Event>::UnregisterSink(BSTEventSink<LocksPicked::Event> *);
template BSTArrayIterator<BSTEventSink<LocksPicked::Event> *> BSTArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<LocksPicked::Event> *> BSTArray<BSTEventSink<LocksPicked::Event> *, BSTArrayHeapAllocator>::end();
