#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/shape/compound/tree/hkpbvtreeshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
class hkpCdBody;
class hkpRayHitCollector;
class hkpShapeContainer;
class hkpTriSampledHeightFieldCollection;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;
template <class T, class U> class hkArray;

class hkpTriSampledHeightFieldBvTreeShape : public hkpBvTreeShape {
public:
    virtual void queryObb(const hkTransformf &, const hkVector4f &, float, hkArray<unsigned int, hkContainerHeapAllocator> &) const;
    HK_DECLARE_CLASS_ALLOCATOR(hkpTriSampledHeightFieldBvTreeShape);
    static const hkClass &staticClass();
    hkpTriSampledHeightFieldBvTreeShape(hkFinishLoadedObjectFlag);
    hkpTriSampledHeightFieldBvTreeShape(const hkpTriSampledHeightFieldCollection *, hkBool);
    hkpTriSampledHeightFieldBvTreeShape();
    virtual void queryAabb(const hkAabb &, hkArray<unsigned int, hkContainerHeapAllocator> &) const;
    virtual unsigned int queryAabbImpl(const hkAabb &, unsigned int *, int) const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    const hkpTriSampledHeightFieldCollection *getShapeCollection() const;
    virtual const hkpShapeContainer *getContainer() const;
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const;
    hkBool getWantAabbRejectionTest() const;
    void setWantAabbRejectionTest(hkBool);
protected:
    static hkBool getExtentsForQueryAabb(hkAabb &, const hkpTriSampledHeightFieldCollection *, unsigned int &, unsigned int &, unsigned int &, unsigned int &);
public:
    static const hkInternalClassMember Members[];
protected:
    hkpSingleShapeContainer m_childContainer;
    int m_childSize;
    hkBool m_wantAabbRejectionTest;
    unsigned char m_padding[12];
};
