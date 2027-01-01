// The inline functions and templates of headers that the original's compiler wrote out for SPECIALMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace SPECIALMenuEvent { struct __declspec(dllexport) NameChangedEvent; }
class __declspec(dllexport) ActorValue;

#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/menus/specialmenu.h"
#include "shared/ai/actorvalue.h"

template void BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *const &);
template unsigned int Find<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, ArrayEqualFunctor<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>(BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *> const &);
template unsigned int Find<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>(BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *const &);
template bool IsInArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, ArrayEqualFunctor<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>(BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *const &, ArrayEqualFunctor<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *> const &);
template bool IsInArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>(BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *const &);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, BSGFxShaderFXTarget, char const[14]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, BSGFxShaderFXTarget &, char const (&)[14]);
template BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>::BSTArrayConstIterator(BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *const *);
template BSTArrayIterator<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>::BSTArrayIterator(BSTEventSink<SPECIALMenuEvent::NameChangedEvent> **);
template BSTEventSource<SPECIALMenuEvent::NameChangedEvent>::BSTEventSource();
template TMenuFactory<SPECIALMenu, g_pSPECIALMenuNameA>::TMenuFactory(void (*)());
template BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *> const &) const;
template BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *const & BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *& BSTArrayIterator<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *> & BSTArrayIterator<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>::operator()(BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *const &, BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template IMenu * TMenuFactory<SPECIALMenu, g_pSPECIALMenuNameA>::CreateMenu(UIMessage const &);
template void BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<SPECIALMenuEvent::NameChangedEvent>::Notify(SPECIALMenuEvent::NameChangedEvent const &);
template void BSTEventSource<SPECIALMenuEvent::NameChangedEvent>::RegisterSink(BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *);
template void BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<SPECIALMenuEvent::NameChangedEvent>::UnregisterSink(BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *);
template BSTArrayIterator<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *> BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *> BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *, BSTArrayHeapAllocator>::end();
