// The inline functions and templates of headers that the original's compiler wrote out for Console.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MenuCursor;
class __declspec(dllexport) ButtonEvent;
class __declspec(dllexport) NiPick;
class __declspec(dllexport) DebugText;
class __declspec(dllexport) ControlMap;
class __declspec(dllexport) Console;
class __declspec(dllexport) ConsoleLog;

#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/controlmap.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmenu/debugtext.h"
#include "bsmenu/menucursor.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"
#include "game/interface/menus/console.h"
#include "game/interface/menus/console.local.h"
#include "game/interface/menus/consolelog.h"
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/fileio/tes.h"
#include "shared/misc/gridcell.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bsmenu/bsguioverlay.h"
#include "bssystem/bstsmartpointer.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int SortedFind<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int SortedInsert<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<ConsoleCommand>::BSTArrayConstIterator(ConsoleCommand const *);
template BSTArrayIterator<ConsoleCommand>::BSTArrayIterator(ConsoleCommand *);
template BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<ConsoleCommand>::~BSTArrayConstIterator();
template BSTArrayIterator<ConsoleCommand>::~BSTArrayIterator();
template bool BSTArrayConstIterator<ConsoleCommand>::operator!=(BSTArrayConstIterator<ConsoleCommand> const &) const;
template ConsoleCommand & BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::operator[](unsigned int);
template ConsoleCommand & BSTArrayIterator<ConsoleCommand>::operator*() const;
template BSTArrayIterator<ConsoleCommand> & BSTArrayIterator<ConsoleCommand>::operator++();
template unsigned int BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSStringT<char, -1, ::DynamicMemoryManagementPol> & BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::GetFirst();
template struct Emit<unsigned int (Script::*)() const, &Script::GetTextLength>;
template bool BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Insert(unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template bool BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog, BSTSingletonSDMOpStaticBuffer<ConsoleLog>>>::QInitialized();
template BSTArrayIterator<ConsoleCommand> BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSStringT<char, -1, ::DynamicMemoryManagementPol>> BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<ConsoleCommand> BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSStringT<char, -1, ::DynamicMemoryManagementPol>> BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::end();

#ifdef BETAVERSION
template BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSGUIOverlay *);
template BSGUIOverlay & BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSGUIOverlay * BSTSmartPointerIntrusiveRefCount<BSGUIOverlay>::Acquire(BSGUIOverlay *);
#endif
