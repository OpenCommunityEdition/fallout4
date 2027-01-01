#pragma once
#include "havok/source/physics/physics/collide/shape/decorator/hknpdecoratorshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeymask.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        MaskWrapper(hkFinishLoadedObjectFlag);
        MaskWrapper();
        virtual void setShapeKeyEnabled(unsigned int, bool);
        virtual bool commitChanges();
        virtual bool isShapeKeyEnabled(unsigned int) const;
        virtual int calcSize() const;
        static const hkInternalClassMember Members[0];
        hknpMaskedShape * m_maskedShape;  // 0x8
    };
    virtual void resetMask();
    virtual bool commitChanges();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpMaskedShape(hkFinishLoadedObjectFlag);
    hknpMaskedShape(const hknpShape *);
    virtual ~hknpMaskedShape();
    const hknpShapeKeyMask * getMask() const;
    hknpShapeKeyMask * accessMask();
    static void postFinish(void *);
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, const hknpShape::GetShapeKeysConfig &) const;
    virtual int getLeafShapes(const unsigned int *, int, hknpShapeCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *, hkAabb *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hkArray<unsigned int, hkContainerHeapAllocator> *, hkAabb *) const;
    virtual void castRayImpl(hknpCollisionQueryContext *, const hknpRayCastQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual hknpShapeSignals * getMutationSignals();
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &, hkGeometry *) const;
    static const hkInternalClassMember Members[0];
protected:
    hknpShapeKeyMask * m_mask;  // 0x40
    hknpMaskedShape::MaskWrapper m_maskWrapper;  // 0x48
    hknpShapeSignals m_mutationSignals;  // 0x58
    int m_maskSize;  // 0x68
};
