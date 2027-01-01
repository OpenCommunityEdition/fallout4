#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/compound/collection/hkpshapecollection.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/util/welding/hkpweldingutility.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkpSampledHeightFieldShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpShapeBufferStorage;

class hkpTriSampledHeightFieldCollection : public hkpShapeCollection {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpTriSampledHeightFieldCollection);
    static const hkClass &staticClass();
    hkpTriSampledHeightFieldCollection(hkFinishLoadedObjectFlag);
    hkpTriSampledHeightFieldCollection(const hkpSampledHeightFieldShape *, float);
    hkpTriSampledHeightFieldCollection();
    virtual ~hkpTriSampledHeightFieldCollection();
    virtual unsigned int getFirstKey() const;
    virtual unsigned int getNextKey(unsigned int) const;
    virtual const hkpShape *getChildShape(unsigned int, hkpShapeBufferStorage &) const;
    virtual unsigned int getCollisionFilterInfo(unsigned int) const;
    virtual void initWeldingInfo(hkpWeldingUtility::WeldingType);
    virtual void setWeldingInfo(unsigned int, short);
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const;
    const hkpSampledHeightFieldShape *getHeightFieldShape() const;
    float getRadius() const { return m_radius; }
    void setRadius(float);
    const hkVector4f &getTriangleExtrusion() const { return m_triangleExtrusion; }
    void setTriangleExtrusion(const hkVector4f &);
protected:
    int getXFromShapeKey(unsigned int) const;
    int getZFromShapeKey(unsigned int) const;
    int getIndexFromShapeKey(unsigned int) const;
    unsigned short getWeldingInfo(unsigned int) const;
public:
    static const hkInternalClassMember Members[];
protected:
    const hkpSampledHeightFieldShape *m_heightfield;
    int m_childSize;
    float m_radius;
    hkArray<unsigned short, hkContainerHeapAllocator> m_weldingInfo;
    hkVector4f m_triangleExtrusion;
};
