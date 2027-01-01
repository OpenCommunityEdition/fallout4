// The inline functions and templates of headers that the original's compiler wrote out for BGSStaticCollection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSMeshCombiner;
class __declspec(dllexport) Setting;
class __declspec(dllexport) hkHalf;
class __declspec(dllexport) hkQuaternionf;
class __declspec(dllexport) hkStringPtr;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) bhkNPCollisionObject;
class __declspec(dllexport) NiCloningProcess;

#include <functional>
#include <new>
#include <xtr1common>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bscrc32.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkphysicssystem.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrycache.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsmeshcombiner.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/bgsstaticcollection.h"
#include "shared/tesforms/objects/bgsstaticcollection.local.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdef.h"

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

template void BSSwap<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *>(BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *&, BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *&);
template unsigned int BSCRC32::CRC<TESBoundObject *>(TESBoundObject *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESBoundObject *>(TESBoundObject *const &, unsigned int, BSIntToType<8>);
template void BSTHashMapBase<BSTHashMapTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, BSTDefaultScatterTable<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>>>::ClearEach<BSContainer::HashMapDeleter<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>>(BSContainer::HashMapDeleter<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>>(BSContainer::HashMapDeleter<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, BSTDefaultScatterTable<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>>>(BSTHashMapBase<BSTHashMapTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, BSTDefaultScatterTable<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>>> &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESBoundObject *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESBoundObject *const &, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *&) const;
template bool TESFile::GetChunkDataStructArray<BGSStaticCollection::REF_COL_DATA>(BGSStaticCollection::REF_COL_DATA *, unsigned int);
template void BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (TESBoundObject *const &, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *const &)>(void (&)(TESBoundObject *const &, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<BSContainer::HashMapDeleter<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>>(BSContainer::HashMapDeleter<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *> &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESBoundObject *const &, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(TESBoundObject *const &, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BGSStaticCollection::REF_COL_DATA const & std::forward<BGSStaticCollection::REF_COL_DATA const &>(BGSStaticCollection::REF_COL_DATA const &);
template TESBoundObject *&& std::forward<TESBoundObject *>(TESBoundObject *&);
template hknpBodyCinfo * hkAllocateStack<hknpBodyCinfo>(int, char const *);
template char const * hkClearBits<char const *, hkStringPtr::StringFlags>(char const *, hkStringPtr::StringFlags);
template void hkDeallocateStack<hknpBodyCinfo>(hknpBodyCinfo *, int);
template BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *&& std::move<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *&>(BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *&);
template COL_LAYER && std::move<COL_LAYER &>(COL_LAYER &);
template void hkHalf::set<1>(float const &);
template void hkHalf::setReal<1>(float const &);
template BSAutoQueuedResourceCollection<QueuedBGSStaticCollection>::BSAutoQueuedResourceCollection(IO_TASK_PRIORITY, QueuedFile *);
template BSSimpleList<BGSStaticCollection::REF_COL_DATA>::BSSimpleList(BGSStaticCollection::REF_COL_DATA const &);
template BSSimpleList<BGSStaticCollection::REF_COL_DATA>::BSSimpleList();
template BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTDefaultScatterTable<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>::BSTDefaultScatterTable();
template BSTHashMap<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, BSTDefaultScatterTable<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>>>::BSTHashMapBase();
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTable<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESBoundObject *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>::BSTScatterTableDefaultKVStorage(TESBoundObject *const &, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *const &);
template BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> *, TESBoundObject *const &, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSmartPointer<BGSStaticCollection::RootFacade::HandleArray, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BGSStaticCollection::RootFacade::HandleArray *);
template BSTSmartPointer<QueuedBGSStaticCollection, ::BSTSmartPointerGamebryoRefCount>::BSTSmartPointer(QueuedBGSStaticCollection *);
template ConcreteFormFactory<BGSStaticCollection, 37>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSStaticCollection, 37, 69, 9>::ConcreteObjectFormFactory(char const *);
template hkLocalArray<hknpBodyCinfo>::hkLocalArray(int);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(NiPointer<NiNode> *, BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSAutoQueuedResourceCollection<QueuedBGSStaticCollection>::~BSAutoQueuedResourceCollection();
template BSSimpleList<BGSStaticCollection::REF_COL_DATA>::~BSSimpleList();
template BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTDefaultScatterTable<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>::~BSTDefaultScatterTable();
template BSTHashMap<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, BSTDefaultScatterTable<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>>>::~BSTHashMapBase();
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTable<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESBoundObject *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSmartPointer<QueuedBGSStaticCollection, ::BSTSmartPointerGamebryoRefCount>::~BSTSmartPointer();
template ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSStaticCollection, 37, 69, 9>::~ConcreteObjectFormFactory();
template std::_Func_class<void, TESBoundObject *, BGSStaticCollection::REF_COL_DATA const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::function<void (TESBoundObject *, BGSStaticCollection::REF_COL_DATA const &)>::~function();
template hkLocalArray<hknpBodyCinfo>::~hkLocalArray();
template BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTSmartPointer<QueuedBGSStaticCollection, ::BSTSmartPointerGamebryoRefCount> const & BSTSmartPointer<QueuedBGSStaticCollection, ::BSTSmartPointerGamebryoRefCount>::operator=(QueuedBGSStaticCollection *);
template BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>::operator=(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> &&);
template SettingT<INISettingCollection> const & SettingT<INISettingCollection>::operator=(bool);
template hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant> & hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>::operator=(hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>);
template void hkRefPtr<hkLocalFrame>::operator=(hkRefPtr<hkLocalFrame> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSSimpleList<BGSStaticCollection::REF_COL_DATA> *const &);
template bool BSTSmartPointer<QueuedBGSStaticCollection, ::BSTSmartPointerGamebryoRefCount>::operator!() const;
template bool BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template struct Emit<bool (BGSStaticCollection::REF_COL_DATA::*)(const BGSStaticCollection::REF_COL_DATA &) const, &BGSStaticCollection::REF_COL_DATA::operator==>;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template struct Emit<bool (BGSStaticCollection::REF_COL_DATA::*)(const BGSStaticCollection::REF_COL_DATA &) const, &BGSStaticCollection::REF_COL_DATA::operator!=>;
template struct EmitConversion<NiPointer<bhkPhysicsSystem>, bhkPhysicsSystem *>;
template BSTSmartPointer<QueuedBGSStaticCollection, ::BSTSmartPointerGamebryoRefCount> const & BSAutoQueuedResourceCollection<QueuedBGSStaticCollection>::operator->();
template BGSStaticCollection::RootFacade::HandleArray * BSTSmartPointer<BGSStaticCollection::RootFacade::HandleArray, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template QueuedBGSStaticCollection * BSTSmartPointer<QueuedBGSStaticCollection, ::BSTSmartPointerGamebryoRefCount>::operator->() const;
template NiPointer<NiNode> & BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSContainer::ForEachResult BSContainer::HashMapDeleter<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>::operator()(TESBoundObject *const &, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *);
template void std::_Func_class<void, TESBoundObject *, BGSStaticCollection::REF_COL_DATA const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(TESBoundObject *, BGSStaticCollection::REF_COL_DATA const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(TESBoundObject *const &, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *const &) const;
template BGSStaticCollection::RootFacade::HandleArray * BSTSmartPointerIntrusiveRefCount<BGSStaticCollection::RootFacade::HandleArray>::Acquire(BGSStaticCollection::RootFacade::HandleArray *);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::Add(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> &&);
template unsigned int BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>::Add(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> &&);
template unsigned int BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Add(bhkNPCollisionObject *const &);
template unsigned int BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Add(NiPointer<NiAVObject> const &);
template unsigned int BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Add(NiPointer<NiNode> const &);
template unsigned int BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::Add(COL_LAYER &&);
template void BSSimpleList<BGSStaticCollection::REF_COL_DATA>::AddHead(BGSStaticCollection::REF_COL_DATA const &, BSSimpleList<BGSStaticCollection::REF_COL_DATA> * (*)(BGSStaticCollection::REF_COL_DATA, void *), void *);
template unsigned int BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> *, TESBoundObject *const &, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template bool BSTHashMapBase<BSTHashMapTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, BSTDefaultScatterTable<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>>>::GetAt(TESBoundObject *const &, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *&) const;
template BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, TESBoundObject *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(TESBoundObject *const &, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *&) const;
template ENUM_FORM_ID ConcreteFormFactory<BGSStaticCollection, 37>::GetFormID() const;
template char const * ConcreteFormFactory<BGSStaticCollection, 37>::GetFormName() const;
template BGSStaticCollection::REF_COL_DATA const & BSSimpleList<BGSStaticCollection::REF_COL_DATA>::GetItem() const;
template BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> *);
template BSSimpleList<BGSStaticCollection::REF_COL_DATA> * BSSimpleList<BGSStaticCollection::REF_COL_DATA>::GetNext() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSStaticCollection, 37, 69, 9>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSStaticCollection, 37, 69, 9>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSStaticCollection, 37, 69, 9>::GetObjectType() const;
template BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<TESBoundObject *>::Hash(TESBoundObject *const &) const;
template BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(TESBoundObject *const &, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *const &);
template char const * BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::Page const *);
template NiPointer<NiNode> const * BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template COL_LAYER const * BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template TESBoundObject *const & BSTScatterTableDefaultKVStorage<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>::QKey() const;
template TESBoundObject *const & BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, BSTDefaultScatterTable<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>>>::QSize() const;
template unsigned int BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSSimpleList<BGSStaticCollection::REF_COL_DATA> *const & BSTScatterTableDefaultKVStorage<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>::QValue() const;
template BSSimpleList<BGSStaticCollection::REF_COL_DATA> *const & BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerGamebryoRefCount<QueuedBGSStaticCollection>::Release(QueuedBGSStaticCollection *);
template bool BSTHashMapBase<BSTHashMapTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, BSTDefaultScatterTable<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>>>::Remove(TESBoundObject *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESBoundObject *const &);
template void BSSimpleList<BGSStaticCollection::REF_COL_DATA>::RemoveAll(void (*)(BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, void *), void *);
template void BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(TESBoundObject *const &);
template BSResource::ErrorCode BSResource::EntryDB<BSModelDB::DBTraits>::RequestUserCreate(BSResource::ID const &, BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> &);
template void * BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTHashMapBase<BSTHashMapTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, BSTDefaultScatterTable<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>>>::SetAt(TESBoundObject *const &, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESBoundObject *const &, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *const &);
template void BSStringT<char, 260, ::FixedLengthMemoryManagementPol>::SetChar(unsigned __int64, char const &);
template void BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>::SetData(NiPointer<NiNode> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *>::SetValue(BSSimpleList<BGSStaticCollection::REF_COL_DATA> *const &);
template void BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSSimpleList<BGSStaticCollection::REF_COL_DATA> *const &);
template bool std::_Func_class<void, TESBoundObject *, BGSStaticCollection::REF_COL_DATA const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<void, TESBoundObject *, BGSStaticCollection::REF_COL_DATA const &, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::end() const;
template struct Emit<__int64 (*)(const void *, const void *), &hkGetByteOffset>;
template struct Emit<int (*)(const void *, const void *), &hkGetByteOffsetInt>;
template hkBool hkArrayBase<hknpBodyCinfo>::isEmpty() const;
template hkBool hkLocalArray<hknpBodyCinfo>::wasReallocated() const;

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESBoundObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESBoundObject *, BSSimpleList<BGSStaticCollection::REF_COL_DATA> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template bool BSTSmartPointer<BGSStaticCollection::RootFacade::HandleArray, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template void BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template TESForm * ConcreteFormFactory<BGSStaticCollection, 37>::Create();
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, int a0) { ::new (p) BGSStaticCollection::REF_COL_DATA(a0); }
void EmitCall2(void *p) { ::new (p) BGSStaticCollection::REF_COL_DATA(); }
#pragma inline_depth()
