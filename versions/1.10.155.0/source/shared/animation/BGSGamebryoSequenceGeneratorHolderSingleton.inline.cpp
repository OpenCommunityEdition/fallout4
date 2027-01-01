// The inline functions and templates of headers that the original's compiler wrote out for BGSGamebryoSequenceGeneratorHolderSingleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IGamebryoSequenceGeneratorHolderSingleton;
class __declspec(dllexport) hkbEventProperty;
class __declspec(dllexport) BShkbAnimationGraph;
class __declspec(dllexport) BGSGamebryoSequenceGenerator;
#ifdef BETAVERSION
class __declspec(dllexport) hkbNode;
#endif

#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/custom/generator/gamebryosequence/bgsgamebryosequencegenerator.h"
#include "havok/source/behavior/custom/generator/gamebryosequence/igamebryosequencegeneratorholdersingleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "shared/animation/bgsgamebryosequencegeneratorholdersingleton.h"
#ifdef BETAVERSION
#include "havok/source/behavior/behavior/node/hkbnode.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<int>(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, int &) const;
template void hkArrayUtil::constructWithCopy<BGSGamebryoSequenceTrigger>(BGSGamebryoSequenceTrigger *, int, BGSGamebryoSequenceTrigger const &, hkTrait::TraitBool<0>);
template BGSGamebryoSequenceTrigger const * hkAddByteOffsetConst<BGSGamebryoSequenceTrigger>(BGSGamebryoSequenceTrigger const *, __int64);
template BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSGamebryoSequenceGeneratorHolderSingleton, BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>::~BSTSingletonSDMOpStaticBuffer();
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int>>>::GetAt(BSFixedString const &, int &) const;
template BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, int &) const;
template BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, int>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template int const & BSTScatterTableDefaultKVStorage<BSFixedString, int>::QValue() const;
template int const & BSTScatterTableEntry<BSFixedString, int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void hkArrayBase<BGSGamebryoSequenceTrigger>::_pushBack(hkMemoryAllocator &, BGSGamebryoSequenceTrigger const &);
template int hkArrayBase<BGSGamebryoSequenceTrigger>::getCapacity() const;
template void hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator>::pushBack(BGSGamebryoSequenceTrigger const &);

#ifdef BETAVERSION
template struct EmitConversion<hkEnum<hkbNode::CloneState, signed char>, hkbNode::CloneState>;
#endif
