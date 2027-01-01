// The inline functions and templates of headers that the original's compiler wrote out for BSFurnitureMarker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFurnitureMarker;
class __declspec(dllexport) BSFurnitureMarkerNode;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsfurnituremarker.h"

template void AllocateSufficient<BSFurnitureMarker, BSTArrayHeapAllocator>(BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator> &, unsigned int);
template void BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::ConstructItems<BSFurnitureMarker const &>(unsigned int, unsigned int, BSFurnitureMarker const &);
template BSFurnitureMarker const & BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::Add(BSFurnitureMarker const &);
template unsigned int BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::SetAt(unsigned int, BSFurnitureMarker const &);
