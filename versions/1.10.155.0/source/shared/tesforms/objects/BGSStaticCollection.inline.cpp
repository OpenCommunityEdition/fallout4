// The inline functions and templates of headers that the original's compiler wrote out for BGSStaticCollection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Setting;
class __declspec(dllexport) hkHalf;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) NiCloningProcess;

#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsmeshcombiner.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h"
#include "shared/tesforms/objects/tesobject.h"

template void BSSwap<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *>(BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *&, BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *&);
template unsigned int BSCRC32::CRC<TESBoundObject *>(TESBoundObject *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESBoundObject *>(TESBoundObject *const &, unsigned int, BSIntToType<8>);
template TESBoundObject *&& std::forward<TESBoundObject *>(TESBoundObject *&);
template BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *&& std::move<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *&>(BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *&);
template COL_LAYER && std::move<COL_LAYER &>(COL_LAYER &);
template void hkHalf::set<1>(float const &);
template void hkHalf::setReal<1>(float const &);
template BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>();
template BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>::BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>();
template BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>();
template BSTScatterTableDefaultHashPolicy<TESBoundObject *>::BSTScatterTableDefaultHashPolicy<TESBoundObject *>();
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(NiPointer<NiNode> *, BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::~BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>();
template BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>::~BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>();
template BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>();
template BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>::~BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>();
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>();
template BSTScatterTableDefaultHashPolicy<TESBoundObject *>::~BSTScatterTableDefaultHashPolicy<TESBoundObject *>();
template BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>::operator=(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> &&);
template SettingT<INISettingCollection> const & SettingT<INISettingCollection>::operator=(bool);
template hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant> & hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>::operator=(hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>);
template bool BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template NiPointer<NiNode> & BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::Add(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> &&);
template unsigned int BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>::Add(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> &&);
template unsigned int BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Add(bhkNPCollisionObject *const &);
template unsigned int BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Add(NiPointer<NiAVObject> const &);
template unsigned int BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Add(NiPointer<NiNode> const &);
template unsigned int BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::Add(COL_LAYER &&);
template unsigned int BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::End() const;
template unsigned int BSTScatterTableDefaultHashPolicy<TESBoundObject *>::Hash(TESBoundObject *const &) const;
template bool BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template char const * BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::Page const *);
template NiPointer<NiNode> const * BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template COL_LAYER const * BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template BSResource::ErrorCode BSResource::EntryDB<BSModelDB::DBTraits>::RequestUserCreate(BSResource::ID const &, BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> &);
template void * BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void BSStringT<char, 260, FixedLengthMemoryManagementPol>::SetChar(unsigned __int64, char const &);
template void BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>::SetData(NiPointer<NiNode> const &);
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template void BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
