// The inline functions and templates of headers that the original's compiler wrote out for ContainerMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectCONT;

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "shared/tesforms/objects/tesobjectcont.h"

template unsigned int const & BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int) const;
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::Insert(unsigned int, unsigned int const &);
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::InsertUninitialized(unsigned int);
