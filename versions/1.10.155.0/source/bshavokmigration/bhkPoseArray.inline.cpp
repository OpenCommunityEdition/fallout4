// The inline functions and templates of headers that the original's compiler wrote out for bhkPoseArray.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkPoseArray;
#endif

#ifdef BETAVERSION
#include <new>
#include "bscore/bstarray.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template BSTArray<hkQsTransformf, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<hkQsTransformf, BSTArrayHeapAllocator>::~BSTArray();
template hkQsTransformf & BSTArray<hkQsTransformf, BSTArrayHeapAllocator>::operator[](unsigned int);
template hkQsTransformf const & BSTArray<hkQsTransformf, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template void BSTArray<hkQsTransformf, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hkQsTransformf, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<hkQsTransformf, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#ifndef BETAVERSION
template struct Emit<const BSTArray<hkQsTransformf, BSTArrayHeapAllocator> & (bhkPoseArray::bhkPose::*)() const, &bhkPoseArray::bhkPose::QBoneTransfA>;
#endif
template bool BSTArray<hkQsTransformf, BSTArrayHeapAllocator>::SetSize(unsigned int);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(void *p) { ::new (p) bhkPoseArray::bhkPose(); }
#endif
#pragma inline_depth()
