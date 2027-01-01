#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/collidable/hkpcollidablequalitytype.h"
#include "havok/physics2012/collide/dispatch/broadphase/hkptypedbroadphasehandle.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMotionState;
class hkTransformf;
class hkpShape;
struct hkAabbUint32;
struct hkInternalClassMember;

class hkpCollidable : public hkpCdBody {
public:
    struct BoundingVolumeData {
        static const hkClass &staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BoundingVolumeData);
        BoundingVolumeData(hkFinishLoadedObjectFlag) {}
        BoundingVolumeData();
        bool hasAllocations() const { return m_childShapeAabbs != 0; }
        void deallocate();
        void allocate(int);
        void invalidate() {
            m_min[0] = 1;
            m_max[0] = 0;
        }
        bool isValid() const { return m_min[0] <= m_max[0]; }
        static const hkInternalClassMember Members[];
        unsigned int m_min[3];
        unsigned char m_expansionMin[3];
        unsigned char m_expansionShift;
        unsigned int m_max[3];
        unsigned char m_expansionMax[3];
        unsigned char m_padding;
        unsigned short m_numChildShapeAabbs;
        unsigned short m_capacityChildShapeAabbs;
        hkAabbUint32 *m_childShapeAabbs;
        unsigned int *m_childShapeKeys;
    };
    enum ForceCollideOntoPpuReasons {
        FORCE_PPU_USER_REQUEST = 1,
        FORCE_PPU_SHAPE_REQUEST,
        FORCE_PPU_MODIFIER_REQUEST = 4,
        FORCE_PPU_SHAPE_UNCHECKED = 8,
    };
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCollidable);
    hkpCollidable(hkFinishLoadedObjectFlag flag) : m_broadPhaseHandle(flag), m_boundingVolumeData(flag) {}
    hkpCollidable(const hkpShape *, const hkMotionState *, int);
    hkpCollidable(const hkpShape *, const hkTransformf *, int);
    ~hkpCollidable() {}
    const hkpShape *getShape() const { return m_shape; }
    void setShape(const hkpShape *);
    void setOwner(void *);
    void *getOwner() const;
    hkBool checkPerformance();
    hkpTypedBroadPhaseHandle *getBroadPhaseHandle() { return &m_broadPhaseHandle; }
    const hkpTypedBroadPhaseHandle *getBroadPhaseHandle() const { return &m_broadPhaseHandle; }
    hkpCollidableQualityType getQualityType() const {
        return static_cast<hkpCollidableQualityType>(m_broadPhaseHandle.m_objectQualityType);
    }
    void setQualityType(hkpCollidableQualityType type) { m_broadPhaseHandle.m_objectQualityType = type; }
    float getAllowedPenetrationDepth() const { return m_allowedPenetrationDepth; }
    void setAllowedPenetrationDepth(float val) { m_allowedPenetrationDepth = val; }
    unsigned int getCollisionFilterInfo() const { return m_broadPhaseHandle.m_collisionFilterInfo; }
    void setCollisionFilterInfo(unsigned int);
    int getType() const;
    static const hkInternalClassMember Members[];
protected:
    signed char m_ownerOffset;
public:
    unsigned char m_forceCollideOntoPpu;
    unsigned short m_shapeSizeOnSpu;
    hkpTypedBroadPhaseHandle m_broadPhaseHandle;
    BoundingVolumeData m_boundingVolumeData;
    float m_allowedPenetrationDepth;
};
