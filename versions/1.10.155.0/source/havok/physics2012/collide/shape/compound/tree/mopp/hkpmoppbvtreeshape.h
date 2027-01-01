#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/shape/compound/tree/hkpbvtreeshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"
#include "havok/physics2012/internal/collide/mopp/code/hkpmoppcode.h"

class hkAabb;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4fComparison;
class hkpCdBody;
class hkpRayHitCollector;
class hkpShapeCollection;
class hkpShapeContainer;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpShapeRayBundleCastInput;
struct hkpShapeRayBundleCastOutput;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;
template <class T, class U> class hkArray;

class hkMoppBvTreeShapeBase : public hkpBvTreeShape {
public:
    virtual void queryObb(const hkTransformf &, const hkVector4f &, float, hkArray<unsigned int, hkContainerHeapAllocator> &) const;
    HK_DECLARE_CLASS_ALLOCATOR(hkMoppBvTreeShapeBase);
    static const hkClass &staticClass();
    hkMoppBvTreeShapeBase(hkFinishLoadedObjectFlag);
    hkMoppBvTreeShapeBase(hkcdShapeType::ShapeTypeEnum, const hkpMoppCode *);
    hkMoppBvTreeShapeBase();
    virtual ~hkMoppBvTreeShapeBase() { m_code->removeReference(); }
    virtual void queryAabb(const hkAabb &, hkArray<unsigned int, hkContainerHeapAllocator> &) const;
    virtual unsigned int queryAabbImpl(const hkAabb &, unsigned int *, int) const;
    static const hkInternalClassMember Members[];
    const hkpMoppCode *m_code;
    const unsigned char *m_moppData;
    unsigned int m_moppDataSize;
    hkVector4f m_codeInfoCopy;
};

class hkpMoppBvTreeShape : public hkMoppBvTreeShapeBase {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpMoppBvTreeShape);
    static const hkClass &staticClass();
    hkpMoppBvTreeShape(hkFinishLoadedObjectFlag);
    hkpMoppBvTreeShape(const hkpShapeCollection *, const hkpMoppCode *);
    hkpMoppBvTreeShape();
    virtual ~hkpMoppBvTreeShape();
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    virtual hkVector4fComparison castRayBundle(const hkpShapeRayBundleCastInput &, hkpShapeRayBundleCastOutput &, const hkVector4fComparison &) const;
    const hkpMoppCode *getMoppCode() const { return m_code; }
    void setMoppCode(const hkpMoppCode *);
    const hkpShapeCollection *getShapeCollection() const;
    virtual const hkpShapeContainer *getContainer() const;
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const;
    const hkpShape *getChild() const;
    static const hkInternalClassMember Members[];
protected:
    hkpSingleShapeContainer m_child;
public:
    int m_childSize;
};
