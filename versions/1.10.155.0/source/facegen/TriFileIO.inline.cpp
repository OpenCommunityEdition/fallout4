// The inline functions and templates of headers that the original's compiler wrote out for TriFileIO.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) FffTriHeaderS;
struct __declspec(dllexport) FffTriMorphS;

#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "facegen/trifileio.hpp"
#include "facegen/trifileio.local.h"
#include "facegen/vect3.hpp"

template BSScrapArray<char>::BSScrapArray(unsigned int, unsigned int);
template BSScrapArray<ShortVert>::BSScrapArray(unsigned int, unsigned int);
template BSScrapArray<FR2Vect3TC<float>>::BSScrapArray();
template BSTArray<char, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<short, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<ShortVert, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<FR2Vect3TC<float>, BSScrapArrayAllocator>::BSTArray();
template FR2Vect3TC<int>::FR2Vect3TC();
template FR2Vect3TC<float>::FR2Vect3TC();
template BSTArray<ShortVert, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<FR2Vect3TC<float>, BSScrapArrayAllocator>::~BSTArray();
template FffTriDiffMorphS const & BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template FffTriStatMorphS const & BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template ShortVert & BSTArray<ShortVert, BSScrapArrayAllocator>::operator[](unsigned int);
template ShortVert const & BSTArray<ShortVert, BSScrapArrayAllocator>::operator[](unsigned int) const;
template FR2Vect3TC<float> & BSTArray<FR2Vect3TC<float>, BSScrapArrayAllocator>::operator[](unsigned int);
template void BSTArray<ShortVert, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<FR2Vect3TC<float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<char, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<short, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<ShortVert, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<FR2Vect3TC<float>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<ShortVert, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<FR2Vect3TC<float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<ShortVert, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<char, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTArray<ShortVert, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTArray<short, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<FR2Vect3TC<float>, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>::SetSize(unsigned int);

#ifdef BETAVERSION
template bool BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>::SetSize(unsigned int);
#endif
