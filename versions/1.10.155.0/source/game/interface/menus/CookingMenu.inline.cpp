// The inline functions and templates of headers that the original's compiler wrote out for CookingMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TutorialEvent;
class __declspec(dllexport) ExamineMenu;
class __declspec(dllexport) WorkbenchMenuBase;
class __declspec(dllexport) BGSConstructibleObject;
class __declspec(dllexport) BGSInventoryItem;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstevent.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/menus/cookingmenu.h"
#include "game/interface/menus/examinemenu.h"
#include "game/interface/menus/workbenchmenubase.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"

template bool operator==<NiAVObject *, BGSKeyword const *>(BSTTuple<NiAVObject *, BGSKeyword const *> const &, BSTTuple<NiAVObject *, BGSKeyword const *> const &);
template unsigned int AddUnique<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator> &, BSTTuple<NiAVObject *, BGSKeyword const *> const &);
template int BSCompare<unsigned int>(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<TutorialEvent> *const &>(unsigned int, unsigned int, BSTEventSink<TutorialEvent> *const &);
template void BSTArray<BGSConstructibleObject *, BSTArrayHeapAllocator>::ConstructItems<BGSConstructibleObject *const &>(unsigned int, unsigned int, BGSConstructibleObject *const &);
template void BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<NiAVObject *, BGSKeyword const *> const &>(unsigned int, unsigned int, BSTTuple<NiAVObject *, BGSKeyword const *> const &);
template void BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::ConstructItems<WorkbenchMenuBase::ModChoiceData const &>(unsigned int, unsigned int, WorkbenchMenuBase::ModChoiceData const &);
template unsigned int Find<BSTEventSink<TutorialEvent> *, ArrayEqualFunctor<BSTEventSink<TutorialEvent> *, BSTEventSink<TutorialEvent> *>, BSTArrayHeapAllocator, BSTEventSink<TutorialEvent> *>(BSTArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<TutorialEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<TutorialEvent> *, BSTEventSink<TutorialEvent> *> const &);
template unsigned int Find<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator, BSTEventSink<TutorialEvent> *>(BSTArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<TutorialEvent> *const &);
template unsigned int Find<BSTTuple<NiAVObject *, BGSKeyword const *>, ArrayEqualFunctor<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTTuple<NiAVObject *, BGSKeyword const *>>, BSTArrayHeapAllocator, BSTTuple<NiAVObject *, BGSKeyword const *>>(BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator> const &, BSTTuple<NiAVObject *, BGSKeyword const *> const &, unsigned int, ArrayEqualFunctor<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTTuple<NiAVObject *, BGSKeyword const *>> const &);
template unsigned int Find<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator, BSTTuple<NiAVObject *, BGSKeyword const *>>(BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator> const &, BSTTuple<NiAVObject *, BGSKeyword const *> const &);
template bool IsInArray<BSTEventSink<TutorialEvent> *, ArrayEqualFunctor<BSTEventSink<TutorialEvent> *, BSTEventSink<TutorialEvent> *>, BSTArrayHeapAllocator, BSTEventSink<TutorialEvent> *>(BSTArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<TutorialEvent> *const &, ArrayEqualFunctor<BSTEventSink<TutorialEvent> *, BSTEventSink<TutorialEvent> *> const &);
template bool IsInArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator, BSTEventSink<TutorialEvent> *>(BSTArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<TutorialEvent> *const &);
template BGSSoundDescriptorForm * BGSDefaultObject::QFormT<BGSSoundDescriptorForm>() const;
template BSTArray<BGSConstructibleObject *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<TutorialEvent> *>::BSTArrayConstIterator(BSTEventSink<TutorialEvent> *const *);
template BSTArrayConstIterator<BGSConstructibleObject *>::BSTArrayConstIterator(BGSConstructibleObject *const *);
template BSTArrayConstIterator<BSTTuple<BGSPerk *, unsigned int>>::BSTArrayConstIterator(BSTTuple<BGSPerk *, unsigned int> const *);
template BSTArrayConstIterator<BSTTuple<NiAVObject *, BGSKeyword const *>>::BSTArrayConstIterator(BSTTuple<NiAVObject *, BGSKeyword const *> const *);
template BSTArrayConstIterator<WorkbenchMenuBase::ModChoiceData>::BSTArrayConstIterator(WorkbenchMenuBase::ModChoiceData const *);
template BSTArrayIterator<BSTEventSink<TutorialEvent> *>::BSTArrayIterator(BSTEventSink<TutorialEvent> **);
template BSTArrayIterator<BGSConstructibleObject *>::BSTArrayIterator(BGSConstructibleObject **);
template BSTArrayIterator<BSTTuple<NiAVObject *, BGSKeyword const *>>::BSTArrayIterator(BSTTuple<NiAVObject *, BGSKeyword const *> *);
template BSTArrayIterator<WorkbenchMenuBase::ModChoiceData>::BSTArrayIterator(WorkbenchMenuBase::ModChoiceData *);
template BSTTuple<NiAVObject *, BGSKeyword const *>::BSTTuple(NiAVObject *const &, BGSKeyword const *const &);
template BSTTuple<NiAVObject *, BGSKeyword const *>::BSTTuple(BSTTuple<NiAVObject *, BGSKeyword const *> const &);
template TMenuFactory<CookingMenu, g_pCookingMenuNameA>::TMenuFactory(void (*)());
template BSTArray<BGSConstructibleObject *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<TutorialEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSConstructibleObject *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<BGSPerk *, unsigned int>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<NiAVObject *, BGSKeyword const *>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<WorkbenchMenuBase::ModChoiceData>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<TutorialEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BGSConstructibleObject *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<NiAVObject *, BGSKeyword const *>>::~BSTArrayIterator();
template BSTArrayIterator<WorkbenchMenuBase::ModChoiceData>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTEventSink<TutorialEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<TutorialEvent> *> const &) const;
template bool BSTArrayConstIterator<BGSConstructibleObject *>::operator!=(BSTArrayConstIterator<BGSConstructibleObject *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<BGSPerk *, unsigned int>>::operator!=(BSTArrayConstIterator<BSTTuple<BGSPerk *, unsigned int>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<NiAVObject *, BGSKeyword const *>>::operator!=(BSTArrayConstIterator<BSTTuple<NiAVObject *, BGSKeyword const *>> const &) const;
template bool BSTArrayConstIterator<WorkbenchMenuBase::ModChoiceData>::operator!=(BSTArrayConstIterator<WorkbenchMenuBase::ModChoiceData> const &) const;
template BSTEventSink<TutorialEvent> *const & BSTArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSConstructibleObject *& BSTArray<BGSConstructibleObject *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<NiAVObject *, BGSKeyword const *> & BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<NiAVObject *, BGSKeyword const *> const & BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template WorkbenchMenuBase::ModChoiceData & BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BGSPerk *, unsigned int> const & BSTArrayConstIterator<BSTTuple<BGSPerk *, unsigned int>>::operator*() const;
template BSTEventSink<TutorialEvent> *& BSTArrayIterator<BSTEventSink<TutorialEvent> *>::operator*() const;
template BGSConstructibleObject *& BSTArrayIterator<BGSConstructibleObject *>::operator*() const;
template BSTTuple<NiAVObject *, BGSKeyword const *> & BSTArrayIterator<BSTTuple<NiAVObject *, BGSKeyword const *>>::operator*() const;
template WorkbenchMenuBase::ModChoiceData & BSTArrayIterator<WorkbenchMenuBase::ModChoiceData>::operator*() const;
template Scaleform::GFx::Movie & Scaleform::Ptr<Scaleform::GFx::Movie>::operator*() const;
template BSTArrayConstIterator<BSTTuple<BGSPerk *, unsigned int>> & BSTArrayConstIterator<BSTTuple<BGSPerk *, unsigned int>>::operator++();
template BSTArrayIterator<BSTEventSink<TutorialEvent> *> & BSTArrayIterator<BSTEventSink<TutorialEvent> *>::operator++();
template BSTArrayIterator<BGSConstructibleObject *> & BSTArrayIterator<BGSConstructibleObject *>::operator++();
template BSTArrayIterator<BSTTuple<NiAVObject *, BGSKeyword const *>> & BSTArrayIterator<BSTTuple<NiAVObject *, BGSKeyword const *>>::operator++();
template BSTArrayIterator<WorkbenchMenuBase::ModChoiceData> & BSTArrayIterator<WorkbenchMenuBase::ModChoiceData>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<TutorialEvent> *, BSTEventSink<TutorialEvent> *>::operator()(BSTEventSink<TutorialEvent> *const &, BSTEventSink<TutorialEvent> *const &) const;
template bool ArrayEqualFunctor<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTTuple<NiAVObject *, BGSKeyword const *>>::operator()(BSTTuple<NiAVObject *, BGSKeyword const *> const &, BSTTuple<NiAVObject *, BGSKeyword const *> const &) const;
template unsigned int BSTArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<TutorialEvent> *const &);
template unsigned int BSTArray<BGSConstructibleObject *, BSTArrayHeapAllocator>::Add(BGSConstructibleObject *const &);
template unsigned int BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::Add(BSTTuple<NiAVObject *, BGSKeyword const *> const &);
template unsigned int BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::Add(WorkbenchMenuBase::ModChoiceData const &);
template unsigned int BSTArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSConstructibleObject *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSConstructibleObject *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::Clear(bool);
template IMenu * TMenuFactory<CookingMenu, g_pCookingMenuNameA>::CreateMenu(UIMessage const &);
template void BSTArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSConstructibleObject *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<TutorialEvent>::Notify(TutorialEvent const &);
template void BSTArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BGSConstructibleObject *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BGSConstructibleObject *, 8>::Swap(BGSConstructibleObject **, BGSConstructibleObject **);
template void BSTArrayInternal::SwapItems<BSTTuple<NiAVObject *, BGSKeyword const *>, 16>::Swap(BSTTuple<NiAVObject *, BGSKeyword const *> *, BSTTuple<NiAVObject *, BGSKeyword const *> *);
template void BSTArrayInternal::SwapItems<WorkbenchMenuBase::ModChoiceData, 56>::Swap(WorkbenchMenuBase::ModChoiceData *, WorkbenchMenuBase::ModChoiceData *);
template BSTArrayIterator<BSTEventSink<TutorialEvent> *> BSTArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSConstructibleObject *> BSTArray<BGSConstructibleObject *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<BGSPerk *, unsigned int>> BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<NiAVObject *, BGSKeyword const *>> BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<WorkbenchMenuBase::ModChoiceData> BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<TutorialEvent> *> BSTArray<BSTEventSink<TutorialEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSConstructibleObject *> BSTArray<BGSConstructibleObject *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTTuple<BGSPerk *, unsigned int>> BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSTTuple<NiAVObject *, BGSKeyword const *>> BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<WorkbenchMenuBase::ModChoiceData> BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::end();
