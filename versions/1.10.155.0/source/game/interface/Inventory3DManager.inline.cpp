// The inline functions and templates of headers that the original's compiler wrote out for Inventory3DManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Interface3D { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) BGSTransform;
class __declspec(dllexport) TESObjectLIGH;

#include <iosfwd>
#include <string>
#include <xmemory0>
#include <xstddef>
#include <xstring>
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstset.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bsshaderdata.h"
#include "bsshader/bsshadertextureset.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/interface3drenderer.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgstransform.h"
#include "shared/tesforms/objects/teslight.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy> *, unsigned int, BSFixedString const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor &);
template void BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (NiPointer<NiAVObject> const &, NiNode *const &)>(void (&)(NiPointer<NiAVObject> const &, NiNode *const &), bool);
template bool BSResource::QAvailable<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> const &);
template bool BSResource::QBusy<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, NiPointer<NiAVObject> const &, NiNode *const &, BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(NiPointer<NiAVObject> const &, NiNode *const &, BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry && std::move<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry &>(BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry &);
template BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry && std::move<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry &>(BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry &);
template BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> && std::move<BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> &>(BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> &);
template BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::BSQueuedResourceCollection(IO_TASK_PRIORITY, QueuedFile *, bool);
template BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::BSQueuedResourceCollection(IO_TASK_PRIORITY, QueuedFile *, bool);
template BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::BSTArray();
template BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::BSTArray();
template BSTArrayConstIterator<BSTTuple<BSFixedString, bool>>::BSTArrayConstIterator(BSTTuple<BSFixedString, bool> const *);
template BSTArrayConstIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry>::BSTArrayConstIterator(BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry const *);
template BSTArrayIterator<BSTTuple<BSFixedString, bool>>::BSTArrayIterator(BSTTuple<BSFixedString, bool> *);
template BSTArrayIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry>::BSTArrayIterator(BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry *);
template BSTDefaultScrapScatterTable<NiPointer<NiAVObject>, NiNode *>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, NiNode *, BSTDefaultScrapScatterTable<NiPointer<NiAVObject>, NiNode *>>>::BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<NiPointer<NiAVObject>, NiNode *>::BSTScatterTableDefaultKVStorage(NiPointer<NiAVObject> const &, NiNode *const &);
template BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, NiPointer<NiAVObject> const &, NiNode *const &);
template BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<NiPointer<NiAVObject>, NiNode *>::BSTScrapHashMap();
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, 1>::BSTSmallArray();
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, 1>::BSTSmallArray();
template NiPointer<BSShaderTextureSet>::NiPointer(BSShaderTextureSet *);
template BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>>::RHandleType(BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> &&);
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> const *);
template BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry::HandleEntry(BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry &&);
template BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry::HandleEntry(BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> &&, BSFixedString &&);
template BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry::HandleEntry(BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry &&);
template BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry::HandleEntry(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> &&, BSFixedString &&);
template BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::~BSQueuedResourceCollection();
template BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::~BSQueuedResourceCollection();
template BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::~BSTArray();
template BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::~BSTArray();
template BSTArrayConstIterator<BSTTuple<BSFixedString, bool>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTTuple<BSFixedString, bool>>::~BSTArrayIterator();
template BSTArrayIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry>::~BSTArrayIterator();
template BSTDefaultScrapScatterTable<NiPointer<NiAVObject>, NiNode *>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, NiNode *, BSTDefaultScrapScatterTable<NiPointer<NiAVObject>, NiNode *>>>::~BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<NiPointer<NiAVObject>, NiNode *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<NiPointer<NiAVObject>, NiNode *>::~BSTScrapHashMap();
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, 1>::~BSTSmallArray();
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, 1>::~BSTSmallArray();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry::~HandleEntry();
template BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry::~HandleEntry();
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(NiNode *const &);
template bool BSTArrayConstIterator<BSTTuple<BSFixedString, bool>>::operator!=(BSTArrayConstIterator<BSTTuple<BSFixedString, bool>> const &) const;
template bool BSTArrayConstIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry>::operator!=(BSTArrayConstIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry & BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::operator[](unsigned int);
template BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry & BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::operator[](unsigned int);
template unsigned __int64 std::_Bitwise_hash<unsigned int>::operator()(unsigned int const &) const;
template unsigned __int64 std::hash<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>::operator()(std::basic_string<char, std::char_traits<char>, std::allocator<char>> const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor::operator()(BSFixedString const &, BSFixedString const &) const;
template void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::Add(BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> &&, bool, BSFixedString &&);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::Add(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> &&, bool, BSFixedString &&);
template unsigned int BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator>::Add(BSTTuple<BSFixedString, bool> &&);
template unsigned int BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::Add(BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry &&);
template unsigned int BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::Add(BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry &&);
template unsigned int BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::AddUninitialized();
template unsigned int BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::AddUninitialized();
template BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::Clear(bool);
template void BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, NiPointer<NiAVObject> const &, NiNode *const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::DestructItems(unsigned int, unsigned int);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::DoClearHandles();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::DoClearHandles();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::DoForceLoad();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::DoForceLoad();
template unsigned int BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::DoOnRequeue(IO_TASK_PRIORITY, IO_TASK_PRIORITY);
template unsigned int BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::DoOnRequeue(IO_TASK_PRIORITY, IO_TASK_PRIORITY);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::DoRegisterPostFlush();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::DoRegisterPostFlush();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::ForceLoad();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::ForceLoad();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::GenerateKey();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::GenerateKey();
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry const & BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::GetFirst() const;
template BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> const *);
template TESForm * BSTSmartPointer<TESForm, BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy>::GetPtr() const;
template BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(NiPointer<NiAVObject> const &, NiNode *const &);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::OnErrorImpl(BSResource::RHandleType<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSMaterialDB::DBTraits>> const &, BSFixedString const &, BSResource::ErrorCode);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::OnErrorImpl(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> const &, BSFixedString const &, BSResource::ErrorCode);
template NiPointer<NiAVObject> const & BSTScatterTableDefaultKVStorage<NiPointer<NiAVObject>, NiNode *>::QKey() const;
template NiPointer<NiAVObject> const & BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, 1> & BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::QRequestedHandles();
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, 1> const & BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::QRequestedHandles() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, NiNode *, BSTDefaultScrapScatterTable<NiPointer<NiAVObject>, NiNode *>>>::QSize() const;
template unsigned int BSTSetBase<BSTSetTraits<BSFixedString, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template NiNode *const & BSTScatterTableDefaultKVStorage<NiPointer<NiAVObject>, NiNode *>::QValue() const;
template NiNode *const & BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::Remove(BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy> *, unsigned int, BSFixedString const &);
template bool BSTSetBase<BSTSetTraits<BSFixedString, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::RemoveElement(BSFixedString const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, ::BSTSetKeyValuePolicy>>, 8>>::RemoveImpl(BSFixedString const &);
template bool BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, NiNode *, BSTDefaultScrapScatterTable<NiPointer<NiAVObject>, NiNode *>>>::SetAt(NiPointer<NiAVObject> const &, NiNode *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(NiPointer<NiAVObject> const &, NiNode *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<NiPointer<NiAVObject>, NiNode *>::SetValue(NiNode *const &);
template void BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>::SetValue(NiNode *const &);
template BSTArrayIterator<BSTTuple<BSFixedString, bool>> BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry> BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::begin();
template BSTArrayIterator<BSTTuple<BSFixedString, bool>> BSTArray<BSTTuple<BSFixedString, bool>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry> BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::end();

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject>>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<NiPointer<NiAVObject>, NiNode *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template unsigned int BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 1>::DoGetBusyHandleCount();
template unsigned int BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 1>::DoGetBusyHandleCount();
#endif
