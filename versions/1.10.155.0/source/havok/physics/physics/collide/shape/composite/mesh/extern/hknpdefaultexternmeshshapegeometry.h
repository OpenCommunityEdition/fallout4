#pragma once
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkGeometry;
struct hkInternalClassMember;

class hknpDefaultExternMeshShapeGeometry : public hknpExternMeshShapeGeometry {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpDefaultExternMeshShapeGeometry(hkFinishLoadedObjectFlag);
    hknpDefaultExternMeshShapeGeometry(const hknpExternMeshShapeGeometry *);
    hknpDefaultExternMeshShapeGeometry(hkGeometry *);
    virtual int getNumTriangles() const;
    virtual void getTriangleVertices(int, hkVector4f *) const;
    virtual unsigned short getTriangleShapeTag(int) const;
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkGeometry> m_geometry;  // 0x10
};
