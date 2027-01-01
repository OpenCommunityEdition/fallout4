#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkInternalClassMember;

class __declspec(align(16)) hknpDefaultExternMeshShapeGeometry : public hknpExternMeshShapeGeometry {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpDefaultExternMeshShapeGeometry);
    static const hkClass &staticClass();
    hknpDefaultExternMeshShapeGeometry(hkFinishLoadedObjectFlag flag) : hknpExternMeshShapeGeometry(flag), m_geometry(flag) {}
    hknpDefaultExternMeshShapeGeometry(const hknpExternMeshShapeGeometry *);
    hknpDefaultExternMeshShapeGeometry(hkGeometry *);
    virtual int getNumTriangles() const;
    virtual void getTriangleVertices(int, hkVector4f *) const;
    virtual unsigned short getTriangleShapeTag(int) const;
    static const hkInternalClassMember Members[];
    hkRefPtr<hkGeometry> m_geometry;
};
