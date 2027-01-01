#pragma once
#include "havok/common/base/container/relarray/hkrelarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
class hkcdVertex;
class hknpConvexPolytopeShape;
struct hkInternalClassMember;
struct hkStridedVertices;
namespace hkTrait { template <bool B> struct TraitBool; }
namespace hkcdGsk { struct Cache; }

class hknpConvexPolytopeShape : public hknpConvexShape {
public:
    struct Face {
        char operator==(const hkTrait::TraitBool<1> &) const;
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        unsigned short m_firstIndex;
        unsigned char m_numIndices;
        unsigned char m_minHalfAngle;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpConvexPolytopeShape);
    static const hkClass &staticClass();
private:
    hknpConvexPolytopeShape(const hknpConvexPolytopeShape &);
protected:
    hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, float radius, int sizeOfBaseClass);
public:
    hknpConvexPolytopeShape(hkFinishLoadedObjectFlag);
    const hkRelArray<Face> &getFaces() const { return m_faces; }
    hkRelArray<Face> &accessFaces() { return m_faces; }
    const hkRelArray<unsigned char> &getFaceVertexIndices() const { return m_indices; }
    hkRelArray<unsigned char> &accessFaceVertexIndices() { return m_indices; }
    const hkVector4f *getPlanes() const { return m_planes.begin(); }
    int getNumPlanes() const { return m_faces.getSize(); }
    hkRelArray<hkVector4f> &accessPlanes() { return m_planes; }
    virtual hknpShapeType::Enum getType() const { return hknpShapeType::CONVEX_POLYTOPE; }
    virtual int calcSize() const;
    virtual int getNumberOfFaces() const { return m_faces.getSize(); }
    virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *) const;
    virtual void getFaceInfo(int faceId, hkVector4f &planeOut, int &minAngleOut) const;
    virtual int getSupportingFace(const hkVector4f &, const hkVector4f &, const hkcdGsk::Cache *, bool, unsigned int, hkVector4f &, int &) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const hknpShape::SdfQuery &, hknpShape::SdfContactPoint *) const;
    virtual void checkConsistency() const;
    static int calcConvexPolytopeShapeSize(int, int, int, int);
protected:
    void init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass);
    static void *allocateConvexPolytopeShape(int, int, int, int, int &);
private:
    void operator=(const hknpConvexPolytopeShape &);
    static hknpConvexPolytopeShape *createFromVerticesInternal(const hkStridedVertices &, float, const hknpConvexShape::BuildConfig &);
public:
    static const hkInternalClassMember Members[];
protected:
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<unsigned char> m_indices;
};
