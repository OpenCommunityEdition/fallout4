// The inline functions and templates of headers that the original's compiler wrote out for BGSGameVM.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSCounterStorage;
namespace GameScript { class __declspec(dllexport) FragmentSystem; }
namespace BSScript { class __declspec(dllexport) IStore; }
namespace GameScript { class __declspec(dllexport) Logger; }
namespace GameScript { class __declspec(dllexport) ObjectBindPolicy; }
namespace GameScript { class __declspec(dllexport) Profiler; }
namespace GameScript { struct __declspec(dllexport) StatsEvent; }
namespace GameScript { class __declspec(dllexport) Store; }
namespace BSResource { class __declspec(dllexport) ArchiveFoundStreamCB; }
namespace GameScript { class __declspec(dllexport) HandlePolicy; }
namespace BSScript { struct __declspec(dllexport) ILoader; }
namespace BSScript { struct __declspec(dllexport) IObjectHandlePolicy; }
class __declspec(dllexport) BSMemStorageHeapAllocator;
namespace BSScript { class __declspec(dllexport) SimpleAllocMemoryPagePolicy; }
class __declspec(dllexport) InputEnableLayerDestroyedEvent;
struct __declspec(dllexport) PositionPlayerEvent;
namespace GameScript { class __declspec(dllexport) DelayFunctor; }

#include <functional>
#include <memory>
#include <xtr1common>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstfreelist.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallsharedarray.h"
#include "bscore/bsttuple.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bslog.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresource.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptboundscript.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptevents.h"
#include "bsscript/bsscriptiloader.h"
#include "bsscript/bsscriptistore.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptmemorypagepolicy.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptutilities.h"
#include "bsscript/bsscriptvariable.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsmemstorage.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/bgsplayerevents.h"
#include "game/magic/magictarget.h"
#include "game/script/bgsgamescriptargumenthelpers.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamescriptevents.h"
#include "game/script/bgsgamescriptfragmentsystem.h"
#include "game/script/bgsgamescripthandlepolicy.h"
#include "game/script/bgsgamescriptlogger.h"
#include "game/script/bgsgamescriptobjectbindpolicy.h"
#include "game/script/bgsgamescriptprofiler.h"
#include "game/script/bgsgamescriptstore.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "game/script/bgsgamevm.local.h"
#include "game/script/eventhandlers/bgsgamescriptbasiceventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptcombateventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptcustomeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptdistanceeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptfragmenteventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptinventoryeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptloseventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptmenueventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptpathingcallbackmgr.h"
#include "game/script/eventhandlers/bgsgamescriptsleepeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptteleporteventhandler.h"
#include "game/script/eventhandlers/bgsgamescripttimereventhandler.h"
#include "game/script/eventhandlers/bgsgamescripttrackedstatseventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptwaiteventhandler.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tes.h"
#include "shared/misc/gridcell.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESObjectREFR)(const TESObjectREFR *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESObjectREFR>;
void (*pBSScript_Internal_BindCObject_TESObjectREFR)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESObjectREFR *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESObjectREFR>;
template BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction(GameScript::SingleSimpleArgument<unsigned int> const &);
template BSTSmartPointer<BSScript::IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BaseCallbackAdapter *);
template BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> &);
template BSTSmartPointer<BSScript::IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(EventCallbackAdapter *);
template BSTSmartPointer<BSScript::IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(LatentCallback *);
template BSTSmartPointer<BSScript::IStore, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::Store *);
template unsigned int BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Add<BSScript::Object *>(BSScript::Object *);
template bool BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::Allocate<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>(BSTFreeListElem<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>> *&, BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>);
template void BSSwap<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy> *>(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy> *&, BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy> *&);
template void BSSwap<BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>> *>(BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>> *&, BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>> *&);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::ErrorLogger *, BSTDefaultScatterTable<BSFixedString, BSScript::ErrorLogger *>>>::ClearEach<UserLogDeleteFunctor>(UserLogDeleteFunctor &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<UserLogDeleteFunctor>(UserLogDeleteFunctor &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTFreeListElem<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::ConstructElem<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>);
template void BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<GameScript::StatsEvent> *const &>(unsigned int, unsigned int, BSTEventSink<GameScript::StatsEvent> *const &);
template GameScript::BasicEventHandler * BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>::Create<GameVM *>(GameVM *);
template GameScript::FragmentEventHandler * BSTSingletonSDMOpStaticBuffer<GameScript::FragmentEventHandler>::Create<GameVM *>(GameVM *);
template GameScript::InventoryEventHandler * BSTSingletonSDMOpStaticBuffer<GameScript::InventoryEventHandler>::Create<GameVM *>(GameVM *);
template GameScript::TimerEventHandler * BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>::Create<GameVM *>(GameVM *);
template std::function<bool (BSScrapArray<BSScript::Variable> &)> BSCore::CreateThreadScrapFunction<bool (BSScrapArray<BSScript::Variable> &), GameScript::SingleSimpleArgument<unsigned int> const &>(GameScript::SingleSimpleArgument<unsigned int> const &);
template unsigned int Find<BSTEventSink<GameScript::StatsEvent> *, ArrayEqualFunctor<BSTEventSink<GameScript::StatsEvent> *, BSTEventSink<GameScript::StatsEvent> *>, BSTArrayHeapAllocator, BSTEventSink<GameScript::StatsEvent> *>(BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<GameScript::StatsEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<GameScript::StatsEvent> *, BSTEventSink<GameScript::StatsEvent> *> const &);
template unsigned int Find<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator, BSTEventSink<GameScript::StatsEvent> *>(BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<GameScript::StatsEvent> *const &);
template void BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::ForEach<ForEachCounter<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>>(ForEachCounter<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>> &) const;
template void ActiveEffectList::ForEach<EffectEventRelayFunctor>(EffectEventRelayFunctor &);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::ErrorLogger *, BSTDefaultScatterTable<BSFixedString, BSScript::ErrorLogger *>>>::ForEach<SaveUserLogFunctor>(SaveUserLogFunctor &) const;
template void MagicTarget::ForEachActiveEffect<EffectEventRelayFunctor>(EffectEventRelayFunctor &);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<SaveUserLogFunctor>(SaveUserLogFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSScript::ErrorLogger *>(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, BSScript::ErrorLogger *&) const;
template void BSTSingletonSDM<GameScript::BasicEventHandler, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<GameVM *>(GameVM *);
template void BSTSingletonSDM<GameScript::FragmentEventHandler, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<GameVM *>(GameVM *);
template void BSTSingletonSDM<GameScript::InventoryEventHandler, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<GameVM *>(GameVM *);
template void BSTSingletonSDM<GameScript::TimerEventHandler, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<GameVM *>(GameVM *);
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::BasicEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>>>::InitSDM<GameVM *>(GameVM *);
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::FragmentEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::FragmentEventHandler>>>::InitSDM<GameVM *>(GameVM *);
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::InventoryEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::InventoryEventHandler>>>::InitSDM<GameVM *>(GameVM *);
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::TimerEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>>>::InitSDM<GameVM *>(GameVM *);
template bool IsInArray<BSTEventSink<GameScript::StatsEvent> *, ArrayEqualFunctor<BSTEventSink<GameScript::StatsEvent> *, BSTEventSink<GameScript::StatsEvent> *>, BSTArrayHeapAllocator, BSTEventSink<GameScript::StatsEvent> *>(BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<GameScript::StatsEvent> *const &, ArrayEqualFunctor<BSTEventSink<GameScript::StatsEvent> *, BSTEventSink<GameScript::StatsEvent> *> const &);
template bool IsInArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator, BSTEventSink<GameScript::StatsEvent> *>(BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<GameScript::StatsEvent> *const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount> const &)>(void (&)(unsigned int const &, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount> const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount> const &)>(void (&)(unsigned int const &, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount> const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount> const &)>(void (&)(unsigned int const &, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount> const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount> const &)>(void (&)(unsigned int const &, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount> const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount> const &)>(void (&)(unsigned int const &, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount> const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount> const &)>(void (&)(unsigned int const &, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount> const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, BSScript::ErrorLogger *const &)>(void (&)(BSFixedString const &, BSScript::ErrorLogger *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned __int64 const &, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> const &)>(void (&)(unsigned __int64 const &, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned __int64 const &, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>> const &)>(void (&)(unsigned __int64 const &, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>> const &), bool);
template void BSScript::ErrorLogger::PostError<char const[16]>(char const (&)[16], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[18]>(char const (&)[18], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[21]>(char const (&)[21], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[22]>(char const (&)[22], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[25]>(char const (&)[25], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[26]>(char const (&)[26], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[37]>(char const (&)[37], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[44]>(char const (&)[44], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[45]>(char const (&)[45], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[50]>(char const (&)[50], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[54]>(char const (&)[54], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[56]>(char const (&)[56], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[57]>(char const (&)[57], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[67]>(char const (&)[67], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[72]>(char const (&)[72], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[89]>(char const (&)[89], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[101]>(char const (&)[101], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[109]>(char const (&)[109], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const[15]>(char const (&)[15], BSScript::ErrorLogger::Severity);
template void BSScript::ErrorLogger::PostError<char const *>(char const *const &, BSScript::ErrorLogger::Severity);
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[83]>(char const (&)[83], unsigned int, BSScript::ErrorLogger::Severity) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, BSScript::ErrorLogger *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, BSScript::ErrorLogger *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template GameScript::SingleSimpleArgument<unsigned int> const & std::forward<GameScript::SingleSimpleArgument<unsigned int> const &>(GameScript::SingleSimpleArgument<unsigned int> const &);
template BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy> *&& std::move<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy> *&>(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy> *&);
template BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>> *&& std::move<BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>> *&>(BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>> *&);
template BSMemStorageAllocated<BSMemStorageHeapAllocator>::BSMemStorageAllocated(unsigned __int64);
template BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<BSFixedString, unsigned __int64>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<unsigned __int64, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<GameScript::StatsEvent> *>::BSTArrayConstIterator(BSTEventSink<GameScript::StatsEvent> *const *);
template BSTArrayIterator<BSTEventSink<GameScript::StatsEvent> *>::BSTArrayIterator(BSTEventSink<GameScript::StatsEvent> **);
template BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::BSTCommonLLMessageQueue(BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>> *);
template BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::BSTCommonMessageQueue();
template BSTDefaultScatterTable<unsigned int, BSLog *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, BSLog *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, BSScript::ErrorLogger *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned __int64, unsigned int>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned __int64, BSLog *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>>::BSTDefaultScatterTable();
template BSTEventSource<GameScript::StatsEvent>::BSTEventSource();
template BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::BSTFreeList();
template BSTFreeListElem<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::BSTFreeListElem();
template BSTHashMap<unsigned int, BSLog *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BSFixedString, BSLog *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BSFixedString, BSScript::ErrorLogger *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<unsigned __int64, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<unsigned __int64, BSLog *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSLog *, BSTDefaultScatterTable<unsigned int, BSLog *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSLog *, BSTDefaultScatterTable<BSFixedString, BSLog *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::ErrorLogger *, BSTDefaultScatterTable<BSFixedString, BSScript::ErrorLogger *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, unsigned int, BSTDefaultScatterTable<unsigned __int64, unsigned int>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSLog *, BSTDefaultScatterTable<unsigned __int64, BSLog *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, BSTDefaultScatterTable<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, BSTDefaultScatterTable<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>>>>::BSTHashMapBase();
template BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::BSTMessageQueue();
template BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTable<unsigned int, BSLog *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BSFixedString, BSLog *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<unsigned __int64, BSLog *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSLog *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSLog *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSLog *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSLog *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSLog *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSLog *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::ErrorLogger *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, BSScript::ErrorLogger *const &);
template BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSScript::ErrorLogger *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSLog *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSLog *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSLog *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSLog *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSLog *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSLog *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSLog *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSLog *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSLog *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonImplicit<ScriptFoundCallback>::BSTSingletonImplicit();
template BSTSingletonSDM<GameVM, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameVM, BSTSingletonSDMOpStaticBuffer<GameVM>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameVM>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSScript::IStore, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>, 512>::BSTStaticFreeList();
template ForEachCounter<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::ForEachCounter();
template std::_Unique_ptr_base<BaseCallbackAdapter, std::default_delete<BaseCallbackAdapter>, 1>::_Unique_ptr_base(BaseCallbackAdapter *);
template std::default_delete<BaseCallbackAdapter>::default_delete();
template std::unique_ptr<BaseCallbackAdapter, std::default_delete<BaseCallbackAdapter>>::unique_ptr();
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> *, BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSMemStorageAllocated<BSMemStorageHeapAllocator>::~BSMemStorageAllocated();
template BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>::~BSScrapArray();
template BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSScript::Internal::ReadableStringTable::StringEntry, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<unsigned __int64, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<GameScript::StatsEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<GameScript::StatsEvent> *>::~BSTArrayIterator();
template BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::~BSTCommonLLMessageQueue();
template BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::~BSTCommonMessageQueue();
template BSTDefaultScatterTable<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, BSScript::ErrorLogger *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned __int64, unsigned int>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>>::~BSTDefaultScatterTable();
template BSTEventSink<BSScript::StatsEvent>::~BSTEventSink();
template BSTEventSink<TESFormDeleteEvent>::~BSTEventSink();
template BSTEventSink<TESFormIDRemapEvent>::~BSTEventSink();
template BSTEventSink<TESInitScriptEvent>::~BSTEventSink();
template BSTEventSink<TESResolveNPCTemplatesEvent>::~BSTEventSink();
template BSTEventSink<TESUniqueIDChangeEvent>::~BSTEventSink();
template BSTEventSink<InputEnableLayerDestroyedEvent>::~BSTEventSink();
template BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::~BSTFreeList();
template BSTFreeListElem<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::~BSTFreeListElem();
template BSTHashMap<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSFixedString, BSScript::ErrorLogger *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<unsigned __int64, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::ErrorLogger *, BSTDefaultScatterTable<BSFixedString, BSScript::ErrorLogger *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, unsigned int, BSTDefaultScatterTable<unsigned __int64, unsigned int>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, BSTDefaultScatterTable<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, BSTDefaultScatterTable<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>>>>::~BSTHashMapBase();
template BSTMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::~BSTMessageQueue();
template BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>::~BSTObjectArena();
template BSTScatterTable<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::ErrorLogger *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonImplicit<ScriptFoundCallback>::~BSTSingletonImplicit();
template BSTSingletonSDM<GameVM, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameVM, BSTSingletonSDMOpStaticBuffer<GameVM>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameVM>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>::~BSTSmallSharedArray();
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSScript::IStore, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>, 512>::~BSTStaticFreeList();
template std::unique_ptr<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>, std::default_delete<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>>>::~unique_ptr();
template std::unique_ptr<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>, std::default_delete<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>>>::~unique_ptr();
template std::unique_ptr<BaseCallbackAdapter, std::default_delete<BaseCallbackAdapter>>::~unique_ptr();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template void BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>::operator delete(void *);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSScript::IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSScript::IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSScript::IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<BSScript::IStore, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSScript::IStore, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSScript::IStore, ::BSTSmartPointerIntrusiveRefCount> &&);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSScript::ErrorLogger *const &);
template bool BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<REFREventCallbacks::IEventCallback, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSScript::IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSScript::IStackCallbackFunctor const *) const;
template bool BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BSTEventSink<GameScript::StatsEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<GameScript::StatsEvent> *> const &) const;
template bool BSTSmartPointer<BSScript::IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSScript::IStackCallbackFunctor const *) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTEventSink<GameScript::StatsEvent> *const & BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BaseCallbackAdapter * std::unique_ptr<BaseCallbackAdapter, std::default_delete<BaseCallbackAdapter>>::operator->() const;
template BSTEventSink<GameScript::StatsEvent> *& BSTArrayIterator<BSTEventSink<GameScript::StatsEvent> *>::operator*() const;
template GameScript::DelayFunctor & BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template REFREventCallbacks::IEventCallback & BSTSmartPointer<REFREventCallbacks::IEventCallback, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSScript::IStackCallbackFunctor & BSTSmartPointer<BSScript::IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BaseCallbackAdapter & std::unique_ptr<BaseCallbackAdapter, std::default_delete<BaseCallbackAdapter>>::operator*() const;
template BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> & BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayIterator<BSTEventSink<GameScript::StatsEvent> *> & BSTArrayIterator<BSTEventSink<GameScript::StatsEvent> *>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<BSTEventSink<GameScript::StatsEvent> *, BSTEventSink<GameScript::StatsEvent> *>::operator()(BSTEventSink<GameScript::StatsEvent> *const &, BSTEventSink<GameScript::StatsEvent> *const &) const;
template BSContainer::ForEachResult ForEachCounter<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> const &);
template void std::_Func_class<void, BSFixedString &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(BSFixedString &) const;
template bool std::_Func_class<bool, BSScrapArray<BSScript::Variable> &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(BSScrapArray<BSScript::Variable> &) const;
template void std::default_delete<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>>::operator()(BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry> *) const;
template void std::default_delete<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>>::operator()(BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1> *) const;
template void std::default_delete<BaseCallbackAdapter>::operator()(BaseCallbackAdapter *) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(BSFixedString const &, BSScript::ErrorLogger *const &) const;
template GameScript::Store * BSTSmartPointerIntrusiveRefCount<GameScript::Store>::Acquire(GameScript::Store *);
template unsigned int BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<GameScript::StatsEvent> *const &);
template unsigned int BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSScript::Internal::ReadableStringTable::StringEntry, BSScrapArrayAllocator>::Clear(bool);
template void BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>::Clear(bool);
template void BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSScript::ErrorLogger *const &);
template GameScript::CombatEventHandler * BSTSingletonSDMOpStaticBuffer<GameScript::CombatEventHandler>::Create();
template GameScript::CustomEventHandler * BSTSingletonSDMOpStaticBuffer<GameScript::CustomEventHandler>::Create();
template GameScript::DistanceEventHandler * BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>::Create();
template GameScript::LOSEventHandler * BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler>::Create();
template GameScript::MenuEventHandler * BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>::Create();
template GameScript::PathingCallbackMgr * BSTSingletonSDMOpStaticBuffer<GameScript::PathingCallbackMgr>::Create();
template GameScript::SleepEventHandler * BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>::Create();
template GameScript::TeleportEventHandler * BSTSingletonSDMOpStaticBuffer<GameScript::TeleportEventHandler>::Create();
template GameScript::TrackedStatsEventHandler * BSTSingletonSDMOpStaticBuffer<GameScript::TrackedStatsEventHandler>::Create();
template GameScript::WaitEventHandler * BSTSingletonSDMOpStaticBuffer<GameScript::WaitEventHandler>::Create();
template void BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::Deallocate(BSTFreeListElem<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>> *&);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>::Destroy(GameScript::BasicEventHandler *);
template void BSTSingletonSDMOpStaticBuffer<GameScript::CombatEventHandler>::Destroy(GameScript::CombatEventHandler *);
template void BSTSingletonSDMOpStaticBuffer<GameScript::CustomEventHandler>::Destroy(GameScript::CustomEventHandler *);
template void BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>::Destroy(GameScript::DistanceEventHandler *);
template void BSTSingletonSDMOpStaticBuffer<GameScript::FragmentEventHandler>::Destroy(GameScript::FragmentEventHandler *);
template void BSTSingletonSDMOpStaticBuffer<GameScript::InventoryEventHandler>::Destroy(GameScript::InventoryEventHandler *);
template void BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler>::Destroy(GameScript::LOSEventHandler *);
template void BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>::Destroy(GameScript::MenuEventHandler *);
template void BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>::Destroy(GameScript::SleepEventHandler *);
template void BSTSingletonSDMOpStaticBuffer<GameScript::TeleportEventHandler>::Destroy(GameScript::TeleportEventHandler *);
template void BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>::Destroy(GameScript::TimerEventHandler *);
template void BSTSingletonSDMOpStaticBuffer<GameScript::TrackedStatsEventHandler>::Destroy(GameScript::TrackedStatsEventHandler *);
template void BSTSingletonSDMOpStaticBuffer<GameScript::WaitEventHandler>::Destroy(GameScript::WaitEventHandler *);
template void BSTFreeListElem<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::DestructElem();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSScript::Internal::ReadableStringTable::StringEntry, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::DoAllocate(BSTFreeListElem<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>> *&);
template void BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::DoDeallocate(BSTFreeListElem<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>> *&);
template bool BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::DoTryPop(BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> &);
template bool BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::DoTryPop(BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> &);
template bool BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::DoTryPush(BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::DoTryPush(BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> & BSTFreeListElem<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::Elem();
template BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::ErrorLogger *, BSTDefaultScatterTable<BSFixedString, BSScript::ErrorLogger *>>>::GetAt(BSFixedString const &, BSScript::ErrorLogger *&) const;
template BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, BSScript::ErrorLogger *&) const;
template BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTFreeList<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::Init(unsigned int, BSTFreeListElem<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>> *);
template void BSTSingletonSDM<GameScript::CombatEventHandler, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<GameScript::CustomEventHandler, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<GameScript::DistanceEventHandler, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<GameScript::LOSEventHandler, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<GameScript::MenuEventHandler, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<GameScript::PathingCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<GameScript::SleepEventHandler, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<GameScript::TeleportEventHandler, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<GameScript::TrackedStatsEventHandler, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<GameScript::WaitEventHandler, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::CombatEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::CombatEventHandler>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::CustomEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::CustomEventHandler>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::LOSEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::MenuEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::PathingCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::PathingCallbackMgr>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::SleepEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::TeleportEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TeleportEventHandler>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::TrackedStatsEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TrackedStatsEventHandler>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::WaitEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::WaitEventHandler>>>::InitSDM();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTSingletonSDM<GameScript::BasicEventHandler, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<GameScript::CombatEventHandler, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<GameScript::CustomEventHandler, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<GameScript::DistanceEventHandler, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<GameScript::FragmentEventHandler, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<GameScript::InventoryEventHandler, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<GameScript::LOSEventHandler, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<GameScript::MenuEventHandler, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<GameScript::SleepEventHandler, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<GameScript::TeleportEventHandler, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<GameScript::TimerEventHandler, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<GameScript::TrackedStatsEventHandler, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<GameScript::WaitEventHandler, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::BasicEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::CombatEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::CombatEventHandler>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::CustomEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::CustomEventHandler>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::FragmentEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::FragmentEventHandler>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::InventoryEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::InventoryEventHandler>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::LOSEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::MenuEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::SleepEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::TeleportEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TeleportEventHandler>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::TimerEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::TrackedStatsEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TrackedStatsEventHandler>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::WaitEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::WaitEventHandler>>>::KillSDM();
template void BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, BSScript::ErrorLogger *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned __int64 const &, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned __int64 const &, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>> const &);
template void BSTEventSource<GameScript::StatsEvent>::Notify(GameScript::StatsEvent const &);
template char const * BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const * BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::Pop(BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> &);
template bool BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::Push(BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> const &);
template void * BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::CombatEventHandler>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::CustomEventHandler>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::FragmentEventHandler>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::InventoryEventHandler>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::PathingCallbackMgr>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::TeleportEventHandler>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::TrackedStatsEventHandler>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::WaitEventHandler>::QBuffer();
template unsigned int ForEachCounter<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::QCount() const;
template bool BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>::QEmpty() const;
template GameScript::BasicEventHandler & BSTSingletonSDM<GameScript::BasicEventHandler, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template GameScript::CombatEventHandler & BSTSingletonSDM<GameScript::CombatEventHandler, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template GameScript::CustomEventHandler & BSTSingletonSDM<GameScript::CustomEventHandler, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template GameScript::FragmentEventHandler & BSTSingletonSDM<GameScript::FragmentEventHandler, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template GameScript::InventoryEventHandler & BSTSingletonSDM<GameScript::InventoryEventHandler, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template GameScript::MenuEventHandler & BSTSingletonSDM<GameScript::MenuEventHandler, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template GameScript::PathingCallbackMgr & BSTSingletonSDM<GameScript::PathingCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template GameScript::SleepEventHandler & BSTSingletonSDM<GameScript::SleepEventHandler, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template GameScript::TeleportEventHandler & BSTSingletonSDM<GameScript::TeleportEventHandler, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template GameScript::TrackedStatsEventHandler & BSTSingletonSDM<GameScript::TrackedStatsEventHandler, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template GameScript::WaitEventHandler & BSTSingletonSDM<GameScript::WaitEventHandler, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template GameScript::BasicEventHandler & BSTSingletonSDMBase<BSTSDMTraits<GameScript::BasicEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>>>::QInstance();
template GameScript::CombatEventHandler & BSTSingletonSDMBase<BSTSDMTraits<GameScript::CombatEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::CombatEventHandler>>>::QInstance();
template GameScript::CustomEventHandler & BSTSingletonSDMBase<BSTSDMTraits<GameScript::CustomEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::CustomEventHandler>>>::QInstance();
template GameScript::FragmentEventHandler & BSTSingletonSDMBase<BSTSDMTraits<GameScript::FragmentEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::FragmentEventHandler>>>::QInstance();
template GameScript::InventoryEventHandler & BSTSingletonSDMBase<BSTSDMTraits<GameScript::InventoryEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::InventoryEventHandler>>>::QInstance();
template GameScript::MenuEventHandler & BSTSingletonSDMBase<BSTSDMTraits<GameScript::MenuEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>>>::QInstance();
template GameScript::PathingCallbackMgr & BSTSingletonSDMBase<BSTSDMTraits<GameScript::PathingCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::PathingCallbackMgr>>>::QInstance();
template GameScript::SleepEventHandler & BSTSingletonSDMBase<BSTSDMTraits<GameScript::SleepEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>>>::QInstance();
template GameScript::TeleportEventHandler & BSTSingletonSDMBase<BSTSDMTraits<GameScript::TeleportEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TeleportEventHandler>>>::QInstance();
template GameScript::TrackedStatsEventHandler & BSTSingletonSDMBase<BSTSDMTraits<GameScript::TrackedStatsEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TrackedStatsEventHandler>>>::QInstance();
template GameScript::WaitEventHandler & BSTSingletonSDMBase<BSTSDMTraits<GameScript::WaitEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::WaitEventHandler>>>::QInstance();
template GameScript::BasicEventHandler *& BSTSingletonSDMBase<BSTSDMTraits<GameScript::BasicEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::BasicEventHandler>>>::QInstancePtr();
template GameScript::TeleportEventHandler *& BSTSingletonSDMBase<BSTSDMTraits<GameScript::TeleportEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TeleportEventHandler>>>::QInstancePtr();
template GameScript::TrackedStatsEventHandler *& BSTSingletonSDMBase<BSTSDMTraits<GameScript::TrackedStatsEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::TrackedStatsEventHandler>>>::QInstancePtr();
template GameScript::WaitEventHandler *& BSTSingletonSDMBase<BSTSDMTraits<GameScript::WaitEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::WaitEventHandler>>>::QInstancePtr();
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::ErrorLogger *>::QKey() const;
template unsigned __int64 const & BSTScatterTableDefaultKVStorage<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned __int64 const & BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::ErrorLogger *, BSTDefaultScatterTable<BSFixedString, BSScript::ErrorLogger *>>>::QSize() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned __int64, unsigned int, BSTDefaultScatterTable<unsigned __int64, unsigned int>>>::QSize() const;
template unsigned int BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<unsigned int, BSLog *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSLog *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSLog *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PackageFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::SceneFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments, ::BSTSmartPointerIntrusiveRefCount>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, BSLog *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSLog *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSLog *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned __int64, BSLog *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSLog *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSLog *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSScript::ErrorLogger *const & BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::ErrorLogger *>::QValue() const;
template BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>> const & BSTScatterTableDefaultKVStorage<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>>::QValue() const;
template BSScript::ErrorLogger *const & BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>> const & BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>>, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<BSScript::IStore>::Release(BSScript::IStore *);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::ErrorLogger *, BSTDefaultScatterTable<BSFixedString, BSScript::ErrorLogger *>>>::Remove(BSFixedString const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &);
template void BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>::RemoveHeadPage(bool);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(BSFixedString const &);
template void * BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSScript::ErrorLogger *, BSTDefaultScatterTable<BSFixedString, BSScript::ErrorLogger *>>>::SetAt(BSFixedString const &, BSScript::ErrorLogger *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, BSScript::ErrorLogger *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::ErrorLogger *>::SetValue(BSScript::ErrorLogger *const &);
template void BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSScript::ErrorLogger *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::Swap(BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>> &);
template void BSTSetBase<BSTSetTraits<BSFixedString, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::Swap(BSTSetBase<BSTSetTraits<BSFixedString, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>> &);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::SwapImpl(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>> &);
template bool BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::TryLock() const;
template bool BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::TryPop(BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> &);
template bool BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::TryPush(BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>>::Unlock() const;
template void std::unique_ptr<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>, std::default_delete<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>>>::_Delete();
template void std::unique_ptr<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>, std::default_delete<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>>>::_Delete();
template void std::unique_ptr<BaseCallbackAdapter, std::default_delete<BaseCallbackAdapter>>::_Delete();
template bool std::_Func_class<void, BSFixedString &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Empty() const;
template BSTArrayIterator<BSTEventSink<GameScript::StatsEvent> *> BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<BSTEventSink<GameScript::StatsEvent> *> BSTArray<BSTEventSink<GameScript::StatsEvent> *, BSTArrayHeapAllocator>::end();
template BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::end() const;
template std::default_delete<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>> & std::_Unique_ptr_base<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>, std::default_delete<BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>>, 1>::get_deleter();
template std::default_delete<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>> & std::_Unique_ptr_base<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>, std::default_delete<BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>>, 1>::get_deleter();
template std::default_delete<BaseCallbackAdapter> & std::_Unique_ptr_base<BaseCallbackAdapter, std::default_delete<BaseCallbackAdapter>, 1>::get_deleter();
template BaseCallbackAdapter * std::unique_ptr<BaseCallbackAdapter, std::default_delete<BaseCallbackAdapter>>::release();
template void std::unique_ptr<BaseCallbackAdapter, std::default_delete<BaseCallbackAdapter>>::reset(BaseCallbackAdapter *);

#ifdef BETAVERSION
template void BSTArray<BSTEventSink<BSScript::LogEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSScript::LogEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSScript::LogEvent> *const &);
template unsigned int Find<BSTEventSink<BSScript::LogEvent> *, ArrayEqualFunctor<BSTEventSink<BSScript::LogEvent> *, BSTEventSink<BSScript::LogEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSScript::LogEvent> *>(BSTArray<BSTEventSink<BSScript::LogEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSScript::LogEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSScript::LogEvent> *, BSTEventSink<BSScript::LogEvent> *> const &);
template unsigned int Find<BSTEventSink<BSScript::LogEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSScript::LogEvent> *>(BSTArray<BSTEventSink<BSScript::LogEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSScript::LogEvent> *const &);
template bool IsInArray<BSTEventSink<BSScript::LogEvent> *, ArrayEqualFunctor<BSTEventSink<BSScript::LogEvent> *, BSTEventSink<BSScript::LogEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSScript::LogEvent> *>(BSTArray<BSTEventSink<BSScript::LogEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSScript::LogEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSScript::LogEvent> *, BSTEventSink<BSScript::LogEvent> *> const &);
template bool IsInArray<BSTEventSink<BSScript::LogEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSScript::LogEvent> *>(BSTArray<BSTEventSink<BSScript::LogEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSScript::LogEvent> *const &);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSScript::ErrorLogger *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTEventSink<BSScript::LogEvent> *const & BSTArray<BSTEventSink<BSScript::LogEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<BSScript::LogEvent> *, BSTEventSink<BSScript::LogEvent> *>::operator()(BSTEventSink<BSScript::LogEvent> *const &, BSTEventSink<BSScript::LogEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSScript::LogEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSScript::LogEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSScript::LogEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTObjectArena<BSScript::Internal::ReadableStringTable::StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>::ClearFront(bool);
#ifndef BETAVERSION
template DebugTextPapyrusEventReceiver * BSTSingletonSDMOpStaticBuffer<DebugTextPapyrusEventReceiver>::Create();
#endif
#ifndef BETAVERSION
template PapyrusLogDataStore * BSTSingletonSDMOpStaticBuffer<PapyrusLogDataStore>::Create();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMOpStaticBuffer<DebugTextPapyrusEventReceiver>::Destroy(DebugTextPapyrusEventReceiver *);
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMOpStaticBuffer<PapyrusLogDataStore>::Destroy(PapyrusLogDataStore *);
#endif
template void BSTArray<BSTEventSink<BSScript::LogEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#ifndef BETAVERSION
template void BSTSingletonSDM<DebugTextPapyrusEventReceiver, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<PapyrusLogDataStore, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<DebugTextPapyrusEventReceiver, BSTSingletonSDMOpStaticBuffer<DebugTextPapyrusEventReceiver>>>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<PapyrusLogDataStore, BSTSingletonSDMOpStaticBuffer<PapyrusLogDataStore>>>::InitSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<DebugTextPapyrusEventReceiver, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDM<PapyrusLogDataStore, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<DebugTextPapyrusEventReceiver, BSTSingletonSDMOpStaticBuffer<DebugTextPapyrusEventReceiver>>>::KillSDM();
#endif
#ifndef BETAVERSION
template void BSTSingletonSDMBase<BSTSDMTraits<PapyrusLogDataStore, BSTSingletonSDMOpStaticBuffer<PapyrusLogDataStore>>>::KillSDM();
#endif
template void BSTArray<BSTEventSink<BSScript::LogEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
#ifndef BETAVERSION
template void * BSTSingletonSDMOpStaticBuffer<DebugTextPapyrusEventReceiver>::QBuffer();
#endif
#ifndef BETAVERSION
template void * BSTSingletonSDMOpStaticBuffer<PapyrusLogDataStore>::QBuffer();
#endif
template void BSTEventSource<BSScript::LogEvent>::RegisterSink(BSTEventSink<BSScript::LogEvent> *);
template void BSTArray<BSTEventSink<BSScript::LogEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
#endif
