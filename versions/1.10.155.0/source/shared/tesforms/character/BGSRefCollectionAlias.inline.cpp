// The inline functions and templates of headers that the original's compiler wrote out for BGSRefCollectionAlias.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSBaseAlias;
class __declspec(dllexport) BGSRefAlias;
class __declspec(dllexport) BGSRefCollectionAlias;

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsrefcollectionalias.h"

template BGSBaseAlias *const & BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template void const * BSTSmallArrayHeapAllocator<4>::QBuffer() const;
