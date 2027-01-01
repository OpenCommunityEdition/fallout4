#pragma once
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/filter/hkpcollisionfilter.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkpCdBody;
class hkpCollidable;
class hkpEntity;
class hkpShapeContainer;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpCollisionInput;
struct hkpShapeRayCastInput;
struct hkpWorldRayCastInput;

class hkpPairCollisionFilter : public hkpCollisionFilter {
public:
    struct PairFilterKey {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PairFilterKey);
        hkpEntity *m_a;
        hkpEntity *m_b;
    };
    struct PairFilterPointerMapOperations {
        static unsigned int hash(PairFilterKey, unsigned int);
        static void invalidate(PairFilterKey &);
        static unsigned int isValid(PairFilterKey);
        static unsigned int equal(PairFilterKey, PairFilterKey);
    };
    class MapPairFilterKeyOverrideType {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MapPairFilterKeyOverrideType);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        void *m_elem;
        int m_numElems;
        int m_hashMod;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpPairCollisionFilter);
    static const hkClass &staticClass();
    hkpPairCollisionFilter(hkFinishLoadedObjectFlag);
    hkpPairCollisionFilter(const hkpCollisionFilter *);
    virtual ~hkpPairCollisionFilter();
    int enableCollisionsBetween(const hkpEntity *, const hkpEntity *);
    int disableCollisionsBetween(const hkpEntity *, const hkpEntity *);
    virtual hkBool isCollisionEnabled(const hkpWorldRayCastInput &, const hkpCollidable &) const;
    virtual hkBool isCollisionEnabled(const hkpShapeRayCastInput &, const hkpShapeContainer &, unsigned int) const;
    virtual hkBool isCollisionEnabled(const hkpCollisionInput &, const hkpCdBody &, const hkpCdBody &, const hkpShapeContainer &, const hkpShapeContainer &, unsigned int, unsigned int) const;
    virtual hkBool isCollisionEnabled(const hkpCollisionInput &, const hkpCdBody &, const hkpCdBody &, const hkpShapeContainer &, unsigned int) const;
    virtual hkBool isCollisionEnabled(const hkpCollidable &, const hkpCollidable &) const;
    hkBool isCollisionEnabled(const hkpEntity *, const hkpEntity *) const;
private:
    void calcKey(const hkpEntity *, const hkpEntity *, PairFilterKey &) const;
protected:
    void clearAll();
public:
    static const hkInternalClassMember Members[];
    hkMap<PairFilterKey, unsigned __int64, PairFilterPointerMapOperations, hkContainerHeapAllocator> m_disabledPairs;
    const hkpCollisionFilter *m_childFilter;
};
