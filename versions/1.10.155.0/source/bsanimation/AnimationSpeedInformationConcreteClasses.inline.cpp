// The inline functions and templates of headers that the original's compiler wrote out for AnimationSpeedInformationConcreteClasses.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace AnimationSpeedInformationTypes { struct __declspec(dllexport) AnimationStateAdjustment; }
namespace AnimationSpeedInformationTypes { struct __declspec(dllexport) GraphSpeedInput; }
namespace AnimationSpeedInformationTypes { struct __declspec(dllexport) RequestedSpeed; }

#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/animationspeedinformationconcreteclasses.h"
#include "bsanimation/bsspeedsampledata.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#endif

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount> &);
template unsigned int BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Add<BSFixedString const &, float>(BSFixedString const &, float);
template unsigned int BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::Add<float, AnimationSpeedInformationTypes::RequestedSpeed>(float, AnimationSpeedInformationTypes::RequestedSpeed);
template unsigned int AddUnique<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>(BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator> &, AnimationSpeedInformationTypes::RequestedSpeed const &);
template void BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const &>(unsigned int, unsigned int, BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const &);
template void BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::ConstructItems<AnimationSpeedInformationTypes::RequestedSpeed const &>(unsigned int, unsigned int, AnimationSpeedInformationTypes::RequestedSpeed const &);
template void BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::ConstructItems<float, AnimationSpeedInformationTypes::RequestedSpeed>(unsigned int, unsigned int, float, AnimationSpeedInformationTypes::RequestedSpeed);
template bool BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::CopyTo<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> &) const;
template unsigned int Find<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, bool (BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const &, BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const &), BSTArrayHeapAllocator, BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>>(BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> const &, BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const &, unsigned int, bool (&)(BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const &, BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const &));
template unsigned int Find<AnimationSpeedInformationTypes::RequestedSpeed, ArrayEqualFunctor<AnimationSpeedInformationTypes::RequestedSpeed, AnimationSpeedInformationTypes::RequestedSpeed>, BSScrapArrayAllocator, AnimationSpeedInformationTypes::RequestedSpeed>(BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator> const &, AnimationSpeedInformationTypes::RequestedSpeed const &, unsigned int, ArrayEqualFunctor<AnimationSpeedInformationTypes::RequestedSpeed, AnimationSpeedInformationTypes::RequestedSpeed> const &);
template unsigned int Find<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator, AnimationSpeedInformationTypes::RequestedSpeed>(BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator> const &, AnimationSpeedInformationTypes::RequestedSpeed const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator, BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>>(BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> const &, BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const &, TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed> const &);
template unsigned int FindFirstGreaterEqualSorted<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator, BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>>(BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> const &, BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const &, TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed> const &, bool &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, IBSTCreator<AnimationSpeedContour> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::NoOpPreviousValueFunctor>(BSFixedString const &, IBSTCreator<AnimationSpeedContour> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::NoOpPreviousValueFunctor &);
template unsigned int SortedInsert<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> &, BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const &, TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed> const &);
template AutoRegisterCreator<CollectionAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<IndividualClipAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<SpeedSampledAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<CollectionAnimationSpeedContour, AnimationSpeedContour>, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour>, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour>, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::AutoRegisterFactory(BSFixedString const &);
template BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTTuple<float, float>>::BSTArrayConstIterator(BSTTuple<float, float> const *);
template BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData>::BSTArrayConstIterator(BSSpeedSampleStateData::DirectionSampleData const *);
template BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTDerivedCreator<CollectionAnimationSpeedContour, AnimationSpeedContour>::BSTDerivedCreator();
template BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour>::BSTDerivedCreator();
template BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour>::BSTDerivedCreator();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<AnimationSpeedContour> const *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, IBSTCreator<AnimationSpeedContour> const *const &);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, IBSTCreator<AnimationSpeedContour> const *const &);
template BSTTuple<float, float>::BSTTuple();
template BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>::BSTTuple();
template IBSTCreator<AnimationSpeedContour>::IBSTCreator();
template AutoRegisterCreator<CollectionAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::~AutoRegisterCreator();
template AutoRegisterCreator<IndividualClipAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::~AutoRegisterCreator();
template AutoRegisterCreator<SpeedSampledAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CollectionAnimationSpeedContour, AnimationSpeedContour>, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour>, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour>, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>::~AutoRegisterFactory();
template BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPoint2, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTTuple<float, float>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTDerivedCreator<CollectionAnimationSpeedContour, AnimationSpeedContour>::~BSTDerivedCreator();
template BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour>::~BSTDerivedCreator();
template BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour>::~BSTDerivedCreator();
template IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
template BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> & BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>::operator=(BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::NoOpPreviousValueFunctor::operator=(IBSTCreator<AnimationSpeedContour> const *const &);
template bool BSTArrayConstIterator<BSTTuple<float, float>>::operator!=(BSTArrayConstIterator<BSTTuple<float, float>> const &) const;
template bool BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData>::operator!=(BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template BSTTuple<float, float> & BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> & BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSSpeedSampleStateData::DirectionSampleData const & BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template AnimationSpeedInformationTypes::RequestedSpeed const & BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPoint2 const & BSTArray<NiPoint2, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<float, float> const & BSTArrayConstIterator<BSTTuple<float, float>>::operator*() const;
template BSSpeedSampleStateData::DirectionSampleData const & BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData>::operator*() const;
template BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayConstIterator<BSTTuple<float, float>> & BSTArrayConstIterator<BSTTuple<float, float>>::operator++();
template BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData> & BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData>::operator++();
template BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template bool ArrayEqualFunctor<AnimationSpeedInformationTypes::RequestedSpeed, AnimationSpeedInformationTypes::RequestedSpeed>::operator()(AnimationSpeedInformationTypes::RequestedSpeed const &, AnimationSpeedInformationTypes::RequestedSpeed const &) const;
template unsigned int BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::Add(BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const &);
template unsigned int BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::Add(AnimationSpeedInformationTypes::RequestedSpeed const &);
template unsigned int BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>, 32>::Allocate(unsigned int) const;
template void BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPoint2, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, IBSTCreator<AnimationSpeedContour> const *const &);
template void BSTDerivedCreator<CollectionAnimationSpeedContour, AnimationSpeedContour>::Destroy(AnimationSpeedContour const *) const;
template void BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour>::Destroy(AnimationSpeedContour const *) const;
template void BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour>::Destroy(AnimationSpeedContour const *) const;
template void BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPoint2, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const & BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::GetFirst() const;
template NiPoint2 const & BSTArray<NiPoint2, BSTArrayHeapAllocator>::GetFirst() const;
template BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const & BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::GetLast() const;
template BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::GetLast() const;
template NiPoint2 const & BSTArray<NiPoint2, BSTArrayHeapAllocator>::GetLast() const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::InitializeTable(BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::Insert(unsigned int, BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const &);
template bool BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template unsigned int BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTFactoryManager<BSFixedString, IBSTCreator<AnimationSpeedContour>, 32, ::BSTSingletonImplicit>::RegisterFactory(BSFixedString const &, IBSTCreator<AnimationSpeedContour> const *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::Rehash();
template void BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>::Set(BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> const &);
template bool BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<AnimationSpeedContour> const *>>>::SetAt(BSFixedString const &, IBSTCreator<AnimationSpeedContour> const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::SetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::SetAtImpl(BSFixedString const &, IBSTCreator<AnimationSpeedContour> const *const &);
template bool BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<AnimationSpeedContour> const *>::SetValue(IBSTCreator<AnimationSpeedContour> const *const &);
template void BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour> const *, ::BSTScatterTableDefaultKVStorage>::SetValue(IBSTCreator<AnimationSpeedContour> const *const &);
template BSTArrayConstIterator<BSTTuple<float, float>> BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData> BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<float, float>> BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSSpeedSampleStateData::DirectionSampleData> BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template void BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<float, float> const &>(unsigned int, unsigned int, BSTTuple<float, float> const &);
template bool BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::CopyTo<BSTTuple<float, float>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::CopyTo<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>(BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &) const;
template void NiStreamSaveBinary<float>(NiBinaryStream &, float &);
template BSTTuple<float, float> & BSTTuple<float, float>::operator=(BSTTuple<float, float> const &);
template BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator>::Add(BSTTuple<float, float> const &);
template unsigned int BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::QAllocSize() const;
template void BSTTuple<float, float>::Set(BSTTuple<float, float> const &);
template bool BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<BSTTuple<float, float>> BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<float, float>> BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::end() const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, float a0) { ::new (p) AnimationSpeedInformationTypes::AnimationStateAdjustment::Variable(a0); }
#pragma inline_depth()
