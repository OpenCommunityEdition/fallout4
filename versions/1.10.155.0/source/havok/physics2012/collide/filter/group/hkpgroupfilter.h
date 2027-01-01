#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/filter/hkpcollisionfilter.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkpCdBody;
class hkpCollidable;
class hkpShapeContainer;
struct hkInternalClassMember;
struct hkpCollisionInput;
struct hkpShapeRayCastInput;
struct hkpWorldRayCastInput;

class hkpGroupFilter : public hkpCollisionFilter {
public:
    virtual int dummyUnused();
    HK_DECLARE_CLASS_ALLOCATOR(hkpGroupFilter);
    static const hkClass &staticClass();
    hkpGroupFilter(hkFinishLoadedObjectFlag);
    hkpGroupFilter();
    virtual ~hkpGroupFilter();
    void enableCollisionsBetween(int, int);
    void disableCollisionsBetween(int, int);
    void enableCollisionsUsingBitfield(unsigned int, unsigned int);
    void disableCollisionsUsingBitfield(unsigned int, unsigned int);
    static unsigned int calcFilterInfo(int, int, int, int);
    static int getLayerFromFilterInfo(unsigned int);
    static int setLayer(unsigned int, int);
    static int getSystemGroupFromFilterInfo(unsigned int);
    static int getSubSystemIdFromFilterInfo(unsigned int);
    static int getSubSystemDontCollideWithFromFilterInfo(unsigned int);
    int getNewSystemGroup();
    hkBool isCollisionEnabled(unsigned int, unsigned int) const;
    virtual hkBool isCollisionEnabled(const hkpWorldRayCastInput &, const hkpCollidable &) const;
    virtual hkBool isCollisionEnabled(const hkpShapeRayCastInput &, const hkpShapeContainer &, unsigned int) const;
    virtual hkBool isCollisionEnabled(const hkpCollisionInput &, const hkpCdBody &, const hkpCdBody &, const hkpShapeContainer &, const hkpShapeContainer &, unsigned int, unsigned int) const;
    virtual hkBool isCollisionEnabled(const hkpCollisionInput &, const hkpCdBody &, const hkpCdBody &, const hkpShapeContainer &, unsigned int) const;
    virtual hkBool isCollisionEnabled(const hkpCollidable &, const hkpCollidable &) const;
    static const hkInternalClassMember Members[];
    int m_nextFreeSystemGroup;
    unsigned int m_collisionLookupTable[32];
    hkVector4f m_pad256[4];
};
