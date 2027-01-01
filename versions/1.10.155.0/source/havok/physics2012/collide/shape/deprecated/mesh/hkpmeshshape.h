#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/shape/compound/collection/hkpshapecollection.h"
#include "havok/physics2012/collide/util/welding/hkpweldingutility.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkpMeshMaterial;
class hkpShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpShapeBufferStorage;

class hkpMeshShape : public hkpShapeCollection {
public:
    enum MeshShapeIndexStridingType {
        INDICES_INVALID,
        INDICES_INT16,
        INDICES_INT32,
        INDICES_MAX_ID,
    };
    enum MeshShapeMaterialIndexStridingType {
        MATERIAL_INDICES_INVALID,
        MATERIAL_INDICES_INT8,
        MATERIAL_INDICES_INT16,
        MATERIAL_INDICES_MAX_ID,
    };
    struct Subpart {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Subpart);
        static const hkClass &staticClass();
        Subpart();
        static const hkInternalClassMember Members[];
        const float *m_vertexBase;
        int m_vertexStriding;
        int m_numVertices;
        const void *m_indexBase;
        hkEnum<MeshShapeIndexStridingType, signed char> m_stridingType;
        hkEnum<MeshShapeMaterialIndexStridingType, signed char> m_materialIndexStridingType;
        int m_indexStriding;
        int m_flipAlternateTriangles;
        int m_numTriangles;
        const void *m_materialIndexBase;
        int m_materialIndexStriding;
        const hkpMeshMaterial *m_materialBase;
        int m_materialStriding;
        int m_numMaterials;
        int m_triangleOffset;
    };
    virtual void addSubpart(const Subpart &);
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpMeshShape);
    hkpMeshShape(hkFinishLoadedObjectFlag);
    hkpMeshShape(float, int);
    virtual void setWeldingInfo(unsigned int, short);
    virtual void initWeldingInfo(hkpWeldingUtility::WeldingType);
    int getNumSubparts() const { return m_subparts.getSize(); }
    const Subpart &getSubpartAt(int) const;
    Subpart &getSubpartAt(int);
    const Subpart &getSubPart(unsigned int) const;
    int getNumBitsForSubpartIndex() const { return m_numBitsForSubpartIndex; }
    void setScaling(const hkVector4f &);
    const hkVector4f &getScaling() const;
    float getRadius() const { return m_radius; }
    void setRadius(float);
    virtual unsigned int getFirstKey() const;
    virtual unsigned int getNextKey(unsigned int) const;
    virtual const hkpShape *getChildShape(unsigned int, hkpShapeBufferStorage &) const;
    int getMaterialIndex(unsigned int) const;
    const hkpMeshMaterial *getMeshMaterial(unsigned int) const;
    virtual unsigned int getCollisionFilterInfo(unsigned int) const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
protected:
    void assertSubpartValidity(const Subpart &);
public:
    static const hkInternalClassMember Members[];
    hkVector4f m_scaling;
    int m_numBitsForSubpartIndex;
    hkArray<Subpart, hkContainerHeapAllocator> m_subparts;
    hkArray<unsigned short, hkContainerHeapAllocator> m_weldingInfo;
    hkEnum<hkpWeldingUtility::WeldingType, unsigned char> m_weldingType;
protected:
    float m_radius;
    int m_pad[3];
};
