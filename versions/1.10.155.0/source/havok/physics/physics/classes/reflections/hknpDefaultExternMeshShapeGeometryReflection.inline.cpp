// The inline functions and templates of headers that the original's compiler wrote out for hknpDefaultExternMeshShapeGeometryReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkGeometry>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkGeometry>::~hkRefPtr<hkGeometry>();
template hkGeometry * hkRefPtr<hkGeometry>::operator->() const;
