// The inline functions and templates of headers that the original's compiler wrote out for BSBezierCurve.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bsmain/bsbeziercurve.h"

template BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>();
template BSBezierCurve::Sample & BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSBezierCurve::Sample const & BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::AddUninitialized();
template bool BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::SetSize(unsigned int);
