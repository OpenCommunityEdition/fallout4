#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/geometryutilities/inertia/hkcompressedinertiatensor.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"
#include "havok/source/physics/physics/hknptypes.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkRefCountedProperties;
class hkTransformf;
class hkcdVertex;
class hknpCollisionQueryCollector;
class hknpCompositeShape;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpHeightFieldShape;
class hknpShapeSignals;
struct hkContainerHeapAllocator;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
struct hkInternalClassMember;
struct hkMassProperties;
struct hkResult;
struct hknpAabbQuery;
struct hknpCdBody;
struct hknpCollisionQueryContext;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
template <class T, class U> class hkArray;
namespace hkcdGsk { struct Cache; }

class hknpShape : public hkReferencedObject {
public:
    enum FlagsEnum {
        IS_CONVEX_SHAPE = 1,
        IS_CONVEX_POLYTOPE_SHAPE,
        IS_COMPOSITE_SHAPE = 4,
        IS_HEIGHT_FIELD_SHAPE = 8,
        USE_SINGLE_POINT_MANIFOLD = 16,
        IS_INTERIOR_TRIANGLE = 32,
        SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 64,
        USE_NORMAL_TO_FIND_SUPPORT_PLANE = 128,
        USE_SMALL_FACE_INDICES = 256,
        NO_GET_SHAPE_KEYS_ON_SPU = 512,
        SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
        IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
        IS_QUAD_SHAPE = 0x1000,
    };
    enum ScaleMode {
        SCALE_SURFACE,
        SCALE_VERTICES,
    };
    enum ConvexRadiusDisplayMode {
        CONVEX_RADIUS_DISPLAY_NONE,
        CONVEX_RADIUS_DISPLAY_PLANAR,
        CONVEX_RADIUS_DISPLAY_ROUNDED,
    };
    struct SdfQuery {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const hkVector4f * m_sphereCenters;  // 0x0
        int m_numSpheres;  // 0x8
        float m_spheresRadius;  // 0xc
        float m_maxDistance;  // 0x10
        int m_levelOfDetail;  // 0x14
    };
    struct SdfContactPoint {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkVector4f m_position;  // 0x0
        hkVector4f m_normal;  // 0x10
        float m_distance;  // 0x20
        unsigned short m_vertexId;  // 0x24
        unsigned int m_queryShapeKey;  // 0x28
        unsigned int m_shapeKey;  // 0x2c
        unsigned short m_shapeTag;  // 0x30
    };
    struct MassConfig {
        enum Quality {
            QUALITY_LOW,
            QUALITY_MEDIUM,
            QUALITY_HIGH,
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static hknpShape::MassConfig fromDensity(float, float, hknpShape::MassConfig::Quality);
        static hknpShape::MassConfig fromMass(float, float, hknpShape::MassConfig::Quality);
    protected:
        MassConfig(float, float, hknpShape::MassConfig::Quality);
    public:
        MassConfig();
        float calcMassFromVolume(float) const;
        float getMassOrNegativeDensity() const;
        hknpShape::MassConfig::Quality m_quality;  // 0x0
        float m_inertiaFactor;  // 0x4
    protected:
        float m_massOrNegativeDensity;  // 0x8
    };
    struct BuildSurfaceGeometryConfig {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        BuildSurfaceGeometryConfig(hknpShape::ConvexRadiusDisplayMode);
        BuildSurfaceGeometryConfig();
        hknpShape::ConvexRadiusDisplayMode m_radiusMode;  // 0x0
        hkBool m_storeShapeKeyInTriangleMaterial;  // 0x4
        hknpShapeKeyMask * m_shapeKeyMask;  // 0x8
        int m_levelOfDetail;  // 0x10
    };
    struct GetShapeKeysConfig {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        GetShapeKeysConfig(int);
        GetShapeKeysConfig();
        void reset();
        hknpShapeKeyPath m_parentShapeKeyPath;  // 0x0
        const hknpShapeKeyMask * m_mask;  // 0x8
        int m_levelOfDetail;  // 0x10
    };
    typedef hkFlags<hknpShape::FlagsEnum, unsigned short> Flags;
    typedef hkcdVertex FaceVerticesBuffer[0];
    typedef hkBlockStream<hknpShape::SdfContactPoint>::Writer SdfContactPointWriter;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    virtual hknpShapeSignals * getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex * getSupportVertices(hkcdVertex *, int) const;
    virtual void getSupportingVertex(const hkVector4f &, hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(const unsigned char *, int, hkcdVertex *) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f &, int &) const;
    virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *) const;
    virtual int getSupportingFace(const hkVector4f &, const hkVector4f &, const hkcdGsk::Cache *, bool, unsigned int, hkVector4f &, int &) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const hknpShape::SdfQuery &, hknpShape::SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(const hknpCdBody &, float, int, hkBlockStream<hknpShape::SdfContactPoint>::Writer &) const;
    virtual hknpShapeKeyMask * createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, const hknpShape::GetShapeKeysConfig &) const;
    virtual int getLeafShapes(const unsigned int *, int, hknpShapeCollector *) const;
    virtual void castRayImpl(hknpCollisionQueryContext *, const hknpRayCastQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual void queryPointImpl(hknpCollisionQueryContext *, const hknpPointQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hkArray<unsigned int, hkContainerHeapAllocator> *, hkAabb *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *, hkAabb *) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo &, const hknpCdBody &, int) const;
    virtual void buildMassProperties(const hknpShape::MassConfig &, hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &, hkGeometry *) const;
    virtual void checkConsistency() const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpShape(hkFinishLoadedObjectFlag dispatchType);
    hknpShape(hknpCollisionDispatchType::Enum dispatchType);
    virtual ~hknpShape();
    void setProperty(unsigned short propertyKey, hkReferencedObject * propertyObject);
    hkReferencedObject * getProperty(unsigned short) const;
    void setMassProperties(const hkDiagonalizedMassProperties &);
    void setMassProperties(const hknpShape::MassConfig &);
    hkResult getMassProperties(hkMassProperties &) const;
    hkResult getMassProperties(hkDiagonalizedMassProperties &) const;
    bool isMutable() const;
    hkFlags<hknpShape::FlagsEnum, unsigned short> getFlags() const;
    void setFlags(hkFlags<hknpShape::FlagsEnum, unsigned short> flags);
    unsigned char getNumShapeKeyBits() const;
    const hknpConvexShape * asConvexShape() const;
    const hknpConvexPolytopeShape * asConvexPolytopeShape() const;
    const hknpCompositeShape * asCompositeShape() const;
    const hknpHeightFieldShape * asHeightFieldShape() const;
protected:
    void init(hknpCollisionDispatchType::Enum dispatchType);
public:
    static const hkInternalClassMember Members[0];
protected:
    hkFlags<hknpShape::FlagsEnum, unsigned short> m_flags;  // 0x10
    unsigned char m_numShapeKeyBits;  // 0x12
public:
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;  // 0x13
    float m_convexRadius;  // 0x14
    unsigned __int64 m_userData;  // 0x18
protected:
    hkRefCountedProperties * m_properties;  // 0x20
};

struct hknpShapeMassProperties : public hkReferencedObject {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpShapeMassProperties(hkFinishLoadedObjectFlag);
    hknpShapeMassProperties();
    virtual ~hknpShapeMassProperties();
    static const hkInternalClassMember Members[0];
    hkCompressedMassProperties m_compressedMassProperties;  // 0x10
};
