#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/shape/decorator/hknpdecoratorshape.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/collide/shape/hknpshapekeymask.h"
#include "havok/physics/physics/collide/shape/hknpshapesignals.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hknpCollisionQueryCollector;
class hknpMaskedShape;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkInternalClassMember;
struct hkResult;
struct hknpAabbQuery;
struct hknpCollisionQueryContext;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCollector;
struct hknpShapeQueryInfo;
template <class T, class U> class hkArray;

class hknpMaskedShape : public hknpDecoratorShape {
public:
    struct MaskWrapper : public hknpShapeKeyMask {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MaskWrapper);
        static const hkClass &staticClass();
        MaskWrapper(hkFinishLoadedObjectFlag);
        MaskWrapper();
        virtual void setShapeKeyEnabled(unsigned int, bool);
        virtual bool commitChanges();
        virtual bool isShapeKeyEnabled(unsigned int) const;
        virtual int calcSize() const;
        static const hkInternalClassMember Members[];
        hknpMaskedShape *m_maskedShape;
    };
    virtual void resetMask();
    virtual bool commitChanges();
    HK_DECLARE_CLASS_ALLOCATOR(hknpMaskedShape);
    static const hkClass &staticClass();
    hknpMaskedShape(hkFinishLoadedObjectFlag);
    hknpMaskedShape(const hknpShape *);
    virtual ~hknpMaskedShape();
    const hknpShapeKeyMask *getMask() const;
    hknpShapeKeyMask *accessMask();
    static void postFinish(void *);
    virtual hknpShapeType::Enum getType() const { return hknpShapeType::MASKED; }
    virtual int calcSize() const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, const hknpShape::GetShapeKeysConfig &) const;
    virtual int getLeafShapes(const unsigned int *, int, hknpShapeCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *, hkAabb *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hkArray<unsigned int, hkContainerHeapAllocator> *, hkAabb *) const;
    virtual void castRayImpl(hknpCollisionQueryContext *, const hknpRayCastQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual hknpShapeSignals *getMutationSignals();
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &, hkGeometry *) const;
    static const hkInternalClassMember Members[];
protected:
    hknpShapeKeyMask *m_mask;
    MaskWrapper m_maskWrapper;
    hknpShapeSignals m_mutationSignals;
    int m_maskSize;
};
