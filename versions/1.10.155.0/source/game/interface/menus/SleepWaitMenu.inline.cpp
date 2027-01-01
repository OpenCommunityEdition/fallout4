// The inline functions and templates of headers that the original's compiler wrote out for SleepWaitMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace HoursPassed { struct __declspec(dllexport) Event; }
struct __declspec(dllexport) BGSAppPausedEvent;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/interface/menus/sleepwaitmenu.h"
#include "game/interface/menus/sleepwaitmenu.local.h"
#include "shared/events/bgsapppausedevent.h"
#include "shared/misc/lipsynchanimdb.h"

template void BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<HoursPassed::Event> *const &>(unsigned int, unsigned int, BSTEventSink<HoursPassed::Event> *const &);
template unsigned int Find<BSTEventSink<HoursPassed::Event> *, ArrayEqualFunctor<BSTEventSink<HoursPassed::Event> *, BSTEventSink<HoursPassed::Event> *>, BSTArrayHeapAllocator, BSTEventSink<HoursPassed::Event> *>(BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<HoursPassed::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<HoursPassed::Event> *, BSTEventSink<HoursPassed::Event> *> const &);
template unsigned int Find<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator, BSTEventSink<HoursPassed::Event> *>(BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<HoursPassed::Event> *const &);
template bool IsInArray<BSTEventSink<HoursPassed::Event> *, ArrayEqualFunctor<BSTEventSink<HoursPassed::Event> *, BSTEventSink<HoursPassed::Event> *>, BSTArrayHeapAllocator, BSTEventSink<HoursPassed::Event> *>(BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<HoursPassed::Event> *const &, ArrayEqualFunctor<BSTEventSink<HoursPassed::Event> *, BSTEventSink<HoursPassed::Event> *> const &);
template bool IsInArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator, BSTEventSink<HoursPassed::Event> *>(BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<HoursPassed::Event> *const &);
template void BSTGlobalEvent::RegisterSink<BGSAppPausedEvent>(BSTEventSink<BGSAppPausedEvent> *);
template void BSTGlobalEvent::UnregisterSink<BGSAppPausedEvent>(BSTEventSink<BGSAppPausedEvent> *);
template BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<HoursPassed::Event> *>::BSTArrayConstIterator(BSTEventSink<HoursPassed::Event> *const *);
template BSTArrayIterator<BSTEventSink<HoursPassed::Event> *>::BSTArrayIterator(BSTEventSink<HoursPassed::Event> **);
template BSTEventSource<HoursPassed::Event>::BSTEventSource();
template TMenuFactory<SleepWaitMenu, g_pSleepWaitMenuNameA>::TMenuFactory(void (*)());
template BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<HoursPassed::Event> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<HoursPassed::Event> *>::~BSTArrayIterator();
template BSTEventSink<BGSAppPausedEvent>::~BSTEventSink();
template bool BSTArrayConstIterator<BSTEventSink<HoursPassed::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<HoursPassed::Event> *> const &) const;
template BSTEventSink<HoursPassed::Event> *const & BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<HoursPassed::Event> *& BSTArrayIterator<BSTEventSink<HoursPassed::Event> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<HoursPassed::Event> *> & BSTArrayIterator<BSTEventSink<HoursPassed::Event> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<HoursPassed::Event> *, BSTEventSink<HoursPassed::Event> *>::operator()(BSTEventSink<HoursPassed::Event> *const &, BSTEventSink<HoursPassed::Event> *const &) const;
template unsigned int BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<HoursPassed::Event> *const &);
template unsigned int BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template IMenu * TMenuFactory<SleepWaitMenu, g_pSleepWaitMenuNameA>::CreateMenu(UIMessage const &);
template void BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<HoursPassed::Event>::Notify(HoursPassed::Event const &);
template void BSTEventSource<BGSAppPausedEvent>::RegisterSink(BSTEventSink<BGSAppPausedEvent> *);
template void BSTEventSource<HoursPassed::Event>::RegisterSink(BSTEventSink<HoursPassed::Event> *);
template void BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<BGSAppPausedEvent>::UnregisterSink(BSTEventSink<BGSAppPausedEvent> *);
template void BSTEventSource<HoursPassed::Event>::UnregisterSink(BSTEventSink<HoursPassed::Event> *);
template BSTArrayIterator<BSTEventSink<HoursPassed::Event> *> BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<HoursPassed::Event> *> BSTArray<BSTEventSink<HoursPassed::Event> *, BSTArrayHeapAllocator>::end();
