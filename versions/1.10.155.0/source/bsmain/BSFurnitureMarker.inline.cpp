// The inline functions and templates of headers that the original's compiler wrote out for BSFurnitureMarker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFurnitureMarkerNode;

#include "bscore/bstarray.h"
#include "bsmain/bsfurnituremarker.h"

template BSFurnitureMarker const & BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
