// The inline functions and templates of headers that the original's compiler wrote out for TESRace.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BGSCharacterTint { namespace Template { class __declspec(dllexport) Groups; } }
namespace Movement { struct __declspec(dllexport) MaxSpeeds; }
struct __declspec(dllexport) SubgraphIdentifier;
class __declspec(dllexport) BGSBodyPart;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) BGSAttackData;
class __declspec(dllexport) BGSMovementType;
class __declspec(dllexport) BoundAnimationData;
namespace BGSCharacterMorph { struct __declspec(dllexport) Slider; }
class __declspec(dllexport) ActorValue;
namespace BGSCharacterMorph { class __declspec(dllexport) FacialBoneRegion; }
class __declspec(dllexport) BGSHeadPart;
#ifdef BETAVERSION
class __declspec(dllexport) BGSAttackDataMap;
#endif

#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/animationstancedata.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bsbasicstreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgscharactermorph.h"
#include "shared/tesforms/character/bgscharactertint.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsmovementtype.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgscolorform.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/bgsdebris.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><short>(short &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><BIPED_OBJECT>(BIPED_OBJECT &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><RACE_SIZE>(RACE_SIZE &) const;
template unsigned int BSTArray<BSFixedString, BSTArrayHeapAllocator>::Add<char const *>(char const *);
template unsigned int BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Add<char const *>(char const *);
template unsigned int BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::Add<TESObjectWEAP const *>(TESObjectWEAP const *);
template unsigned int AddUnique<BGSTextureSet *, BSTArrayHeapAllocator>(BSTArray<BGSTextureSet *, BSTArrayHeapAllocator> &, BGSTextureSet *const &);
template unsigned int BSCRC32::CRC<TESRace const *>(TESRace const *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESRace const *>(TESRace const *const &, unsigned int, BSIntToType<8>);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>>>::ClearEach<BSContainer::HashMapDeleter<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>>(BSContainer::HashMapDeleter<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *> &, bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BoneBaseScales *>>>::ClearEach<BSContainer::HashMapDeleter<BSFixedString, BGSCharacterMorph::BoneBaseScales *>>(BSContainer::HashMapDeleter<BSFixedString, BGSCharacterMorph::BoneBaseScales *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>>(BSContainer::HashMapDeleter<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<BSFixedString, BGSCharacterMorph::BoneBaseScales *>>(BSContainer::HashMapDeleter<BSFixedString, BGSCharacterMorph::BoneBaseScales *> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>>>(BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>>> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BoneBaseScales *>>>(BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BoneBaseScales *>>> &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage> *, unsigned int, TESRace const *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator>::ConstructItems<BGSCharacterMorph::Group *const &>(unsigned int, unsigned int, BGSCharacterMorph::Group *const &);
template void BSTArray<BGSColorForm *, BSTArrayHeapAllocator>::ConstructItems<BGSColorForm *const &>(unsigned int, unsigned int, BGSColorForm *const &);
template void BSTArray<BGSTextureSet *, BSTArrayHeapAllocator>::ConstructItems<BGSTextureSet *const &>(unsigned int, unsigned int, BGSTextureSet *const &);
template void BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>::ConstructItems<BGSCharacterMorph::FacialBoneRegion *const &>(unsigned int, unsigned int, BGSCharacterMorph::FacialBoneRegion *const &);
template void BSTArray<TESNPC *, BSTArrayHeapAllocator>::ConstructItems<TESNPC *const &>(unsigned int, unsigned int, TESNPC *const &);
template void BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>::ConstructItems<TESRace::MOVEMENT_SPEED_OVERRIDE const &>(unsigned int, unsigned int, TESRace::MOVEMENT_SPEED_OVERRIDE const &);
template void BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::ConstructItems<BGSCharacterMorph::Preset const &>(unsigned int, unsigned int, BGSCharacterMorph::Preset const &);
template void BSTArray<BSFixedString, BSTArrayHeapAllocator>::ConstructItems<char const *>(unsigned int, unsigned int, char const *);
template void BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::ConstructItems<TESObjectWEAP const *>(unsigned int, unsigned int, TESObjectWEAP const *);
template unsigned int Find<BGSCharacterMorph::Group *, ArrayEqualFunctor<BGSCharacterMorph::Group *, BGSCharacterMorph::Group *>, BSTArrayHeapAllocator, BGSCharacterMorph::Group *>(BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator> const &, BGSCharacterMorph::Group *const &, unsigned int, ArrayEqualFunctor<BGSCharacterMorph::Group *, BGSCharacterMorph::Group *> const &);
template unsigned int Find<BGSCharacterMorph::Group *, ArrayEqualFunctor<BGSCharacterMorph::Group *, BGSCharacterMorph::Group const *>, BSTArrayHeapAllocator, BGSCharacterMorph::Group const *>(BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator> const &, BGSCharacterMorph::Group const *const &, unsigned int, ArrayEqualFunctor<BGSCharacterMorph::Group *, BGSCharacterMorph::Group const *> const &);
template unsigned int Find<BGSCharacterMorph::Group *, BSTArrayHeapAllocator, BGSCharacterMorph::Group *>(BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator> const &, BGSCharacterMorph::Group *const &);
template unsigned int Find<BGSCharacterMorph::Group *, BSTArrayHeapAllocator, BGSCharacterMorph::Group const *>(BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator> const &, BGSCharacterMorph::Group const *const &);
template unsigned int Find<BGSHeadPart *, BSTArrayHeapAllocator, BGSHeadPart *>(BSTArray<BGSHeadPart *, BSTArrayHeapAllocator> const &, BGSHeadPart *const &);
template unsigned int Find<BGSTextureSet *, ArrayEqualFunctor<BGSTextureSet *, BGSTextureSet *>, BSTArrayHeapAllocator, BGSTextureSet *>(BSTArray<BGSTextureSet *, BSTArrayHeapAllocator> const &, BGSTextureSet *const &, unsigned int, ArrayEqualFunctor<BGSTextureSet *, BGSTextureSet *> const &);
template unsigned int Find<BGSTextureSet *, BSTArrayHeapAllocator, BGSTextureSet *>(BSTArray<BGSTextureSet *, BSTArrayHeapAllocator> const &, BGSTextureSet *const &);
template unsigned int Find<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator, unsigned int>(BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator> const &, unsigned int const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceNodeLocationData<NiPoint3>> const &);
template unsigned int Find<EquipSlotData, ArrayEqualFunctor<EquipSlotData, BGSEquipSlot *>, BSTArrayHeapAllocator, BGSEquipSlot *>(BSTArray<EquipSlotData, BSTArrayHeapAllocator> const &, BGSEquipSlot *const &, unsigned int, ArrayEqualFunctor<EquipSlotData, BGSEquipSlot *> const &);
template unsigned int Find<EquipSlotData, BSTArrayHeapAllocator, BGSEquipSlot *>(BSTArray<EquipSlotData, BSTArrayHeapAllocator> const &, BGSEquipSlot *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>(BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSCharacterMorph::Slider *>(BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BGSCharacterMorph::Slider *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<IDLE_CHATTER_VALUE>(BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage> const *, unsigned int, TESRace const *const &, IDLE_CHATTER_VALUE &) const;
template bool TESFile::GetChunkDataArray<int>(int *, unsigned int);
template bool TESFile::GetChunkDataStructStream<RACE_DATA>(RACE_DATA &);
template bool TESForm::InitItemT<BGSDebris>(BGSDebris *&, unsigned int &);
template bool TESForm::InitItemT<BGSDebris>(BGSDebris *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<BGSMovementType>(BGSMovementType *&, unsigned int &);
template bool TESForm::InitItemT<BGSMovementType>(BGSMovementType *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<TESRace>(TESRace *&, unsigned int &);
template bool TESForm::InitItemT<TESRace>(TESRace *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSDebris, TESForm::DefaultFormIDResolver<BGSDebris>>(BGSDebris *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSMovementType, TESForm::DefaultFormIDResolver<BGSMovementType>>(BGSMovementType *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESRace, TESForm::DefaultFormIDResolver<TESRace>>(TESRace *&, unsigned int &, TESForm *);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BGSCharacterMorph::Slider *const &)>(void (&)(unsigned int const &, BGSCharacterMorph::Slider *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESRace const *const &, IDLE_CHATTER_VALUE const &)>(void (&)(TESRace const *const &, IDLE_CHATTER_VALUE const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *const &)>(void (&)(BSFixedString const &, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, BGSCharacterMorph::BoneBaseScales *const &)>(void (&)(BSFixedString const &, BGSCharacterMorph::BoneBaseScales *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, BGSCharacterMorph::TransformMinMax *const &)>(void (&)(BSFixedString const &, BGSCharacterMorph::TransformMinMax *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<BSContainer::HashMapDeleter<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>>(BSContainer::HashMapDeleter<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<BSContainer::HashMapDeleter<BSFixedString, BGSCharacterMorph::BoneBaseScales *>>(BSContainer::HashMapDeleter<BSFixedString, BGSCharacterMorph::BoneBaseScales *> &, bool);
template BGSKeyword *&& std::move<BGSKeyword *&>(BGSKeyword *&);
template BSScrapArray<BGSKeyword *>::BSScrapArray(unsigned int);
template BSScrapArray<IKeywordFormBase const *>::BSScrapArray();
template BSScrapArray<InteractionUtils::InteractionCombatData>::BSScrapArray();
template BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSColorForm *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSKeyword *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BGSTextureSet *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSCharacterTint::Template::Group *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<TESNPC *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>();
template BSTArray<EquipSlotData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>::BSTArray();
template BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSCharacterMorph::Group *>::BSTArrayConstIterator(BGSCharacterMorph::Group *const *);
template BSTArrayConstIterator<BGSCharacterMorph::FacialBoneRegion *>::BSTArrayConstIterator(BGSCharacterMorph::FacialBoneRegion *const *);
template BSTArrayConstIterator<BGSCharacterMorph::FacialBoneRegion *>::BSTArrayConstIterator(BSTArrayConstIterator<BGSCharacterMorph::FacialBoneRegion *> const &);
template BSTArrayIterator<BGSCharacterMorph::Group *>::BSTArrayIterator(BGSCharacterMorph::Group **);
template BSTArrayIterator<BGSCharacterMorph::FacialBoneRegion *>::BSTArrayIterator(BGSCharacterMorph::FacialBoneRegion **);
template BSTArrayIterator<BGSCharacterMorph::FacialBoneRegion *>::BSTArrayIterator(BSTArrayIterator<BGSCharacterMorph::FacialBoneRegion *> const &);
template BSTDefaultScatterTable<unsigned int, BGSCharacterMorph::Slider *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<TESRace const *, IDLE_CHATTER_VALUE>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BoneBaseScales *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax *>::BSTDefaultScatterTable();
template BSTHashMap<unsigned int, BGSCharacterMorph::Slider *, BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<TESRace const *, IDLE_CHATTER_VALUE, BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSCharacterMorph::Slider *, BSTDefaultScatterTable<unsigned int, BGSCharacterMorph::Slider *>>>::BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSCharacterMorph::Slider *, BSTDefaultScatterTable<unsigned int, BGSCharacterMorph::Slider *>>>();
template BSTHashMapBase<BSTHashMapTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTDefaultScatterTable<TESRace const *, IDLE_CHATTER_VALUE>>>::BSTHashMapBase<BSTHashMapTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTDefaultScatterTable<TESRace const *, IDLE_CHATTER_VALUE>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BoneBaseScales *>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BoneBaseScales *>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax *>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax *>>>();
template BSTScatterTable<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<TESRace const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<TESRace const *, IDLE_CHATTER_VALUE>::BSTScatterTableDefaultKVStorage(TESRace const *const &, IDLE_CHATTER_VALUE const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template ConcreteFormFactory<TESRace, 17>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESRace, 17, 50, 5>::ConcreteObjectFormFactory(char const *);
template TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>::FirstObjectComparisonFunctor();
template NiPointer<BGSAttackData>::NiPointer();
template BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSColorForm *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSTextureSet *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<TESNPC *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>::~BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>();
template BSTArray<EquipSlotData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSCharacterMorph::Group *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSCharacterMorph::FacialBoneRegion *>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSCharacterMorph::Group *>::~BSTArrayIterator();
template BSTArrayIterator<BGSCharacterMorph::FacialBoneRegion *>::~BSTArrayIterator();
template BSTDefaultScatterTable<unsigned int, BGSCharacterMorph::Slider *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<TESRace const *, IDLE_CHATTER_VALUE>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BoneBaseScales *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax *>::~BSTDefaultScatterTable();
template BSTHashMap<unsigned int, BGSCharacterMorph::Slider *, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<TESRace const *, IDLE_CHATTER_VALUE, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSCharacterMorph::Slider *, BSTDefaultScatterTable<unsigned int, BGSCharacterMorph::Slider *>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSCharacterMorph::Slider *, BSTDefaultScatterTable<unsigned int, BGSCharacterMorph::Slider *>>>();
template BSTHashMapBase<BSTHashMapTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTDefaultScatterTable<TESRace const *, IDLE_CHATTER_VALUE>>>::~BSTHashMapBase<BSTHashMapTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTDefaultScatterTable<TESRace const *, IDLE_CHATTER_VALUE>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BoneBaseScales *>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BoneBaseScales *>>>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax *>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax *>>>();
template BSTScatterTable<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<TESRace const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, BGSCharacterMorph::BoneBaseScales *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>::~BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>();
template ConcreteFormFactory<TESRace, 17>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESRace, 17, 50, 5>::~ConcreteObjectFormFactory();
template NiPointer<BGSAttackData>::~NiPointer();
template BSTArrayIterator<BGSCharacterMorph::FacialBoneRegion *> const & BSTArrayIterator<BGSCharacterMorph::FacialBoneRegion *>::operator=(BSTArrayIterator<BGSCharacterMorph::FacialBoneRegion *> const &);
template bool BSTArrayConstIterator<BGSCharacterMorph::Group *>::operator!=(BSTArrayConstIterator<BGSCharacterMorph::Group *> const &) const;
template bool BSTArrayConstIterator<BGSCharacterMorph::FacialBoneRegion *>::operator!=(BSTArrayConstIterator<BGSCharacterMorph::FacialBoneRegion *> const &) const;
template BGSCharacterMorph::Group *const & BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSColorForm *& BSTArray<BGSColorForm *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSTextureSet *& BSTArray<BGSTextureSet *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSTextureSet *const & BSTArray<BGSTextureSet *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESNPC *& BSTArray<TESNPC *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>> const & BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template EquipSlotData & BSTArray<EquipSlotData, BSTArrayHeapAllocator>::operator[](unsigned int);
template TESRace::MOVEMENT_SPEED_OVERRIDE & BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>::operator[](unsigned int);
template TESRace::MOVEMENT_SPEED_OVERRIDE const & BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BGSCharacterMorph::Group *, BGSCharacterMorph::Group const *>::operator()(BGSCharacterMorph::Group *const &, BGSCharacterMorph::Group const *const &) const;
template BGSDebris * TESForm::DefaultFormIDResolver<BGSDebris>::operator()(unsigned int &);
template BGSMovementType * TESForm::DefaultFormIDResolver<BGSMovementType>::operator()(unsigned int &);
template TESRace * TESForm::DefaultFormIDResolver<TESRace>::operator()(unsigned int &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(TESRace const *const &, IDLE_CHATTER_VALUE const &) const;
template unsigned int BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator>::Add(BGSCharacterMorph::Group *const &);
template unsigned int BSTArray<BGSColorForm *, BSTArrayHeapAllocator>::Add(BGSColorForm *const &);
template unsigned int BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::Add(BGSHeadPart *&&);
template unsigned int BSTArray<BGSKeyword *, BSScrapArrayAllocator>::Add(BGSKeyword *&&);
template unsigned int BSTArray<BGSTextureSet *, BSTArrayHeapAllocator>::Add(BGSTextureSet *&&);
template unsigned int BSTArray<BGSTextureSet *, BSTArrayHeapAllocator>::Add(BGSTextureSet *const &);
template unsigned int BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>::Add(BGSCharacterMorph::FacialBoneRegion *const &);
template unsigned int BSTArray<TESNPC *, BSTArrayHeapAllocator>::Add(TESNPC *const &);
template unsigned int BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>::Add(TESRace::MOVEMENT_SPEED_OVERRIDE const &);
template unsigned int BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::Add(BGSCharacterMorph::Preset const &);
template unsigned int BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSColorForm *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSTextureSet *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<TESNPC *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<EquipSlotData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSColorForm *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSTextureSet *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESNPC *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<EquipSlotData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax *>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template TESForm * ConcreteFormFactory<TESRace, 17>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSColorForm *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSTextureSet *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESNPC *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<EquipSlotData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BGSCharacterMorph::Group *const & BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BGSTextureSet *const & BSTArray<BGSTextureSet *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BGSCharacterMorph::FacialBoneRegion *const & BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template TESNPC *const & BSTArray<TESNPC *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>> const & BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template InteractionUtils::InteractionCombatData const & BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template ENUM_FORM_ID ConcreteFormFactory<TESRace, 17>::GetFormID() const;
template char const * ConcreteFormFactory<TESRace, 17>::GetFormName() const;
template unsigned int BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BGSCharacterMorph::FacialBoneRegion *>);
template EquipSlotData & BSTArray<EquipSlotData, BSTArrayHeapAllocator>::GetLast();
template BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage> *);
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESRace, 17, 50, 5>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESRace, 17, 50, 5>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESRace, 17, 50, 5>::GetObjectType() const;
template unsigned int BSTScatterTableDefaultHashPolicy<TESRace const *>::Hash(TESRace const *const &) const;
template BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BGSKeyword *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESRace const *const &, IDLE_CHATTER_VALUE const &);
template struct Emit<const BoundAnimationData * (AnimationClipDataSingleton::AnimationClipData::*)() const, &AnimationClipDataSingleton::AnimationClipData::QAnimData>;
template struct Emit<const BSTHashMap<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTDefaultScatterTable> & (BGSCharacterMorph::FacialBoneRegion::*)() const, &BGSCharacterMorph::FacialBoneRegion::QBoneMinMaxMap>;
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, BGSCharacterMorph::Slider *>::QKey() const;
template TESRace const *const & BSTScatterTableDefaultKVStorage<TESRace const *, IDLE_CHATTER_VALUE>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>::QKey() const;
template TESRace const *const & BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSCharacterMorph::Slider *, BSTDefaultScatterTable<unsigned int, BGSCharacterMorph::Slider *>>>::QSize() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>>>::QSize() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BoneBaseScales *>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template NiPoint3 const & AnimationStanceNodeLocationData<NiPoint3>::QStanceLocation(unsigned int) const;
template BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BGSCharacterMorph::Slider *const & BSTScatterTableDefaultKVStorage<unsigned int, BGSCharacterMorph::Slider *>::QValue() const;
template IDLE_CHATTER_VALUE const & BSTScatterTableDefaultKVStorage<TESRace const *, IDLE_CHATTER_VALUE>::QValue() const;
template BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *const & BSTScatterTableDefaultKVStorage<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>::QValue() const;
template BGSCharacterMorph::Slider *const & BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>::QValue() const;
template IDLE_CHATTER_VALUE const & BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>::QValue() const;
template BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *const & BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<IAnimationStanceData>::Release(IAnimationStanceData *);
template void NiPointer<BGSAttackData>::Release(BGSAttackData *);
template void BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BGSColorForm *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BGSTextureSet *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<TESNPC *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<EquipSlotData, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTDefaultScatterTable<TESRace const *, IDLE_CHATTER_VALUE>>>::Remove(TESRace const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage> *, unsigned int, TESRace const *const &);
template BSTArrayIterator<BGSCharacterMorph::FacialBoneRegion *> BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BGSCharacterMorph::FacialBoneRegion *>);
template BSTArrayIterator<BGSCharacterMorph::FacialBoneRegion *> BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BGSCharacterMorph::FacialBoneRegion *>);
template void BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<EquipSlotData, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(TESRace const *const &);
template bool BSTArray<BGSTextureSet *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<BGSHeadPart *, BSTArrayHeapAllocator>::SetAt(unsigned int, BGSHeadPart *const &);
template void BSTArray<BGSTextureSet *, BSTArrayHeapAllocator>::SetAt(unsigned int, BGSTextureSet *const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSCharacterMorph::Slider *, BSTDefaultScatterTable<unsigned int, BGSCharacterMorph::Slider *>>>::SetAt(unsigned int const &, BGSCharacterMorph::Slider *const &);
template bool BSTHashMapBase<BSTHashMapTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTDefaultScatterTable<TESRace const *, IDLE_CHATTER_VALUE>>>::SetAt(TESRace const *const &, IDLE_CHATTER_VALUE const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>>>::SetAt(BSFixedString const &, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::BoneBaseScales *>>>::SetAt(BSFixedString const &, BGSCharacterMorph::BoneBaseScales *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, BGSCharacterMorph::Slider *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESRace const *const &, IDLE_CHATTER_VALUE const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, BGSCharacterMorph::BoneBaseScales *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESRace const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, BGSCharacterMorph::Slider *>::SetValue(BGSCharacterMorph::Slider *const &);
template void BSTScatterTableDefaultKVStorage<TESRace const *, IDLE_CHATTER_VALUE>::SetValue(IDLE_CHATTER_VALUE const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *>::SetValue(BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, BGSCharacterMorph::BoneBaseScales *>::SetValue(BGSCharacterMorph::BoneBaseScales *const &);
template void BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Slider *, BSTScatterTableDefaultKVStorage>::SetValue(BGSCharacterMorph::Slider *const &);
template void BSTScatterTableEntry<TESRace const *, IDLE_CHATTER_VALUE, BSTScatterTableDefaultKVStorage>::SetValue(IDLE_CHATTER_VALUE const &);
template void BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *, BSTScatterTableDefaultKVStorage>::SetValue(BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *const &);
template void BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTScatterTableDefaultKVStorage>::SetValue(BGSCharacterMorph::BoneBaseScales *const &);
template BSTArrayIterator<BGSCharacterMorph::Group *> BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSCharacterMorph::FacialBoneRegion *> BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSCharacterMorph::Group *> BSTArray<BGSCharacterMorph::Group *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSCharacterMorph::FacialBoneRegion *> BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template bool BSTArray<unsigned int, BSTArrayHeapAllocator>::AppendTo<unsigned int, BSScrapArrayAllocator>(BSTArray<unsigned int, BSScrapArrayAllocator> &) const;
template void BSTArray<BSTTuple<float, BGSAttackData *>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<float, BGSAttackData *> const &>(unsigned int, unsigned int, BSTTuple<float, BGSAttackData *> const &);
template unsigned int Find<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator, unsigned int>(BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator> const &, unsigned int const &, unsigned int, TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceFireLocationData<NiPoint3>> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<float, BGSAttackData *>, TupleUtils::FirstObjectSortingFunctor<float, BGSAttackData *>, BSScrapArrayAllocator, BSTTuple<float, BGSAttackData *>>(BSTArray<BSTTuple<float, BGSAttackData *>, BSScrapArrayAllocator> const &, BSTTuple<float, BGSAttackData *> const &, TupleUtils::FirstObjectSortingFunctor<float, BGSAttackData *> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<float, BGSAttackData *>, TupleUtils::FirstObjectSortingFunctor<float, BGSAttackData *>, BSScrapArrayAllocator, BSTTuple<float, BGSAttackData *>>(BSTArray<BSTTuple<float, BGSAttackData *>, BSScrapArrayAllocator> const &, BSTTuple<float, BGSAttackData *> const &, TupleUtils::FirstObjectSortingFunctor<float, BGSAttackData *> const &, bool &);
template bool IsInArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator, unsigned int>(BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator> const &, unsigned int const &, TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceFireLocationData<NiPoint3>> const &);
template unsigned int SortedInsert<BSTTuple<float, BGSAttackData *>, TupleUtils::FirstObjectSortingFunctor<float, BGSAttackData *>, BSScrapArrayAllocator>(BSTArray<BSTTuple<float, BGSAttackData *>, BSScrapArrayAllocator> &, BSTTuple<float, BGSAttackData *> const &, TupleUtils::FirstObjectSortingFunctor<float, BGSAttackData *> const &);
template BSScrapArray<BSTTuple<float, BGSAttackData *>>::BSScrapArray();
template BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<float, BGSAttackData *>, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>::BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>(BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>> const *);
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>>::BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>>(BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>> const *);
template BSTArrayConstIterator<BSStringT<char, -1, DynamicMemoryManagementPol>>::BSTArrayConstIterator(BSStringT<char, -1, DynamicMemoryManagementPol> const *);
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>::BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>(BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>> *);
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>>::BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>>(BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>> *);
template BSTArrayIterator<BSStringT<char, -1, DynamicMemoryManagementPol>>::BSTArrayIterator(BSStringT<char, -1, DynamicMemoryManagementPol> *);
template BSTTuple<float, BGSAttackData *>::BSTTuple(BSTTuple<float, BGSAttackData *> const &);
template TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceFireLocationData<NiPoint3>>::FirstObjectComparisonFunctor();
template TupleUtils::FirstObjectSortingFunctor<float, BGSAttackData *>::FirstObjectSortingFunctor();
template BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::~BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<float, BGSAttackData *>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>::~BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>();
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>>::~BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>>();
template BSTArrayConstIterator<BSStringT<char, -1, DynamicMemoryManagementPol>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>::~BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>();
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>>::~BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>>();
template BSTArrayIterator<BSStringT<char, -1, DynamicMemoryManagementPol>>::~BSTArrayIterator();
template BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>::~BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template NiPointer<BGSAttackData> & NiPointer<BGSAttackData>::operator=(NiPointer<BGSAttackData> const &);
template bool BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>::operator!=(BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>>::operator!=(BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>> const &) const;
template bool BSTArrayConstIterator<BSStringT<char, -1, DynamicMemoryManagementPol>>::operator!=(BSTArrayConstIterator<BSStringT<char, -1, DynamicMemoryManagementPol>> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>> const & BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<float, BGSAttackData *> & BSTArray<BSTTuple<float, BGSAttackData *>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<float, BGSAttackData *> const & BSTArray<BSTTuple<float, BGSAttackData *>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template int TupleUtils::FirstObjectSortingFunctor<float, BGSAttackData *>::operator()(BSTTuple<float, BGSAttackData *> const &, BSTTuple<float, BGSAttackData *> const &) const;
template BGSAttackData * NiPointer<BGSAttackData>::Acquire(BGSAttackData *);
template unsigned int BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::Add();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiPointer<BGSAttackData>, BSTDefaultScatterTable<BSFixedString, NiPointer<BGSAttackData>>>>::Begin() const;
template void BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<float, BGSAttackData *>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, BGSAttackData *>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiPointer<BGSAttackData>, BSTDefaultScatterTable<BSFixedString, NiPointer<BGSAttackData>>>>::End() const;
template BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage> const *);
template bool BSTArray<BSTTuple<float, BGSAttackData *>, BSScrapArrayAllocator>::Insert(unsigned int, BSTTuple<float, BGSAttackData *> const &);
template bool BSTArray<BSTTuple<float, BGSAttackData *>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template NiPoint3 const & AnimationStanceFireLocationData<NiPoint3>::QFireLocation(BSTPoint2<char, BSTPointDefaultOps<char>> const &) const;
template NiPoint3 const & AnimationStanceFireLocationData<NiPoint3>::QFireLocation() const;
template BSTPoint2<char, BSTPointDefaultOps<char>> const & AnimationStanceFireLocationData<NiPoint3>::QGridExtents() const;
template unsigned int AnimationStanceFireLocationData<NiPoint3>::QGridOffset(BSTPoint2<char, BSTPointDefaultOps<char>> const &) const;
template bool AnimationStanceFireLocationData<NiPoint3>::QHasGrid() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiPointer<BGSAttackData>, BSTDefaultScatterTable<BSFixedString, NiPointer<BGSAttackData>>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template NiPointer<BGSAttackData> const & BSTScatterTableDefaultKVStorage<BSFixedString, NiPointer<BGSAttackData>>::QValue() const;
template NiPointer<BGSAttackData> const & BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>> BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>> BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSStringT<char, -1, DynamicMemoryManagementPol>> BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>> BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>> BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSStringT<char, -1, DynamicMemoryManagementPol>> BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::end();
#endif
