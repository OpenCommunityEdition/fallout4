// The inline functions and templates of headers that the original's compiler wrote out for BGSSaveLoadManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSaveLoadThread;
class __declspec(dllexport) BSSaveDataSystemUtilityImage;
class __declspec(dllexport) SaveLoadMessageTypeEvent;
class __declspec(dllexport) hkCommand;
struct __declspec(dllexport) hknpBodyActivationEvent;
struct __declspec(dllexport) hknpEvent;
struct __declspec(dllexport) hknpUnaryBodyEvent;
namespace BSScript { class __declspec(dllexport) BoundScript; }
class __declspec(dllexport) TESTrapListener;
namespace BSScript { class __declspec(dllexport) ObjectBindPolicy; }
class __declspec(dllexport) BGSSaveLoadFileEntry;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) BGSSaveLoadFile;
class __declspec(dllexport) BSSaveDataSystemUtility;
class __declspec(dllexport) BGSSaveLoadManager;
class __declspec(dllexport) BSSaveDataSystemUtilityFile;
class __declspec(dllexport) BSSystemUtility;
class __declspec(dllexport) LoadingMenu;
namespace BSGraphics { class __declspec(dllexport) Renderer; }

#include <new>
#include <windows.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bsstringutilities.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstoptional.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bscore/win32/bsstring_win32.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bshavok/bhkcharproxycontroller.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptboundscript.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptobjectbindpolicy.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystemutilities/bssavedatasystemutility.h"
#include "bssystemutilities/bssavedatasystemutilityfile.h"
#include "bssystemutilities/bssavedatasystemutilityimage.h"
#include "bssystemutilities/bssystemutility.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/playercharacter.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/loadingmenu.h"
#include "game/interface/uiblurmanager.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/bgssaveloadhistory.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/havok/testraplistener.h"
#include "shared/misc/gridcell.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSCRC32::CRC<BGSLocation *>(BGSLocation *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSLocation *>(BGSLocation *const &, unsigned int, BSIntToType<8>);
template void ClearArray<BGSSaveLoadFileEntry, BSTArrayHeapAllocator>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned __int64 const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template void BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::ConstructItems<BGSSaveLoadFileEntry *const &>(unsigned int, unsigned int, BGSSaveLoadFileEntry *const &);
template void BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::ConstructItems<BSStringT<char, -1, ::DynamicMemoryManagementPol> const &>(unsigned int, unsigned int, BSStringT<char, -1, ::DynamicMemoryManagementPol> const &);
template unsigned int Find<BGSSaveLoadFileEntry *, ArrayEqualFunctor<BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *>, BSTArrayHeapAllocator, BGSSaveLoadFileEntry *>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> const &, BGSSaveLoadFileEntry *const &, unsigned int, ArrayEqualFunctor<BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *> const &);
template unsigned int FindFirstGreaterEqualSorted<BGSSaveLoadFileEntry *, int (BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *), BSTArrayHeapAllocator, BGSSaveLoadFileEntry *>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> const &, BGSSaveLoadFileEntry *const &, int (&)(BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *));
template unsigned int FindFirstGreaterEqualSorted<BGSSaveLoadFileEntry *, int (BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *), BSTArrayHeapAllocator, BGSSaveLoadFileEntry *>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> const &, BGSSaveLoadFileEntry *const &, int (&)(BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *), bool &);
template BSContainer::ForEachResult BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSSaveLoadFileEntry>>(BSContainer::ArrayElementDeleter<BGSSaveLoadFileEntry> &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSFixedString>(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BSFixedString &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSFixedString>(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &, BSFixedString &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (BGSLocation *const &, BGSLocation *const &)>(void (&)(BGSLocation *const &, BGSLocation *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, BSFixedString const &)>(void (&)(BSFixedString const &, BSFixedString const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned __int64 const &, NiPointer<CombatObjectBase> const &)>(void (&)(unsigned __int64 const &, NiPointer<CombatObjectBase> const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned __int64 const &, BSFixedString const &)>(void (&)(unsigned __int64 const &, BSFixedString const &), bool);
template void BSTGlobalEvent::Notify<EndLoadGameEvent>(EndLoadGameEvent const &);
template void BSTGlobalEvent::Notify<SaveLoadMessageTypeEvent>(SaveLoadMessageTypeEvent const &);
template bool RemoveFirstEqual<BGSSaveLoadFileEntry *, ArrayEqualFunctor<BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *>, BSTArrayHeapAllocator, BGSSaveLoadFileEntry *>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> &, BGSSaveLoadFileEntry *const &, ArrayEqualFunctor<BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *> const &);
template bool RemoveFirstEqual<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator, BGSSaveLoadFileEntry *>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> &, BGSSaveLoadFileEntry *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> *, unsigned int, BGSLocation *const &, BGSLocation *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned __int64 const &, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtIfNotPresent<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtIfNotPresentImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BGSLocation *const &, BGSLocation *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned __int64 const &, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned int SortedInsert<BGSSaveLoadFileEntry *, int (BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *), BSTArrayHeapAllocator>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> &, BGSSaveLoadFileEntry *const &, int (&)(BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *));
template void BSStringUtilities::Split<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>(char const *, char const *, BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator> &, bool);
template BSContainer::ArrayElementDeleter<BGSSaveLoadFileEntry>::ArrayElementDeleter();
template BSScrapArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>>::BSScrapArray(unsigned int);
template BSScrapArray<NiPointer<bhkCharProxyController>>::BSScrapArray();
template BSScrapArray<BSScript::MergedBoundScript>::BSScrapArray();
template BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *>::BSTArrayConstIterator(BSTEventSink<EndLoadGameEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::BSTArrayConstIterator(BSTEventSink<SaveLoadMessageTypeEvent> *const *);
template BSTArrayConstIterator<BGSSaveLoadFileEntry *>::BSTArrayConstIterator(BGSSaveLoadFileEntry *const *);
template BSTArrayConstIterator<BGSSaveLoadFileEntry *>::BSTArrayConstIterator(BSTArrayConstIterator<BGSSaveLoadFileEntry *> const &);
template BSTArrayConstIterator<NiPointer<bhkCharProxyController>>::BSTArrayConstIterator(NiPointer<bhkCharProxyController> const *);
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *>::BSTArrayIterator(BSTEventSink<EndLoadGameEvent> **);
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::BSTArrayIterator(BSTEventSink<SaveLoadMessageTypeEvent> **);
template BSTArrayIterator<BGSSaveLoadFileEntry *>::BSTArrayIterator(BGSSaveLoadFileEntry **);
template BSTArrayIterator<NiPointer<bhkCharProxyController>>::BSTArrayIterator(NiPointer<bhkCharProxyController> *);
template BSTCommonStaticMessageQueue<BGSSaveLoadThread::AsyncRequest, 8>::BSTCommonStaticMessageQueue();
template BSTDefaultScatterTable<BSFixedString, BSFixedString>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned __int64, NiPointer<CombatObjectBase>>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned __int64, BSFixedString>::BSTDefaultScatterTable();
template BSTHashMap<BSFixedString, BSFixedString, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<unsigned __int64, BSFixedString, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScatterTable<BSFixedString, BSFixedString>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPointer<CombatObjectBase>, BSTDefaultScatterTable<unsigned __int64, NiPointer<CombatObjectBase>>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::BSTHashMapBase();
template BSTMessageQueue<BGSSaveLoadThread::AsyncRequest>::BSTMessageQueue();
template BSTOptional<SaveLoadMessageType>::BSTOptional(SaveLoadMessageType const &);
template BSTScatterTable<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSLocation *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<unsigned int, BSFixedString>::BSTScatterTableDefaultKVStorage(unsigned int const &, BSFixedString const &);
template BSTScatterTableDefaultKVStorage<unsigned __int64, BSFixedString>::BSTScatterTableDefaultKVStorage(unsigned __int64 const &, BSFixedString const &);
template BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BSFixedString const &);
template BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> *, BGSLocation *const &, BGSLocation *const &);
template BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned __int64 const &, BSFixedString const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSet<BGSLocation *, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<BGSLocation *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::BSTSetKeyValuePolicy(BGSLocation *const &, BGSLocation *const &);
template BSTSingletonSDM<CombatObjectSharedSaveLoadManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>::BSTSingletonSDMOpStaticBuffer();
template BSTValueEvent<SaveLoadMessageType>::BSTValueEvent(SaveLoadMessageType const &);
template NiPointer<bhkCharProxyController>::NiPointer(NiPointer<bhkCharProxyController> const &);
template BSTLocklessQueue::ObjMultiProdCons<BGSSaveLoadThread::AsyncRequest, 8, 0>::ObjMultiProdCons();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>::ObjQueueBase();
template BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>::PtrMultiProdCons();
template hkEnum<hkCommand::PrimaryType, unsigned char>::hkEnum();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(BSFixedString *);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> const *);
#endif
template BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSSaveLoadFileEntry *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<NiPointer<bhkCharProxyController>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BGSSaveLoadFileEntry *>::~BSTArrayIterator();
template BSTArrayIterator<NiPointer<bhkCharProxyController>>::~BSTArrayIterator();
template BSTCommonStaticMessageQueue<BGSSaveLoadThread::AsyncRequest, 8>::~BSTCommonStaticMessageQueue();
template BSTDefaultScatterTable<BSFixedString, BSFixedString>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned __int64, NiPointer<CombatObjectBase>>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned __int64, BSFixedString>::~BSTDefaultScatterTable();
template BSTHashMap<BSFixedString, BSFixedString, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<unsigned __int64, BSFixedString, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScatterTable<BSFixedString, BSFixedString>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPointer<CombatObjectBase>, BSTDefaultScatterTable<unsigned __int64, NiPointer<CombatObjectBase>>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::~BSTHashMapBase();
template BSTMessageQueue<BGSSaveLoadThread::AsyncRequest>::~BSTMessageQueue();
template BSTScatterTable<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSLocation *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BSFixedString, BSFixedString>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<CombatObjectBase>>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<unsigned __int64, BSFixedString>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSetBase<BSTSetTraits<BGSLocation *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::~BSTSetKeyValuePolicy();
template BSTSingletonSDM<CombatObjectSharedSaveLoadManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTValueEvent<SaveLoadMessageType>::~BSTValueEvent();
template NiPointer<CombatObjectBase>::~NiPointer();
template NiPointer<bhkCharProxyController>::~NiPointer();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>::~ObjQueueBase();
template BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template void hkEnum<hkCommand::PrimaryType, unsigned char>::operator=(hkCommand::PrimaryType);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSFixedString const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(BGSLocation *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSFixedString const &);
template bool BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *> const &) const;
template bool BSTArrayConstIterator<BGSSaveLoadFileEntry *>::operator!=(BSTArrayConstIterator<BGSSaveLoadFileEntry *> const &) const;
template bool BSTArrayConstIterator<NiPointer<bhkCharProxyController>>::operator!=(BSTArrayConstIterator<NiPointer<bhkCharProxyController>> const &) const;
template bool NiPointer<bhkCharProxyController>::operator!=(bhkCharProxyController *) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template BGSSaveLoadFileEntry *const & BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSStringT<char, -1, ::DynamicMemoryManagementPol> & BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::operator[](unsigned int);
template bhkCharProxyController * NiPointer<bhkCharProxyController>::operator->() const;
template BGSSaveLoadFileEntry *const & BSTArrayConstIterator<BGSSaveLoadFileEntry *>::operator*() const;
template BSTEventSink<EndLoadGameEvent> *& BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *>::operator*() const;
template BSTEventSink<SaveLoadMessageTypeEvent> *& BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::operator*() const;
template BGSSaveLoadFileEntry *& BSTArrayIterator<BGSSaveLoadFileEntry *>::operator*() const;
template NiPointer<bhkCharProxyController> & BSTArrayIterator<NiPointer<bhkCharProxyController>>::operator*() const;
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *> & BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *> & BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::operator++();
template BSTArrayIterator<BGSSaveLoadFileEntry *> & BSTArrayIterator<BGSSaveLoadFileEntry *>::operator++();
template BSTArrayIterator<NiPointer<bhkCharProxyController>> & BSTArrayIterator<NiPointer<bhkCharProxyController>>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator++();
template BSTArrayConstIterator<BGSSaveLoadFileEntry *> & BSTArrayConstIterator<BGSSaveLoadFileEntry *>::operator--();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BGSSaveLoadFileEntry>::operator()(BGSSaveLoadFileEntry *);
template bool ArrayEqualFunctor<BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *>::operator()(BGSSaveLoadFileEntry *const &, BGSSaveLoadFileEntry *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(unsigned __int64 const &, BSFixedString const &) const;
template bhkCharProxyController * NiPointer<bhkCharProxyController>::Acquire(bhkCharProxyController *);
template unsigned int BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::Add(BSStringT<char, -1, ::DynamicMemoryManagementPol> &&);
template void BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>::Add(BGSSaveLoadThread::AsyncRequest *);
template bool BSTSetBase<BSTSetTraits<BGSLocation *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElement(BGSLocation *const &);
template BGSSaveLoadThread::AsyncRequest * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>::AllocObject();
template BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template struct Emit<int (*)(const char *, _SECURITY_ATTRIBUTES *), &BSCreateDirectory>;
template struct Emit<int (*)(const char *), &BSDeleteFile>;
template struct Emit<int (*)(char *, unsigned long *), &BSGetUserName>;
template struct Emit<int (*)(const char *, int), &BSaccess>;
template struct Emit<int (*)(const char *, ...), &BSprintf>;
template BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>::Clear();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BSFixedString const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> *, BGSLocation *const &, BGSLocation *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned __int64 const &, BSFixedString const &);
template BGSSaveLoadThread::AsyncRequest * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>::Consume();
template CombatObjectSharedSaveLoadManager * BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>::Destroy(CombatObjectSharedSaveLoadManager *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>::FreeObject(BGSSaveLoadThread::AsyncRequest *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedString, BSTDefaultScatterTable<unsigned int, BSFixedString>>>::GetAt(unsigned int const &, BSFixedString &) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::GetAt(unsigned __int64 const &, BSFixedString &) const;
template BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, BSFixedString &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned __int64 const &, BSFixedString &) const;
template struct Emit<BGSSaveLoadHistory * (BGSSaveLoadGame::*)(), &BGSSaveLoadGame::GetHistory>;
template BGSSaveLoadFileEntry *& BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::GetLast();
template BSStringT<char, -1, ::DynamicMemoryManagementPol> & BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::GetLast();
template BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> *);
template BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> const *);
template struct Emit<BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> & (BGSSaveLoadManager::*)(), &BGSSaveLoadManager::GetSaveGameList>;
template unsigned int BSTScatterTableDefaultHashPolicy<BGSLocation *>::Hash(BGSLocation *const &) const;
template BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTSingletonSDM<CombatObjectSharedSaveLoadManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>>>::InitSDM();
template bool BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::Insert(unsigned int, BGSSaveLoadFileEntry *const &);
template bool BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::Insert(unsigned int, BSStringT<char, -1, ::DynamicMemoryManagementPol> const &);
template bool BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template void BSTSingletonSDM<CombatObjectSharedSaveLoadManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>>>::KillSDM();
template void BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BGSSaveLoadThread::AsyncRequest * BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>::Next();
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(BGSLocation *const &, BGSLocation *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, BSFixedString const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned __int64 const &, NiPointer<CombatObjectBase> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned __int64 const &, BSFixedString const &);
template void BSTEventSource<EndLoadGameEvent>::Notify(EndLoadGameEvent const &);
template void BSTEventSource<SaveLoadMessageTypeEvent>::Notify(SaveLoadMessageTypeEvent const &);
template bool BSTCommonStaticMessageQueue<BGSSaveLoadThread::AsyncRequest, 8>::Pop(BGSSaveLoadThread::AsyncRequest &);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>::Produce(BGSSaveLoadThread::AsyncRequest *);
template bool BSTCommonStaticMessageQueue<BGSSaveLoadThread::AsyncRequest, 8>::Push(BGSSaveLoadThread::AsyncRequest const &);
template void * BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>::QBuffer();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::QContainsKey(unsigned __int64 const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(unsigned __int64 const &) const;
template UIBlurManager & BSTSingletonSDM<UIBlurManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template UIBlurManager & BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager, BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>::QInstance();
template CombatObjectSharedSaveLoadManager *& BSTSingletonSDMBase<BSTSDMTraits<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>>>::QInstancePtr();
template UIBlurManager *& BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager, BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>::QInstancePtr();
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BSFixedString>::QKey() const;
template unsigned __int64 const & BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<CombatObjectBase>>::QKey() const;
template BGSLocation *const & BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned __int64 const & BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BGSLocation *const & BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::QKey() const;
template struct Emit<const char * (BSSaveDataSystemUtility::SaveDataEntry::*)(), &BSSaveDataSystemUtility::SaveDataEntry::QName>;
template struct Emit<const BSTArray<TESQuest *, BSTArrayHeapAllocator> & (BGSStoryTeller::*)(), &BGSStoryTeller::QRunningQuests>;
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedString, BSTDefaultScatterTable<unsigned int, BSFixedString>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BSFixedString>::QValue() const;
template NiPointer<CombatObjectBase> const & BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<CombatObjectBase>>::QValue() const;
template BGSLocation *const & BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>::QValue() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template NiPointer<CombatObjectBase> const & BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BGSLocation *const & BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::QValue() const;
template BSTArrayIterator<BGSSaveLoadFileEntry *> BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::RBegin();
template BSTArrayIterator<BGSSaveLoadFileEntry *> BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::REnd();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<BSScript::BoundScript>::Release(BSScript::BoundScript *);
template void NiPointer<CombatObjectBase>::Release(CombatObjectBase *);
template void NiPointer<bhkCharProxyController>::Release(bhkCharProxyController *);
template void BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::RemoveAt(unsigned __int64 const &, BSFixedString &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAt(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned __int64 const &, BSFixedString &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(unsigned __int64 const &, BSFixedString &);
template void BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::RemoveLast();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedString, BSTDefaultScatterTable<unsigned int, BSFixedString>>>::SetAt(unsigned int const &, BSFixedString const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::SetAt(unsigned __int64 const &, BSFixedString const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedString, BSTDefaultScatterTable<unsigned int, BSFixedString>>>::SetAtIfNotPresent(unsigned int const &, BSFixedString const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtIfNotPresentImpl(unsigned int const &, BSFixedString const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, BSFixedString const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl(BGSLocation *const &, BGSLocation *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned __int64 const &, BSFixedString const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, BSFixedString>::SetValue(BSFixedString const &);
template void BSTScatterTableDefaultKVStorage<unsigned __int64, BSFixedString>::SetValue(BSFixedString const &);
template void BSTScatterTableEntry<unsigned int, BSFixedString, ::BSTScatterTableDefaultKVStorage>::SetValue(BSFixedString const &);
template void BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>::SetValue(BGSLocation *const &);
template void BSTScatterTableEntry<unsigned __int64, BSFixedString, ::BSTScatterTableDefaultKVStorage>::SetValue(BSFixedString const &);
template void BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::SetValue(BGSLocation *const &);
template void BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>::Sync(BSIntToType<0>);
template bool BSTCommonStaticMessageQueue<BGSSaveLoadThread::AsyncRequest, 8>::TryPop(BGSSaveLoadThread::AsyncRequest &);
template bool BSTCommonStaticMessageQueue<BGSSaveLoadThread::AsyncRequest, 8>::TryPush(BGSSaveLoadThread::AsyncRequest const &);
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *> BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *> BSTArray<BSTEventSink<SaveLoadMessageTypeEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSSaveLoadFileEntry *> BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<bhkCharProxyController>> BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *> BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *> BSTArray<BSTEventSink<SaveLoadMessageTypeEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSSaveLoadFileEntry *> BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<NiPointer<bhkCharProxyController>> BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::end();
template hknpBodyId const * hkArrayBase<hknpBodyId>::end() const;
template struct Emit<const hkArray<hknpBodyId, hkContainerHeapAllocator> & (hknpWorld::*)(), &hknpWorld::getActiveBodies>;

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<BGSLocation *, BGSLocation *, ::BSTSetKeyValuePolicy> const *, unsigned int);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSSaveLoadThread::AsyncRequest(); }
void EmitCall2(void *p) { ::new (p) BSSaveDataSystemUtility::SaveDataEntry(); }
#pragma inline_depth()
