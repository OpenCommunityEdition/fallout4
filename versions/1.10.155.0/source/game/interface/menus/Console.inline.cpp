// The inline functions and templates of headers that the original's compiler wrote out for Console.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MenuCursor;
class __declspec(dllexport) ButtonEvent;
class __declspec(dllexport) NiPick;
class __declspec(dllexport) DebugText;
class __declspec(dllexport) ControlMap;
class __declspec(dllexport) Console;
class __declspec(dllexport) ConsoleLog;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bsstringutilities.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/controlmap.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsmenu/debugtext.h"
#include "bsmenu/imenu.h"
#include "bsmenu/menucursor.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/aiprocess.h"
#include "game/interface/menus/console.h"
#include "game/interface/menus/console.local.h"
#include "game/interface/menus/consolelog.h"
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/fileio/tes.h"
#include "shared/misc/gridcell.h"
#include "shared/misc/lipsynchanimdb.h"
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

template unsigned int FindFirstGreaterEqualSorted<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ArrayQuickSortFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, ArrayQuickSortFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &);
template unsigned int FindFirstGreaterEqualSorted<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ArrayQuickSortFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, ArrayQuickSortFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &, bool &);
template unsigned int SortedFind<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ArrayQuickSortFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, ArrayQuickSortFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &);
template unsigned int SortedFind<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int SortedInsert<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ArrayQuickSortFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, ArrayQuickSortFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &);
template unsigned int SortedInsert<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template void BSStringUtilities::SplitString<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>(char const *, char const *, BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator> &, bool);
template BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<ConsoleMacro, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<ConsoleCommand>::BSTArrayConstIterator(ConsoleCommand const *);
template BSTArrayIterator<ConsoleCommand>::BSTArrayIterator(ConsoleCommand *);
template BSTSingletonSDM<ConsoleHotkeyManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<ConsoleHotkeyManager, BSTSingletonSDMOpStaticBuffer<ConsoleHotkeyManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<ConsoleHotkeyManager>::BSTSingletonSDMOpStaticBuffer();
template TMenuFactory<Console, g_pConsoleNameA>::TMenuFactory(void (*)());
template BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<ConsoleMacro, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<ConsoleCommand>::~BSTArrayConstIterator();
template BSTArrayIterator<ConsoleCommand>::~BSTArrayIterator();
template BSTSingletonSDM<ConsoleHotkeyManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<ConsoleHotkeyManager, BSTSingletonSDMOpStaticBuffer<ConsoleHotkeyManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<ConsoleHotkeyManager>::~BSTSingletonSDMOpStaticBuffer();
template bool BSTArrayConstIterator<ConsoleCommand>::operator!=(BSTArrayConstIterator<ConsoleCommand> const &) const;
template ConsoleCommand & BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::operator[](unsigned int);
template ConsoleHotkey & BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>::operator[](unsigned int);
template ConsoleHotkey const & BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template ConsoleMacro & BSTArray<ConsoleMacro, BSTArrayHeapAllocator>::operator[](unsigned int);
template ConsoleMacro const & BSTArray<ConsoleMacro, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template ConsoleCommand & BSTArrayIterator<ConsoleCommand>::operator*() const;
template BSTArrayIterator<ConsoleCommand> & BSTArrayIterator<ConsoleCommand>::operator++();
template int ArrayQuickSortFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &) const;
template unsigned int BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<ConsoleMacro, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ConsoleMacro, BSTArrayHeapAllocator>::Clear(bool);
template IMenu * TMenuFactory<Console, g_pConsoleNameA>::CreateMenu(UIMessage const &);
template void BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ConsoleMacro, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template ConsoleMacro const & BSTArray<ConsoleMacro, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSStringT<char, -1, ::DynamicMemoryManagementPol> & BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::GetFirst();
template struct Emit<unsigned int (Script::*)() const, &Script::GetTextLength>;
template bool BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Insert(unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template struct Emit<unsigned int (*)(unsigned int, unsigned int, unsigned int, unsigned int), &MakeRGBA>;
template void BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<ConsoleMacro, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void * BSTSingletonSDMOpStaticBuffer<ConsoleHotkeyManager>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog, BSTSingletonSDMOpStaticBuffer<ConsoleLog>>>::QInitialized();
template ConsoleHotkeyManager & BSTSingletonSDM<ConsoleHotkeyManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template ConsoleHotkeyManager & BSTSingletonSDMBase<BSTSDMTraits<ConsoleHotkeyManager, BSTSingletonSDMOpStaticBuffer<ConsoleHotkeyManager>>>::QInstance();
template ConsoleHotkeyManager *& BSTSingletonSDMBase<BSTSDMTraits<ConsoleHotkeyManager, BSTSingletonSDMOpStaticBuffer<ConsoleHotkeyManager>>>::QInstancePtr();
template void BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<ConsoleMacro, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<ConsoleMacro, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<ConsoleHotkey, 48>::Swap(ConsoleHotkey *, ConsoleHotkey *);
template void BSTArrayInternal::SwapItems<ConsoleMacro, 48>::Swap(ConsoleMacro *, ConsoleMacro *);
template BSTArrayIterator<ConsoleCommand> BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSStringT<char, -1, ::DynamicMemoryManagementPol>> BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<ConsoleCommand> BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSStringT<char, -1, ::DynamicMemoryManagementPol>> BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::end();
template struct Emit<char * (*)(char *, const char *), &strpbrk>;

#ifdef BETAVERSION
template BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSGUIOverlay *);
template BSGUIOverlay & BSTSmartPointer<BSGUIOverlay, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSGUIOverlay * BSTSmartPointerIntrusiveRefCount<BSGUIOverlay>::Acquire(BSGUIOverlay *);
template ConsoleHotkeyManager * BSTSingletonSDMOpStaticBuffer<ConsoleHotkeyManager>::Create();
template void BSTSingletonSDM<ConsoleHotkeyManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<ConsoleHotkeyManager, BSTSingletonSDMOpStaticBuffer<ConsoleHotkeyManager>>>::InitSDM();
#endif
