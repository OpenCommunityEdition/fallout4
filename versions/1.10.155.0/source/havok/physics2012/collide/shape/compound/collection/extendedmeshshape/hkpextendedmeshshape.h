#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics2012/collide/shape/compound/collection/hkpshapecollection.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/util/welding/hkpweldingutility.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkpConvexShape;
class hkpMeshMaterial;
class hkpMeshShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpShapeBufferStorage;
template <class T> class hkRefPtr;

class hkpExtendedMeshShape : public hkpShapeCollection {
public:
    enum IndexStridingType {
        INDICES_INVALID,
        INDICES_INT8,
        INDICES_INT16,
        INDICES_INT32,
        INDICES_MAX_ID,
    };
    enum MaterialIndexStridingType {
        MATERIAL_INDICES_INVALID,
        MATERIAL_INDICES_INT8,
        MATERIAL_INDICES_INT16,
        MATERIAL_INDICES_MAX_ID,
    };
    enum SubpartType {
        SUBPART_TRIANGLES,
        SUBPART_SHAPE,
        SUBPART_TYPE_MAX,
    };
    enum SubpartTypesAndFlags {
        SUBPART_TYPE_MASK = 1,
        SUBPART_MATERIAL_INDICES_MASK = 6,
        SUBPART_MATERIAL_INDICES_SHIFT = 1,
        SUBPART_NUM_MATERIALS_MASK = 0xfff8,
        SUBPART_NUM_MATERIALS_SHIFT = 3,
    };
    struct Subpart {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Subpart);
        static const hkClass &staticClass();
        HK_DECLARE_POD_TYPE();
        Subpart(hkFinishLoadedObjectFlag) {}
        Subpart(SubpartType);
        SubpartType getType() const;
        void setType(SubpartType);
        MaterialIndexStridingType getMaterialIndexStridingType() const;
        void setMaterialIndexStridingType(MaterialIndexStridingType);
        unsigned short getNumMaterials() const;
        void setNumMaterials(unsigned short);
        static const hkInternalClassMember Members[];
    protected:
        unsigned short m_typeAndFlags;
    public:
        unsigned short m_shapeInfo;
        short m_materialStriding;
        unsigned short m_materialIndexStriding;
        const void *m_materialIndexBase;
        const hkpMeshMaterial *m_materialBase;
        unsigned __int64 m_userData;
    };
    struct TrianglesSubpart : public Subpart {
        static const hkClass &staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TrianglesSubpart);
        HK_DECLARE_POD_TYPE();
        TrianglesSubpart(hkFinishLoadedObjectFlag flag) : Subpart(flag) {}
        TrianglesSubpart();
        void setTranslation(const hkVector4f &);
        void setRotation(const hkQuaternionf &);
        void setScaling(const hkVector4f &);
        const hkVector4f &getTranslation() const;
        const hkQuaternionf &getRotation() const;
        const hkVector4f &getScaling() const;
        static const hkInternalClassMember Members[];
        int m_numTriangleShapes;
        const float *m_vertexBase;
        int m_numVertices;
        const void *m_indexBase;
        unsigned short m_vertexStriding;
        int m_triangleOffset;
        unsigned short m_indexStriding;
        hkEnum<IndexStridingType, signed char> m_stridingType;
        signed char m_flipAlternateTriangles;
        hkVector4f m_extrusion;
        hkQsTransformf m_transform;
    };
    struct ShapesSubpart : public Subpart {
        static const hkClass &staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ShapesSubpart);
        ShapesSubpart(hkFinishLoadedObjectFlag);
        ShapesSubpart(const ShapesSubpart &);
        ShapesSubpart(const hkpConvexShape *const *, int, const hkTransformf &);
        ShapesSubpart(const hkpConvexShape *const *, int, const hkVector4f &);
        ShapesSubpart();
        ~ShapesSubpart();
        void setFlags(int);
        int getFlags() const;
        const hkVector4f &getTranslation() const;
        const hkQuaternionf &getRotation() const;
        static const hkInternalClassMember Members[];
        hkArray<hkRefPtr<hkpConvexShape>, hkContainerHeapAllocator> m_childShapes;
    protected:
        hkQuaternionf m_rotation;
        hkVector4f m_translation;
    };
    virtual void addTrianglesSubpart(const TrianglesSubpart &);
    virtual int addShapesSubpart(const ShapesSubpart &);
    HK_DECLARE_CLASS_ALLOCATOR(hkpExtendedMeshShape);
    static const hkClass &staticClass();
    hkpExtendedMeshShape(hkFinishLoadedObjectFlag);
    hkpExtendedMeshShape(const hkpMeshShape *);
    hkpExtendedMeshShape(float, int);
    virtual ~hkpExtendedMeshShape();
    int getNumTrianglesSubparts() const;
    int getNumShapesSubparts() const;
    const TrianglesSubpart &getTrianglesSubpartAt(int) const;
    TrianglesSubpart &getTrianglesSubpartAt(int);
    const ShapesSubpart &getShapesSubpartAt(int) const;
    ShapesSubpart &getShapesSubpartAt(int);
    const Subpart &getSubPart(unsigned int) const;
    int getSubPartIndex(unsigned int) const;
    int getTerminalIndexInSubPart(unsigned int) const;
    int getNumBitsForSubpartIndex() const;
    int getSubpartShapeKeyBase(int) const;
    SubpartType getSubpartType(unsigned int) const;
    unsigned short getShapeInfo(unsigned int) const;
    void setShapeInfo(unsigned int, unsigned short);
    const hkArray<TrianglesSubpart, hkContainerHeapAllocator> &getTriangleSubparts() const;
    const hkArray<ShapesSubpart, hkContainerHeapAllocator> &getShapesSubparts() const;
    const hkpMeshMaterial *getMeshMaterial(unsigned int) const;
    float getRadius() const;
    void setRadius(float);
    virtual int getNumChildShapes() const;
    virtual unsigned int getFirstKey() const;
    virtual unsigned int getNextKey(unsigned int) const;
    virtual void setWeldingInfo(unsigned int, short);
    virtual void initWeldingInfo(hkpWeldingUtility::WeldingType);
    virtual const hkpShape *getChildShape(unsigned int, hkpShapeBufferStorage &) const;
    virtual unsigned int getCollisionFilterInfo(unsigned int) const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const;
protected:
    static void calcAabbExtents(const ShapesSubpart &, hkAabb &);
    static void calcAabbExtents(TrianglesSubpart &, hkAabb &);
public:
    void recalcAabbExtents();
protected:
    TrianglesSubpart *expandOneTriangleSubparts();
    ShapesSubpart *expandOneShapesSubparts();
    void freeTriangleSubparts();
    void freeShapesSubparts();
    int _getNumChildShapesInTrianglesSubpart(const TrianglesSubpart &, int) const;
    int _getNumChildShapesInShapesSubpart(const ShapesSubpart &) const;
    void assertTrianglesSubpartValidity(const TrianglesSubpart &);
    void assertShapesSubpartValidity(const ShapesSubpart &);
public:
    static const hkInternalClassMember Members[];
protected:
    TrianglesSubpart m_embeddedTrianglesSubpart;
public:
    hkVector4f m_aabbHalfExtents;
    hkVector4f m_aabbCenter;
    const hkClass *m_materialClass;
    int m_numBitsForSubpartIndex;
protected:
    hkArray<TrianglesSubpart, hkContainerHeapAllocator> m_trianglesSubparts;
    hkArray<ShapesSubpart, hkContainerHeapAllocator> m_shapesSubparts;
public:
    hkArray<unsigned short, hkContainerHeapAllocator> m_weldingInfo;
    hkEnum<hkpWeldingUtility::WeldingType, unsigned char> m_weldingType;
    unsigned int m_defaultCollisionFilterInfo;
    int m_cachedNumChildShapes;
protected:
    float m_triangleRadius;
    int m_padding;
};
