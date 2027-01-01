// The inline functions and templates of headers that the original's compiler wrote out for MovementError.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) MovementErrorFrame;

#include "bscore/bstarray.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/movementerror.h"

template bool BSPathingStreamRead::Read<BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>>(BSTArray<MovementErrorFrame, BSTArrayHeapAllocator> &);
template bool BSPathingStreamWrite::Write<BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>>(BSTArray<MovementErrorFrame, BSTArrayHeapAllocator> const &);
template MovementErrorFrame && std::move<MovementErrorFrame &>(MovementErrorFrame &);
template BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::~BSTArray();
template MovementErrorFrame & BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::operator[](unsigned int);
template MovementErrorFrame const & BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::Add(MovementErrorFrame const &);
template unsigned int BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSPathingStream::Trait<MovementErrorFrame>::Read(BSPathingStreamRead &, MovementErrorFrame &);
template bool BSPathingStream::Trait<BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>>::Read(BSPathingStreamRead &, BSTArray<MovementErrorFrame, BSTArrayHeapAllocator> &);
template bool BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSPathingStream::Trait<MovementErrorFrame>::Write(BSPathingStreamWrite &, MovementErrorFrame const &);
template bool BSPathingStream::Trait<BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>>::Write(BSPathingStreamWrite &, BSTArray<MovementErrorFrame, BSTArrayHeapAllocator> const &);

#ifdef BETAVERSION
template unsigned int BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::Add(MovementErrorFrame &&);
template void BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::RemoveLast();
#endif
