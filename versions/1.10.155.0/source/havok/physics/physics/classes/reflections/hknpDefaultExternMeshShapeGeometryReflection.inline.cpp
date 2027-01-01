// The inline functions and templates of headers that the original's compiler wrote out for hknpDefaultExternMeshShapeGeometryReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpDefaultExternMeshShapeGeometry;
class __declspec(dllexport) hknpExternMeshShapeGeometry;

#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpdefaultexternmeshshapegeometry.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"

template hkRefPtr<hkGeometry>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkGeometry>::~hkRefPtr();
template hkGeometry * hkRefPtr<hkGeometry>::operator->() const;
