#pragma once
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/inertia/hkcompressedinertiatensor.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"
#include "havok/physics/physics/hknptypes.h"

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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SdfQuery);
        const hkVector4f *m_sphereCenters;
        int m_numSpheres;
        float m_spheresRadius;
        float m_maxDistance;
        int m_levelOfDetail;
    };
    struct SdfContactPoint {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SdfContactPoint);
        hkVector4f m_position;
        hkVector4f m_normal;
        float m_distance;
        unsigned short m_vertexId;
        unsigned int m_queryShapeKey;
        unsigned int m_shapeKey;
        unsigned short m_shapeTag;
    };
    struct MassConfig {
        enum Quality {
            QUALITY_LOW,
            QUALITY_MEDIUM,
            QUALITY_HIGH,
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MassConfig);
        static MassConfig fromDensity(float density, float inertiaFactor = 1.5f, MassConfig::Quality quality = QUALITY_HIGH);
        static MassConfig fromMass(float mass, float inertiaFactor = 1.5f, MassConfig::Quality quality = QUALITY_HIGH);
    protected:
        MassConfig(float massOrNegativeDensity, float inertiaFactor, MassConfig::Quality quality);
    public:
        MassConfig();
        float calcMassFromVolume(float volume) const;
        float getMassOrNegativeDensity() const { return m_massOrNegativeDensity; }
        MassConfig::Quality m_quality;
        float m_inertiaFactor;
    protected:
        float m_massOrNegativeDensity;
    };
    struct BuildSurfaceGeometryConfig {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BuildSurfaceGeometryConfig);
        BuildSurfaceGeometryConfig(ConvexRadiusDisplayMode radiusMode) : m_radiusMode(radiusMode), m_storeShapeKeyInTriangleMaterial(false), m_shapeKeyMask(0), m_levelOfDetail(0) {}
        BuildSurfaceGeometryConfig();
        ConvexRadiusDisplayMode m_radiusMode;
        hkBool m_storeShapeKeyInTriangleMaterial;
        hknpShapeKeyMask *m_shapeKeyMask;
        int m_levelOfDetail;
    };
    struct GetShapeKeysConfig {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetShapeKeysConfig);
        GetShapeKeysConfig(int);
        GetShapeKeysConfig();
        void reset() {
            m_mask = 0;
            m_levelOfDetail = 0;
        }
        hknpShapeKeyPath m_parentShapeKeyPath;
        const hknpShapeKeyMask *m_mask;
        int m_levelOfDetail;
    };
    typedef hkFlags<FlagsEnum, unsigned short> Flags;
    typedef hkcdVertex FaceVerticesBuffer[0];
    typedef hkBlockStream<SdfContactPoint>::Writer SdfContactPointWriter;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    virtual hknpShapeSignals *getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex *getSupportVertices(hkcdVertex *, int) const;
    virtual void getSupportingVertex(const hkVector4f &, hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(const unsigned char *, int, hkcdVertex *) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f &, int &) const;
    virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *) const;
    virtual int getSupportingFace(const hkVector4f &, const hkVector4f &, const hkcdGsk::Cache *, bool, unsigned int, hkVector4f &, int &) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery &, SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(const hknpCdBody &, float, int, hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual hknpShapeKeyMask *createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, const GetShapeKeysConfig &) const;
    virtual int getLeafShapes(const unsigned int *, int, hknpShapeCollector *) const;
    virtual void castRayImpl(hknpCollisionQueryContext *, const hknpRayCastQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual void queryPointImpl(hknpCollisionQueryContext *, const hknpPointQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hkArray<unsigned int, hkContainerHeapAllocator> *, hkAabb *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *, hkAabb *) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo &, const hknpCdBody &, int) const;
    virtual void buildMassProperties(const MassConfig &, hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &, hkGeometry *) const;
    virtual void checkConsistency() const;
    HK_DECLARE_CLASS_ALLOCATOR(hknpShape);
    static const hkClass &staticClass();
    hknpShape(hkFinishLoadedObjectFlag dispatchType);
    hknpShape(hknpCollisionDispatchType::Enum dispatchType);
    virtual ~hknpShape();
    void setProperty(unsigned short propertyKey, hkReferencedObject *propertyObject);
    hkReferencedObject *getProperty(unsigned short propertyKey) const;
    void setMassProperties(const hkDiagonalizedMassProperties &massProperties);
    void setMassProperties(const MassConfig &massConfig);
    hkResult getMassProperties(hkMassProperties &massPropertiesOut) const;
    hkResult getMassProperties(hkDiagonalizedMassProperties &massPropertiesOut) const;
    bool isMutable() const;
    hkFlags<FlagsEnum, unsigned short> getFlags() const { return m_flags; }
    void setFlags(hkFlags<FlagsEnum, unsigned short> flags);
    unsigned char getNumShapeKeyBits() const { return m_numShapeKeyBits; }
    const hknpConvexShape *asConvexShape() const {
        return m_flags.anyIsSet(IS_CONVEX_SHAPE) ? reinterpret_cast<const hknpConvexShape *>(this) : 0;
    }
    const hknpConvexPolytopeShape *asConvexPolytopeShape() const {
        return m_flags.anyIsSet(IS_CONVEX_POLYTOPE_SHAPE) ? reinterpret_cast<const hknpConvexPolytopeShape *>(this) : 0;
    }
    const hknpCompositeShape *asCompositeShape() const {
        return m_flags.anyIsSet(IS_COMPOSITE_SHAPE) ? reinterpret_cast<const hknpCompositeShape *>(this) : 0;
    }
    const hknpHeightFieldShape *asHeightFieldShape() const {
        return m_flags.anyIsSet(IS_HEIGHT_FIELD_SHAPE) ? reinterpret_cast<const hknpHeightFieldShape *>(this) : 0;
    }
protected:
    void init(hknpCollisionDispatchType::Enum dispatchType);
public:
    static const hkInternalClassMember Members[];
protected:
    __declspec(align(16)) hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
public:
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
protected:
    hkRefCountedProperties *m_properties;
};

struct hknpShapeMassProperties : public hkReferencedObject {
    HK_DECLARE_CLASS_ALLOCATOR(hknpShapeMassProperties);
    static const hkClass &staticClass();
    hknpShapeMassProperties(hkFinishLoadedObjectFlag);
    hknpShapeMassProperties() {}
    virtual ~hknpShapeMassProperties() {}
    static const hkInternalClassMember Members[];
    hkCompressedMassProperties m_compressedMassProperties;
};

#include "havok/physics/physics/collide/shape/hknpshape.inl"
