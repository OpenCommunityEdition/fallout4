#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
class hkpShapeContainer;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpAabbCastCollector;
template <class T, class U> class hkArray;

class hkpBvTreeShape : public hkpShape {
public:
    enum BvTreeType {
        BVTREE_MOPP,
        BVTREE_TRISAMPLED_HEIGHTFIELD,
        BVTREE_STATIC_COMPOUND,
        BVTREE_COMPRESSED_MESH,
        BVTREE_USER,
        BVTREE_MAX,
    };
    virtual void queryAabb(const hkAabb &, hkArray<unsigned int, hkContainerHeapAllocator> &) const = 0;
    virtual void castAabbImpl(const hkAabb &, const hkVector4f &, hkpAabbCastCollector &) const;
    virtual unsigned int queryAabbImpl(const hkAabb &, unsigned int *, int) const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpBvTreeShape);
    static const hkClass &staticClass();
    hkpBvTreeShape(hkFinishLoadedObjectFlag);
    hkpBvTreeShape(hkcdShapeType::ShapeTypeEnum, BvTreeType);
    hkpBvTreeShape();
    unsigned int queryAabb(const hkAabb &, unsigned int *, int) const;
    void castAabb(const hkAabb &, const hkVector4f &, hkpAabbCastCollector &) const;
    static void registerBvTreeCollideFunctions();
    static void registerBvTreeCollideFunctions_StaticCompound();
    static void registerBvTreeCollideQueryFunctions();
    virtual const hkpShapeContainer *getContainer() const = 0;
    static const hkInternalClassMember Members[];
    hkEnum<BvTreeType, unsigned char> m_bvTreeType;
};
