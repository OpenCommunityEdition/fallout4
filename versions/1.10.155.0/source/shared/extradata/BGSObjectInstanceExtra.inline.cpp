// The inline functions and templates of headers that the original's compiler wrote out for BGSObjectInstanceExtra.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) NiPoint4;
class __declspec(dllexport) MemoryManager;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) BSGeometrySegmentData;
class __declspec(dllexport) BGSBodyPart;
class __declspec(dllexport) TESModel;
class __declspec(dllexport) NiObjectNET;
class __declspec(dllexport) BGSLoadGameBuffer;
namespace BGSMod { namespace Template { class __declspec(dllexport) Item; } }
class __declspec(dllexport) BGSDefaultObject;
namespace BSConnectPoint { class __declspec(dllexport) ChildOrigin; }
class __declspec(dllexport) BGSSaveGameBuffer;
#ifdef BETAVERSION
class __declspec(dllexport) NiRefObject;
class __declspec(dllexport) TES;
#endif

#include "bscore/bscoretypes.h"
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
#include "bshavok/bsconnectpoint.h"
#include "bsshader/bsfadenode.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/processlists.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "shared/fileio/modelloader.h"
#include "shared/formcomponents/bgsattachparentarray.h"
#include "shared/formcomponents/bgsinstancenamingrulesform.h"
#include "shared/formcomponents/bgsmod_container.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/tesobject.h"
#ifdef BETAVERSION
#include "bscore/bstobjectarena.h"
#include "bsmain/bsmodeldb.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/fileio/tes.h"
#endif

template unsigned int BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::Add<BGSKeyword *>(BGSKeyword *);
template unsigned int BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::Add<BGSMod::Template::Item const *>(BGSMod::Template::Item const *);
template unsigned int BSCRC32::CRC<BGSKeyword *>(BGSKeyword *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSKeyword *>(BGSKeyword *const &, unsigned int, BSIntToType<8>);
template void BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::ConstructItems<BGSKeyword *>(unsigned int, unsigned int, BGSKeyword *);
template void BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::ConstructItems<BGSMod::Template::Item const *>(unsigned int, unsigned int, BGSMod::Template::Item const *);
template unsigned int Find<BGSKeyword const *, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword *>, BSScrapArrayAllocator, BGSKeyword *>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> const &, BGSKeyword *const &, unsigned int, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword *> const &);
template unsigned int Find<BGSKeyword const *, BSScrapArrayAllocator, BGSKeyword *>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> const &, BGSKeyword *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSAttachParentArray const *>(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSKeyword *const &, BGSAttachParentArray const *&) const;
template BGSKeyword * GetFormAsTypeChecked<BGSKeyword>(TESForm *);
template BGSAttachParentArray * TESForm::GetFormComponentT<BGSAttachParentArray>();
template BGSInstanceNamingRulesForm const * TESForm::GetFormComponentT<BGSInstanceNamingRulesForm>() const;
template BGSMod::Template::Items const * TESForm::GetFormComponentT<BGSMod::Template::Items>() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSKeyword *const &, BGSAttachParentArray const *const &)>(void (&)(BGSKeyword *const &, BGSAttachParentArray const *const &), bool);
template bool RemoveFirstEqual<BGSKeyword const *, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword *>, BSScrapArrayAllocator, BGSKeyword *>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> &, BGSKeyword *const &, ArrayEqualFunctor<BGSKeyword const *, BGSKeyword *> const &);
template bool RemoveFirstEqual<BGSKeyword const *, BSScrapArrayAllocator, BGSKeyword *>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> &, BGSKeyword *const &);
template void BGSSaveGameBuffer::SaveSimpleData<unsigned char>(unsigned char);
template void BGSSaveGameBuffer::SaveSimpleData<unsigned short>(unsigned short);
template void BGSSaveGameBuffer::SaveSimpleData<unsigned int>(unsigned int);
template BSScrapArray<BGSKeyword *>::BSScrapArray<BGSKeyword *>();
template BSScrapArray<BGSKeyword const *>::BSScrapArray<BGSKeyword const *>();
template BSScrapArray<BGSMod::Container const *>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<BGSKeyword *, unsigned int>>::BSScrapArray<BSTTuple<BGSKeyword *, unsigned int>>();
template BSTArray<BGSKeyword *, BSScrapArrayAllocator>::BSTArray<BGSKeyword *, BSScrapArrayAllocator>();
template BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::BSTArray<BGSKeyword const *, BSScrapArrayAllocator>();
template BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>();
template BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData>::BSTArrayConstIterator(BSFadeNode::FlattenedGeometryData const *);
template BSTDefaultScrapScatterTable<BGSKeyword *, BGSAttachParentArray const *>::BSTDefaultScrapScatterTable<BGSKeyword *, BGSAttachParentArray const *>();
template BSTHashMapBase<BSTHashMapTraits<BGSKeyword *, BGSAttachParentArray const *, BSTDefaultScrapScatterTable<BGSKeyword *, BGSAttachParentArray const *>>>::BSTHashMapBase<BSTHashMapTraits<BGSKeyword *, BGSAttachParentArray const *, BSTDefaultScrapScatterTable<BGSKeyword *, BGSAttachParentArray const *>>>();
template BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<BGSKeyword *>::BSTScatterTableDefaultHashPolicy<BGSKeyword *>();
template BSTScatterTableDefaultKVStorage<BGSKeyword *, BGSAttachParentArray const *>::BSTScatterTableDefaultKVStorage(BGSKeyword *const &, BGSAttachParentArray const *const &);
template BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>();
template BSTScrapHashMap<BGSKeyword *, BGSAttachParentArray const *>::BSTScrapHashMap<BGSKeyword *, BGSAttachParentArray const *>();
template BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>();
template NiPointer<NiAVObject>::NiPointer<NiAVObject>();
template NiPointer<NiNode>::NiPointer(NiNode *);
template BSTArray<BGSKeyword *, BSScrapArrayAllocator>::~BSTArray<BGSKeyword *, BSScrapArrayAllocator>();
template BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::~BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>();
template BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>();
template BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData>::~BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData>();
template BSTDefaultScrapScatterTable<BGSKeyword *, BGSAttachParentArray const *>::~BSTDefaultScrapScatterTable<BGSKeyword *, BGSAttachParentArray const *>();
template BSTHashMapBase<BSTHashMapTraits<BGSKeyword *, BGSAttachParentArray const *, BSTDefaultScrapScatterTable<BGSKeyword *, BGSAttachParentArray const *>>>::~BSTHashMapBase<BSTHashMapTraits<BGSKeyword *, BGSAttachParentArray const *, BSTDefaultScrapScatterTable<BGSKeyword *, BGSAttachParentArray const *>>>();
template BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<BGSKeyword *>::~BSTScatterTableDefaultHashPolicy<BGSKeyword *>();
template BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>();
template BSTScrapHashMap<BGSKeyword *, BGSAttachParentArray const *>::~BSTScrapHashMap<BGSKeyword *, BGSAttachParentArray const *>();
template BSStringT<char, -1, DynamicMemoryManagementPol> & BSStringT<char, -1, DynamicMemoryManagementPol>::operator=(char const *);
template NiPointer<NiAVObject> & NiPointer<NiAVObject>::operator=(NiAVObject *);
template bool BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData>::operator!=(BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData> const &) const;
template BGSKeyword *& BSTArray<BGSKeyword *, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSMod::Template::Item *const & BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSFadeNode::FlattenedGeometryData const & BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData>::operator*() const;
template BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData> & BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData>::operator++();
template bool ArrayEqualFunctor<BGSKeyword const *, BGSKeyword *>::operator()(BGSKeyword const *const &, BGSKeyword *const &) const;
template NiAVObject * NiPointer<NiAVObject>::Acquire(NiAVObject *);
template NiNode * NiPointer<NiNode>::Acquire(NiNode *);
template unsigned int BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template unsigned __int64 DynamicMemoryManagementPol<char, -1>::Allocate(unsigned __int64, char *&);
template void BSTArray<BGSKeyword *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> *, BGSKeyword *const &, BGSAttachParentArray const *const &);
template void BSStringT<char, -1, DynamicMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> *) const;
template void DynamicMemoryManagementPol<char, -1>::Deallocate(char *&);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BGSKeyword *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSKeyword *, BGSAttachParentArray const *, BSTDefaultScrapScatterTable<BGSKeyword *, BGSAttachParentArray const *>>>::GetAt(BGSKeyword *const &, BGSAttachParentArray const *&) const;
template BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSKeyword *const &) const;
template NiPointer<NiAVObject> const & NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::GetAt(unsigned int) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSKeyword *const &, BGSAttachParentArray const *&) const;
template bool NiTFlags<unsigned __int64, NiAVObject>::GetBit(unsigned __int64) const;
template BGSKeyword * BGSTypedKeywordValue<2>::GetKeyword() const;
template BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> *);
template TBO_InstanceData * BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template unsigned int NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::GetSize() const;
template unsigned int BSTScatterTableDefaultHashPolicy<BGSKeyword *>::Hash(BGSKeyword *const &) const;
template BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BGSMod::Container const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSKeyword *const &, BGSAttachParentArray const *const &);
template ModelLoader & BSTSingletonSDM<ModelLoader, BSTSingletonSDMOpStaticBuffer>::QInstance();
template ProcessLists & BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>::QInstance();
template ModelLoader & BSTSingletonSDMBase<BSTSDMTraits<ModelLoader, BSTSingletonSDMOpStaticBuffer<ModelLoader>>>::QInstance();
template ProcessLists & BSTSingletonSDMBase<BSTSDMTraits<ProcessLists, BSTSingletonSDMOpStaticBuffer<ProcessLists>>>::QInstance();
template ModelLoader *& BSTSingletonSDMBase<BSTSDMTraits<ModelLoader, BSTSingletonSDMOpStaticBuffer<ModelLoader>>>::QInstancePtr();
template ProcessLists *& BSTSingletonSDMBase<BSTSDMTraits<ProcessLists, BSTSingletonSDMOpStaticBuffer<ProcessLists>>>::QInstancePtr();
template BGSKeyword *const & BSTScatterTableDefaultKVStorage<BGSKeyword *, BGSAttachParentArray const *>::QKey() const;
template BGSKeyword *const & BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned __int64 BSStringT<char, -1, DynamicMemoryManagementPol>::QMaxLength() const;
template BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BGSAttachParentArray const *const & BSTScatterTableDefaultKVStorage<BGSKeyword *, BGSAttachParentArray const *>::QValue() const;
template BGSAttachParentArray const *const & BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSStringT<char, -1, DynamicMemoryManagementPol>::Set(char const *, unsigned __int64);
template bool BSTHashMapBase<BSTHashMapTraits<BGSKeyword *, BGSAttachParentArray const *, BSTDefaultScrapScatterTable<BGSKeyword *, BGSAttachParentArray const *>>>::SetAt(BGSKeyword *const &, BGSAttachParentArray const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSKeyword *const &, BGSAttachParentArray const *const &);
template void BSStringT<char, -1, DynamicMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, -1, DynamicMemoryManagementPol>::SetMaxLength(unsigned __int64);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSKeyword *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSKeyword *, BGSAttachParentArray const *>::SetValue(BGSAttachParentArray const *const &);
template void BSTScatterTableEntry<BGSKeyword *, BGSAttachParentArray const *, BSTScatterTableDefaultKVStorage>::SetValue(BGSAttachParentArray const *const &);
template BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData> BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSFadeNode::FlattenedGeometryData> BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>();
template BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>();
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BGSMod::Attachment::Instance const **, BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Page **&);
template bool BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template unsigned int BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Add(BGSMod::Attachment::Instance const &);
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::End() const;
template char const * BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BGSMod::Attachment::Instance const *const * BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSMod::Attachment::Instance const *, BSTObjectArenaScrapAlloc, 32>::end() const;
#endif
