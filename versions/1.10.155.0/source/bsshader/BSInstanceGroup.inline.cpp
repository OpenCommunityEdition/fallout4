// The inline functions and templates of headers that the original's compiler wrote out for BSInstanceGroup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSInstanceGroup;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsinstancegroup.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"

template unsigned int Find<BSGeometry *, ArrayEqualFunctor<BSGeometry *, BSGeometry *>, BSTArrayHeapAllocator, BSGeometry *>(BSTArray<BSGeometry *, BSTArrayHeapAllocator> const &, BSGeometry *const &, unsigned int, ArrayEqualFunctor<BSGeometry *, BSGeometry *> const &);
template unsigned int Find<BSGeometry *, BSTArrayHeapAllocator, BSGeometry *>(BSTArray<BSGeometry *, BSTArrayHeapAllocator> const &, BSGeometry *const &);
template BSGeometry *& BSTArray<BSGeometry *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSGeometry *const & BSTArray<BSGeometry *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSGeometry *, BSGeometry *>::operator()(BSGeometry *const &, BSGeometry *const &) const;
template void BSTArray<BSGeometry *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSGeometry *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
