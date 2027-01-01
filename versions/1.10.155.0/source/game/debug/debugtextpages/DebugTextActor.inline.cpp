// The inline functions and templates of headers that the original's compiler wrote out for DebugTextActor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BGSAbilityPerkEntry;
class __declspec(dllexport) ModelReferenceEffect;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) ActorValueInfo;
class __declspec(dllexport) BGSQuestPerkEntry;
class __declspec(dllexport) AIProcess;
class __declspec(dllexport) BGSAttackDataMap;
class __declspec(dllexport) ActorValue;
#endif

#ifdef BETAVERSION
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/animationstancedata.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bsthashmap.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/perks.h"
#include "game/debug/debugtextpages/debugtextactor.local.h"
#include "game/magic/modelreferenceeffect.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgscharactermorph.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template unsigned int BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::Add<NiPointer<BGSAttackData>, unsigned int>(NiPointer<BGSAttackData>, unsigned int);
template unsigned int ArrayPartitionRecursive<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, int (*)(BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &, BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &), BSScrapArrayAllocator>(BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator> &, int (*const &)(BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &, BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, int (*)(BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &, BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &), BSScrapArrayAllocator>(BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator> &, int (*const &)(BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &, BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &), unsigned int, unsigned int);
template void BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::ConstructItems<BGSHeadPart const *const &>(unsigned int, unsigned int, BGSHeadPart const *const &);
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::ConstructItems<NiPointer<BGSAttackData>, unsigned int>(unsigned int, unsigned int, NiPointer<BGSAttackData>, unsigned int);
template unsigned int Find<InteractionUtils::InteractionCombatData, bool (InteractionUtils::InteractionCombatData const &, BSFixedString const &), BSScrapArrayAllocator, BSFixedString>(BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator> const &, BSFixedString const &, unsigned int, bool (&)(InteractionUtils::InteractionCombatData const &, BSFixedString const &));
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiPointer<BGSAttackData>, BSTDefaultScatterTable<BSFixedString, NiPointer<BGSAttackData>>>>::ForEach<GatherAttackDataFunctor>(GatherAttackDataFunctor &) const;
template BSContainer::ForEachResult BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator>::ForEach<RenderPerkEntryArraysVisitor>(RenderPerkEntryArraysVisitor &);
template BSContainer::ForEachResult BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::ForEach<RenderPerkStackVisitor>(RenderPerkStackVisitor &);
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<ShowEquippedItemsFunctor>(ShowEquippedItemsFunctor &) const;
template void BGSInventoryList::ForEach<ShowEquippedItemsFunctor>(ShowEquippedItemsFunctor &) const;
template BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<ShowEquippedItemsFunctor>(ShowEquippedItemsFunctor &) const;
template void TESDataHandler::ForEachFormOfType<ActorKeywordListTraversalFunctor>(ENUM_FORM_ID, ActorKeywordListTraversalFunctor &);
template void TESObjectREFR::ForEachInventoryItem<ShowEquippedItemsFunctor>(ShowEquippedItemsFunctor &, bool) const;
template void QuickSort<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, int (*)(BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &, BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &), BSScrapArrayAllocator>(BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator> &, int (*const &)(BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &, BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &));
template BSScrapArray<BGSHeadPart const *>::BSScrapArray();
template BSScrapArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>>::BSScrapArray();
template BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BGSHeadPart const *>::BSTArrayConstIterator(BGSHeadPart const *const *);
template BSTArrayIterator<BGSHeadPart const *>::BSTArrayIterator(BGSHeadPart const **);
template BSTTuple<NiPointer<BGSAttackData>, unsigned int>::BSTTuple(NiPointer<BGSAttackData> const &, unsigned int const &);
template BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSHeadPart const *>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSHeadPart const *>::~BSTArrayIterator();
template BSTTuple<NiPointer<BGSAttackData>, unsigned int>::~BSTTuple();
template bool BSTArrayConstIterator<BGSHeadPart const *>::operator!=(BSTArrayConstIterator<BGSHeadPart const *> const &) const;
template BGSHeadPart const *& BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<NiPointer<BGSAttackData>, unsigned int> & BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int);
template ModelReferenceEffect * NiPointer<ModelReferenceEffect>::operator->() const;
template TESObjectWEAP const & BGSObjectInstanceT<TESObjectWEAP>::operator*() const;
template BGSHeadPart const *& BSTArrayIterator<BGSHeadPart const *>::operator*() const;
template BSTArrayIterator<BGSHeadPart const *> & BSTArrayIterator<BGSHeadPart const *>::operator++();
template unsigned int BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::Add(BGSHeadPart const *const &);
template unsigned int BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>> const & BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template struct Emit<const BSTHashMap<unsigned int, BGSCharacterMorph::Transform, BSTDefaultScatterTable> * (TESNPC::*)() const, &TESNPC::QFacialBoneRegionSliderValues>;
template struct Emit<const BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> >, BSTArrayHeapAllocator> & (EquippedWeaponData::*)() const, &EquippedWeaponData::QFireLocationDataArray>;
template BSTPoint2<float, BSTPointDefaultOps<float>> const & AnimationStanceFireLocationData<NiPoint3>::QGridSize() const;
template BSTPoint2<float, BSTPointDefaultOps<float>> const & AnimationStanceFireLocationData<NiPoint3>::QGridStart() const;
template void BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BGSHeadPart const *, 8>::Swap(BGSHeadPart const **, BGSHeadPart const **);
template void BSTArrayInternal::SwapItems<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, 16>::Swap(BSTTuple<NiPointer<BGSAttackData>, unsigned int> *, BSTTuple<NiPointer<BGSAttackData>, unsigned int> *);
template BSTArrayIterator<BGSHeadPart const *> BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BGSHeadPart const *> BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::end();
#endif
