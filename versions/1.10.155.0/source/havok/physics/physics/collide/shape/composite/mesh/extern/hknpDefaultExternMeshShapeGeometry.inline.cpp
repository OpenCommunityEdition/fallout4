// The inline functions and templates of headers that the original's compiler wrote out for hknpDefaultExternMeshShapeGeometry.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hknpExternMeshShapeGeometry;
class __declspec(dllexport) hknpDefaultExternMeshShapeGeometry;
#endif

#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"
#include "havok/source/common/base/types/hkrefptr.h"
#ifdef BETAVERSION
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpdefaultexternmeshshapegeometry.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"
#endif

template hkRefPtr<hkGeometry>::hkRefPtr();
template void hkRefPtr<hkGeometry>::setAndDontIncrementRefCount(hkGeometry *);

#ifdef BETAVERSION
template hkRefPtr<hkGeometry>::~hkRefPtr();
template hkGeometry * hkRefPtr<hkGeometry>::operator->() const;
#endif
