// The inline functions and templates of headers that the original's compiler wrote out for TESObjectCELL.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstscrapset.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkphysicssystem.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bsportal.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingcell.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsleafanimnode.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/savegame/bgssaveloadgame.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/pathfinding/navmesh/navmesharray.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/world/bgscombinedcellgeometrydb.h"
#include "shared/tesforms/world/bgslightingtemplate.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectcell_priv.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nicolor.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Add<BSLeafAnimNode *>(BSLeafAnimNode *);
template unsigned int BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Add<BSTriShape *>(BSTriShape *);
template unsigned int BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::Add<NiNode *>(NiNode *);
template unsigned int BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::Add<NiPointer<BSFadeNode>>(NiPointer<BSFadeNode>);
template unsigned int BGSStoryEventManager::AddEvent<BGSOnActorAttachEvent>(BGSOnActorAttachEvent const &);
template void BSClamp<int>(int &, int, int);
template void BSClamp<unsigned int>(unsigned int &, unsigned int, unsigned int);
template void BSSwap<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *>(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *&, BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *&);
template unsigned int BSCRC32::CRC<NiNode *>(NiNode *const &, unsigned int);
template unsigned int BSCRC32::CRC<NiNode *>(NiNode *const &, unsigned int, BSIntToType<8>);
template unsigned int BSCRC32::CRC<bhkPhysicsSystem *>(bhkPhysicsSystem *const &, unsigned int);
template unsigned int BSCRC32::CRC<bhkPhysicsSystem *>(bhkPhysicsSystem *const &, unsigned int, BSIntToType<8>);
template void BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<NiNode> const &>(unsigned int, unsigned int, NiPointer<NiNode> const &);
template void BSTArray<NiPoint3, BSScrapArrayAllocator>::ConstructItems<NiPoint3 const &>(unsigned int, unsigned int, NiPoint3 const &);
template void BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::ConstructItems<NiNode *>(unsigned int, unsigned int, NiNode *);
template void BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<BSFadeNode>>(unsigned int, unsigned int, NiPointer<BSFadeNode>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<bhkPhysicsSystem *>(BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, bhkPhysicsSystem *const &, bhkPhysicsSystem *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSGeometry *, NiPointer<BSFadeNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSGeometry *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGeometry *, NiPointer<BSFadeNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<NiPointer<BSFadeNode>>(BSTScatterTableEntry<BSGeometry *, NiPointer<BSFadeNode>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSGeometry *const &, NiPointer<BSFadeNode> &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<NiPointer<NiNode>>(BSTScatterTableEntry<unsigned int, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, NiPointer<NiNode> &) const;
template bool TESForm::InitItemT<BGSLightingTemplate>(BGSLightingTemplate *&, unsigned int &);
template bool TESForm::InitItemT<BGSLightingTemplate>(BGSLightingTemplate *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSLightingTemplate, TESForm::DefaultFormIDResolver<BGSLightingTemplate>>(BGSLightingTemplate *&, unsigned int &, TESForm *);
template void BSTScatterTableBase<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (bhkPhysicsSystem *const &, bhkPhysicsSystem *const &)>(void (&)(bhkPhysicsSystem *const &, bhkPhysicsSystem *const &), bool);
template bool BSResource::QAvailable<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>> const &);
template BGSKeyword const * BGSDefaultObject::QFormT<BGSKeyword const>() const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, bhkPhysicsSystem *const &, bhkPhysicsSystem *const &, BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(bhkPhysicsSystem *const &, bhkPhysicsSystem *const &, BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned __int64 hkClearBits<unsigned __int64, unsigned int>(unsigned __int64, unsigned int);
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *&& std::move<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *&>(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *&);
template CELLJobs::AnimatedRefJobData && std::move<CELLJobs::AnimatedRefJobData &>(CELLJobs::AnimatedRefJobData &);
template BSScrapArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>>::BSScrapArray();
template BSSimpleList<TESObjectCELL::RENDER_FAILURE_DATA *>::BSSimpleList(TESObjectCELL::RENDER_FAILURE_DATA *const &);
template BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<CELLJobs::AnimatedRefJobData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<LOADED_CELL_DATA::AnimatedRefObject>::BSTArrayConstIterator(LOADED_CELL_DATA::AnimatedRefObject const *);
template BSTArrayConstIterator<LOADED_CELL_DATA::AnimatedRefObject>::BSTArrayConstIterator(BSTArrayConstIterator<LOADED_CELL_DATA::AnimatedRefObject> const &);
template BSTArrayConstIterator<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayIterator<LOADED_CELL_DATA::AnimatedRefObject>::BSTArrayIterator(LOADED_CELL_DATA::AnimatedRefObject *);
template BSTArrayIterator<LOADED_CELL_DATA::AnimatedRefObject>::BSTArrayIterator(BSTArrayIterator<LOADED_CELL_DATA::AnimatedRefObject> const &);
template BSTArrayIterator<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTBTree<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree(unsigned int);
template BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy(unsigned int);
template BSTDefaultScrapScatterTable<bhkPhysicsSystem *, bhkPhysicsSystem *>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTDefaultScrapScatterTable<bhkPhysicsSystem *, bhkPhysicsSystem *>>>::BSTHashMapBase();
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::BSTObjectArena();
template BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BSMultiBoundNode *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<NiNode *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<bhkPhysicsSystem *, bhkPhysicsSystem *>::BSTScatterTableDefaultKVStorage(bhkPhysicsSystem *const &, bhkPhysicsSystem *const &);
template BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> *, bhkPhysicsSystem *const &, bhkPhysicsSystem *const &);
template BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<bhkPhysicsSystem *, bhkPhysicsSystem *>::BSTScrapHashMap();
template BSTScrapSet<unsigned int>::BSTScrapSet(unsigned int);
template BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template ConcreteFormFactory<TESObjectCELL, 63>::ConcreteFormFactory(char const *);
template NiPointer<BSLeafAnimNode>::NiPointer(BSLeafAnimNode *);
template NiPointer<BSMultiBoundNode>::NiPointer(BSMultiBoundNode *);
template NiPointer<BSMultiBoundNode>::NiPointer();
template NiPointer<BSPortalGraph>::NiPointer();
template NiTListBase<DFALL<NiTListItem<TESObjectCELL *>>, TESObjectCELL *>::NiTListBase();
template hkPtrAndInt<hkSlot, unsigned int, 3>::hkPtrAndInt(hkSlot *, unsigned int);
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Iterator::Iterator(bhkNPCollisionObject **, BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Page *);
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Iterator::Iterator(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Iterator const &);
template BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(NiPointer<BSLeafAnimNode> *, BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(NiPointer<BSTriShape> *, BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(NiPointer<NiAVObject> *, BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Page::Page(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Page **&);
template BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<CELLJobs::AnimatedRefJobData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<LOADED_CELL_DATA::AnimatedRefObject>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<LOADED_CELL_DATA::AnimatedRefObject>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTDefaultScrapScatterTable<bhkPhysicsSystem *, bhkPhysicsSystem *>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTDefaultScrapScatterTable<bhkPhysicsSystem *, bhkPhysicsSystem *>>>::~BSTHashMapBase();
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::~BSTObjectArena();
template BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BSMultiBoundNode *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<NiNode *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<bhkPhysicsSystem *, bhkPhysicsSystem *>::~BSTScrapHashMap();
template BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>::~BSTTuple();
template ConcreteFormFactory<TESObjectCELL, 63>::~ConcreteFormFactory();
template NiPointer<BSLeafAnimNode>::~NiPointer();
template NiPointer<BSMultiBoundNode>::~NiPointer();
template NiPointer<BSPortalGraph>::~NiPointer();
template NiPointer<bhkNPCollisionObjectBase>::~NiPointer();
template NiTListBase<DFALL<NiTListItem<TESObjectCELL *>>, TESObjectCELL *>::~NiTListBase();
template NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *>>, TESObjectCELL *>::~NiTPointerListBase();
template BSTArrayIterator<LOADED_CELL_DATA::AnimatedRefObject> const & BSTArrayIterator<LOADED_CELL_DATA::AnimatedRefObject>::operator=(BSTArrayIterator<LOADED_CELL_DATA::AnimatedRefObject> const &);
template BSTAtomicValue<unsigned int> & BSTAtomicValue<unsigned int>::operator=(unsigned int);
template BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount> const &);
template NiPointer<BSMultiBoundNode> & NiPointer<BSMultiBoundNode>::operator=(NiPointer<BSMultiBoundNode> const &);
template NiPointer<BSPortalGraph> & NiPointer<BSPortalGraph>::operator=(BSPortalGraph *);
template BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::operator=(BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs> *);
template SettingT<GameSettingCollection> const & SettingT<GameSettingCollection>::operator=(float);
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(bhkPhysicsSystem *const &);
template bool BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSPrecomputedVisibility::CellVisibilityData const *) const;
template bool BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Iterator::operator==(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Iterator const &) const;
template bool BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<LOADED_CELL_DATA::AnimatedRefObject>::operator!=(BSTArrayConstIterator<LOADED_CELL_DATA::AnimatedRefObject> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSPrecomputedVisibility::CellVisibilityData const *) const;
template bool NiPointer<BSMultiBoundNode>::operator!=(BSMultiBoundNode *) const;
template bool BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Iterator::operator!=(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Iterator const &) const;
template bool BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template CELLJobs::AnimatedRefJobData & BSTArray<CELLJobs::AnimatedRefJobData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSLightingTemplate * TESForm::DefaultFormIDResolver<BGSLightingTemplate>::operator()(unsigned int &);
template BSPrecomputedVisibility::CellVisibilityData * BSTSmartPointerIntrusiveRefCount<BSPrecomputedVisibility::CellVisibilityData>::Acquire(BSPrecomputedVisibility::CellVisibilityData *);
template BSLeafAnimNode * NiPointer<BSLeafAnimNode>::Acquire(BSLeafAnimNode *);
template BSMultiBoundNode * NiPointer<BSMultiBoundNode>::Acquire(BSMultiBoundNode *);
template BSPortalGraph * NiPointer<BSPortalGraph>::Acquire(BSPortalGraph *);
template BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs> * BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::Acquire(BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs> *const &);
template unsigned int BSTArray<CELLJobs::AnimatedRefJobData, BSTArrayHeapAllocator>::Add(CELLJobs::AnimatedRefJobData &&);
template unsigned int BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::Add(NiPointer<NiNode> const &);
template unsigned int BSTArray<NiPoint3, BSScrapArrayAllocator>::Add(NiPoint3 const &);
template unsigned int BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Add(TESObjectCELL *const &);
template unsigned int BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Add(bhkNPCollisionObject *const &);
template void NiTListBase<DFALL<NiTListItem<TESObjectCELL *>>, TESObjectCELL *>::AddNodeTail(NiTListItem<TESObjectCELL *> *);
template void BSSimpleList<TESObjectCELL::RENDER_FAILURE_DATA *>::AddTail(TESObjectCELL::RENDER_FAILURE_DATA *const &, BSSimpleList<TESObjectCELL::RENDER_FAILURE_DATA *> * (*)(TESObjectCELL::RENDER_FAILURE_DATA *, void *), void *);
template void NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *>>, TESObjectCELL *>::AddTail(TESObjectCELL *const &);
template unsigned int BSTArray<CELLJobs::AnimatedRefJobData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPoint3, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void * DFALL<NiTListItem<TESObjectCELL *>>::Allocate();
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Iterator BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Begin() const;
template BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CELLJobs::AnimatedRefJobData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Clear(bool);
template void BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> *, bhkPhysicsSystem *const &, bhkPhysicsSystem *const &);
template TESForm * ConcreteFormFactory<TESObjectCELL, 63>::Create();
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> *) const;
template void DFALL<NiTListItem<TESObjectCELL *>>::Deallocate(void *);
template void NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *>>, TESObjectCELL *>::DeleteItem(NiTListItem<TESObjectCELL *> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CELLJobs::AnimatedRefJobData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Iterator BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::End() const;
template BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::End() const;
template void * NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *>>, TESObjectCELL *>::FindPos(TESObjectCELL *const &, void *) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, NiPointer<NiNode>, BSTDefaultScatterTable<unsigned int, NiPointer<NiNode>>>>::GetAt(unsigned int const &, NiPointer<NiNode> &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSGeometry *, NiPointer<BSFadeNode>, BSTDefaultScatterTable<BSGeometry *, NiPointer<BSFadeNode>>>>::GetAt(BSGeometry *const &, NiPointer<BSFadeNode> &) const;
template bool BSTHashMapBase<BSTHashMapTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTDefaultScrapScatterTable<bhkPhysicsSystem *, bhkPhysicsSystem *>>>::GetAt(bhkPhysicsSystem *const &, bhkPhysicsSystem *&) const;
template BSTScatterTableEntry<unsigned int, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template BSTScatterTableEntry<BSGeometry *, NiPointer<BSFadeNode>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSGeometry *, NiPointer<BSFadeNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSGeometry *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGeometry *, NiPointer<BSFadeNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSGeometry *, NiPointer<BSFadeNode>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSGeometry *const &) const;
template BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, bhkPhysicsSystem *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, NiPointer<NiNode> &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSGeometry *, NiPointer<BSFadeNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSGeometry *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGeometry *, NiPointer<BSFadeNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSGeometry *const &, NiPointer<BSFadeNode> &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(bhkPhysicsSystem *const &, bhkPhysicsSystem *&) const;
template struct Emit<bool (BGSSaveLoadGame::*)() const, &BGSSaveLoadGame::GetDeferInitForms>;
template ENUM_FORM_ID ConcreteFormFactory<TESObjectCELL, 63>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectCELL, 63>::GetFormName() const;
template void * NiTListBase<DFALL<NiTListItem<TESObjectCELL *>>, TESObjectCELL *>::GetHeadPos() const;
template unsigned int BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<LOADED_CELL_DATA::AnimatedRefObject>);
template struct Emit<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> (NavMeshArray::*)(unsigned int), &NavMeshArray::GetNavMeshByID>;
template struct Emit<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> (NavMeshArray::*)(unsigned int), &NavMeshArray::GetNavMeshByIndex>;
template BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> *);
template TESObjectCELL *const & NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *>>, TESObjectCELL *>::GetNext(void *&) const;
template BSPrecomputedVisibility::CellVisibilityData * BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template struct Emit<bool (TESDataHandler::*)(), &TESDataHandler::GetSaveLoadGame>;
template unsigned int NiTListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::GetSize() const;
template unsigned int BSTScatterTableDefaultHashPolicy<NiNode *>::Hash(NiNode *const &) const;
template unsigned int BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>::Hash(bhkPhysicsSystem *const &) const;
template BSTScatterTableEntry<unsigned int, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSGeometry *, NiPointer<BSFadeNode>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSGeometry *, NiPointer<BSFadeNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSGeometry *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGeometry *, NiPointer<BSFadeNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSGeometry *, NiPointer<BSFadeNode>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> *);
template bool NiTListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::IsEmpty() const;
template void BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template NiTListItem<TESObjectCELL *> * NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *>>, TESObjectCELL *>::NewItem();
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(bhkPhysicsSystem *const &, bhkPhysicsSystem *const &);
template char const * BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::PageEnd(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Page const *);
template char const * BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bhkNPCollisionObject *const * BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::PageEndT(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Page const *);
template NiPointer<BSLeafAnimNode> const * BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template NiPointer<BSTriShape> const * BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template NiPointer<NiAVObject> const * BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BGSCombinedCellGeometryDB::Data *const & BSResource::Entry<BGSCombinedCellGeometryDB::Data *, BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>>::CArgs>::QData() const;
template BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount> const & BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs>::QData() const;
template bool BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::QEmpty() const;
template bool BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bhkPhysicsSystem *const & BSTScatterTableDefaultKVStorage<bhkPhysicsSystem *, bhkPhysicsSystem *>::QKey() const;
template bhkPhysicsSystem *const & BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::QSize() const;
template unsigned int BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template bhkPhysicsSystem *const & BSTScatterTableDefaultKVStorage<bhkPhysicsSystem *, bhkPhysicsSystem *>::QValue() const;
template bhkPhysicsSystem *const & BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<BSLeafAnimNode>::Release(BSLeafAnimNode *);
template void NiPointer<BSMultiBoundNode>::Release(BSMultiBoundNode *);
template void NiPointer<BSPortalGraph>::Release(BSPortalGraph *);
template void NiPointer<bhkNPCollisionObjectBase>::Release(bhkNPCollisionObjectBase *);
template void BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void NiTPointerListBase<DFALL<NiTListItem<TESObjectCELL *>>, TESObjectCELL *>::RemoveAll();
template BSTArrayIterator<LOADED_CELL_DATA::AnimatedRefObject> BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<LOADED_CELL_DATA::AnimatedRefObject>);
template BSTArrayIterator<LOADED_CELL_DATA::AnimatedRefObject> BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<LOADED_CELL_DATA::AnimatedRefObject>);
template void BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::RemoveHeadPage(bool);
template void BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Reserve();
template void * BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTArray<CELLJobs::AnimatedRefJobData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTDefaultScrapScatterTable<bhkPhysicsSystem *, bhkPhysicsSystem *>>>::SetAt(bhkPhysicsSystem *const &, bhkPhysicsSystem *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(bhkPhysicsSystem *const &, bhkPhysicsSystem *const &);
template void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::SetGrowBy(unsigned int);
template void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<bhkPhysicsSystem *, bhkPhysicsSystem *>::SetValue(bhkPhysicsSystem *const &);
template void BSTScatterTableEntry<bhkPhysicsSystem *, bhkPhysicsSystem *, ::BSTScatterTableDefaultKVStorage>::SetValue(bhkPhysicsSystem *const &);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>>::Swap(BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScatterTable<unsigned int, unsigned int>>> &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Swap(BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>> &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SwapImpl(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>> &);
template BSTArrayIterator<LOADED_CELL_DATA::AnimatedRefObject> BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Iterator BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::begin() const;
template BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<LOADED_CELL_DATA::AnimatedRefObject> BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::Iterator BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::end() const;
template BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<BSLeafAnimNode>, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::end() const;
template unsigned int hkPtrAndInt<hkSlot, unsigned int, 3>::getInt() const;
template BSLeafAnimNode * NiPointer<BSLeafAnimNode>::getPtr() const;
template hkSlot * hkPtrAndInt<hkSlot, unsigned int, 3>::getPtr() const;
template void hkPtrAndInt<hkSlot, unsigned int, 3>::setPtr(hkSlot *);

#ifdef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<NiColorA>(BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, NiColorA &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, NiColorA const &)>(void (&)(unsigned int const &, NiColorA const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, NiColorA const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, NiColorA const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTDefaultScrapScatterTable<unsigned int, NiColorA>::BSTDefaultScrapScatterTable(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<unsigned int, NiColorA, BSTDefaultScrapScatterTable<unsigned int, NiColorA>>>::BSTHashMapBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableDefaultKVStorage<unsigned int, NiColorA>::BSTScatterTableDefaultKVStorage(unsigned int const &, NiColorA const &);
template BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, NiColorA const &);
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<unsigned int, NiColorA>::BSTScrapHashMap(unsigned int);
template BSTDefaultScrapScatterTable<unsigned int, NiColorA>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, NiColorA, BSTDefaultScrapScatterTable<unsigned int, NiColorA>>>::~BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<unsigned int, NiColorA>::~BSTScrapHashMap();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(NiColorA const &);
template BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 64>::ClearFront(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, NiColorA const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, NiColorA, BSTDefaultScrapScatterTable<unsigned int, NiColorA>>>::GetAt(unsigned int const &, NiColorA &) const;
template BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, NiColorA &) const;
template BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, NiColorA const &);
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, NiColorA>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template NiColorA const & BSTScatterTableDefaultKVStorage<unsigned int, NiColorA>::QValue() const;
template NiColorA const & BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, NiColorA, BSTDefaultScrapScatterTable<unsigned int, NiColorA>>>::SetAt(unsigned int const &, NiColorA const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, NiColorA const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, NiColorA>::SetValue(NiColorA const &);
template void BSTScatterTableEntry<unsigned int, NiColorA, ::BSTScatterTableDefaultKVStorage>::SetValue(NiColorA const &);
#endif
