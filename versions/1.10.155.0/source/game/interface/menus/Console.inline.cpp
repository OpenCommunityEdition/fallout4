// The inline functions and templates of headers that the original's compiler wrote out for Console.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MenuCursor;
class __declspec(dllexport) NiPick;
class __declspec(dllexport) ControlMap;
class __declspec(dllexport) Console;
class __declspec(dllexport) ConsoleLog;

#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/controlmap.h"
#include "bsmenu/menucursor.h"
#include "game/interface/menus/console.h"
#include "game/interface/menus/console.local.h"
#include "game/interface/menus/consolelog.h"
#include "gamebryo/corelibs/nicollision/nipick.h"
#ifdef BETAVERSION
#include "bsmenu/bsguioverlay.h"
#include "bssystem/bstsmartpointer.h"
#endif

template BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::BSTArray<ConsoleCommand, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<ConsoleCommand>::BSTArrayConstIterator(ConsoleCommand const *);
template BSTArrayIterator<ConsoleCommand>::BSTArrayIterator(ConsoleCommand *);
template BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::~BSTArray<ConsoleCommand, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<ConsoleCommand>::~BSTArrayConstIterator<ConsoleCommand>();
template BSTArrayIterator<ConsoleCommand>::~BSTArrayIterator<ConsoleCommand>();
template bool BSTArrayConstIterator<ConsoleCommand>::operator!=(BSTArrayConstIterator<ConsoleCommand> const &) const;
template ConsoleCommand & BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::operator[](unsigned int);
template ConsoleCommand & BSTArrayIterator<ConsoleCommand>::operator*() const;
template BSTArrayIterator<ConsoleCommand> & BSTArrayIterator<ConsoleCommand>::operator++();
template unsigned int BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSStringT<char, -1, DynamicMemoryManagementPol> & BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::GetFirst();
template bool BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog, BSTSingletonSDMOpStaticBuffer<ConsoleLog>>>::QInitialized();
template BSTArrayIterator<ConsoleCommand> BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSStringT<char, -1, DynamicMemoryManagementPol>> BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<ConsoleCommand> BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSStringT<char, -1, DynamicMemoryManagementPol>> BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::end();

#ifdef BETAVERSION
template BSTSmartPointer<BSGUIOverlay, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSGUIOverlay, BSTSmartPointerIntrusiveRefCount>::operator=(BSGUIOverlay *);
template BSGUIOverlay & BSTSmartPointer<BSGUIOverlay, BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSGUIOverlay * BSTSmartPointerIntrusiveRefCount<BSGUIOverlay>::Acquire(BSGUIOverlay *);
#endif
