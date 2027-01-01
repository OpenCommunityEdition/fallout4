// The inline functions and templates of headers that the original's compiler wrote out for TESFurniture.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFurnitureMarker;
namespace BGSMod { namespace Property { class __declspec(dllexport) InterpValue; } }
struct __declspec(dllexport) WorkbenchData;
class __declspec(dllexport) TESContainer;
class __declspec(dllexport) TESFurniture;
class __declspec(dllexport) PlayerCharacter;
namespace BGSMod { namespace Attachment { class __declspec(dllexport) Mod; } }
#ifdef BETAVERSION
class __declspec(dllexport) BSBound;
#endif

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsfurnituremarker.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsmod_container.h"
#include "shared/formcomponents/bgsmod_filter.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/bgsmod_bridge.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/tesfurniture.local.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#ifdef BETAVERSION
#include "bsmain/bsbound.h"
#endif

template unsigned int BSCRC32::CRC<TESFurniture *>(TESFurniture *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESFurniture *>(TESFurniture *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESFurniture *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<char, BSScrapArrayAllocator>::ConstructItems<char const &>(unsigned int, unsigned int, char const &);
template void BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>::ConstructItems<TESFurniture::EntryPointData const &>(unsigned int, unsigned int, TESFurniture::EntryPointData const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<TESContainer *>(BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESFurniture *const &, TESContainer *&) const;
template bool TESFile::GetChunkDataStruct<OLD_WorkbenchData>(OLD_WorkbenchData &);
template bool TESFile::GetChunkDataStruct<WorkbenchData>(WorkbenchData &);
template bool TESFile::GetChunkDataStructArray<BSFurnitureMarkerSaveStruct>(BSFurnitureMarkerSaveStruct *, unsigned int);
template bool TESFile::GetChunkDataStructArray<BSFurnitureMarkerSaveStruct_BeforeVersion125>(BSFurnitureMarkerSaveStruct_BeforeVersion125 *, unsigned int);
template void BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESFurniture *const &, TESContainer *const &)>(void (&)(TESFurniture *const &, TESContainer *const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESFurniture *const &, TESContainer *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(TESFurniture *const &, TESContainer *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template char && std::move<char &>(char &);
template BSScrapArray<char>::BSScrapArray(unsigned int);
template BSScrapArray<BSFurnitureMarkerSaveStruct>::BSScrapArray(unsigned int, unsigned int);
template BSScrapArray<BSFurnitureMarkerSaveStruct_BeforeVersion125>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<char, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSFurnitureMarkerSaveStruct, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSFurnitureMarkerSaveStruct_BeforeVersion125, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSFurnitureMarker>::BSTArrayConstIterator(BSFurnitureMarker const *);
template BSTArrayIterator<BSFurnitureMarker>::BSTArrayIterator(BSFurnitureMarker *);
template BSTDefaultScatterTable<TESFurniture *, TESContainer *>::BSTDefaultScatterTable();
template BSTHashMap<TESFurniture *, TESContainer *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESFurniture *, TESContainer *, BSTDefaultScatterTable<TESFurniture *, TESContainer *>>>::BSTHashMapBase();
template BSTScatterTable<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESFurniture *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<TESFurniture *, TESContainer *>::BSTScatterTableDefaultKVStorage(TESFurniture *const &, TESContainer *const &);
template BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> *, TESFurniture *const &, TESContainer *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template ConcreteBoundObjectFormFactory<TESFurniture, 42, 22, 3>::ConcreteBoundObjectFormFactory(char const *, BGSMod::Property::BridgeI const *);
template ConcreteFormFactory<TESFurniture, 42>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESFurniture, 42, 22, 3>::ConcreteObjectFormFactory(char const *);
template BGSMod::Property::Bridge<TESFurniture::InstanceData>::Entry::Entry(char const *, SettingT<GameSettingCollection> *, SettingT<GameSettingCollection> *, void (*)(TESFurniture::InstanceData &, BGSMod::Property::Mod const &, TESBoundObject const *, unsigned char), bool (*)(TESFurniture::InstanceData const &, BGSMod::Filter::Value &), bool);
template BSScrapArray<char>::~BSScrapArray();
template BSTArray<char, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSFurnitureMarkerSaveStruct, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSFurnitureMarkerSaveStruct_BeforeVersion125, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSFurnitureMarker>::~BSTArrayConstIterator();
template BSTArrayIterator<BSFurnitureMarker>::~BSTArrayIterator();
template BSTDefaultScatterTable<TESFurniture *, TESContainer *>::~BSTDefaultScatterTable();
template BSTHashMap<TESFurniture *, TESContainer *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESFurniture *, TESContainer *, BSTDefaultScatterTable<TESFurniture *, TESContainer *>>>::~BSTHashMapBase();
template BSTScatterTable<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESFurniture *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template ConcreteBoundObjectFormFactory<TESFurniture, 42, 22, 3>::~ConcreteBoundObjectFormFactory();
template ConcreteFormFactory<TESFurniture, 42>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESFurniture, 42, 22, 3>::~ConcreteObjectFormFactory();
template NiPointer<Actor> & NiPointer<Actor>::operator=(NiPointer<Actor> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(TESContainer *const &);
template bool BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BGSMod::Property::Bridge<TESFurniture::InstanceData>::Entry::operator==(char const *) const;
template bool BSTArrayConstIterator<BSFurnitureMarker>::operator!=(BSTArrayConstIterator<BSFurnitureMarker> const &) const;
template char & BSTArray<char, BSScrapArrayAllocator>::operator[](unsigned int);
template BSFurnitureMarkerSaveStruct & BSTArray<BSFurnitureMarkerSaveStruct, BSScrapArrayAllocator>::operator[](unsigned int);
template BSFurnitureMarkerSaveStruct_BeforeVersion125 & BSTArray<BSFurnitureMarkerSaveStruct_BeforeVersion125, BSScrapArrayAllocator>::operator[](unsigned int);
template TESFurniture::EntryPointData & BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>::operator[](unsigned int);
template TESFurniture::EntryPointData const & BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSFurnitureMarker & BSTArrayIterator<BSFurnitureMarker>::operator*() const;
template BSTArrayIterator<BSFurnitureMarker> & BSTArrayIterator<BSFurnitureMarker>::operator++();
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(TESFurniture *const &, TESContainer *const &) const;
template void BGSMod::Property::Bridge<TESFurniture::InstanceData>::Entry::operator()(TESFurniture::InstanceData &, BGSMod::Property::Mod const &, TESBoundObject const *, unsigned char) const;
template bool BGSMod::Property::Bridge<TESFurniture::InstanceData>::Entry::operator()(TESFurniture::InstanceData const &, BGSMod::Filter::Value &) const;
template unsigned int BSTArray<char, BSScrapArrayAllocator>::Add(char &&);
template unsigned int BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>::Add(TESFurniture::EntryPointData const &);
template unsigned int BSTArray<char, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BGSMod::Property::Bridge<TESFurniture::InstanceData>::ApplyMods(void *, BGSObjectInstanceExtra const &, TESBoundObject const *) const;
template void BSTArray<char, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSFurnitureMarkerSaveStruct, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSFurnitureMarkerSaveStruct_BeforeVersion125, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSFurnitureMarkerSaveStruct, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSFurnitureMarkerSaveStruct_BeforeVersion125, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> *, TESFurniture *const &, TESContainer *const &);
template TESForm * ConcreteFormFactory<TESFurniture, 42>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<char, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFurnitureMarkerSaveStruct, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFurnitureMarkerSaveStruct_BeforeVersion125, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<TESFurniture *, TESContainer *, BSTDefaultScatterTable<TESFurniture *, TESContainer *>>>::GetAt(TESFurniture *const &, TESContainer *&) const;
template BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESFurniture *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESFurniture *const &, TESContainer *&) const;
template ENUM_FORM_ID ConcreteFormFactory<TESFurniture, 42>::GetFormID() const;
template char const * ConcreteFormFactory<TESFurniture, 42>::GetFormName() const;
template BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> *);
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESFurniture, 42, 22, 3>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESFurniture, 42, 22, 3>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESFurniture, 42, 22, 3>::GetObjectType() const;
template BGSMod::Property::BridgeI const * ConcreteBoundObjectFormFactory<TESFurniture, 42, 22, 3>::GetPropertyBridge() const;
template char const * BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetPropertyDisplayName(unsigned int) const;
template SettingT<GameSettingCollection> const * BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetPropertyDisplayNameGS(unsigned int) const;
template float BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetPropertyDisplayScale(unsigned int) const;
template bool BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetPropertyHigherIsBad(unsigned int) const;
template char const * BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetPropertyName(unsigned int) const;
template bool BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetPropertyValue(unsigned int, TBO_InstanceData const &, BGSMod::Filter::Value &) const;
template char const * BGSMod::Property::Bridge<TESFurniture::InstanceData>::GetViewablePropertyName(unsigned int) const;
template unsigned int BSTScatterTableDefaultHashPolicy<TESFurniture *>::Hash(TESFurniture *const &) const;
template BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<char, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSFurnitureMarkerSaveStruct, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSFurnitureMarkerSaveStruct_BeforeVersion125, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSFurnitureMarkerSaveStruct, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTArray<BSFurnitureMarkerSaveStruct_BeforeVersion125, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<char, BSScrapArrayAllocator>::Insert(unsigned int, char const &);
template bool BSTArray<char, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESFurniture *const &, TESContainer *const &);
template char const * BGSMod::Property::Bridge<TESFurniture::InstanceData>::Entry::QDisplayName() const;
template SettingT<GameSettingCollection> const * BGSMod::Property::Bridge<TESFurniture::InstanceData>::Entry::QDisplayNameGS() const;
template float BGSMod::Property::Bridge<TESFurniture::InstanceData>::Entry::QDisplayScale() const;
template bool BGSMod::Property::Bridge<TESFurniture::InstanceData>::Entry::QHigherIsBad() const;
template TESFurniture *const & BSTScatterTableDefaultKVStorage<TESFurniture *, TESContainer *>::QKey() const;
template TESFurniture *const & BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template char const * BGSMod::Property::Bridge<TESFurniture::InstanceData>::Entry::QName() const;
template BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template TESContainer *const & BSTScatterTableDefaultKVStorage<TESFurniture *, TESContainer *>::QValue() const;
template TESContainer *const & BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<TESFurniture *, TESContainer *, BSTDefaultScatterTable<TESFurniture *, TESContainer *>>>::Remove(TESFurniture *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESFurniture *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(TESFurniture *const &);
template bool BSTHashMapBase<BSTHashMapTraits<TESFurniture *, TESContainer *, BSTDefaultScatterTable<TESFurniture *, TESContainer *>>>::SetAt(TESFurniture *const &, TESContainer *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESFurniture *const &, TESContainer *const &);
template bool BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFurniture *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<TESFurniture *, TESContainer *>::SetValue(TESContainer *const &);
template void BSTScatterTableEntry<TESFurniture *, TESContainer *, ::BSTScatterTableDefaultKVStorage>::SetValue(TESContainer *const &);
template BSTArrayIterator<BSFurnitureMarker> BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSFurnitureMarker> BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::end();
