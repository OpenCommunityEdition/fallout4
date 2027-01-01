// The inline functions and templates of headers that the original's compiler wrote out for BGSGrassManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) NiCloningProcess;
namespace BSResource { struct __declspec(dllexport) ID; }
namespace BSResource { class __declspec(dllexport) Location; }
class __declspec(dllexport) NiObjectNET;
class __declspec(dllexport) TESObjectLAND;
namespace BSResource { class __declspec(dllexport) StreamBase; }
class __declspec(dllexport) NiPoint4;
namespace BSResource { class __declspec(dllexport) IEntryDB; }
class __declspec(dllexport) BSMultiStreamInstanceTriShape;
class __declspec(dllexport) BSLightingShaderProperty;
class __declspec(dllexport) BSShaderProperty;
namespace BSResource { struct __declspec(dllexport) EntryBase; }
struct __declspec(dllexport) BSIOStreamTraits;
class __declspec(dllexport) BSGrassShaderProperty;
class __declspec(dllexport) NiAVObject;

#include "bscore/bscoremath.h"
#include "bscore/bssafesleep.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsinstancetrishape.h"
#include "bsmain/bsiostream.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsmultistreaminstancetrishape.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstiostream.h"
#include "bsresource/bsresourcearchive2.local.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrycache.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcelocation.h"
#include "bsresource/bsresourcesdirectory.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreambase.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bsgrassshaderproperty.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bgsgrassmanager.h"
#include "shared/misc/bgsgrassmanager.local.h"
#include "shared/tesforms/world/tesland.h"

template unsigned int BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::Add<BSInstanceTriShape *>(BSInstanceTriShape *);
template void BSTHashMapBase<BSTHashMapTraits<unsigned __int64, GrassType *, BSTDefaultScatterTable<unsigned __int64, GrassType *>>>::ClearEach<BSContainer::HashMapDeleter<unsigned __int64, GrassType *>>(BSContainer::HashMapDeleter<unsigned __int64, GrassType *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<unsigned __int64, GrassType *>>(BSContainer::HashMapDeleter<unsigned __int64, GrassType *> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<unsigned __int64, GrassType *, BSTDefaultScatterTable<unsigned __int64, GrassType *>>>(BSTHashMapBase<BSTHashMapTraits<unsigned __int64, GrassType *, BSTDefaultScatterTable<unsigned __int64, GrassType *>>> &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned __int64 const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template void BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::ConstructItems<BSInstanceTriShape *>(unsigned int, unsigned int, BSInstanceTriShape *);
template bool BSResource::SDirectory2::Exists<BSResource::SDirectory2::ReaderHandlePolicy>(BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> const &, BSResource::ID const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<GrassType *>(BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &, GrassType *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::KillTable<void (NiObject *const &, NiObject *const &)>(void (&)(NiObject *const &, NiObject *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::KillTable<void (NiObject *const &, bool const &)>(void (&)(NiObject *const &, bool const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned __int64 const &, GrassType *const &)>(void (&)(unsigned __int64 const &, GrassType *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<BSContainer::HashMapDeleter<unsigned __int64, GrassType *>>(BSContainer::HashMapDeleter<unsigned __int64, GrassType *> &, bool);
template bool BSResource::QFailed<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> const &);
template bool BSResource::SDirectory2::Retrieve<BSResource::SDirectory2::ReaderHandlePolicy>(BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> const &, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &);
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry && std::move<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry &>(BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry &);
template BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> && std::move<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> &>(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> &);
template BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<48> *);
template BSTDefaultScatterTable<unsigned __int64, GrassType *>::BSTDefaultScatterTable(unsigned int);
template BSTHashMap<unsigned __int64, GrassType *, BSTDefaultScatterTable>::BSTHashMap(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, GrassType *, BSTDefaultScatterTable<unsigned __int64, GrassType *>>>::BSTHashMapBase<BSTHashMapTraits<unsigned __int64, GrassType *, BSTDefaultScatterTable<unsigned __int64, GrassType *>>>(unsigned int);
template BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>();
template BSTScatterTable<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256>::BSTScatterTable();
template BSTScatterTable<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256>::BSTScatterTable();
template BSTScatterTable<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::BSTScatterTableBase<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTScatterTableBase<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::BSTScatterTableBase<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>(unsigned int);
template BSTScatterTableDefaultHashPolicy<NiObject *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>(unsigned int);
template BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSGrassManager, BSTSingletonSDMOpStaticBuffer<BGSGrassManager>>>::BSTSingletonSDMBase<BSTSDMTraits<BGSGrassManager, BSTSingletonSDMOpStaticBuffer<BGSGrassManager>>>();
template BSTSingletonSDMOpStaticBuffer<BGSGrassManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<BSMultiStreamInstanceTriShape, BSTSmartPointerGamebryoRefCount>::BSTSmartPointer();
template BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>::Entry(BSResource::ID const &);
template NiPointer<BSInstanceTriShape>::NiPointer(BSInstanceTriShape *);
template NiPointer<BSInstanceTriShape>::NiPointer();
template BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>::RHandleType(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> &&);
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(GrassType **);
template BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs::CArgs(BSFixedString &&, BSModelDB::DBTraits::ArgsType const &);
template BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs::CArgs(BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs const &);
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry::HandleEntry(BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry &&);
template BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::Iterator::Iterator(BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::Iterator const &);
template BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::Page::Page(BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::Page **&);
template BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>::~BSTArrayAllocatorFunctor();
template BSTDefaultScatterTable<unsigned __int64, GrassType *>::~BSTDefaultScatterTable();
template BSTHashMap<NiObject *, NiObject *, NiCloningProcess::TableType>::~BSTHashMap();
template BSTHashMap<NiObject *, bool, NiCloningProcess::TableType>::~BSTHashMap();
template BSTHashMap<unsigned __int64, GrassType *, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<NiObject *, NiObject *, NiCloningProcess::TableType<NiObject *, NiObject *>>>::~BSTHashMapBase<BSTHashMapTraits<NiObject *, NiObject *, NiCloningProcess::TableType<NiObject *, NiObject *>>>();
template BSTHashMapBase<BSTHashMapTraits<NiObject *, bool, NiCloningProcess::TableType<NiObject *, bool>>>::~BSTHashMapBase<BSTHashMapTraits<NiObject *, bool, NiCloningProcess::TableType<NiObject *, bool>>>();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, GrassType *, BSTDefaultScatterTable<unsigned __int64, GrassType *>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned __int64, GrassType *, BSTDefaultScatterTable<unsigned __int64, GrassType *>>>();
template BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::~BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>();
template BSTScatterTable<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256>::~BSTScatterTable();
template BSTScatterTable<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256>::~BSTScatterTable();
template BSTScatterTable<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::~BSTScatterTableBase<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTScatterTableBase<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::~BSTScatterTableBase<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<NiObject *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::~BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::~BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSGrassManager, BSTSingletonSDMOpStaticBuffer<BGSGrassManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<BGSGrassManager, BSTSingletonSDMOpStaticBuffer<BGSGrassManager>>>();
template BSTSingletonSDMOpStaticBuffer<BGSGrassManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<BSMultiStreamInstanceTriShape, BSTSmartPointerGamebryoRefCount>::~BSTSmartPointer();
template NiPointer<BSInstanceTriShape>::~NiPointer();
template NiCloningProcess::TableType<NiObject *, NiObject *>::~TableType();
template NiCloningProcess::TableType<NiObject *, bool>::~TableType();
template BSTSmartPointer<BSMultiStreamInstanceTriShape, BSTSmartPointerGamebryoRefCount> const & BSTSmartPointer<BSMultiStreamInstanceTriShape, BSTSmartPointerGamebryoRefCount>::operator=(BSMultiStreamInstanceTriShape *);
template NiPointer<BSInstanceTriShape> & NiPointer<BSInstanceTriShape>::operator=(BSInstanceTriShape *);
template NiPointer<NiProperty> & NiPointer<NiProperty>::operator=(NiProperty *);
template BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>::operator=(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> const &);
template BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>::operator=(BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *);
template BSTIOStream::TIStream<BSIOStreamTraits> & BSTIOStream::TIStream<BSIOStreamTraits>::operator>>(unsigned char &);
template BSTIOStream::TIStream<BSIOStreamTraits> & BSTIOStream::TIStream<BSIOStreamTraits>::operator>>(unsigned int &);
template BSTIOStream::TIStream<BSIOStreamTraits> & BSTIOStream::TIStream<BSIOStreamTraits>::operator>>(float &);
template BSTIOStream::TOStream<BSIOStreamTraits> & BSTIOStream::TOStream<BSIOStreamTraits>::operator<<(unsigned char const &);
template BSTIOStream::TOStream<BSIOStreamTraits> & BSTIOStream::TOStream<BSIOStreamTraits>::operator<<(unsigned int const &);
template BSTIOStream::TOStream<BSIOStreamTraits> & BSTIOStream::TOStream<BSIOStreamTraits>::operator<<(float const &);
template bool NiPointer<BSInstanceTriShape>::operator==(BSInstanceTriShape *) const;
template bool BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>::operator==(BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> const *);
template bool BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::Iterator::operator==(BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::Iterator const &) const;
template bool BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::Iterator::operator!=(BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::Iterator const &) const;
template BSMultiStreamInstanceTriShape::InstanceGroup *const & BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<BSInstanceTriShape> & BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSMultiStreamInstanceTriShape * BSTSmartPointerGamebryoRefCount<BSMultiStreamInstanceTriShape>::Acquire(BSMultiStreamInstanceTriShape *);
template BSInstanceTriShape * NiPointer<BSInstanceTriShape>::Acquire(BSInstanceTriShape *);
template NiProperty * NiPointer<NiProperty>::Acquire(NiProperty *);
template BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> * BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::Acquire(BSResource::ID const &);
template BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> * BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::AcquireIfExist(BSResource::ID const &);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::AcquireReadCtrl(BSSafeSleep &);
template unsigned int BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>::Add(BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry &&);
template unsigned int BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::Add(BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *const &);
template unsigned int BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>::AddUninitialized();
template unsigned int BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::AddUninitialized();
template BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, 4096>::StreamRequest * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, 4096>::StreamRequest, 8192, 0>, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, 4096>::StreamRequest, 4096, 0>::AllocObject();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template bool BSTSmallArrayHeapAllocator<48>::Allocate(unsigned int, unsigned int);
template BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::Iterator BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::Begin() const;
template void BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::Clear(bool);
template BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> * BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::Create(BSResource::ID const &);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>::Deallocate() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage> *) const;
template unsigned int volatile BSTAtomicValue<unsigned int volatile>::Decrement();
template void BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::DestructEntry(BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::DestructEntry(BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::Iterator BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::End() const;
template BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage> *);
template bool BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>::GetUserFlags(unsigned int &) const;
template BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int volatile BSTAtomicValue<unsigned int volatile>::Increment();
template unsigned int BSTAtomicValue<unsigned int>::Increment();
template bool BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage> *);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::NoOpFunctor(BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> const &);
template char const * BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::PageEnd(BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::Page const *);
template BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *const * BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::PageEndT(BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::Page const *);
template bool BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>>::PopIfSameOrBetter(unsigned int, bool);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, 4096>::StreamRequest, 8192, 0>, BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, 4096>::StreamRequest, 4096, 0>::Produce(BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>, 4096>::StreamRequest *);
template unsigned int BSTSmallArrayHeapAllocator<48>::QAllocSize() const;
template bool BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::QEmpty() const;
template NiObject *const & BSTScatterTableDefaultKVStorage<NiObject *, NiObject *>::QKey() const;
template NiObject *const & BSTScatterTableDefaultKVStorage<NiObject *, bool>::QKey() const;
template unsigned __int64 const & BSTScatterTableDefaultKVStorage<unsigned __int64, GrassType *>::QKey() const;
template NiObject *const & BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>::QKey() const;
template NiObject *const & BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned __int64 const & BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::QSize() const;
template BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::QTerminatorAddr();
template BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template bool BSTIOStream::TIStream<BSIOStreamTraits>::QValid() const;
template bool BSTIOStream::TOStream<BSIOStreamTraits>::QValid() const;
template NiObject *const & BSTScatterTableDefaultKVStorage<NiObject *, NiObject *>::QValue() const;
template bool const & BSTScatterTableDefaultKVStorage<NiObject *, bool>::QValue() const;
template GrassType *const & BSTScatterTableDefaultKVStorage<unsigned __int64, GrassType *>::QValue() const;
template NiObject *const & BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>::QValue() const;
template bool const & BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>::QValue() const;
template GrassType *const & BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>::QValue() const;
template unsigned int BSTIOStream::TIStream<BSIOStreamTraits>::Read(void *, unsigned int);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerGamebryoRefCount<BSMultiStreamInstanceTriShape>::Release(BSMultiStreamInstanceTriShape *);
template void NiPointer<BSInstanceTriShape>::Release(BSInstanceTriShape *);
template void NiPointer<NiProperty>::Release(NiProperty *);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::ReleaseReadCtrl();
template void BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::RemoveHeadPage(bool);
template BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> * BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>::Replicate();
template void * BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::Reserve();
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned __int64, GrassType *>::SetValue(GrassType *const &);
template void BSTScatterTableEntry<unsigned __int64, GrassType *, BSTScatterTableDefaultKVStorage>::SetValue(GrassType *const &);
template bool BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::TryAcquireWriteOrResetCtrl(BSSafeSleep &);
template bool BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::TryAcquireWriteOrResetCtrl();
template unsigned int BSTIOStream::TOStream<BSIOStreamTraits>::Write(void const *, unsigned int);

#ifdef BETAVERSION
template void BSTObjectArena<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> *, BSTObjectArenaScrapAlloc, 128>::ClearFront(bool);
#endif
