#pragma once
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpBody;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hknpBodyIdPair;
struct hknpQueryFilterData;

class hknpPairCollisionFilter : public hknpCollisionFilter {
public:
    struct Key {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hknpBodyId m_bodyIdA;  // 0x0
        hknpBodyId m_bodyIdB;  // 0x4
    };
    struct MapOperations {
        static unsigned int hash(hknpPairCollisionFilter::Key, unsigned int);
        static void invalidate(hknpPairCollisionFilter::Key &);
        static unsigned int isValid(hknpPairCollisionFilter::Key);
        static unsigned int equal(hknpPairCollisionFilter::Key, hknpPairCollisionFilter::Key);
    };
    class MapPairFilterKeyOverrideType {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        void * m_elem;  // 0x0
        int m_numElems;  // 0x8
        int m_hashMod;  // 0xc
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpPairCollisionFilter(hkFinishLoadedObjectFlag);
    hknpPairCollisionFilter(const hknpCollisionFilter *);
    int disableCollisionsBetween(hknpWorld *, hknpBodyId, hknpBodyId);
    int enableCollisionsBetween(hknpWorld *, hknpBodyId, hknpBodyId);
    void clearAll();
    virtual int filterBodyPairs(const hknpWorld &, hknpBodyIdPair *, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const hknpCollisionFilter::FilterInput &, const hknpCollisionFilter::FilterInput &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData &, const hknpBody &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const;
protected:
    void calcKey(hknpBodyId, hknpBodyId, hknpPairCollisionFilter::Key &) const;
    bool _isCollisionEnabled(hknpBodyId, hknpBodyId) const;
public:
    static const hkInternalClassMember Members[0];
    hkMap<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations, hkContainerHeapAllocator> m_disabledPairs;  // 0x18
    hkRefPtr<const hknpCollisionFilter> m_childFilter;  // 0x28
};
