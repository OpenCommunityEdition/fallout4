// The inline functions and templates of headers that the original's compiler wrote out for PipboyRadioData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"

template void BSTScatterTableBase<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (float const &, float const &)>(void (&)(float const &, float const &), bool);
template BSTScatterTable<float, float, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<float>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTSet<float, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<float, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy> const *);
#endif
template BSTScatterTable<float, float, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<float>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTSetBase<BSTSetTraits<float, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<float, float>::~BSTSetKeyValuePolicy();
template BSTScatterTableBase<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template bool BSTScatterTableBase<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template BSTScatterTableBase<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy> *);
template BSTScatterTableBase<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy> const *);
template void BSTScatterTableKernel<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(float const &, float const &);
template float const & BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>::QKey() const;
template float const & BSTSetKeyValuePolicy<float, float>::QKey() const;
template BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template float const & BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>::QValue() const;
template float const & BSTSetKeyValuePolicy<float, float>::QValue() const;

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<float, float, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<float, float, ::BSTSetKeyValuePolicy> const *, unsigned int);
#endif
