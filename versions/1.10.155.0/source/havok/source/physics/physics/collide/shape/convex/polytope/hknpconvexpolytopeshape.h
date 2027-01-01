#pragma once
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
class hkcdVertex;
class hknpConvexPolytopeShape;
struct hkInternalClassMember;
struct hkStridedVertices;
namespace hkTrait { template <int T> struct TraitBool; }
namespace hkcdGsk { struct Cache; }

class hknpConvexPolytopeShape : public hknpConvexShape {
public:
    struct Face {
        char operator==(const hkTrait::TraitBool<1> &) const;
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_firstIndex;  // 0x0
        unsigned char m_numIndices;  // 0x2
        unsigned char m_minHalfAngle;  // 0x3
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
private:
    hknpConvexPolytopeShape(const hknpConvexPolytopeShape &);
protected:
    hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, float radius, int sizeOfBaseClass);
public:
    hknpConvexPolytopeShape(hkFinishLoadedObjectFlag);
    const hkRelArray<hknpConvexPolytopeShape::Face> & getFaces() const;
    hkRelArray<hknpConvexPolytopeShape::Face> & accessFaces();
    const hkRelArray<unsigned char> & getFaceVertexIndices() const;
    hkRelArray<unsigned char> & accessFaceVertexIndices();
    const hkVector4f * getPlanes() const;
    int getNumPlanes() const;
    hkRelArray<hkVector4f> & accessPlanes();
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual int getNumberOfFaces() const;
    virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *) const;
    virtual void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const;
    virtual int getSupportingFace(const hkVector4f &, const hkVector4f &, const hkcdGsk::Cache *, bool, unsigned int, hkVector4f &, int &) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const hknpShape::SdfQuery &, hknpShape::SdfContactPoint *) const;
    virtual void checkConsistency() const;
    static int calcConvexPolytopeShapeSize(int, int, int, int);
protected:
    void init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass);
    static void * allocateConvexPolytopeShape(int, int, int, int, int &);
private:
    void operator=(const hknpConvexPolytopeShape &);
    static hknpConvexPolytopeShape * createFromVerticesInternal(const hkStridedVertices &, float, const hknpConvexShape::BuildConfig &);
public:
    static const hkInternalClassMember Members[0];
protected:
    hkRelArray<hkVector4f> m_planes;  // 0x40
    hkRelArray<hknpConvexPolytopeShape::Face> m_faces;  // 0x44
    hkRelArray<unsigned char> m_indices;  // 0x48
};
