// The inline functions and templates of headers that the original's compiler wrote out for BSBezierCurve.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bsmain/bsbeziercurve.h"
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#endif

template BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>();
template BSBezierCurve::Sample & BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSBezierCurve::Sample const & BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::AddUninitialized();
template bool BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::SetSize(unsigned int);

#ifdef BETAVERSION
template bool BSTArray<NiPoint3, BSScrapArrayAllocator>::CopyTo<NiPoint3, BSTArrayHeapAllocator>(BSTArray<NiPoint3, BSTArrayHeapAllocator> &) const;
#endif
