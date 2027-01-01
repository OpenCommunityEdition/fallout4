// The inline functions and templates of headers that the original's compiler wrote out for BSShaderPropertyLightData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bslight.h"

template bool RemoveFirstEqual<BSLight *, ArrayEqualFunctor<BSLight *, BSLight *>, BSTArrayHeapAllocator, BSLight *>(BSTArray<BSLight *, BSTArrayHeapAllocator> &, BSLight *const &, ArrayEqualFunctor<BSLight *, BSLight *> const &);
template bool RemoveFirstEqual<BSLight *, BSTArrayHeapAllocator, BSLight *>(BSTArray<BSLight *, BSTArrayHeapAllocator> &, BSLight *const &);
template BSLight *& BSTArray<BSLight *, BSTArrayHeapAllocator>::operator[](unsigned int);
template bool BSTArray<BSLight *, BSTArrayHeapAllocator>::Insert(unsigned int, BSLight *const &);
template bool BSTArray<BSLight *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);

#ifdef BETAVERSION
template bool IsInArray<BSLight *, ArrayEqualFunctor<BSLight *, BSLight *>, BSTArrayHeapAllocator, BSLight *>(BSTArray<BSLight *, BSTArrayHeapAllocator> const &, BSLight *const &, ArrayEqualFunctor<BSLight *, BSLight *> const &);
template bool IsInArray<BSLight *, BSTArrayHeapAllocator, BSLight *>(BSTArray<BSLight *, BSTArrayHeapAllocator> const &, BSLight *const &);
#endif
