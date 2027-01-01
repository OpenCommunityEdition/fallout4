// The inline functions and templates of headers that the original's compiler wrote out for hkcdGskImpl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/types/hkcdwingededge.h"
#include "havok/geometry/internal/algorithms/gsk/hkcdgskimpl.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkPadSpu<hkcdWingedEdge::Edge *>::hkPadSpu();
template hkPadSpu<hkcdGskBase::ShapeInterface const *>::hkPadSpu();
template hkPadSpu<void const *>::hkPadSpu();
template void hkPadSpu<hkcdWingedEdge::Edge *>::operator=(hkcdWingedEdge::Edge *);
template void hkPadSpu<hkcdGskBase::ShapeInterface const *>::operator=(hkcdGskBase::ShapeInterface const *);
template void hkPadSpu<void const *>::operator=(void const *);
template int & hkPadSpu<int>::ref() const;
