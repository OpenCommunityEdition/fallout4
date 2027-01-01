// The inline functions and templates of headers that the original's compiler wrote out for TESObjectWEAP.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) SubgraphIdentifier;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) BGSAimModel;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) Main;
class __declspec(dllexport) TESLeveledList;
class __declspec(dllexport) PlayerCamera;
class __declspec(dllexport) NiTransform;
class __declspec(dllexport) TESAmmo;
class __declspec(dllexport) TESRace;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsbasicstreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/combat/vats.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmod_container.h"
#include "shared/formcomponents/bgsmod_filter.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tempeffects/bstempeffectdebris.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/objects/bgsaimmodel.h"
#include "shared/tesforms/objects/bgsmod_bridge.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/bgszoomdata.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/teslevitem.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#ifdef BETAVERSION
#include "shared/animation/animationsystemutils.h"
#include "shared/misc/bgsjsonutil.h"
#include "shared/tesforms/objects/tesobjectweap.local.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSStreamer::BaseT<BSStreamer::StaticAllocator<312>> const & BSStreamer::BaseT<BSStreamer::StaticAllocator<312>>::operator>><char>(char &) const;
template BSStreamer::BaseT<BSStreamer::StaticAllocator<312>> const & BSStreamer::BaseT<BSStreamer::StaticAllocator<312>>::operator>><unsigned char>(unsigned char &) const;
template BSStreamer::BaseT<BSStreamer::StaticAllocator<10>> const & BSStreamer::BaseT<BSStreamer::StaticAllocator<10>>::operator>><unsigned short>(unsigned short &) const;
template BSStreamer::BaseT<BSStreamer::StaticAllocator<312>> const & BSStreamer::BaseT<BSStreamer::StaticAllocator<312>>::operator>><unsigned short>(unsigned short &) const;
template BSStreamer::BaseT<BSStreamer::StaticAllocator<10>> const & BSStreamer::BaseT<BSStreamer::StaticAllocator<10>>::operator>><unsigned int>(unsigned int &) const;
template BSStreamer::BaseT<BSStreamer::StaticAllocator<312>> const & BSStreamer::BaseT<BSStreamer::StaticAllocator<312>>::operator>><unsigned int>(unsigned int &) const;
template BSStreamer::BaseT<BSStreamer::StaticAllocator<32>> const & BSStreamer::BaseT<BSStreamer::StaticAllocator<32>>::operator>><unsigned int>(unsigned int &) const;
template BSStreamer::BaseT<BSStreamer::StaticAllocator<10>> const & BSStreamer::BaseT<BSStreamer::StaticAllocator<10>>::operator>><float>(float &) const;
template BSStreamer::BaseT<BSStreamer::StaticAllocator<312>> const & BSStreamer::BaseT<BSStreamer::StaticAllocator<312>>::operator>><float>(float &) const;
template BSStreamer::BaseT<BSStreamer::StaticAllocator<32>> const & BSStreamer::BaseT<BSStreamer::StaticAllocator<32>>::operator>><float>(float &) const;
template BSStreamer::BaseT<BSStreamer::StaticAllocator<312>> const & BSStreamer::BaseT<BSStreamer::StaticAllocator<312>>::operator>><SOUND_LEVEL>(SOUND_LEVEL &) const;
template BSStreamer::BaseT<BSStreamer::StaticAllocator<312>> const & BSStreamer::BaseT<BSStreamer::StaticAllocator<312>>::operator>><STAGGER_MAGNITUDE>(STAGGER_MAGNITUDE &) const;
template BSStreamer::BaseT<BSStreamer::StaticAllocator<312>> const & BSStreamer::BaseT<BSStreamer::StaticAllocator<312>>::operator>><WEAPONHITBEHAVIOR>(WEAPONHITBEHAVIOR &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><WEAPON_RUMBLE_PATTERN>(WEAPON_RUMBLE_PATTERN &) const;
template BSStreamer::BaseT<BSStreamer::StaticAllocator<32>> const & BSStreamer::BaseT<BSStreamer::StaticAllocator<32>>::operator>><bool>(bool &) const;
template unsigned int BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::Add<TESObjectWEAP *>(TESObjectWEAP *);
template unsigned int BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::Add<TESRace *>(TESRace *);
template unsigned int BSTArray<NiPointer<Projectile>, BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>>(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>);
template void BGSMod::Property::Mod::Apply<unsigned char>(unsigned char &, unsigned char const &, unsigned char) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template void BSTArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<WeaponFiredEvent> *const &>(unsigned int, unsigned int, BSTEventSink<WeaponFiredEvent> *const &);
template void BSTArray<TESObjectWEAP *, BSScrapArrayAllocator>::ConstructItems<TESObjectWEAP *const &>(unsigned int, unsigned int, TESObjectWEAP *const &);
template void BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::ConstructItems<TESObjectWEAP *>(unsigned int, unsigned int, TESObjectWEAP *);
template void BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>::ConstructItems<TESRace *>(unsigned int, unsigned int, TESRace *);
template void BSTArray<NiPointer<Projectile>, BSScrapArrayAllocator>::ConstructItems<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>>(unsigned int, unsigned int, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>);
template void TESForm::CopyMember<BGSMod::Attachment::Mod>(BGSMod::Attachment::Mod *, BGSMod::Attachment::Mod *&);
template void TESForm::CopyMember<BGSMod::Attachment::Mod>(BGSMod::Attachment::Mod *, BGSMod::Attachment::Mod *&, TESForm *);
template unsigned int Find<BSTEventSink<WeaponFiredEvent> *, ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent> *, BSTEventSink<WeaponFiredEvent> *>, BSTArrayHeapAllocator, BSTEventSink<WeaponFiredEvent> *>(BSTArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<WeaponFiredEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent> *, BSTEventSink<WeaponFiredEvent> *> const &);
template unsigned int Find<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator, BSTEventSink<WeaponFiredEvent> *>(BSTArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<WeaponFiredEvent> *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<MELEE_ATTACK_SPEED>(BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, MELEE_ATTACK_SPEED &) const;
template bool TESFile::GetChunkDataStructStream<TESObjectWEAP::RangedData>(TESObjectWEAP::RangedData &);
template bool TESForm::InitItemT<BGSAimModel>(BGSAimModel *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<BGSZoomData>(BGSZoomData *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<BGSMod::Attachment::Mod>(BGSMod::Attachment::Mod *&, unsigned int &);
template bool TESForm::InitItemT<TESAmmo>(TESAmmo *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<TESLevItem>(TESLevItem *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSAimModel, TESForm::DefaultFormIDResolver<BGSAimModel>>(BGSAimModel *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSZoomData, TESForm::DefaultFormIDResolver<BGSZoomData>>(BGSZoomData *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESAmmo, TESForm::DefaultFormIDResolver<TESAmmo>>(TESAmmo *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESLevItem, TESForm::DefaultFormIDResolver<TESLevItem>>(TESLevItem *&, unsigned int &, TESForm *);
template bool BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, SubgraphIdentifier const &, SubgraphIdentifier const &, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(SubgraphIdentifier const &, SubgraphIdentifier const &, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool IsInArray<BSTEventSink<WeaponFiredEvent> *, ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent> *, BSTEventSink<WeaponFiredEvent> *>, BSTArrayHeapAllocator, BSTEventSink<WeaponFiredEvent> *>(BSTArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<WeaponFiredEvent> *const &, ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent> *, BSTEventSink<WeaponFiredEvent> *> const &);
template bool IsInArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator, BSTEventSink<WeaponFiredEvent> *>(BSTArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<WeaponFiredEvent> *const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, MELEE_ATTACK_SPEED const &)>(void (&)(unsigned int const &, MELEE_ATTACK_SPEED const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, MELEE_ATTACK_SPEED const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl<BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(SubgraphIdentifier const &, SubgraphIdentifier const &, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, MELEE_ATTACK_SPEED const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>::BSPointerHandleSmartPointer(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>> const &);
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>::BSPointerHandleSmartPointer(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> const &);
template BSScrapArray<NiPointer<Projectile>>::BSScrapArray(unsigned int);
template BSScrapArray<NiPoint2>::BSScrapArray();
template BSTArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<Projectile>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPoint2, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<WeaponFiredEvent> *>::BSTArrayConstIterator(BSTEventSink<WeaponFiredEvent> *const *);
template BSTArrayIterator<BSTEventSink<WeaponFiredEvent> *>::BSTArrayIterator(BSTEventSink<WeaponFiredEvent> **);
template BSTDefaultScatterTable<unsigned int, MELEE_ATTACK_SPEED>::BSTDefaultScatterTable();
template BSTEventSource<WeaponFiredEvent>::BSTEventSource();
template BSTHashMap<unsigned int, MELEE_ATTACK_SPEED, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, MELEE_ATTACK_SPEED, BSTDefaultScatterTable<unsigned int, MELEE_ATTACK_SPEED>>>::BSTHashMapBase();
template BSTScatterTable<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<unsigned int, MELEE_ATTACK_SPEED>::BSTScatterTableDefaultKVStorage(unsigned int const &, MELEE_ATTACK_SPEED const &);
template BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, MELEE_ATTACK_SPEED const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSStreamer::BaseT<BSStreamer::StaticAllocator<10>>::BaseT(bool);
template BSStreamer::BaseT<BSStreamer::StaticAllocator<312>>::BaseT(bool);
template BSStreamer::BaseT<BSStreamer::StaticAllocator<32>>::BaseT(bool);
template BSStreamer::BasicStreamer<10>::BasicStreamer(bool);
template BSStreamer::BasicStreamer<312>::BasicStreamer(bool);
template BSStreamer::BasicStreamer<32>::BasicStreamer(bool);
template ConcreteBoundObjectFormFactory<TESObjectWEAP, 43, 12, 1>::ConcreteBoundObjectFormFactory(char const *, BGSMod::Property::BridgeI const *);
template ConcreteFormFactory<TESObjectWEAP, 43>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESObjectWEAP, 43, 12, 1>::ConcreteObjectFormFactory(char const *);
template NiPointer<BSTempEffectDebris>::NiPointer(BSTempEffectDebris *);
template NiPointer<Projectile>::NiPointer(NiPointer<Projectile> const &);
template NiPointer<Projectile>::NiPointer();
template BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSStreamer::StaticAllocator<10>::StaticAllocator();
template BSStreamer::StaticAllocator<312>::StaticAllocator();
template BSStreamer::StaticAllocator<32>::StaticAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(MELEE_ATTACK_SPEED *);
template BSTScrapSet<SubgraphIdentifier>::Entry::Entry(BSTScrapSet<SubgraphIdentifier>::Entry const &);
template BSTScrapSet<SubgraphIdentifier>::Entry::Entry();
template BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::Entry::Entry(char const *, SettingT<GameSettingCollection> *, SettingT<GameSettingCollection> *, void (*)(TESObjectWEAP::InstanceData &, BGSMod::Property::Mod const &, TESBoundObject const *, unsigned char), bool (*)(TESObjectWEAP::InstanceData const &, BGSMod::Filter::Value &), bool);
template BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager>>::~BSPointerHandleSmartPointer();
template BSTArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<Projectile>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<NiPoint2, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<WeaponFiredEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<WeaponFiredEvent> *>::~BSTArrayIterator();
template BSTDefaultScatterTable<unsigned int, MELEE_ATTACK_SPEED>::~BSTDefaultScatterTable();
template BSTHashMap<unsigned int, MELEE_ATTACK_SPEED, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, MELEE_ATTACK_SPEED, BSTDefaultScatterTable<unsigned int, MELEE_ATTACK_SPEED>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template ConcreteBoundObjectFormFactory<TESObjectWEAP, 43, 12, 1>::~ConcreteBoundObjectFormFactory();
template ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESObjectWEAP, 43, 12, 1>::~ConcreteObjectFormFactory();
template NiPointer<BSTempEffectDebris>::~NiPointer();
template NiPointer<Projectile>::~NiPointer();
template BSTScrapSet<SubgraphIdentifier>::Entry::~Entry();
template BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template NiPointer<Projectile> & NiPointer<Projectile>::operator=(Projectile *);
template BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(SubgraphIdentifier const &);
template BSTScrapSet<SubgraphIdentifier>::Entry const & BSTScrapSet<SubgraphIdentifier>::Entry::operator=(BSTScrapSet<SubgraphIdentifier>::Entry const &);
template BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(SubgraphIdentifier const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(MELEE_ATTACK_SPEED const &);
template bool BSTSmartPointer<VATSCommand, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::Entry::operator==(char const *) const;
template bool BSTArrayConstIterator<BSTEventSink<WeaponFiredEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<WeaponFiredEvent> *> const &) const;
template bool NiPointer<Projectile>::operator!=(Projectile *) const;
template struct Emit<bool (TESObjectWEAP::RangedData::*)(const TESObjectWEAP::RangedData &) const, &TESObjectWEAP::RangedData::operator!=>;
template BSTEventSink<WeaponFiredEvent> *const & BSTArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<Projectile> & BSTArray<NiPointer<Projectile>, BSScrapArrayAllocator>::operator[](unsigned int);
template NiPoint2 & BSTArray<NiPoint2, BSScrapArrayAllocator>::operator[](unsigned int);
template Projectile * NiPointer<Projectile>::operator->() const;
template BGSMod::Template::Item *const & BSTArrayConstIterator<BGSMod::Template::Item *>::operator*() const;
template BSTEventSink<WeaponFiredEvent> *& BSTArrayIterator<BSTEventSink<WeaponFiredEvent> *>::operator*() const;
template BSTArrayConstIterator<BGSMod::Template::Item *> & BSTArrayConstIterator<BGSMod::Template::Item *>::operator++();
template BSTArrayIterator<BSTEventSink<WeaponFiredEvent> *> & BSTArrayIterator<BSTEventSink<WeaponFiredEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent> *, BSTEventSink<WeaponFiredEvent> *>::operator()(BSTEventSink<WeaponFiredEvent> *const &, BSTEventSink<WeaponFiredEvent> *const &) const;
template BGSAimModel * TESForm::DefaultFormIDResolver<BGSAimModel>::operator()(unsigned int &);
template BGSZoomData * TESForm::DefaultFormIDResolver<BGSZoomData>::operator()(unsigned int &);
template TESAmmo * TESForm::DefaultFormIDResolver<TESAmmo>::operator()(unsigned int &);
template TESLevItem * TESForm::DefaultFormIDResolver<TESLevItem>::operator()(unsigned int &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(unsigned int const &, MELEE_ATTACK_SPEED const &) const;
template void BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::Entry::operator()(TESObjectWEAP::InstanceData &, BGSMod::Property::Mod const &, TESBoundObject const *, unsigned char) const;
template bool BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::Entry::operator()(TESObjectWEAP::InstanceData const &, BGSMod::Filter::Value &) const;
template BSTempEffectDebris * NiPointer<BSTempEffectDebris>::Acquire(BSTempEffectDebris *);
template Projectile * NiPointer<Projectile>::Acquire(Projectile *);
template unsigned int BSTArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<WeaponFiredEvent> *const &);
template unsigned int BSTArray<TESObjectWEAP *, BSScrapArrayAllocator>::Add(TESObjectWEAP *const &);
template bool BSTScrapSet<SubgraphIdentifier>::AddElementUnique(SubgraphIdentifier const &);
template unsigned int BSTArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<TESObjectWEAP *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<Projectile>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::ApplyMods(void *, BGSObjectInstanceExtra const &, TESBoundObject const *) const;
template void BSTArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<Projectile>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiPoint2, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiPoint2, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, MELEE_ATTACK_SPEED const &);
template TESForm * ConcreteFormFactory<TESObjectWEAP, 43>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<Projectile>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPoint2, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, MELEE_ATTACK_SPEED, BSTDefaultScatterTable<unsigned int, MELEE_ATTACK_SPEED>>>::GetAt(unsigned int const &, MELEE_ATTACK_SPEED &) const;
template BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, MELEE_ATTACK_SPEED &) const;
template ENUM_FORM_ID ConcreteFormFactory<TESObjectWEAP, 43>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectWEAP, 43>::GetFormName() const;
template InteractionUtils::InteractionData & BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>::GetLast();
template BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> *);
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESObjectWEAP, 43, 12, 1>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESObjectWEAP, 43, 12, 1>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESObjectWEAP, 43, 12, 1>::GetObjectType() const;
template BGSMod::Property::BridgeI const * ConcreteBoundObjectFormFactory<TESObjectWEAP, 43, 12, 1>::GetPropertyBridge() const;
template char const * BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetPropertyDisplayName(unsigned int) const;
template SettingT<GameSettingCollection> const * BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetPropertyDisplayNameGS(unsigned int) const;
template float BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetPropertyDisplayScale(unsigned int) const;
template bool BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetPropertyHigherIsBad(unsigned int) const;
template char const * BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetPropertyName(unsigned int) const;
template bool BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetPropertyValue(unsigned int, TBO_InstanceData const &, BGSMod::Filter::Value &) const;
template bool BSPointerHandleManagerInterface<Projectile, HandleManager>::GetSmartPointer(BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> const &, NiPointer<Projectile> &);
template char const * BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::GetViewablePropertyName(unsigned int) const;
template BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<NiPointer<Projectile>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, MELEE_ATTACK_SPEED const &);
template void BSTEventSource<WeaponFiredEvent>::Notify(WeaponFiredEvent const &);
template struct Emit<const NiPointer<Actor> & (VATS::*)() const, &VATS::QAttacker>;
template unsigned char const * BSStreamer::StaticAllocator<10>::QBuffer() const;
template unsigned char const * BSStreamer::StaticAllocator<312>::QBuffer() const;
template unsigned char const * BSStreamer::StaticAllocator<32>::QBuffer() const;
template char const * BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::Entry::QDisplayName() const;
template SettingT<GameSettingCollection> const * BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::Entry::QDisplayNameGS() const;
template float BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::Entry::QDisplayScale() const;
template bool BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::Entry::QHigherIsBad() const;
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, MELEE_ATTACK_SPEED>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template SubgraphIdentifier const & BSTScrapSet<SubgraphIdentifier>::Entry::QKey() const;
template BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template unsigned int BSStreamer::StaticAllocator<10>::QMaxSize();
template unsigned int BSStreamer::StaticAllocator<312>::QMaxSize();
template unsigned int BSStreamer::StaticAllocator<32>::QMaxSize();
template char const * BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::Entry::QName() const;
template BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template struct Emit<const NiPointer<Actor> & (VATS::*)() const, &VATS::QStranger>;
template BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template MELEE_ATTACK_SPEED const & BSTScatterTableDefaultKVStorage<unsigned int, MELEE_ATTACK_SPEED>::QValue() const;
template MELEE_ATTACK_SPEED const & BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template SubgraphIdentifier const & BSTScrapSet<SubgraphIdentifier>::Entry::QValue() const;
template void BSStreamer::BaseT<BSStreamer::StaticAllocator<10>>::Read(unsigned char *, unsigned int) const;
template void BSStreamer::BaseT<BSStreamer::StaticAllocator<312>>::Read(unsigned char *, unsigned int) const;
template void BSStreamer::BaseT<BSStreamer::StaticAllocator<32>>::Read(unsigned char *, unsigned int) const;
template void BSTEventSource<WeaponFiredEvent>::RegisterSink(BSTEventSink<WeaponFiredEvent> *);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<BSTempEffectDebris>::Release(BSTempEffectDebris *);
template void NiPointer<Projectile>::Release(Projectile *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, MELEE_ATTACK_SPEED, BSTDefaultScatterTable<unsigned int, MELEE_ATTACK_SPEED>>>::RemoveAt(unsigned int const &, MELEE_ATTACK_SPEED &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAt(BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, MELEE_ATTACK_SPEED &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(unsigned int const &, MELEE_ATTACK_SPEED &);
template void BSTArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSStreamer::BaseT<BSStreamer::StaticAllocator<10>>::Reset();
template void BSStreamer::BaseT<BSStreamer::StaticAllocator<312>>::Reset();
template void BSStreamer::BaseT<BSStreamer::StaticAllocator<32>>::Reset();
template void BSTScrapSet<SubgraphIdentifier>::Entry::Set(SubgraphIdentifier const &, SubgraphIdentifier const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, MELEE_ATTACK_SPEED, BSTDefaultScatterTable<unsigned int, MELEE_ATTACK_SPEED>>>::SetAt(unsigned int const &, MELEE_ATTACK_SPEED const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<SubgraphIdentifier, SubgraphIdentifier, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAtIfNotPresent(SubgraphIdentifier const &, SubgraphIdentifier const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, MELEE_ATTACK_SPEED const &);
template struct Emit<void (TESObjectWEAP::InstanceData::*)(unsigned int, bool), &TESObjectWEAP::InstanceData::SetFlags>;
template void BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template bool BSTArray<NiPoint2, BSScrapArrayAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, MELEE_ATTACK_SPEED>::SetValue(MELEE_ATTACK_SPEED const &);
template void BSTScatterTableEntry<unsigned int, MELEE_ATTACK_SPEED, ::BSTScatterTableDefaultKVStorage>::SetValue(MELEE_ATTACK_SPEED const &);
template void BSTScrapSet<SubgraphIdentifier>::Entry::SetValue(SubgraphIdentifier const &);
template void BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template void BSStreamer::BaseT<BSStreamer::StaticAllocator<32>>::Skip(unsigned int);
template void BSTEventSource<WeaponFiredEvent>::UnregisterSink(BSTEventSink<WeaponFiredEvent> *);
template BSTArrayIterator<BSTEventSink<WeaponFiredEvent> *> BSTArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSMod::Template::Item *> BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTEventSink<WeaponFiredEvent> *> BSTArray<BSTEventSink<WeaponFiredEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSMod::Template::Item *> BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template AnimationSystemUtils::UtilsClipData & BSTArray<AnimationSystemUtils::UtilsClipData, BSScrapArrayAllocator>::GetFirst();
template bool BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl(SubgraphIdentifier const &, SubgraphIdentifier const &);
#endif
