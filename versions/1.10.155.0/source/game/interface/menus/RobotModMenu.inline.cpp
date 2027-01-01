// The inline functions and templates of headers that the original's compiler wrote out for RobotModMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorValueInfo;
class __declspec(dllexport) RobotModMenu;
class __declspec(dllexport) ActorState;
namespace BuildABot { class __declspec(dllexport) ModTreeNode; }

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/imenu.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/interface/buildabot.h"
#include "game/interface/menus/robotmodmenu.h"
#include "game/interface/menus/workbenchmenubase.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/ai/actorvalue.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdamagetype.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template unsigned int BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::Add<BGSConstructibleObject *, BGSMod::Attachment::Mod *, unsigned char, unsigned char>(BGSConstructibleObject *, BGSMod::Attachment::Mod *, unsigned char, unsigned char);
template unsigned int BSTArray<BSTTuple<TESObjectWEAP *, unsigned int>, BSTArrayHeapAllocator>::Add<TESObjectWEAP *, unsigned int>(TESObjectWEAP *, unsigned int);
template BGSDamageType * BSBetaDyncast<BGSDamageType *, TESForm *>(TESForm *);
template BSUIMessageData const * BSBetaDyncast<BSUIMessageData const *, IUIMessageData const *>(IUIMessageData const *);
template void BSTArray<BSTEventSink<ActorCPMEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ActorCPMEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ActorCPMEvent> *const &);
template void BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<unsigned int, float> const &>(unsigned int, unsigned int, BSTTuple<unsigned int, float> const &);
template void BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::ConstructItems<BGSConstructibleObject *, BGSMod::Attachment::Mod *, unsigned char, unsigned char>(unsigned int, unsigned int, BGSConstructibleObject *, BGSMod::Attachment::Mod *, unsigned char, unsigned char);
template void BSTArray<BSTTuple<TESObjectWEAP *, unsigned int>, BSTArrayHeapAllocator>::ConstructItems<TESObjectWEAP *, unsigned int>(unsigned int, unsigned int, TESObjectWEAP *, unsigned int);
template unsigned int Find<BSTEventSink<ActorCPMEvent> *, ArrayEqualFunctor<BSTEventSink<ActorCPMEvent> *, BSTEventSink<ActorCPMEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ActorCPMEvent> *>(BSTArray<BSTEventSink<ActorCPMEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ActorCPMEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ActorCPMEvent> *, BSTEventSink<ActorCPMEvent> *> const &);
template unsigned int Find<BSTEventSink<ActorCPMEvent> *, BSTArrayHeapAllocator, BSTEventSink<ActorCPMEvent> *>(BSTArray<BSTEventSink<ActorCPMEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ActorCPMEvent> *const &);
template unsigned int Find<BuildABot::ModTreeNode *, ArrayEqualFunctor<BuildABot::ModTreeNode *, BuildABot::ModTreeNode *>, BSTObjectArenaScrapAlloc, BuildABot::ModTreeNode *, 32>(BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32> const &, BuildABot::ModTreeNode *const &, ArrayEqualFunctor<BuildABot::ModTreeNode *, BuildABot::ModTreeNode *> const &);
template unsigned int Find<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, BuildABot::ModTreeNode *, 32>(BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32> const &, BuildABot::ModTreeNode *const &);
template unsigned int Find<BSTTuple<unsigned int, float>, TupleUtils::FirstObjectComparisonFunctor<unsigned int, float>, BSScrapArrayAllocator, unsigned int>(BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator> const &, unsigned int const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<unsigned int, float> const &);
template unsigned int Find<BSTTuple<unsigned int, float>, TupleUtils::FirstObjectComparisonFunctor<unsigned int, float>, BSTArrayHeapAllocator, unsigned int>(BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator> const &, unsigned int const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<unsigned int, float> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<unsigned int, float>, TupleUtils::FirstObjectSortingFunctor<unsigned int, float>, BSScrapArrayAllocator, BSTTuple<unsigned int, float>>(BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator> const &, BSTTuple<unsigned int, float> const &, TupleUtils::FirstObjectSortingFunctor<unsigned int, float> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<unsigned int, float>, TupleUtils::FirstObjectSortingFunctor<unsigned int, float>, BSScrapArrayAllocator, BSTTuple<unsigned int, float>>(BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator> const &, BSTTuple<unsigned int, float> const &, TupleUtils::FirstObjectSortingFunctor<unsigned int, float> const &, bool &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<unsigned int, float>, TupleUtils::FirstObjectSortingFunctor<unsigned int, float>, BSTArrayHeapAllocator, BSTTuple<unsigned int, float>>(BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator> const &, BSTTuple<unsigned int, float> const &, TupleUtils::FirstObjectSortingFunctor<unsigned int, float> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<unsigned int, float>, TupleUtils::FirstObjectSortingFunctor<unsigned int, float>, BSTArrayHeapAllocator, BSTTuple<unsigned int, float>>(BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator> const &, BSTTuple<unsigned int, float> const &, TupleUtils::FirstObjectSortingFunctor<unsigned int, float> const &, bool &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSKeyword const *const &, unsigned int &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BuildABot::ModTreeNode *>(BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, NiAVObject *const &, BuildABot::ModTreeNode *&) const;
template bool IsInArray<BSTEventSink<ActorCPMEvent> *, ArrayEqualFunctor<BSTEventSink<ActorCPMEvent> *, BSTEventSink<ActorCPMEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ActorCPMEvent> *>(BSTArray<BSTEventSink<ActorCPMEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ActorCPMEvent> *const &, ArrayEqualFunctor<BSTEventSink<ActorCPMEvent> *, BSTEventSink<ActorCPMEvent> *> const &);
template bool IsInArray<BSTEventSink<ActorCPMEvent> *, BSTArrayHeapAllocator, BSTEventSink<ActorCPMEvent> *>(BSTArray<BSTEventSink<ActorCPMEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ActorCPMEvent> *const &);
template void BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (NiAVObject *const &, BuildABot::ModTreeNode *const &)>(void (&)(NiAVObject *const &, BuildABot::ModTreeNode *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSKeyword const *const &, unsigned int const &)>(void (&)(BGSKeyword const *const &, unsigned int const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, NiAVObject *const &, BuildABot::ModTreeNode *const &, BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSKeyword const *const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(NiAVObject *const &, BuildABot::ModTreeNode *const &, BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BGSKeyword const *const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned int SortedInsert<BSTTuple<unsigned int, float>, TupleUtils::FirstObjectSortingFunctor<unsigned int, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator> &, BSTTuple<unsigned int, float> const &, TupleUtils::FirstObjectSortingFunctor<unsigned int, float> const &);
template unsigned int SortedInsert<BSTTuple<unsigned int, float>, TupleUtils::FirstObjectSortingFunctor<unsigned int, float>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator> &, BSTTuple<unsigned int, float> const &, TupleUtils::FirstObjectSortingFunctor<unsigned int, float> const &);
template BGSKeyword const *&& std::move<BGSKeyword const *&>(BGSKeyword const *&);
template BSTTuple<unsigned int, float> && std::move<BSTTuple<unsigned int, float> &>(BSTTuple<unsigned int, float> &);
template BSTTuple<NiAVObject *, BGSKeyword const *> && std::move<BSTTuple<NiAVObject *, BGSKeyword const *> &>(BSTTuple<NiAVObject *, BGSKeyword const *> &);
template BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::BSTArray(BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> const &);
template BSTArray<BSTTuple<TESObjectWEAP *, unsigned int>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::BSTArray();
template BSTDefaultScatterTable<NiAVObject *, BuildABot::ModTreeNode *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BGSKeyword const *, unsigned int>::BSTDefaultScatterTable();
template BSTEventSink<ActorCPMEvent>::BSTEventSink();
template BSTHashMap<NiAVObject *, BuildABot::ModTreeNode *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BGSKeyword const *, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<NiAVObject *, BuildABot::ModTreeNode *, BSTDefaultScatterTable<NiAVObject *, BuildABot::ModTreeNode *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *, unsigned int, BSTDefaultScatterTable<BGSKeyword const *, unsigned int>>>::BSTHashMapBase();
template BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTable<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<NiAVObject *, BuildABot::ModTreeNode *>::BSTScatterTableDefaultKVStorage(NiAVObject *const &, BuildABot::ModTreeNode *const &);
template BSTScatterTableDefaultKVStorage<BGSKeyword const *, unsigned int>::BSTScatterTableDefaultKVStorage(BGSKeyword const *const &, unsigned int const &);
template BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> *, NiAVObject *const &, BuildABot::ModTreeNode *const &);
template BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BGSKeyword const *const &, unsigned int const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTTuple<unsigned int, float>::BSTTuple(BSTTuple<unsigned int, float> &&);
template BSTTuple<BGSMod::Attachment::Mod *, unsigned char>::BSTTuple(BGSMod::Attachment::Mod *const &, unsigned char const &);
template BSTTuple<NiAVObject *, BGSKeyword const *>::BSTTuple(BSTTuple<NiAVObject *, BGSKeyword const *> &&);
template BSTTuple<TESObjectWEAP *, unsigned int>::BSTTuple(TESObjectWEAP *const &, unsigned int const &);
template TupleUtils::FirstObjectComparisonFunctor<unsigned int, float>::FirstObjectComparisonFunctor();
template TupleUtils::FirstObjectSortingFunctor<unsigned int, float>::FirstObjectSortingFunctor();
template TMenuFactory<RobotModMenu, g_pRobotModMenuNameA>::TMenuFactory(void (*)());
template BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BuildABot::ModTreeNode **, BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<BSTTuple<TESObjectWEAP *, unsigned int>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::~BSTArray();
template BSTDefaultScatterTable<NiAVObject *, BuildABot::ModTreeNode *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BGSKeyword const *, unsigned int>::~BSTDefaultScatterTable();
template BSTEventSink<ActorCPMEvent>::~BSTEventSink();
template BSTHashMap<NiAVObject *, BuildABot::ModTreeNode *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BGSKeyword const *, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<NiAVObject *, BuildABot::ModTreeNode *, BSTDefaultScatterTable<NiAVObject *, BuildABot::ModTreeNode *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *, unsigned int, BSTDefaultScatterTable<BGSKeyword const *, unsigned int>>>::~BSTHashMapBase();
template BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTable<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BuildABot::ModTreeNode *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template bool BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTEventSink<ActorCPMEvent> *const & BSTArray<BSTEventSink<ActorCPMEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<unsigned int, float> & BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<unsigned int, float> const & BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<unsigned int, float> const & BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<TESObjectWEAP *, unsigned int> & BSTArray<BSTTuple<TESObjectWEAP *, unsigned int>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BuildABot::ModTreeNode *& BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<BSTEventSink<ActorCPMEvent> *, BSTEventSink<ActorCPMEvent> *>::operator()(BSTEventSink<ActorCPMEvent> *const &, BSTEventSink<ActorCPMEvent> *const &) const;
template bool ArrayEqualFunctor<BuildABot::ModTreeNode *, BuildABot::ModTreeNode *>::operator()(BuildABot::ModTreeNode *const &, BuildABot::ModTreeNode *const &) const;
template bool TupleUtils::FirstObjectComparisonFunctor<unsigned int, float>::operator()(BSTTuple<unsigned int, float> const &, unsigned int const &) const;
template int TupleUtils::FirstObjectSortingFunctor<unsigned int, float>::operator()(BSTTuple<unsigned int, float> const &, BSTTuple<unsigned int, float> const &) const;
template unsigned int BSTArray<BSTEventSink<ActorCPMEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ActorCPMEvent> *const &);
template unsigned int BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::Add(BSTTuple<unsigned int, float> &&);
template unsigned int BSTArray<BSTTuple<NiAVObject *, BGSKeyword const *>, BSTArrayHeapAllocator>::Add(BSTTuple<NiAVObject *, BGSKeyword const *> &&);
template unsigned int BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Add(BuildABot::ModTreeNode *const &);
template unsigned int BSTArray<BSTEventSink<ActorCPMEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<TESObjectWEAP *, unsigned int>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<BSTTuple<TESObjectWEAP *, unsigned int>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<NiAVObject *, BuildABot::ModTreeNode *, BSTDefaultScatterTable<NiAVObject *, BuildABot::ModTreeNode *>>>::Clear(bool);
template void BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> *, NiAVObject *const &, BuildABot::ModTreeNode *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BGSKeyword const *const &, unsigned int const &);
template IMenu * TMenuFactory<RobotModMenu, g_pRobotModMenuNameA>::CreateMenu(UIMessage const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTEventSink<ActorCPMEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESObjectWEAP *, unsigned int>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSTHashMapBase<BSTHashMapTraits<NiAVObject *, BuildABot::ModTreeNode *, BSTDefaultScatterTable<NiAVObject *, BuildABot::ModTreeNode *>>>::GetAt(NiAVObject *const &, BuildABot::ModTreeNode *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *, unsigned int, BSTDefaultScatterTable<BGSKeyword const *, unsigned int>>>::GetAt(BGSKeyword const *const &, unsigned int &) const;
template BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, NiAVObject *const &) const;
template BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSKeyword const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(NiAVObject *const &, BuildABot::ModTreeNode *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSKeyword const *const &, unsigned int &) const;
template BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::Insert(unsigned int, BSTTuple<unsigned int, float> const &);
template bool BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::Insert(unsigned int, BSTTuple<unsigned int, float> const &);
template bool BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BSTEventSink<ActorCPMEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(NiAVObject *const &, BuildABot::ModTreeNode *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSKeyword const *const &, unsigned int const &);
template char const * BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BuildABot::ModTreeNode *const * BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template NiAVObject *const & BSTScatterTableDefaultKVStorage<NiAVObject *, BuildABot::ModTreeNode *>::QKey() const;
template BGSKeyword const *const & BSTScatterTableDefaultKVStorage<BGSKeyword const *, unsigned int>::QKey() const;
template NiAVObject *const & BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BGSKeyword const *const & BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *, unsigned int, BSTDefaultScatterTable<BGSKeyword const *, unsigned int>>>::QSize() const;
template unsigned int BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BuildABot::ModTreeNode *const & BSTScatterTableDefaultKVStorage<NiAVObject *, BuildABot::ModTreeNode *>::QValue() const;
template unsigned int const & BSTScatterTableDefaultKVStorage<BGSKeyword const *, unsigned int>::QValue() const;
template BuildABot::ModTreeNode *const & BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template unsigned int const & BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTEventSource<ActorCPMEvent>::RegisterSink(BSTEventSink<ActorCPMEvent> *);
template void BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<BSTEventSink<ActorCPMEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTHashMapBase<BSTHashMapTraits<NiAVObject *, BuildABot::ModTreeNode *, BSTDefaultScatterTable<NiAVObject *, BuildABot::ModTreeNode *>>>::SetAt(NiAVObject *const &, BuildABot::ModTreeNode *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *, unsigned int, BSTDefaultScatterTable<BGSKeyword const *, unsigned int>>>::SetAt(BGSKeyword const *const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(NiAVObject *const &, BuildABot::ModTreeNode *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSKeyword const *const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<NiAVObject *, BuildABot::ModTreeNode *>::SetValue(BuildABot::ModTreeNode *const &);
template void BSTScatterTableDefaultKVStorage<BGSKeyword const *, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<NiAVObject *, BuildABot::ModTreeNode *, ::BSTScatterTableDefaultKVStorage>::SetValue(BuildABot::ModTreeNode *const &);
template void BSTScatterTableEntry<BGSKeyword const *, unsigned int, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template void BSTEventSource<ActorCPMEvent>::UnregisterSink(BSTEventSink<ActorCPMEvent> *);
template BSTArrayConstIterator<BGSMod::Attachment::Mod const *> BSTArray<BGSMod::Attachment::Mod const *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<unsigned int, float>> BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayConstIterator<BGSMod::Attachment::Mod const *> BSTArray<BGSMod::Attachment::Mod const *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSTTuple<unsigned int, float>> BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::end();
template BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template void BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
