// The inline functions and templates of headers that the original's compiler wrote out for hknpNarrowPhaseTask.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkPadSpu<hknpSolverData *>::operator=(hknpSolverData *);
template hknpSolverData * hkPadSpu<hknpSolverData *>::operator->() const;
template hkBlockStreamBase::Range * hkArrayBase<hkBlockStreamBase::Range>::begin();
template unsigned int & hkPadSpu<unsigned int>::ref() const;
