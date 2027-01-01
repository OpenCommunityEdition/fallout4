// The inline functions and templates of headers that the original's compiler wrote out for BSBezierCurve.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "bscore/bstarray.h"
#include "bsmain/bsbeziercurve.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::BSTArray();
template BSBezierCurve::Sample & BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSBezierCurve::Sample const & BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template struct Emit<void (BSBezierCurve::Sample::*)(float), &BSBezierCurve::Sample::SetApproximateDistance>;
template struct Emit<void (BSBezierCurve::Sample::*)(const NiPoint3 &), &BSBezierCurve::Sample::SetPosition>;
template bool BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::SetSize(unsigned int);

#ifdef BETAVERSION
template bool BSTArray<NiPoint3, BSScrapArrayAllocator>::CopyTo<NiPoint3, BSTArrayHeapAllocator>(BSTArray<NiPoint3, BSTArrayHeapAllocator> &) const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSBezierCurve::Sample(); }
#pragma inline_depth()
