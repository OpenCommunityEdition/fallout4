// The inline functions and templates of headers that the original's compiler wrote out for TerminalMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TerminalMenu;
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }
class __declspec(dllexport) BGSTerminal;
class __declspec(dllexport) BGSHackTerminal;

#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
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
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/interface/menus/terminalmenu.h"
#include "game/interface/menus/terminalmenu.local.h"
#include "game/interface/pipboyinventorydata.h"
#include "game/interface/uimessagedata.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/ai/tescondition.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/objects/bgsterminal.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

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

template BSTSmartPointer<IMessageBoxCallback, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(TerminalMenuUtils::HolotapeSelectionCallback *);
template BSTSmartPointer<REFREventCallbacks::IEventCallback, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(TerminalRunResultsCallback *);
template unsigned int BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>::Add<BGSTerminal::MenuItem const &, BGSTerminal const *>(BGSTerminal::MenuItem const &, BGSTerminal const *);
template unsigned int BGSStoryEventManager::AddEvent<BGSHackTerminal>(BGSHackTerminal const &);
template unsigned int BSCRC32::CRC<void *>(void *const &, unsigned int);
template unsigned int BSCRC32::CRC<void *>(void *const &, unsigned int, BSIntToType<8>);
template void BSTArray<BGSTerminal *, BSTArrayHeapAllocator>::ConstructItems<BGSTerminal *const &>(unsigned int, unsigned int, BGSTerminal *const &);
template void BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::ConstructItems<BSFixedStringCS const &>(unsigned int, unsigned int, BSFixedStringCS const &);
template void BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>::ConstructItems<BGSTerminal::MenuItem const &, BGSTerminal const *>(unsigned int, unsigned int, BGSTerminal::MenuItem const &, BGSTerminal const *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, void *const &, unsigned int &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (void *const &, unsigned int const &)>(void (&)(void *const &, unsigned int const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, void *const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(void *const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template HackingGame::WordMapping && std::move<HackingGame::WordMapping &>(HackingGame::WordMapping &);
template BSScrapArray<BSFixedStringCS>::BSScrapArray();
template BSStaticStringT<21>::BSStaticStringT();
template BSStringT<char, 21, ::FixedLengthMemoryManagementPol>::BSStringT();
template BSTArray<BGSTerminal *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator>::BSTArray();
template BSTDefaultScatterTable<void *, unsigned int>::BSTDefaultScatterTable();
template BSTHashMap<void *, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<void *, unsigned int, BSTDefaultScatterTable<void *, unsigned int>>>::BSTHashMapBase();
template BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTable<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<void *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<void *, unsigned int>::BSTScatterTableDefaultKVStorage(void *const &, unsigned int const &);
template BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, void *const &, unsigned int const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTTuple<BGSTerminal::MenuItem::Flag, TerminalMenu::Mode>::BSTTuple(BGSTerminal::MenuItem::Flag const &, TerminalMenu::Mode const &);
template REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::ConcreteEventCallbackFactory(char const *);
template FixedLengthMemoryManagementPol<char, 21>::FixedLengthMemoryManagementPol();
template TMenuFactory<TerminalMenu, g_pTerminalMenuNameA>::TMenuFactory(void (*)());
template TMenuFactory<TerminalMenuButtons, g_pTerminalMenuButtonsNameA>::TMenuFactory(void (*)());
template BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSFixedStringCS *, BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSStringT<char, 21, ::FixedLengthMemoryManagementPol>::~BSStringT();
template BSTArray<BGSTerminal *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator>::~BSTArray();
template BSTDefaultScatterTable<void *, unsigned int>::~BSTDefaultScatterTable();
template BSTHashMap<void *, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<void *, unsigned int, BSTDefaultScatterTable<void *, unsigned int>>>::~BSTHashMapBase();
template BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTable<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<void *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSmartPointer<IMessageBoxCallback, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::~ConcreteEventCallbackFactory();
template FixedLengthMemoryManagementPol<char, 21>::~FixedLengthMemoryManagementPol();
template void BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template bool Scaleform::Ptr<Scaleform::GFx::Movie>::operator==(Scaleform::GFx::Movie *) const;
template bool BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template TerminalMenu::ListItem & BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>::operator[](unsigned int);
template TerminalMenu::ListItem const & BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template HackingGame::WordMapping & BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator>::operator[](unsigned int);
template HackingGame::WordMapping const & BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSFixedStringCS const & BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template HackingGame::WordBucket & BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator>::operator[](unsigned int);
template HackingGame::WordBucket const & BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<BSStringT<char, 21, ::FixedLengthMemoryManagementPol>, char const *>;
template BGSTerminal::MenuItem const & BSTArrayConstIterator<BGSTerminal::MenuItem>::operator*() const;
template BSFixedStringCS & BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<BGSTerminal::MenuItem> & BSTArrayConstIterator<BGSTerminal::MenuItem>::operator++();
template BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSStaticStringT<21> & BSStaticStringT<21>::operator+=(char const *);
template BSStringT<char, 21, ::FixedLengthMemoryManagementPol> & BSStringT<char, 21, ::FixedLengthMemoryManagementPol>::operator+=(char const *);
template TerminalMenuUtils::HolotapeSelectionCallback * BSTSmartPointerIntrusiveRefCount<TerminalMenuUtils::HolotapeSelectionCallback>::Acquire(TerminalMenuUtils::HolotapeSelectionCallback *);
template TerminalRunResultsCallback * BSTSmartPointerIntrusiveRefCount<TerminalRunResultsCallback>::Acquire(TerminalRunResultsCallback *);
template unsigned int BSTArray<BGSTerminal *, BSTArrayHeapAllocator>::Add(BGSTerminal *const &);
template unsigned int BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator>::Add(HackingGame::WordMapping &&);
template unsigned int BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::Add(BSFixedStringCS const &);
template unsigned int BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Add(BSFixedStringCS const &);
template unsigned int BSTArray<BGSTerminal *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template unsigned __int64 FixedLengthMemoryManagementPol<char, 21>::Allocate(unsigned __int64, char *&);
template BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<BGSTerminal *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, void *const &, unsigned int const &);
template void BSStringT<char, 21, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template IMenu * TMenuFactory<TerminalMenu, g_pTerminalMenuNameA>::CreateMenu(UIMessage const &);
template IMenu * TMenuFactory<TerminalMenuButtons, g_pTerminalMenuButtonsNameA>::CreateMenu(UIMessage const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void FixedLengthMemoryManagementPol<char, 21>::Deallocate(char *&);
template void BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BGSTerminal *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::End() const;
template struct Emit<bool (BGSTerminal::MenuItem::*)() const, &BGSTerminal::MenuItem::ForcesRedraw>;
template bool BSTHashMapBase<BSTHashMapTraits<void *, unsigned int, BSTDefaultScatterTable<void *, unsigned int>>>::GetAt(void *const &, unsigned int &) const;
template BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, void *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(void *const &, unsigned int &) const;
template char const * REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::GetCallbackType() const;
template struct Emit<const char * (BGSTerminal::MenuItem::*)() const, &BGSTerminal::MenuItem::GetDisplayText>;
template BGSTerminal *& BSTArray<BGSTerminal *, BSTArrayHeapAllocator>::GetLast();
template BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template REFREventCallbacks::IEventCallbackFactory * REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::GetNext() const;
template REFREventCallbacks::IEventCallback * BSTSmartPointer<REFREventCallbacks::IEventCallback, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template unsigned int BSTScatterTableDefaultHashPolicy<void *>::Hash(void *const &) const;
template BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSStringT<char, 21, ::FixedLengthMemoryManagementPol>::Init();
template void BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(void *const &, unsigned int const &);
template char const * BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSFixedStringCS const * BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Page const *);
template struct Emit<const TESCondition & (BGSTerminal::BodyTextItem::*)() const, &BGSTerminal::BodyTextItem::QConditions>;
template struct Emit<const TESCondition & (BGSTerminal::MenuItem::*)() const, &BGSTerminal::MenuItem::QConditions>;
template bool BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template struct Emit<const BGSLocalizedString & (BGSTerminal::BodyTextItem::*)() const, &BGSTerminal::BodyTextItem::QItemText>;
template struct Emit<const BGSLocalizedString & (BGSTerminal::MenuItem::*)() const, &BGSTerminal::MenuItem::QItemText>;
template void *const & BSTScatterTableDefaultKVStorage<void *, unsigned int>::QKey() const;
template void *const & BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned __int64 BSStringT<char, 21, ::FixedLengthMemoryManagementPol>::QLength() const;
template unsigned __int64 BSStringT<char, 21, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template struct Emit<unsigned short (BGSTerminal::MenuItem::*)() const, &BGSTerminal::MenuItem::QPapyrusID>;
template struct Emit<const BGSLocalizedString & (BGSTerminal::MenuItem::*)() const, &BGSTerminal::MenuItem::QResponseText>;
template unsigned int BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template char const * BSStringT<char, 21, ::FixedLengthMemoryManagementPol>::QString() const;
template BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template unsigned int const & BSTScatterTableDefaultKVStorage<void *, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<IMessageBoxCallback>::Release(IMessageBoxCallback *);
template void BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTArray<BGSTerminal *, BSTArrayHeapAllocator>::RemoveLast();
template void * BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Reserve();
template struct Emit<bool (BGSTerminal::MenuItem::*)() const, &BGSTerminal::MenuItem::ReturnsToTopLevel>;
template bool BSStringT<char, 21, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template bool BSTHashMapBase<BSTHashMapTraits<void *, unsigned int, BSTDefaultScatterTable<void *, unsigned int>>>::SetAt(void *const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(void *const &, unsigned int const &);
template void BSStringT<char, 21, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 21, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template void REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::SetNext(REFREventCallbacks::IEventCallbackFactory *);
template void BSTScatterTableKernel<BSTScatterTableTraits<void *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<void *, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<void *, unsigned int, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template void BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<HackingGame::WordMapping, 16>::Swap(HackingGame::WordMapping *, HackingGame::WordMapping *);
template void BSTArrayInternal::SwapItems<BSFixedStringCS, 8>::Swap(BSFixedStringCS *, BSFixedStringCS *);
template BSTArrayConstIterator<BGSTerminal::MenuItem> BSTArray<BGSTerminal::MenuItem, BSTArrayHeapAllocator>::begin() const;
template BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayConstIterator<BGSTerminal::MenuItem> BSTArray<BGSTerminal::MenuItem, BSTArrayHeapAllocator>::end() const;
template BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template bool BSTSmartPointer<REFREventCallbacks::IEventCallback, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const BGSTerminal::MenuItem & a0, const BGSTerminal * a1) { ::new (p) TerminalMenu::ListItem(a0, a1); }
#pragma inline_depth()
