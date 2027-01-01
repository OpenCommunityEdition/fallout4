#pragma once
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"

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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Key);
        hknpBodyId m_bodyIdA;
        hknpBodyId m_bodyIdB;
    };
    struct MapOperations {
        static unsigned int hash(Key key, unsigned int mod) { return static_cast<unsigned int>(mod & key.m_bodyIdB.value() * static_cast<unsigned __int64>(static_cast<int>(0x9E3779B1))); }
        static void invalidate(Key &key) {
            key.m_bodyIdA = hknpBodyId(hknpBodyId::INVALID);
            key.m_bodyIdB = hknpBodyId(hknpBodyId::INVALID);
        }
        static unsigned int isValid(Key);
        static unsigned int equal(Key, Key);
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
    HK_DECLARE_CLASS_ALLOCATOR(hknpPairCollisionFilter);
    static const hkClass &staticClass();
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
    void calcKey(hknpBodyId bodyIdA, hknpBodyId bodyIdB, Key &keyOut) const;
    bool _isCollisionEnabled(hknpBodyId, hknpBodyId) const;
public:
    static const hkInternalClassMember Members[];
    hkMap<Key, unsigned int, MapOperations, hkContainerHeapAllocator> m_disabledPairs;
    hkRefPtr<const hknpCollisionFilter> m_childFilter;
};

#include "havok/physics/physics/collide/filter/pair/hknppaircollisionfilter.inl"
