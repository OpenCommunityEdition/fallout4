// The inline functions and templates of headers that the original's compiler wrote out for BGSObjectInstanceExtra.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSObjectInstanceExtra;
class __declspec(dllexport) BSExtraData;
struct __declspec(dllexport) INSTANCE_FILTER;
namespace BGSMod { namespace Attachment { class __declspec(dllexport) LoadData; } }
struct __declspec(dllexport) SpawnExplosionData;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) NiPoint4;
class __declspec(dllexport) ExtraDataList;
class __declspec(dllexport) BSDataBufferHeapAllocator;
class __declspec(dllexport) MemoryManager;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) BSGeometrySegmentData;
namespace BSConnectPoint { class __declspec(dllexport) ChildOrigin; }
class __declspec(dllexport) NiNode;
class __declspec(dllexport) BGSBodyPart;
class __declspec(dllexport) QueuedReference;
namespace BGSMod { namespace Template { class __declspec(dllexport) Items; } }
class __declspec(dllexport) TESModel;
class __declspec(dllexport) NiObjectNET;
namespace BGSMod { class __declspec(dllexport) Container; }
class __declspec(dllexport) Actor;
class __declspec(dllexport) BGSLoadGameBuffer;
namespace BGSMod { namespace Template { class __declspec(dllexport) Item; } }
class __declspec(dllexport) BGSDefaultObject;
class __declspec(dllexport) BGSInstanceNamingRulesForm;
namespace BGSMod { namespace Attachment { class __declspec(dllexport) Mod; } }
class __declspec(dllexport) TESRace;
class __declspec(dllexport) BGSSaveGameBuffer;
#ifdef BETAVERSION
class __declspec(dllexport) Setting;
class __declspec(dllexport) NiRefObject;
class __declspec(dllexport) Main;
class __declspec(dllexport) TES;
#endif

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsrandom.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bsdatabuffer.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/processlists.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/extradata/bgsobjectinstanceextra.local.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/modelloader.h"
#include "shared/formcomponents/bgsattachparentarray.h"
#include "shared/formcomponents/bgsinstancenamingrulesform.h"
#include "shared/formcomponents/bgsmod_container.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bscore/bstobjectarena.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentry.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/fileio/tes.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template unsigned int BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::Add<BGSKeyword *>(BGSKeyword *);
template unsigned int BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::Add<BGSMod::Template::Item const *>(BGSMod::Template::Item const *);
template unsigned int AddUnique<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>(BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator> &, BGSMod::Attachment::Mod const *const &);
template BGSMod::ObjectIndexData * BSTDataBuffer<1, BSDataBufferHeapAllocator>::AllocateBlock<BGSMod::ObjectIndexData>(unsigned char, unsigned int);
template unsigned int BSCRC32::CRC<BGSKeyword *>(BGSKeyword *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSKeyword *>(BGSKeyword *const &, unsigned int, BSIntToType<8>);
template void BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::ConstructItems<BGSMod::Attachment::Mod const *const &>(unsigned int, unsigned int, BGSMod::Attachment::Mod const *const &);
template void BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::ConstructItems<BGSKeyword *>(unsigned int, unsigned int, BGSKeyword *);
template void BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::ConstructItems<BGSMod::Template::Item const *>(unsigned int, unsigned int, BGSMod::Template::Item const *);
template bool BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::CopyTo<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>(BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator> &) const;
template unsigned int Find<BGSKeyword const *, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword *>, BSScrapArrayAllocator, BGSKeyword *>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> const &, BGSKeyword *const &, unsigned int, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword *> const &);
template unsigned int Find<BGSKeyword const *, BSScrapArrayAllocator, BGSKeyword *>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> const &, BGSKeyword *const &);
template unsigned int Find<BGSMod::Attachment::Mod const *, ArrayEqualFunctor<BGSMod::Attachment::Mod const *, BGSMod::Attachment::Mod const *>, BSScrapArrayAllocator, BGSMod::Attachment::Mod const *>(BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator> const &, BGSMod::Attachment::Mod const *const &, unsigned int, ArrayEqualFunctor<BGSMod::Attachment::Mod const *, BGSMod::Attachment::Mod const *> const &);
template unsigned int Find<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator, BGSMod::Attachment::Mod const *>(BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator> const &, BGSMod::Attachment::Mod const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSAttachParentArray const *>(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSKeyword *const &, BGSAttachParentArray const *&) const;
template BGSMod::ObjectIndexData * BSTDataBuffer<1, BSDataBufferHeapAllocator>::GetBuffer<BGSMod::ObjectIndexData>(unsigned char, unsigned int &) const;
template BGSMod::Property::Mod * BSTDataBuffer<2, BSDataBufferHeapAllocator>::GetBuffer<BGSMod::Property::Mod>(unsigned char, unsigned int &) const;
template BGSKeyword * GetFormAsTypeChecked<BGSKeyword>(TESForm *);
template BGSAttachParentArray * TESForm::GetFormComponentT<BGSAttachParentArray>();
template BGSInstanceNamingRulesForm const * TESForm::GetFormComponentT<BGSInstanceNamingRulesForm>() const;
template BGSMod::Template::Items const * TESForm::GetFormComponentT<BGSMod::Template::Items>() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSKeyword *const &, BGSAttachParentArray const *const &)>(void (&)(BGSKeyword *const &, BGSAttachParentArray const *const &), bool);
template bool RemoveFirstEqual<BGSKeyword const *, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword *>, BSScrapArrayAllocator, BGSKeyword *>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> &, BGSKeyword *const &, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword *> const &);
template bool RemoveFirstEqual<BGSKeyword const *, BSScrapArrayAllocator, BGSKeyword *>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> &, BGSKeyword *const &);
template void BGSSaveGameBuffer::SaveSimpleData<unsigned char>(unsigned char);
template void BGSSaveGameBuffer::SaveSimpleData<unsigned short>(unsigned short);
template void BGSSaveGameBuffer::SaveSimpleData<unsigned int>(unsigned int);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSKeyword *const &, BGSAttachParentArray const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BGSKeyword *const &, BGSAttachParentArray const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template char * BSTDataBuffer<1, BSDataBufferHeapAllocator>::_GetBuffer<char>(unsigned int) const;
template char * BSTDataBuffer<2, BSDataBufferHeapAllocator>::_GetBuffer<char>(unsigned int) const;
template BGSMod::ObjectIndexData * BSTDataBuffer<1, BSDataBufferHeapAllocator>::_GetBuffer<BGSMod::ObjectIndexData>(unsigned int) const;
template BGSMod::Property::Mod * BSTDataBuffer<2, BSDataBufferHeapAllocator>::_GetBuffer<BGSMod::Property::Mod>(unsigned int) const;
template BSScrapArray<BGSKeyword *>::BSScrapArray();
template BSScrapArray<BGSKeyword const *>::BSScrapArray();
template BSScrapArray<BGSMod::Container const *>::BSScrapArray(unsigned int);
template BSScrapArray<BGSMod::Attachment::Mod const *>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<BGSKeyword *, unsigned int>>::BSScrapArray();
template BSScrapArray<ModDamageData>::BSScrapArray();
template BSTArray<BGSKeyword *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<ModDamageData, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BGSMod::Attachment::Mod const *>::BSTArrayConstIterator(BGSMod::Attachment::Mod const *const *);
template BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData>::BSTArrayConstIterator(BSFadeNode::FlattenedGeometryData const *);
template BSTArrayConstIterator<ModDamageData>::BSTArrayConstIterator(ModDamageData const *);
template BSTArrayIterator<BGSMod::Attachment::Mod const *>::BSTArrayIterator(BGSMod::Attachment::Mod const **);
template BSTArrayIterator<ModDamageData>::BSTArrayIterator(ModDamageData *);
template BSTDataBuffer<1, BSDataBufferHeapAllocator>::BSTDataBuffer(BSTDataBuffer<1, BSDataBufferHeapAllocator> const &);
template BSTDataBuffer<1, BSDataBufferHeapAllocator>::BSTDataBuffer(unsigned int);
template BSTDefaultScrapScatterTable<BGSKeyword *, BGSAttachParentArray const *>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<BGSKeyword *, BGSAttachParentArray const *, BSTDefaultScrapScatterTable<BGSKeyword *, BGSAttachParentArray const *>>>::BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSKeyword *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BGSKeyword *, BGSAttachParentArray const *>::BSTScatterTableDefaultKVStorage(BGSKeyword *const &, BGSAttachParentArray const *const &);
template BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> *, BGSKeyword *const &, BGSAttachParentArray const *const &);
template BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BGSKeyword *, BGSAttachParentArray const *>::BSTScrapHashMap();
template BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BGSMod::Attachment::LoadDataT<100>::LoadDataT(TESObjectREFR *, NiNode *, BSModelDB::DBTraits::ArgsType const &, BSModelDB::HandleListHead *);
template NiPointer<NiAVObject>::NiPointer();
template NiPointer<NiNode>::NiPointer(NiNode *);
template BSTDataBuffer<1, BSDataBufferHeapAllocator>::Block::Block(unsigned char, unsigned int);
template BSTDataBuffer<1, BSDataBufferHeapAllocator>::Block::Block();
template BSScrapArray<BSTTuple<BGSKeyword *, unsigned int>>::~BSScrapArray();
template BSTArray<BGSKeyword *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<ModDamageData, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSMod::Attachment::Mod const *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<ModDamageData>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSMod::Attachment::Mod const *>::~BSTArrayIterator();
template BSTArrayIterator<ModDamageData>::~BSTArrayIterator();
template BSTDataBuffer<1, BSDataBufferHeapAllocator>::~BSTDataBuffer();
template BSTDefaultScrapScatterTable<BGSKeyword *, BGSAttachParentArray const *>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<BGSKeyword *, BGSAttachParentArray const *, BSTDefaultScrapScatterTable<BGSKeyword *, BGSAttachParentArray const *>>>::~BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSKeyword *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BGSKeyword *, BGSAttachParentArray const *>::~BSTScrapHashMap();
template BGSMod::Attachment::LoadDataT<100>::~LoadDataT();
template BSStringT<char, -1, ::DynamicMemoryManagementPol> & BSStringT<char, -1, ::DynamicMemoryManagementPol>::operator=(char const *);
template NiPointer<NiAVObject> & NiPointer<NiAVObject>::operator=(NiAVObject *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BGSAttachParentArray const *const &);
template bool BSTArrayConstIterator<BGSMod::Attachment::Mod const *>::operator!=(BSTArrayConstIterator<BGSMod::Attachment::Mod const *> const &) const;
template bool BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData>::operator!=(BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData> const &) const;
template bool BSTArrayConstIterator<ModDamageData>::operator!=(BSTArrayConstIterator<ModDamageData> const &) const;
template BGSKeyword *& BSTArray<BGSKeyword *, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSMod::Template::Item *const & BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSMod::Attachment::Mod const *& BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSMod::Attachment::Mod const *const & BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template ModDamageData & BSTArray<ModDamageData, BSScrapArrayAllocator>::operator[](unsigned int);
template struct EmitConversion<NiPointer<BSGeometry>, BSGeometry *>;
template struct EmitConversion<NiPointer<NiAVObject>, NiAVObject *>;
template BGSMod::Attachment::Mod const *const & BSTArrayConstIterator<BGSMod::Attachment::Mod const *>::operator*() const;
template BSFadeNode::FlattenedGeometryData const & BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData>::operator*() const;
template BGSMod::Attachment::Mod const *& BSTArrayIterator<BGSMod::Attachment::Mod const *>::operator*() const;
template ModDamageData & BSTArrayIterator<ModDamageData>::operator*() const;
template BSTArrayConstIterator<BGSMod::Attachment::Mod const *> & BSTArrayConstIterator<BGSMod::Attachment::Mod const *>::operator++();
template BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData> & BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData>::operator++();
template BSTArrayIterator<BGSMod::Attachment::Mod const *> & BSTArrayIterator<BGSMod::Attachment::Mod const *>::operator++();
template BSTArrayIterator<ModDamageData> & BSTArrayIterator<ModDamageData>::operator++();
template bool ArrayEqualFunctor<BGSKeyword const *, BGSKeyword *>::operator()(BGSKeyword const *const &, BGSKeyword *const &) const;
template bool ArrayEqualFunctor<BGSMod::Attachment::Mod const *, BGSMod::Attachment::Mod const *>::operator()(BGSMod::Attachment::Mod const *const &, BGSMod::Attachment::Mod const *const &) const;
template NiAVObject * NiPointer<NiAVObject>::Acquire(NiAVObject *);
template NiNode * NiPointer<NiNode>::Acquire(NiNode *);
template unsigned int BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::Add(BGSMod::Attachment::Mod const *const &);
template unsigned int BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<ModDamageData, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template unsigned __int64 DynamicMemoryManagementPol<char, -1>::Allocate(unsigned __int64, char *&);
template struct Emit<int (*)(char *, unsigned __int64, const char *, ...), &BSsprintf>;
template struct Emit<int (*)(const char *, const char *, unsigned __int64), &BSstrncmp>;
template void BSTArray<BGSKeyword *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<ModDamageData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> *, BGSKeyword *const &, BGSAttachParentArray const *const &);
template void BSStringT<char, -1, ::DynamicMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void DynamicMemoryManagementPol<char, -1>::Deallocate(char *&);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BGSKeyword *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ModDamageData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTDataBuffer<1, BSDataBufferHeapAllocator>::FreeBuffer();
template bool BSTHashMapBase<BSTHashMapTraits<BGSKeyword *, BGSAttachParentArray const *, BSTDefaultScrapScatterTable<BGSKeyword *, BGSAttachParentArray const *>>>::GetAt(BGSKeyword *const &, BGSAttachParentArray const *&) const;
template BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSKeyword *const &) const;
template NiPointer<NiAVObject> const & NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::GetAt(unsigned int) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSKeyword *const &, BGSAttachParentArray const *&) const;
template bool NiTFlags<unsigned __int64, NiAVObject>::GetBit(unsigned __int64) const;
template struct Emit<TBO_InstanceData * (TESObjectREFR::*)() const, &TESObjectREFR::GetInstanceData>;
template BGSKeyword * BGSTypedKeywordValue<2>::GetKeyword() const;
template struct Emit<LOADED_REF_DATA * (TESObjectREFR::*)() const, &TESObjectREFR::GetLoadedData>;
template BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> *);
template TBO_InstanceData * BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template unsigned int NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::GetSize() const;
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::Has3D>;
template unsigned int BSTScatterTableDefaultHashPolicy<BGSKeyword *>::Hash(BGSKeyword *const &) const;
template BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSKeyword *const &, BGSAttachParentArray const *const &);
template void BGSMod::Attachment::LoadDataT<100>::Push(NiAVObject *);
template unsigned int BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::QAllocSize() const;
template struct Emit<const BGSTypedKeywordValue<2> & (BGSMod::Attachment::Mod::*)() const, &BGSMod::Attachment::Mod::QAttachPoint>;
template char * BSTDataBuffer<1, BSDataBufferHeapAllocator>::QEnd() const;
template char * BSTDataBuffer<2, BSDataBufferHeapAllocator>::QEnd() const;
template struct Emit<const NiPointer<BSGeometry> & (BSFadeNode::FlattenedGeometryData::*)() const, &BSFadeNode::FlattenedGeometryData::QGeometry>;
template unsigned char BSTDataBuffer<1, BSDataBufferHeapAllocator>::Block::QID() const;
template unsigned char BSTDataBuffer<2, BSDataBufferHeapAllocator>::Block::QID() const;
template ModelLoader & BSTSingletonSDM<ModelLoader, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template ProcessLists & BSTSingletonSDM<ProcessLists, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template ModelLoader & BSTSingletonSDMBase<BSTSDMTraits<ModelLoader, BSTSingletonSDMOpStaticBuffer<ModelLoader>>>::QInstance();
template ProcessLists & BSTSingletonSDMBase<BSTSDMTraits<ProcessLists, BSTSingletonSDMOpStaticBuffer<ProcessLists>>>::QInstance();
template ModelLoader *& BSTSingletonSDMBase<BSTSDMTraits<ModelLoader, BSTSingletonSDMOpStaticBuffer<ModelLoader>>>::QInstancePtr();
template ProcessLists *& BSTSingletonSDMBase<BSTSDMTraits<ProcessLists, BSTSingletonSDMOpStaticBuffer<ProcessLists>>>::QInstancePtr();
template BGSKeyword *const & BSTScatterTableDefaultKVStorage<BGSKeyword *, BGSAttachParentArray const *>::QKey() const;
template BGSKeyword *const & BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned __int64 BSStringT<char, -1, ::DynamicMemoryManagementPol>::QMaxLength() const;
template unsigned int BSTDataBuffer<1, BSDataBufferHeapAllocator>::Block::QSize() const;
template unsigned int BSTDataBuffer<2, BSDataBufferHeapAllocator>::Block::QSize() const;
template char * BSTDataBuffer<1, BSDataBufferHeapAllocator>::QStart() const;
template char * BSTDataBuffer<2, BSDataBufferHeapAllocator>::QStart() const;
template BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template unsigned int BSTDataBuffer<1, BSDataBufferHeapAllocator>::QTotalSize() const;
template unsigned int BSTDataBuffer<2, BSDataBufferHeapAllocator>::QTotalSize() const;
template BGSAttachParentArray const *const & BSTScatterTableDefaultKVStorage<BGSKeyword *, BGSAttachParentArray const *>::QValue() const;
template BGSAttachParentArray const *const & BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template struct Emit<float (*)(), &RandomFloat0To1>;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSStringT<char, -1, ::DynamicMemoryManagementPol>::Set(char const *, unsigned __int64);
template bool BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSKeyword *, BGSAttachParentArray const *, BSTDefaultScrapScatterTable<BGSKeyword *, BGSAttachParentArray const *>>>::SetAt(BGSKeyword *const &, BGSAttachParentArray const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSKeyword *const &, BGSAttachParentArray const *const &);
template void BSStringT<char, -1, ::DynamicMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, -1, ::DynamicMemoryManagementPol>::SetMaxLength(unsigned __int64);
template bool BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSKeyword *, BGSAttachParentArray const *>::SetValue(BGSAttachParentArray const *const &);
template void BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, ::BSTScatterTableDefaultKVStorage>::SetValue(BGSAttachParentArray const *const &);
template void BSTDataBuffer<1, BSDataBufferHeapAllocator>::_AllocateBuffer(unsigned int);
template BSTDataBuffer<1, BSDataBufferHeapAllocator>::Block * BSTDataBuffer<1, BSDataBufferHeapAllocator>::_GetBlock(unsigned char, unsigned int &) const;
template BSTDataBuffer<2, BSDataBufferHeapAllocator>::Block * BSTDataBuffer<2, BSDataBufferHeapAllocator>::_GetBlock(unsigned char, unsigned int &) const;
template BSTArrayIterator<BGSMod::Attachment::Mod const *> BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BGSMod::Attachment::Mod const *> BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData> BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<ModDamageData> BSTArray<ModDamageData, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BGSMod::Attachment::Mod const *> BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BGSMod::Attachment::Mod const *> BSTArray<BGSMod::Attachment::Mod const *, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData> BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<ModDamageData> BSTArray<ModDamageData, BSScrapArrayAllocator>::end();

#ifdef BETAVERSION
template BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>::RHandleType();
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BGSMod::Attachment::Instance const **, BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template bool BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BGSMod::Attachment::Instance const *& BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template unsigned int BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Add(BGSMod::Attachment::Instance const &);
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::End() const;
template char const * BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BGSMod::Attachment::Instance const *const * BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Reserve();
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::end() const;
#endif
