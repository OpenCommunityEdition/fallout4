// The inline functions and templates of headers that the original's compiler wrote out for BShkbAnimationGraph.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bsanimationgraph.h"
#include "bsanimation/bsanimationgraphchannel.h"
#include "bsanimation/bsanimationstream.h"
#include "bsanimation/bshkbglobaltransitiondata.h"
#include "bsanimation/bshkbutils.h"
#include "bsanimation/bshknontransformcontroller.h"
#include "bsanimation/bsloadedbehavior.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bststatichashmap.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/rig/hkabone.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/character/hkbcharacterstringdata.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/container/queue/hkqueue.h"
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool operator==<BSFixedString, BSFixedString>(BSTTuple<BSFixedString, BSFixedString> const &, BSTTuple<BSFixedString, BSFixedString> const &);
template unsigned int AddUnique<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator> &, BSTTuple<BSFixedString, BSFixedString> const &);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::ConstructItems<BShkNonTransformController *const &>(unsigned int, unsigned int, BShkNonTransformController *const &);
template void BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>::ConstructItems<LoadedBehavior const &>(unsigned int, unsigned int, LoadedBehavior const &);
template void BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>::ConstructItems<hkRefPtr<hkbEventPayload> const &>(unsigned int, unsigned int, hkRefPtr<hkbEventPayload> const &);
template unsigned int Find<BSTTuple<BSFixedString, BSFixedString>, ArrayEqualFunctor<BSTTuple<BSFixedString, BSFixedString>, BSTTuple<BSFixedString, BSFixedString>>, BSScrapArrayAllocator, BSTTuple<BSFixedString, BSFixedString>>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator> const &, BSTTuple<BSFixedString, BSFixedString> const &, unsigned int, ArrayEqualFunctor<BSTTuple<BSFixedString, BSFixedString>, BSTTuple<BSFixedString, BSFixedString>> const &);
template unsigned int Find<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator, BSTTuple<BSFixedString, BSFixedString>>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator> const &, BSTTuple<BSFixedString, BSFixedString> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<short>(BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, short const &, short &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<float>(BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, float &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<bool>(BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, bool &) const;
template struct Emit<int (BSAnimationGraphChannel::*)() const, &BSAnimationGraphChannel::GetValue<int>>;
template void BSTScatterTableBase<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (short const &, short const &)>(void (&)(short const &, short const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, short const &)>(void (&)(BSFixedString const &, short const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, float const &)>(void (&)(BSFixedString const &, float const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, bool const &)>(void (&)(BSFixedString const &, bool const &), bool);
template bool IAnimationStreamRead::Read<unsigned char>(unsigned char &);
template bool IAnimationStreamRead::Read<short>(short &);
template bool IAnimationStreamRead::Read<unsigned short>(unsigned short &);
template bool IAnimationStreamRead::Read<int>(int &);
template bool IAnimationStreamRead::Read<float>(float &);
template bool IAnimationStreamRead::Read<SubgraphIdentifier>(SubgraphIdentifier &);
template bool RemoveFirstEqual<BSTTuple<BSFixedString, BSFixedString>, ArrayEqualFunctor<BSTTuple<BSFixedString, BSFixedString>, BSTTuple<BSFixedString, BSFixedString>>, BSScrapArrayAllocator, BSTTuple<BSFixedString, BSFixedString>>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator> &, BSTTuple<BSFixedString, BSFixedString> const &, ArrayEqualFunctor<BSTTuple<BSFixedString, BSFixedString>, BSTTuple<BSFixedString, BSFixedString>> const &);
template bool RemoveFirstEqual<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator, BSTTuple<BSFixedString, BSFixedString>>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator> &, BSTTuple<BSFixedString, BSFixedString> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> *, unsigned int, short const &, short const &, BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, short const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, float const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, BSAnimationGraphLoadScrapper const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(short const &, short const &, BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, short const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, float const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, BSAnimationGraphLoadScrapper const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, bool const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool IAnimationStreamWrite::Write<unsigned char>(unsigned char const &);
template bool IAnimationStreamWrite::Write<short>(short const &);
template bool IAnimationStreamWrite::Write<unsigned short>(unsigned short const &);
template bool IAnimationStreamWrite::Write<int>(int const &);
template bool IAnimationStreamWrite::Write<float>(float const &);
template bool IAnimationStreamWrite::Write<SubgraphIdentifier>(SubgraphIdentifier const &);
template float * hkMemoryAllocator::_bufAlloc<float>(int &);
template void hkMemoryAllocator::_bufFree<short>(void *, int);
template void hkMemoryAllocator::_bufFree<float>(void *, int);
template void hkArrayUtil::constructWithArray<hkStringPtr>(hkStringPtr *, int, hkStringPtr const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<float>(float *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbAnimationBindingWithTriggers *>(hkbAnimationBindingWithTriggers **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRefPtr<hkbAssetBundle>>(hkRefPtr<hkbAssetBundle> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkStringPtr>(hkStringPtr *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkaBone>(hkaBone *, int, hkTrait::TraitBool<0>);
template int hkbVariableValue::get<int>() const;
template hkbEvent * hkAllocateChunk<hkbEvent>(int, int);
template short * hkAllocateStack<short>(int, char const *);
template void hkDeallocateChunk<hkbEvent>(hkbEvent *, int, int);
template void hkDeallocateStack<short>(short *, int);
template void hkbVariableValue::set<int>(int);
template struct Emit<void (hkbVariableValue::*)(float), &hkbVariableValue::set<float>>;
template void hkbVariableValue::set<bool>(bool);
template BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>::BSTArray();
template BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BShkNonTransformController *>::BSTArrayConstIterator(BShkNonTransformController *const *);
template BSTArrayIterator<BShkNonTransformController *>::BSTArrayIterator(BShkNonTransformController **);
template BSTDefaultScrapScatterTable<short, short>::BSTDefaultScrapScatterTable(unsigned int);
template BSTDefaultScrapScatterTable<BSFixedString, short>::BSTDefaultScrapScatterTable(unsigned int);
template BSTDefaultScrapScatterTable<BSFixedString, float>::BSTDefaultScrapScatterTable(unsigned int);
template BSTDefaultScrapScatterTable<BSFixedString, bool>::BSTDefaultScrapScatterTable(unsigned int);
template BSTDefaultScrapScatterTable<BSFixedString, bool>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<short, short, BSTDefaultScrapScatterTable<short, short>>>::BSTHashMapBase(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, short, BSTDefaultScrapScatterTable<BSFixedString, short>>>::BSTHashMapBase(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, float, BSTDefaultScrapScatterTable<BSFixedString, float>>>::BSTHashMapBase(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, bool, BSTDefaultScrapScatterTable<BSFixedString, bool>>>::BSTHashMapBase(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, bool, BSTDefaultScrapScatterTable<BSFixedString, bool>>>::BSTHashMapBase();
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<short>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<short, short>::BSTScatterTableDefaultKVStorage(short const &, short const &);
template BSTScatterTableDefaultKVStorage<BSFixedString, short>::BSTScatterTableDefaultKVStorage(BSFixedString const &, short const &);
template BSTScatterTableDefaultKVStorage<BSFixedString, float>::BSTScatterTableDefaultKVStorage(BSFixedString const &, float const &);
template BSTScatterTableDefaultKVStorage<BSFixedString, BSAnimationGraphLoadScrapper const *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, BSAnimationGraphLoadScrapper const *const &);
template BSTScatterTableDefaultKVStorage<BSFixedString, bool>::BSTScatterTableDefaultKVStorage(BSFixedString const &, bool const &);
template BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> *, short const &, short const &);
template BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, short const &);
template BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, float const &);
template BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSAnimationGraphLoadScrapper const *const &);
template BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, bool const &);
template BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<short, short>::BSTScrapHashMap(unsigned int);
template BSTScrapHashMap<BSFixedString, short>::BSTScrapHashMap(unsigned int);
template BSTScrapHashMap<BSFixedString, float>::BSTScrapHashMap(unsigned int);
template BSTScrapHashMap<BSFixedString, bool>::BSTScrapHashMap(unsigned int);
template BSTScrapHashMap<BSFixedString, bool>::BSTScrapHashMap();
template BSTSmallArray<hkRefPtr<hkbEventPayload>, 1>::BSTSmallArray();
template hkArray<short, hkContainerHeapAllocator>::hkArray();
template hkArray<float, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbAnimationBindingWithTriggers *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkbAssetBundle>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkStringPtr, hkContainerHeapAllocator>::hkArray();
template hkArray<hkaBone, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<float>::hkArrayBase();
template hkArrayBase<hkbAnimationBindingWithTriggers *>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkbAssetBundle>>::hkArrayBase();
template hkArrayBase<hkStringPtr>::hkArrayBase();
template hkArrayBase<hkaBone>::hkArrayBase();
template hkLocalArray<short>::hkLocalArray(int);
template hkQueue<hkbEvent>::hkQueue();
template hkRefPtr<hkbBehaviorGraph>::hkRefPtr();
template hkRefPtr<hkbEventPayload>::hkRefPtr(hkRefPtr<hkbEventPayload> const &);
template hkRefPtr<hkbEventPayload>::hkRefPtr();
template hkStringMap<int, hkContainerHeapAllocator>::hkStringMap();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> const *);
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTTuple<BSFixedString, short> *, BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTTuple<BSFixedString, BSFixedString> *, BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTTuple<BSFixedString, bool> *, BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(LoadedBehavior *, BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>::~BSTArray();
template BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BShkNonTransformController *>::~BSTArrayConstIterator();
template BSTArrayIterator<BShkNonTransformController *>::~BSTArrayIterator();
template BSTBTree<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTDefaultScrapScatterTable<short, short>::~BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<BSFixedString, short>::~BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<BSFixedString, float>::~BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<BSFixedString, bool>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<short, short, BSTDefaultScrapScatterTable<short, short>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<hkbNode *, hkbNode *, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, short, BSTDefaultScrapScatterTable<BSFixedString, short>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, float, BSTDefaultScrapScatterTable<BSFixedString, float>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, bool, BSTDefaultScrapScatterTable<BSFixedString, bool>>>::~BSTHashMapBase();
template BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<short>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BSFixedString, short>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, float>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableDefaultKVStorage<BSFixedString, bool>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<short, short>::~BSTScrapHashMap();
template BSTScrapHashMap<BSFixedString, short>::~BSTScrapHashMap();
template BSTScrapHashMap<BSFixedString, float>::~BSTScrapHashMap();
template BSTScrapHashMap<BSFixedString, bool>::~BSTScrapHashMap();
template BSTScrapSet<hkbNode *>::~BSTScrapSet();
template BSTTuple<BSFixedString, short>::~BSTTuple();
template hkArray<short, hkContainerHeapAllocator>::~hkArray();
template hkArray<float, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbAnimationBindingWithTriggers *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkbAssetBundle>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkStringPtr, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkaBone, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<float>::~hkArrayBase();
template hkArrayBase<hkbAnimationBindingWithTriggers *>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkbAssetBundle>>::~hkArrayBase();
template hkArrayBase<hkStringPtr>::~hkArrayBase();
template hkArrayBase<hkaBone>::~hkArrayBase();
template hkLocalArray<short>::~hkLocalArray();
template hkQueue<hkbEvent>::~hkQueue();
template hkRefPtr<hkbAssetBundle>::~hkRefPtr();
template hkRefPtr<hkbBehaviorGraph>::~hkRefPtr();
template hkRefPtr<hkbEventPayload>::~hkRefPtr();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScrapSet<hkbNode *>::Entry::~Entry();
template void * hkRefPtr<hkbEventPayload>::operator new(unsigned __int64, void *);
template void hkRefPtr<hkbAssetBundle>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkbEventPayload>::operator delete(void *, unsigned __int64);
template BSTSmartPointer<BShkbGlobalTransitionData, ::BSTSmartPointerHavokRefCount> const & BSTSmartPointer<BShkbGlobalTransitionData, ::BSTSmartPointerHavokRefCount>::operator=(BShkbGlobalTransitionData *);
template BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount> const & BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>::operator=(BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount> const &);
template hkArray<short, hkContainerHeapAllocator> & hkArray<short, hkContainerHeapAllocator>::operator=(hkArray<short, hkContainerHeapAllocator> const &);
template hkArray<hkStringPtr, hkContainerHeapAllocator> & hkArray<hkStringPtr, hkContainerHeapAllocator>::operator=(hkArray<hkStringPtr, hkContainerHeapAllocator> const &);
template void hkRefPtr<hkbBehaviorGraph>::operator=(hkbBehaviorGraph *);
template void BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(short const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(short const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(float const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSAnimationGraphLoadScrapper const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(bool const &);
template bool BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>::operator==(hkbBehaviorGraph const *) const;
template bool BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BShkNonTransformController *>::operator!=(BSTArrayConstIterator<BShkNonTransformController *> const &) const;
template bool BSTSmartPointer<hkbBehaviorGraph, ::BSTSmartPointerHavokRefCount>::operator!=(hkbBehaviorGraph const *) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BShkNonTransformController *& BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BSFixedString, BSFixedString> const & BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSBoneLODSetting & BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>::operator[](unsigned int);
template LoadedBehavior & BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int);
template BSFlattenedBoneRef & BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSFlattenedBoneRef const & BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template short const & hkArrayBase<short>::operator[](int) const;
template hkbNodeInfo *const & hkArrayBase<hkbNodeInfo *>::operator[](int) const;
template hkRefPtr<hkReferencedObject const> & hkArrayBase<hkRefPtr<hkReferencedObject const>>::operator[](int);
template hkStringPtr const & hkArrayBase<hkStringPtr>::operator[](int) const;
template hkaBone & hkArrayBase<hkaBone>::operator[](int);
template hkaBone const & hkArrayBase<hkaBone>::operator[](int) const;
template hkbVariableValue & hkArrayBase<hkbVariableValue>::operator[](int);
template hkbVariableValue const & hkArrayBase<hkbVariableValue>::operator[](int) const;
template bool ArrayEqualFunctor<BSTTuple<BSFixedString, BSFixedString>, BSTTuple<BSFixedString, BSFixedString>>::operator()(BSTTuple<BSFixedString, BSFixedString> const &, BSTTuple<BSFixedString, BSFixedString> const &) const;
template BSContainer::ForEachResult BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(hkbNode *const &, hkbNode *const &);
template BShkbGlobalTransitionData * BSTSmartPointerHavokRefCount<BShkbGlobalTransitionData>::Acquire(BShkbGlobalTransitionData *);
template hkbBehaviorGraph * BSTSmartPointerHavokRefCount<hkbBehaviorGraph>::Acquire(hkbBehaviorGraph *);
template unsigned int BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::Add(BShkNonTransformController *const &);
template unsigned int BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>::Add(LoadedBehavior const &);
template unsigned int BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>::Add(hkRefPtr<hkbEventPayload> const &);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, BSFixedString> const &);
template unsigned int BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();
template unsigned int BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();
template BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>, 8>::Allocate(unsigned int) const;
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>::Clear(bool);
template void BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> *, short const &, short const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, short const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, float const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, BSAnimationGraphLoadScrapper const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, bool const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template LoadedBehavior const & BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<short, short, BSTDefaultScrapScatterTable<short, short>>>::GetAt(short const &, short &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, float, BSTDefaultScrapScatterTable<BSFixedString, float>>>::GetAt(BSFixedString const &, float &) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, bool, BSTDefaultScrapScatterTable<BSFixedString, bool>>>::GetAt(BSFixedString const &, bool &) const;
template BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, short const &) const;
template BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(short const &, short &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, float &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, bool &) const;
template BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(short const &, short const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, short const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, float const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, bool const &);
template char const * BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple<BSFixedString, short> const * BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple<BSFixedString, BSFixedString> const * BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple<BSFixedString, bool> const * BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template LoadedBehavior const * BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>::QAllocSize() const;
template bool BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, short>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, float>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, bool>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template hkbNode *const & BSTScrapSet<hkbNode *>::Entry::QKey() const;
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<short, short, BSTDefaultScrapScatterTable<short, short>>>::QSize() const;
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template short const & BSTScatterTableDefaultKVStorage<BSFixedString, short>::QValue() const;
template float const & BSTScatterTableDefaultKVStorage<BSFixedString, float>::QValue() const;
template bool const & BSTScatterTableDefaultKVStorage<BSFixedString, bool>::QValue() const;
template short const & BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template float const & BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template bool const & BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template hkbNode *const & BSTScrapSet<hkbNode *>::Entry::QValue() const;
template bool BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, ::BSTSingletonImplicit>::RegisterFactory(BSFixedString const &, BSAnimationGraphLoadScrapper const *);
template void BSTScatterTableBase<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template void BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template bool BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<short, short, BSTDefaultScrapScatterTable<short, short>>>::SetAt(short const &, short const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, short, BSTDefaultScrapScatterTable<BSFixedString, short>>>::SetAt(BSFixedString const &, short const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, float, BSTDefaultScrapScatterTable<BSFixedString, float>>>::SetAt(BSFixedString const &, float const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, BSAnimationGraphLoadScrapper const *>>>::SetAt(BSFixedString const &, BSAnimationGraphLoadScrapper const *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, bool, BSTDefaultScrapScatterTable<BSFixedString, bool>>>::SetAt(BSFixedString const &, bool const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(short const &, short const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, short const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, float const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, BSAnimationGraphLoadScrapper const *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, bool const &);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTScatterTableKernel<BSTScatterTableTraits<short, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<short, short>::SetValue(short const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, short>::SetValue(short const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, float>::SetValue(float const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, BSAnimationGraphLoadScrapper const *>::SetValue(BSAnimationGraphLoadScrapper const *const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, bool>::SetValue(bool const &);
template void BSTScatterTableEntry<short, short, ::BSTScatterTableDefaultKVStorage>::SetValue(short const &);
template void BSTScatterTableEntry<BSFixedString, short, ::BSTScatterTableDefaultKVStorage>::SetValue(short const &);
template void BSTScatterTableEntry<BSFixedString, float, ::BSTScatterTableDefaultKVStorage>::SetValue(float const &);
template void BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSAnimationGraphLoadScrapper const *const &);
template void BSTScatterTableEntry<BSFixedString, bool, ::BSTScatterTableDefaultKVStorage>::SetValue(bool const &);
template void hkArrayBase<float>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbAnimationBindingWithTriggers *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkbAssetBundle>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkStringPtr>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaBone>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkStringPtr>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkaBone>::_reserve(hkMemoryAllocator &, int);
template BSTArrayIterator<BShkNonTransformController *> BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::begin() const;
template hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> const * hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::begin() const;
template void hkArrayBase<float>::clear();
template void hkArrayBase<hkbAnimationBindingWithTriggers *>::clear();
template void hkArrayBase<hkRefPtr<hkbAssetBundle>>::clear();
template void hkArrayBase<hkStringPtr>::clear();
template void hkArrayBase<hkaBone>::clear();
template void hkQueue<hkbEvent>::clear();
template void hkArray<short, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<float, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbAnimationBindingWithTriggers *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkbAssetBundle>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkStringPtr, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkaBone, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<short>::copy(short *, short const *, int);
template void hkArrayBase<float>::copy(float *, float const *, int);
template void hkArrayBase<hkStringPtr>::copy(hkStringPtr *, hkStringPtr const *, int);
template hkArrayBase<short> & hkArrayBase<short>::copyFromArray(hkMemoryAllocator &, hkArrayBase<short> const &, hkTrait::TraitBool<1>);
template hkArrayBase<hkStringPtr> & hkArrayBase<hkStringPtr>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkStringPtr> const &, hkTrait::TraitBool<0>);
template BSTArrayIterator<BShkNonTransformController *> BSTArray<BShkNonTransformController *, BSTArrayHeapAllocator>::end();
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::end() const;
template void hkQueue<hkbEvent>::enqueue(hkbEvent const &);
template struct Emit<hkArray<hkbNodeInfo *, hkContainerHeapAllocator> & (hkbBehaviorGraph::*)(), &hkbBehaviorGraph::getActiveNodes>;
template int hkArrayBase<float>::getCapacity() const;
template int hkArrayBase<hkbAnimationBindingWithTriggers *>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkbAssetBundle>>::getCapacity() const;
template int hkArrayBase<hkStringPtr>::getCapacity() const;
template int hkArrayBase<hkaBone>::getCapacity() const;
template int hkArrayBase<float>::getSize() const;
template int hkArrayBase<hkbNodeInfo *>::getSize() const;
template int hkArrayBase<hkbVariableValue>::getSize() const;
template int hkQueue<hkbEvent>::getSize() const;
template void hkQueue<hkbEvent>::increaseCapacity();
template hkBool hkQueue<hkbEvent>::isEmpty() const;
template void hkQueue<hkbEvent>::releaseMemory();
template void hkRefPtr<hkTask>::setAndDontIncrementRefCount(hkTask *);
template void hkRefPtr<hkbAnimationBindingSet>::setAndDontIncrementRefCount(hkbAnimationBindingSet *);
template void hkRefPtr<hkbBehaviorGraph>::setAndDontIncrementRefCount(hkbBehaviorGraph *);
template void hkRefPtr<hkbEventPayload>::setAndDontIncrementRefCount(hkbEventPayload *);
template void hkRefPtr<hkbSymbolIdMap>::setAndDontIncrementRefCount(hkbSymbolIdMap *);
template void hkQueue<hkbEvent>::setCapacity(int);
template hkbBehaviorGraph::GlobalTransitionData * hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::val() const;
template hkbAnimationBindingSet * hkRefPtr<hkbAnimationBindingSet>::val() const;
template hkbCharacterStringData * hkRefPtr<hkbCharacterStringData>::val() const;
template hkbSymbolIdMap * hkRefPtr<hkbSymbolIdMap>::val() const;
template hkBool hkLocalArray<short>::wasReallocated() const;

#ifdef BETAVERSION
template void AllocateSufficient<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator> &, unsigned int);
template void BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<BSFixedString, float> const &>(unsigned int, unsigned int, BSTTuple<BSFixedString, float> const &);
template BSTTuple<BSFixedString, float>::BSTTuple(BSTTuple<BSFixedString, float> const &);
template BSTTuple<BSFixedString, float>::BSTTuple();
template unsigned int BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::Add(BSTTuple<BSFixedString, float> const &);
template unsigned int BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::QAllocSize() const;
template bool BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
#endif
