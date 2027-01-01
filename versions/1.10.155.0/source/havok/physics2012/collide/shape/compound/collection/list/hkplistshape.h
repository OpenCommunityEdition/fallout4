#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/compound/collection/hkpshapecollection.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/physics2012/collide/shape/hkpshapecontainer.h"

class hkAabb;
class hkBitField;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkpCdBody;
class hkpRayHitCollector;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpShapeBufferStorage;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;

class hkpListShape : public hkpShapeCollection {
public:
    enum ListShapeFlags {
        ALL_FLAGS_CLEAR,
        DISABLE_SPU_CACHE_FOR_LIST_CHILD_INFO,
    };
    struct ChildInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ChildInfo);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        const hkpShape *m_shape;
        unsigned int m_collisionFilterInfo;
        unsigned short m_shapeInfo;
        short m_shapeSize;
        int m_numChildShapes;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpListShape);
    static const hkClass &staticClass();
    hkpListShape(hkFinishLoadedObjectFlag);
    hkpListShape(const hkpShape *const *, int, hkpShapeContainer::ReferencePolicy);
    hkpListShape();
    virtual ~hkpListShape();
    virtual const hkpShape *getChildShape(unsigned int, hkpShapeBufferStorage &) const;
    virtual unsigned int getCollisionFilterInfo(unsigned int) const;
    virtual void getAabb(const hkTransformf &, float, hkAabb &) const;
    virtual hkBool castRay(const hkpShapeRayCastInput &, hkpShapeRayCastOutput &) const;
    virtual void castRayWithCollector(const hkpShapeRayCastInput &, const hkpCdBody &, hkpRayHitCollector &) const;
    void setShapeInfo(unsigned int, unsigned short);
    unsigned short getShapeInfo(unsigned int) const;
    const hkpShape *getChildShapeInl(int i) const;
    void recalcAabbExtents(hkAabb &);
    void recalcAabbExtents();
    void disableChild(unsigned int);
    void enableChild(unsigned int);
    void setEnabledChildren(const hkBitField &);
    unsigned int isChildEnabled(unsigned int index) const {
        if (index < 256)
            return (1 << (index & 0x1F)) & m_enabledChildren[static_cast<unsigned __int64>(index) >> 5];
        return 1;
    }
    void setCollisionFilterInfo(unsigned int, unsigned int);
    virtual int getNumChildShapes() const { return m_childInfo.getSize() - m_numDisabledChildren; }
    virtual unsigned int getFirstKey() const;
    virtual unsigned int getNextKey(unsigned int) const;
    virtual int calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &, int) const;
    int getNumAabbsForSharedBufferForAabbsAndChildInfos() const;
protected:
    void setShapes(const hkpShape *const *, int, const unsigned int *, hkpShapeContainer::ReferencePolicy);
public:
    static const hkInternalClassMember Members[];
    hkArray<ChildInfo, hkContainerHeapAllocator> m_childInfo;
    unsigned short m_flags;
    unsigned short m_numDisabledChildren;
    hkVector4f m_aabbHalfExtents;
    hkVector4f m_aabbCenter;
    unsigned int m_enabledChildren[8];
};
