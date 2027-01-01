// The inline functions and templates of headers that the original's compiler wrote out for ExtraDataList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsocclusionshape.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsportal.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bslight.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/refrinteraction.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorcause.h"
#include "shared/ai/package.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsdialoguebranch.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/bgsmessage.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/objects/teskey.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/bgsgodrays.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/bgslocationreftype.h"
#include "shared/tesforms/world/tesworldspace.h"

template unsigned int AddUnique<BGSLocationRefType *, BSTArrayHeapAllocator>(BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> &, BGSLocationRefType *const &);
template unsigned int AddUnique<TESForm *, BSTArrayHeapAllocator>(BSTArray<TESForm *, BSTArrayHeapAllocator> &, TESForm *const &);
template unsigned int AddUnique<BGSKeyword const *, BSTArrayHeapAllocator>(BSTArray<BGSKeyword const *, BSTArrayHeapAllocator> &, BGSKeyword const *const &);
template bool BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::AppendTo<SubGraphData, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> &) const;
template bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::AppendTo<BSFixedString, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &) const;
template void BSSwap<ExtraDataList const *>(ExtraDataList const *&, ExtraDataList const *&);
template void BSTArray<float, BSTArrayHeapAllocator>::ConstructItems<float const &>(unsigned int, unsigned int, float const &);
template void BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator>::ConstructItems<BGSLocationRefType *const &>(unsigned int, unsigned int, BGSLocationRefType *const &);
template void BSTArray<NiAVObject *, BSTArrayHeapAllocator>::ConstructItems<NiAVObject *const &>(unsigned int, unsigned int, NiAVObject *const &);
template void BSTArray<TESForm *, BSTArrayHeapAllocator>::ConstructItems<TESForm *const &>(unsigned int, unsigned int, TESForm *const &);
template void BSTArray<BGSKeyword const *, BSTArrayHeapAllocator>::ConstructItems<BGSKeyword const *const &>(unsigned int, unsigned int, BGSKeyword const *const &);
template void BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::ConstructItems<SubgraphHandle const &>(unsigned int, unsigned int, SubgraphHandle const &);
template void BSTArray<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<bool, BSTArrayHeapAllocator>::ConstructItems<bool const &>(unsigned int, unsigned int, bool const &);
template bool BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::CopyTo<SubGraphData, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> &) const;
template bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::CopyTo<BSFixedString, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &) const;
template unsigned int Find<BGSLocationRefType *, ArrayEqualFunctor<BGSLocationRefType *, BGSLocationRefType *>, BSTArrayHeapAllocator, BGSLocationRefType *>(BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> const &, BGSLocationRefType *const &, unsigned int, ArrayEqualFunctor<BGSLocationRefType *, BGSLocationRefType *> const &);
template unsigned int Find<BGSLocationRefType *, ArrayEqualFunctor<BGSLocationRefType *, BGSLocationRefType const *>, BSTArrayHeapAllocator, BGSLocationRefType const *>(BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> const &, BGSLocationRefType const *const &, unsigned int, ArrayEqualFunctor<BGSLocationRefType *, BGSLocationRefType const *> const &);
template unsigned int Find<BGSLocationRefType *, BSTArrayHeapAllocator, BGSLocationRefType *>(BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> const &, BGSLocationRefType *const &);
template unsigned int Find<BGSLocationRefType *, BSTArrayHeapAllocator, BGSLocationRefType const *>(BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator> const &, BGSLocationRefType const *const &);
template unsigned int Find<TESForm *, ArrayEqualFunctor<TESForm *, TESForm *>, BSTArrayHeapAllocator, TESForm *>(BSTArray<TESForm *, BSTArrayHeapAllocator> const &, TESForm *const &, unsigned int, ArrayEqualFunctor<TESForm *, TESForm *> const &);
template unsigned int Find<TESForm *, BSTArrayHeapAllocator, TESForm *>(BSTArray<TESForm *, BSTArrayHeapAllocator> const &, TESForm *const &);
template unsigned int Find<BGSKeyword const *, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *>, BSTArrayHeapAllocator, BGSKeyword const *>(BSTArray<BGSKeyword const *, BSTArrayHeapAllocator> const &, BGSKeyword const *const &, unsigned int, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *> const &);
template unsigned int Find<BGSKeyword const *, BSTArrayHeapAllocator, BGSKeyword const *>(BSTArray<BGSKeyword const *, BSTArrayHeapAllocator> const &, BGSKeyword const *const &);
template bool TESFile::GetChunkData<unsigned short>(unsigned short &);
template bool TESFile::GetChunkData<int>(int &);
template bool TESFile::GetChunkDataArray<float>(float *, unsigned int);
template bool TESForm::InitItemT<BGSGodRays>(BGSGodRays *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<TESWorldSpace>(TESWorldSpace *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSGodRays, TESForm::DefaultFormIDResolver<BGSGodRays>>(BGSGodRays *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESWorldSpace, TESForm::DefaultFormIDResolver<TESWorldSpace>>(TESWorldSpace *&, unsigned int &, TESForm *);
template bool IsInArray<BGSKeyword const *, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *>, BSTArrayHeapAllocator, BGSKeyword const *>(BSTArray<BGSKeyword const *, BSTArrayHeapAllocator> const &, BGSKeyword const *const &, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *> const &);
template bool IsInArray<BGSKeyword const *, BSTArrayHeapAllocator, BGSKeyword const *>(BSTArray<BGSKeyword const *, BSTArrayHeapAllocator> const &, BGSKeyword const *const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (unsigned int const &, unsigned int const &)>(void (&)(unsigned int const &, unsigned int const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, NiPoint3 const &)>(void (&)(BSFixedString const &, NiPoint3 const &), bool);
template bool BGSLoadGameBuffer::LoadFormID<BGSSoundCategory const>(BGSSoundCategory const *&);
template bool BGSLoadGameBuffer::LoadFormID<BGSSoundOutput const>(BGSSoundOutput const *&);
template bool BGSLoadGameBuffer::LoadFormID<AlchemyItem>(AlchemyItem *&);
template bool BGSLoadGameBuffer::LoadFormID<BGSDialogueBranch>(BGSDialogueBranch *&);
template bool BGSLoadGameBuffer::LoadFormID<BGSEncounterZone>(BGSEncounterZone *&);
template bool BGSLoadGameBuffer::LoadFormID<BGSLocation>(BGSLocation *&);
template bool BGSLoadGameBuffer::LoadFormID<BGSLocationRefType>(BGSLocationRefType *&);
template bool BGSLoadGameBuffer::LoadFormID<BGSMessage>(BGSMessage *&);
template bool BGSLoadGameBuffer::LoadFormID<BGSScene>(BGSScene *&);
template bool BGSLoadGameBuffer::LoadFormID<EnchantmentItem>(EnchantmentItem *&);
template bool BGSLoadGameBuffer::LoadFormID<TESActorBase>(TESActorBase *&);
template bool BGSLoadGameBuffer::LoadFormID<TESCombatStyle>(TESCombatStyle *&);
template bool BGSLoadGameBuffer::LoadFormID<TESFaction>(TESFaction *&);
template bool BGSLoadGameBuffer::LoadFormID<TESForm>(TESForm *&);
template bool BGSLoadGameBuffer::LoadFormID<TESGlobal>(TESGlobal *&);
template bool BGSLoadGameBuffer::LoadFormID<TESKey>(TESKey *&);
template bool BGSLoadGameBuffer::LoadFormID<TESPackage>(TESPackage *&);
template bool BGSLoadGameBuffer::LoadFormID<TESQuest>(TESQuest *&);
template bool BGSLoadGameBuffer::LoadFormID<TESTopic>(TESTopic *&);
template bool BGSLoadGameBuffer::LoadFormID<TESTopicInfo>(TESTopicInfo *&);
template bool RemoveFirstEqualFast<TESForm *, ArrayEqualFunctor<TESForm *, TESForm *>, BSTArrayHeapAllocator, TESForm *>(BSTArray<TESForm *, BSTArrayHeapAllocator> &, TESForm *const &, ArrayEqualFunctor<TESForm *, TESForm *> const &);
template bool RemoveFirstEqualFast<TESForm *, BSTArrayHeapAllocator, TESForm *>(BSTArray<TESForm *, BSTArrayHeapAllocator> &, TESForm *const &);
template bool RemoveFirstEqualFast<BGSKeyword const *, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *>, BSTArrayHeapAllocator, BGSKeyword const *>(BSTArray<BGSKeyword const *, BSTArrayHeapAllocator> &, BGSKeyword const *const &, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword const *> const &);
template bool RemoveFirstEqualFast<BGSKeyword const *, BSTArrayHeapAllocator, BGSKeyword const *>(BSTArray<BGSKeyword const *, BSTArrayHeapAllocator> &, BGSKeyword const *const &);
template void BGSSaveGameBuffer::SaveSimpleData<char>(char);
template void BGSSaveGameBuffer::SaveSimpleData<short>(short);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy> *, unsigned int, unsigned int const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template ExtraDataList const *&& std::move<ExtraDataList const *&>(ExtraDataList const *&);
template BSSimpleList<Crime *>::BSSimpleList(Crime *const &);
template BSTArray<unsigned int, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<float, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiAVObject *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<TESForm *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSKeyword const *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::BSTArray();
template BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::BSTArray();
template BSTArray<BSFixedString, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<bool, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<16> *);
template BSTArrayConstIterator<BGSLocationRefType *>::BSTArrayConstIterator(BGSLocationRefType *const *);
template BSTArrayConstIterator<NiAVObject *>::BSTArrayConstIterator(NiAVObject *const *);
template BSTArrayConstIterator<BSTTuple<BSFixedString, BSFixedString>>::BSTArrayConstIterator(BSTTuple<BSFixedString, BSFixedString> const *);
template BSTArrayConstIterator<FACTION_RANK>::BSTArrayConstIterator(FACTION_RANK const *);
template BSTArrayConstIterator<FACTION_RANK>::BSTArrayConstIterator(BSTArrayConstIterator<FACTION_RANK> const &);
template BSTArrayConstIterator<SubgraphHandle>::BSTArrayConstIterator(SubgraphHandle const *);
template BSTArrayConstIterator<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayConstIterator<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTArrayConstIterator<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTArrayIterator<BGSLocationRefType *>::BSTArrayIterator(BGSLocationRefType **);
template BSTArrayIterator<NiAVObject *>::BSTArrayIterator(NiAVObject **);
template BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>>::BSTArrayIterator(BSTTuple<BSFixedString, BSFixedString> *);
template BSTArrayIterator<FACTION_RANK>::BSTArrayIterator(FACTION_RANK *);
template BSTArrayIterator<FACTION_RANK>::BSTArrayIterator(BSTArrayIterator<FACTION_RANK> const &);
template BSTArrayIterator<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayIterator<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTArrayIterator<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTDefaultScatterTable<unsigned int, unsigned int>::BSTDefaultScatterTable(unsigned int);
template BSTHashMap<unsigned int, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::BSTHashMapBase(unsigned int);
template BSTScatterTable<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);
template BSTScatterTable<unsigned int, unsigned int, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy> *, unsigned int const &, unsigned int const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTSet<unsigned int, ::BSTScatterTableDefaultHashPolicy>::BSTSet(unsigned int);
template BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase(unsigned int);
template BSTSetKeyValuePolicy<unsigned int, unsigned int>::BSTSetKeyValuePolicy(unsigned int const &, unsigned int const &);
template BSTSmallArray<SubGraphData, 1>::BSTSmallArray();
template BSTSmallArray<SubgraphHandle, 1>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<112>::BSTSmallArrayHeapAllocator();
template BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount> const &);
template NiPointer<ActorCause>::NiPointer();
template NiPointer<AddCellGrassTask>::NiPointer(NiPointer<AddCellGrassTask> const &);
template NiPointer<AddCellGrassTask>::NiPointer(AddCellGrassTask *);
template NiPointer<BSMultiBound>::NiPointer(NiPointer<BSMultiBound> const &);
template NiPointer<BSMultiBound>::NiPointer(BSMultiBound *);
template NiPointer<BSMultiBoundRoom>::NiPointer(NiPointer<BSMultiBoundRoom> const &);
template NiPointer<BSMultiBoundRoom>::NiPointer(BSMultiBoundRoom *);
template NiPointer<BSPortal>::NiPointer(NiPointer<BSPortal> const &);
template NiPointer<BSPortal>::NiPointer(BSPortal *);
template NiPointer<NiNode>::NiPointer(NiPointer<NiNode> const &);
template BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(NiAVObject **, BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSSimpleList<Crime *>::~BSSimpleList();
template BSTArray<float, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<DECAL_CREATION_DATA *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiAVObject *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<TESForm *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSKeyword const *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>::~BSTArray();
template BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8>>::~BSTArray();
template BSTArray<BSFixedString, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<bool, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<BGSLocationRefType *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<NiAVObject *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<BSFixedString, BSFixedString>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<FACTION_RANK>::~BSTArrayConstIterator();
template BSTArrayConstIterator<SubgraphHandle>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSLocationRefType *>::~BSTArrayIterator();
template BSTArrayIterator<NiAVObject *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>>::~BSTArrayIterator();
template BSTArrayIterator<FACTION_RANK>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTDefaultScatterTable<BSFixedString, NiPoint3>::~BSTDefaultScatterTable();
template BSTHashMap<BSFixedString, NiPoint3, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiPoint3, BSTDefaultScatterTable<BSFixedString, NiPoint3>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, unsigned int, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, NiPoint3, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, NiPoint3>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, NiPoint3, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSetBase<BSTSetTraits<unsigned int, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<unsigned int, unsigned int>::~BSTSetKeyValuePolicy();
template BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTTuple<BSFixedString, BSFixedString>::~BSTTuple();
template NiPointer<ActorCause>::~NiPointer();
template NiPointer<AddCellGrassTask>::~NiPointer();
template NiPointer<BSMultiBound>::~NiPointer();
template NiPointer<BSMultiBoundRoom>::~NiPointer();
template NiPointer<BSPortal>::~NiPointer();
template BSTArrayIterator<FACTION_RANK> const & BSTArrayIterator<FACTION_RANK>::operator=(BSTArrayIterator<FACTION_RANK> const &);
template BSTArrayIterator<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>> const & BSTArrayIterator<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>>::operator=(BSTArrayIterator<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>> const &);
template BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>::operator=(TBO_InstanceData *);
template BSUntypedPointerHandle<21, 5> const & BSUntypedPointerHandle<21, 5>::operator=(unsigned int);
template NiPointer<ActorCause> & NiPointer<ActorCause>::operator=(ActorCause *);
template NiPointer<AddCellGrassTask> & NiPointer<AddCellGrassTask>::operator=(NiPointer<AddCellGrassTask> const &);
template NiPointer<AddCellGrassTask> & NiPointer<AddCellGrassTask>::operator=(AddCellGrassTask *);
template NiPointer<BSLight> & NiPointer<BSLight>::operator=(NiPointer<BSLight> const &);
template NiPointer<BSMultiBound> & NiPointer<BSMultiBound>::operator=(BSMultiBound *);
template NiPointer<BSMultiBoundRoom> & NiPointer<BSMultiBoundRoom>::operator=(BSMultiBoundRoom *);
template NiPointer<BSOcclusionShape> & NiPointer<BSOcclusionShape>::operator=(BSOcclusionShape *);
template NiPointer<BSPortal> & NiPointer<BSPortal>::operator=(BSPortal *);
template NiPointer<NiLight> & NiPointer<NiLight>::operator=(NiPointer<NiLight> const &);
template NiPointer<NiNode> & NiPointer<NiNode>::operator=(NiNode *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template bool BSUntypedPointerHandle<21, 5>::operator==(int) const;
template bool NiPointer<AddCellGrassTask>::operator==(AddCellGrassTask *) const;
template bool BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BGSLocationRefType *>::operator!=(BSTArrayConstIterator<BGSLocationRefType *> const &) const;
template bool BSTArrayConstIterator<NiAVObject *>::operator!=(BSTArrayConstIterator<NiAVObject *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<BSFixedString, BSFixedString>>::operator!=(BSTArrayConstIterator<BSTTuple<BSFixedString, BSFixedString>> const &) const;
template bool BSTArrayConstIterator<FACTION_RANK>::operator!=(BSTArrayConstIterator<FACTION_RANK> const &) const;
template bool BSTArrayConstIterator<SubgraphHandle>::operator!=(BSTArrayConstIterator<SubgraphHandle> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSUntypedPointerHandle<21, 5>::operator!=(BSUntypedPointerHandle<21, 5> const &) const;
template bool BSUntypedPointerHandle<21, 5>::operator!=(int) const;
template bool BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template float & BSTArray<float, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSLocationRefType *& BSTArray<BGSLocationRefType *, BSTArrayHeapAllocator>::operator[](unsigned int);
