// The inline functions and templates of headers that the original's compiler wrote out for bhkRagdollTemplate.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#endif

#ifdef BETAVERSION
template BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::~BSTArray();
template hkpConstraintData::ConstraintType & BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::Add(hkpConstraintData::ConstraintType const &);
template unsigned int BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<hkpConstraintData::ConstraintType, BSTArrayHeapAllocator>::SetSize(unsigned int);
#endif
