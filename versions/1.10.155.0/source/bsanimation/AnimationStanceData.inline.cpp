// The inline functions and templates of headers that the original's compiler wrote out for AnimationStanceData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/animationstancedata.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoad<char>(NiBinaryStream &, char *, unsigned int);
template void NiBinaryStreamLoad<AnimationBoneTransform>(NiBinaryStream &, AnimationBoneTransform *, unsigned int);
template void NiBinaryStreamLoad<NiPoint3>(NiBinaryStream &, NiPoint3 *, unsigned int);
template void NiStreamLoadBinary<char>(NiBinaryStream &, char &);
template void NiStreamLoadBinary<AnimationBoneTransform>(NiBinaryStream &, AnimationBoneTransform &);
template void NiStreamLoadBinary<NiPoint3>(NiBinaryStream &, NiPoint3 &);
template AnimationStanceFireLocationData<AnimationBoneTransform>::AnimationStanceFireLocationData(AnimationStanceFireLocationData<AnimationBoneTransform> const &);
template AnimationStanceFireLocationData<NiPoint3>::AnimationStanceFireLocationData(AnimationStanceFireLocationData<NiPoint3> const &);
template AnimationStanceNodeLocationData<AnimationBoneTransform>::AnimationStanceNodeLocationData(AnimationStanceNodeLocationData<AnimationBoneTransform> const &);
template AnimationStanceNodeLocationData<NiPoint3>::AnimationStanceNodeLocationData(AnimationStanceNodeLocationData<NiPoint3> const &);
template AutoRegisterCreator<AnimationStanceData<AnimationBoneTransform>, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<AnimationStanceData<NiPoint3>, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>, IAnimationStanceData>, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3>, IAnimationStanceData>, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4>>::AutoRegisterFactory(BSFixedString const &);
template BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>>::BSTArrayConstIterator(BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>> const *);
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>::BSTArrayConstIterator(BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>> const *);
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>>::BSTArrayIterator(BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>> *);
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>::BSTArrayIterator(BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>> *);
template BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>, IAnimationStanceData>::BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>, IAnimationStanceData>();
template BSTDerivedCreator<AnimationStanceData<NiPoint3>, IAnimationStanceData>::BSTDerivedCreator<AnimationStanceData<NiPoint3>, IAnimationStanceData>();
template BSTPoint2<char, BSTPointDefaultOps<char>>::BSTPoint2(BSTPoint2<char, BSTPointDefaultOps<char>> const &);
template BSTPoint2<char, BSTPointDefaultOps<char>>::BSTPoint2<char, BSTPointDefaultOps<char>>();
template BSTPoint2Base<char>::BSTPoint2Base(BSTPoint2Base<char> const &);
template BSTPoint2Base<char>::BSTPoint2Base<char>();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IAnimationStanceData> const *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, IBSTCreator<IAnimationStanceData> const *const &);
template BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>::BSTTuple(unsigned int const &, AnimationStanceFireLocationData<AnimationBoneTransform> const &);
template BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>::BSTTuple(unsigned int const &, AnimationStanceFireLocationData<NiPoint3> const &);
template BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>::BSTTuple(unsigned int const &, AnimationStanceNodeLocationData<AnimationBoneTransform> const &);
template BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>::BSTTuple(unsigned int const &, AnimationStanceNodeLocationData<NiPoint3> const &);
template TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>::FirstObjectComparisonFunctor<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>();
template IBSTCreator<IAnimationStanceData>::IBSTCreator<IAnimationStanceData>();
template AutoRegisterCreator<AnimationStanceData<AnimationBoneTransform>, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4>>::~AutoRegisterCreator<AnimationStanceData<AnimationBoneTransform>, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4>>();
template AutoRegisterCreator<AnimationStanceData<NiPoint3>, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4>>::~AutoRegisterCreator<AnimationStanceData<NiPoint3>, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4>>();
template AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>, IAnimationStanceData>, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4>>::~AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>, IAnimationStanceData>, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4>>();
template AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3>, IAnimationStanceData>, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4>>::~AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3>, IAnimationStanceData>, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4>>();
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>>::~BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>>();
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>::~BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>();
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>>::~BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>>();
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>::~BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>();
template BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>, IAnimationStanceData>::~BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>, IAnimationStanceData>();
template BSTDerivedCreator<AnimationStanceData<NiPoint3>, IAnimationStanceData>::~BSTDerivedCreator<AnimationStanceData<NiPoint3>, IAnimationStanceData>();
template IBSTCreator<IAnimationStanceData>::~IBSTCreator<IAnimationStanceData>();
template BSTPoint2Base<char> & BSTPoint2Base<char>::operator=(BSTPoint2Base<char> const &);
template bool BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>>::operator!=(BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>::operator!=(BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>> const &) const;
template BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>> & BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>> const & BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>> & BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>> & BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>> & BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>>::operator*() const;
template BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>> & BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>::operator*() const;
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>> & BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>>::operator++();
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>> & BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>::operator++();
template bool TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>::operator()(BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>> const &, unsigned int const &) const;
template unsigned int BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage>, 8>::Allocate(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage> *, BSFixedString const &, IBSTCreator<IAnimationStanceData> const *const &);
template void BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>, IAnimationStanceData>::Destroy(IAnimationStanceData const *) const;
template void BSTDerivedCreator<AnimationStanceData<NiPoint3>, IAnimationStanceData>::Destroy(IAnimationStanceData const *) const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage> *);
template AnimationBoneTransform const & AnimationStanceFireLocationData<AnimationBoneTransform>::QFireLocation(BSTPoint2<char, BSTPointDefaultOps<char>> const &) const;
template AnimationBoneTransform const & AnimationStanceFireLocationData<AnimationBoneTransform>::QFireLocation() const;
template BSTPoint2<char, BSTPointDefaultOps<char>> const & AnimationStanceFireLocationData<AnimationBoneTransform>::QGridExtents() const;
template unsigned int AnimationStanceFireLocationData<AnimationBoneTransform>::QGridOffset(BSTPoint2<char, BSTPointDefaultOps<char>> const &) const;
template BSTPoint2<float, BSTPointDefaultOps<float>> const & AnimationStanceFireLocationData<AnimationBoneTransform>::QGridSize() const;
template BSTPoint2<float, BSTPointDefaultOps<float>> const & AnimationStanceFireLocationData<AnimationBoneTransform>::QGridStart() const;
template bool AnimationStanceFireLocationData<AnimationBoneTransform>::QHasGrid() const;
template AnimationBoneTransform const & AnimationStanceNodeLocationData<AnimationBoneTransform>::QStanceLocation(unsigned int) const;
template bool BSTFactoryManager<BSFixedString, IBSTCreator<IAnimationStanceData>, 4, BSTSingletonImplicit>::RegisterFactory(BSFixedString const &, IBSTCreator<IAnimationStanceData> const *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IAnimationStanceData> const *>>>::SetAt(BSFixedString const &, IBSTCreator<IAnimationStanceData> const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, IBSTCreator<IAnimationStanceData> const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IAnimationStanceData> const *, 4, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IAnimationStanceData> const *>::SetValue(IBSTCreator<IAnimationStanceData> const *const &);
template void BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData> const *, BSTScatterTableDefaultKVStorage>::SetValue(IBSTCreator<IAnimationStanceData> const *const &);
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>> BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>> BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>> BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>> BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template void NiBinaryStreamSave<AnimationBoneTransform>(NiBinaryStream &, AnimationBoneTransform const *, unsigned int);
template void NiBinaryStreamSave<NiPoint3>(NiBinaryStream &, NiPoint3 const *, unsigned int);
template void NiStreamSaveBinary<char const>(NiBinaryStream &, char const &);
template void NiStreamSaveBinary<AnimationBoneTransform const>(NiBinaryStream &, AnimationBoneTransform const &);
template void NiStreamSaveBinary<NiPoint3 const>(NiBinaryStream &, NiPoint3 const &);
template void NiStreamSaveBinary<AnimationBoneTransform>(NiBinaryStream &, AnimationBoneTransform &);
template void NiStreamSaveBinary<NiPoint3>(NiBinaryStream &, NiPoint3 &);
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>>::BSTArrayConstIterator(BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>> const *);
template TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>::FirstObjectComparisonFunctor<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>();
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>>::~BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>>();
template bool BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>>::operator!=(BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>> const &) const;
template BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>> const & BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>> const & BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>>::operator*() const;
template BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>> const & BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>::operator*() const;
template BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>> const & BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>>::operator*() const;
template BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>> const & BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>>::operator*() const;
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>> & BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>>::operator++();
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>> & BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>>::operator++();
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>> & BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>>::operator++();
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>> & BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>>::operator++();
template bool TupleUtils::FirstObjectComparisonFunctor<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>::operator()(BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>> const &, unsigned int const &) const;
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>> BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>> BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>> BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>> BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>> BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>> BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>> BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>> BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>::end() const;
#endif
