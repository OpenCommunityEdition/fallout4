// The inline functions and templates of headers that the original's compiler wrote out for ConeProjectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProjectile;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/tesforms/objects/bgsprojectile.h"

template unsigned int Find<hknpBodyId, ArrayEqualFunctor<hknpBodyId, hknpBodyId>, BSTArrayHeapAllocator, hknpBodyId>(BSTArray<hknpBodyId, BSTArrayHeapAllocator> const &, hknpBodyId const &, unsigned int, ArrayEqualFunctor<hknpBodyId, hknpBodyId> const &);
template unsigned int Find<hknpBodyId, BSTArrayHeapAllocator, hknpBodyId>(BSTArray<hknpBodyId, BSTArrayHeapAllocator> const &, hknpBodyId const &, unsigned int);
template unsigned int BSTArray<hknpBodyId, BSTArrayHeapAllocator>::Add(hknpBodyId &&);
