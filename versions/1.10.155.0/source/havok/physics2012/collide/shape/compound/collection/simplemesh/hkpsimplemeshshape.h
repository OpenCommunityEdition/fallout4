#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/shape/compound/collection/hkpshapecollection.h"
#include "havok/physics2012/collide/util/welding/hkpweldingutility.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
class hkpShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpShapeBufferStorage;

class hkpSimpleMeshShape : public hkpShapeCollection {
public:
    struct Triangle {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Triangle);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        int m_a;
        int m_b;
        int m_c;
        unsigned short m_weldingInfo;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpSimpleMeshShape);
    static const hkClass &staticClass();
    hkpSimpleMeshShape(hkFinishLoadedObjectFlag);
    hkpSimpleMeshShape(float);
    virtual unsigned int getFirstKey() const;
    virtual unsigned int getNextKey(unsigned int) const;
    virtual const hkpShape *getChildShape(unsigned int, hkpShapeBufferStorage &) const;
    virtual void setWeldingInfo(unsigned int, short);
    virtual void initWeldingInfo(hkpWeldingUtility::WeldingType);
    float getRadius() const;
    void setRadius(float);
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    static const hkInternalClassMember Members[];
    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
    hkArray<unsigned char, hkContainerHeapAllocator> m_materialIndices;
    float m_radius;
    hkEnum<hkpWeldingUtility::WeldingType, unsigned char> m_weldingType;
};
