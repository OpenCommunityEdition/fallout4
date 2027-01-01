// The inline functions and templates of headers that the original's compiler wrote out for hknpDefaultExternMeshShapeGeometry.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkGeometry>::hkRefPtr<hkGeometry>();
template void hkRefPtr<hkGeometry>::setAndDontIncrementRefCount(hkGeometry *);

#ifdef BETAVERSION
template hkRefPtr<hkGeometry>::~hkRefPtr<hkGeometry>();
template hkGeometry * hkRefPtr<hkGeometry>::operator->() const;
#endif
