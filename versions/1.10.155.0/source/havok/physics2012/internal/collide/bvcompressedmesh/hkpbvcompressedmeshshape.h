#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/shape/compound/tree/hkpbvtreeshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"
#include "havok/physics2012/collide/util/welding/hkpweldingutility.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkTransformf;
class hkVector4f;
class hkpBvCompressedMeshShapeCinfo;
class hkpCdBody;
class hkpRayHitCollector;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkInternalClassMember;
struct hkpAabbCastCollector;
struct hkpShapeBufferStorage;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpBvCompressedMeshShape : public hkpBvTreeShape, public hkpShapeContainer {
public:
    enum PerPrimitiveDataMode {
        PER_PRIMITIVE_DATA_NONE,
        PER_PRIMITIVE_DATA_8_BIT,
        PER_PRIMITIVE_DATA_PALETTE,
        PER_PRIMITIVE_DATA_STRING_PALETTE,
    };
    enum PrimitiveType {
        PRIMITIVE_TYPE_BOX,
        PRIMITIVE_TYPE_HULL,
        PRIMITIVE_TYPE_SPHERE,
        PRIMITIVE_TYPE_CAPSULE,
        PRIMITIVE_TYPE_CYLINDER,
    };
    enum Config {
        NUM_BYTES_FOR_TREE = 160,
        MAX_NUM_VERTICES_PER_HULL = 255,
        MAX_NUM_PRIMITIVES = 0x800000,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpBvCompressedMeshShape);
    static const hkClass &staticClass();
    hkpBvCompressedMeshShape(hkFinishLoadedObjectFlag);
    hkpBvCompressedMeshShape();
    hkpBvCompressedMeshShape(const hkpBvCompressedMeshShapeCinfo &);
    virtual ~hkpBvCompressedMeshShape();
    float getConvexRadius() const;
    unsigned int getPrimitiveUserData(unsigned int) const;
    hkStringPtr getPrimitiveUserString(unsigned int) const;
    PerPrimitiveDataMode getCollisionFilterInfoMode() const;
    PerPrimitiveDataMode getUserDataMode() const;
    hkArray<unsigned int, hkContainerHeapAllocator> &accessCollisionFilterInfoPalette();
    hkArray<unsigned int, hkContainerHeapAllocator> &accessUserDataPalette();
    hkArray<hkStringPtr, hkContainerHeapAllocator> &accessUserStringPalette();
    void convertToGeometry(hkGeometry &, const hkArray<unsigned int, hkContainerHeapAllocator> *, const hkArray<unsigned int, hkContainerHeapAllocator> *) const;
    virtual const hkpShapeContainer *getContainer() const;
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    virtual void queryAabb(const hkAabb &, hkArray<unsigned int, hkContainerHeapAllocator> &) const;
    virtual unsigned int queryAabbImpl(const hkAabb &, unsigned int *, int) const;
    virtual void castAabbImpl(const hkAabb &, const hkVector4f &, hkpAabbCastCollector &) const;
    virtual int getNumChildShapes() const;
    virtual unsigned int getFirstKey() const;
    virtual unsigned int getNextKey(unsigned int) const;
    virtual const hkpShape *getChildShape(unsigned int, hkpShapeBufferStorage &) const;
    virtual unsigned int getCollisionFilterInfo(unsigned int) const;
    static const hkInternalClassMember Members[];
    static hkVector4f g_vertexBufferPool[12][255];
protected:
    float m_convexRadius;
    hkEnum<hkpWeldingUtility::WeldingType, unsigned char> m_weldingType;
    hkBool m_hasPerPrimitiveCollisionFilterInfo;
    hkBool m_hasPerPrimitiveUserData;
    hkArray<unsigned int, hkContainerHeapAllocator> m_collisionFilterInfoPalette;
    hkArray<unsigned int, hkContainerHeapAllocator> m_userDataPalette;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_userStringPalette;
    __declspec(align(16)) unsigned char m_tree[160];
};
