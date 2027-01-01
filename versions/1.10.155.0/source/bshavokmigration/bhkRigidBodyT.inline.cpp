// The inline functions and templates of headers that the original's compiler wrote out for bhkRigidBodyT.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkRigidBodyT;
class __declspec(dllexport) hkVector4f;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "bscore/bstarray.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#ifndef BETAVERSION
template void BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<bhkRefObject> const &>(unsigned int, unsigned int, NiPointer<bhkRefObject> const &);
#endif
#ifndef BETAVERSION
template bool BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::CopyTo<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>(BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator> &) const;
#endif
#ifndef BETAVERSION
template NiPointer<bhkRefObject>::NiPointer(NiPointer<bhkRefObject> const &);
#endif
#ifndef BETAVERSION
template NiPointer<bhkRefObject>::NiPointer();
#endif
#ifndef BETAVERSION
template NiPointer<bhkRefObject> & NiPointer<bhkRefObject>::operator=(NiPointer<bhkRefObject> const &);
#endif
#ifndef BETAVERSION
template NiPointer<bhkRefObject> const & BSTArrayConstIterator<NiPointer<bhkRefObject>>::operator*() const;
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<NiPointer<bhkRefObject>> & BSTArrayConstIterator<NiPointer<bhkRefObject>>::operator++();
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::Add(NiPointer<bhkRefObject> const &);
#endif
#ifndef BETAVERSION
template void BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::QAllocSize() const;
#endif
#ifndef BETAVERSION
template bool BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
#endif
#ifndef BETAVERSION
template bool BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::SetSize(unsigned int);
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<NiPointer<bhkRefObject>> BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::begin() const;
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<NiPointer<bhkRefObject>> BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::end() const;
#endif
#endif
