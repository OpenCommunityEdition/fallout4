// The inline functions and templates of headers that the original's compiler wrote out for bhkPoseArray.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#endif

#ifdef BETAVERSION
template BSTArray<hkQsTransformf, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<hkQsTransformf, BSTArrayHeapAllocator>::~BSTArray();
template hkQsTransformf & BSTArray<hkQsTransformf, BSTArrayHeapAllocator>::operator[](unsigned int);
template hkQsTransformf const & BSTArray<hkQsTransformf, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template void BSTArray<hkQsTransformf, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hkQsTransformf, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<hkQsTransformf, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<hkQsTransformf, BSTArrayHeapAllocator>::SetSize(unsigned int);
#endif
