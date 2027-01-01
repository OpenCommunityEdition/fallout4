#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpBody;
class hknpWorld;
struct hkInternalClassMember;
struct hknpBodyId;
struct hknpBodyIdPair;
struct hknpQueryFilterData;

namespace hknpGroupCollisionFilterTypes {

// How many bits of the filter info each of its parts has.
template <int LAYER_BITS, int SUB_SYSTEM_ID_BITS, int SUB_SYSTEM_DONT_COLLIDE_WITH_BITS, int SYSTEM_GROUP_BITS>
struct Config {
    enum {
        SUB_SYSTEM_ID_SHIFT = LAYER_BITS,
        SUB_SYSTEM_DONT_COLLIDE_WITH_SHIFT = SUB_SYSTEM_ID_SHIFT + SUB_SYSTEM_ID_BITS,
        SYSTEM_GROUP_SHIFT = SUB_SYSTEM_DONT_COLLIDE_WITH_SHIFT + SUB_SYSTEM_DONT_COLLIDE_WITH_BITS,
        LAYER_MASK = (1 << LAYER_BITS) - 1,
        SUB_SYSTEM_ID_MASK = (1 << SUB_SYSTEM_ID_BITS) - 1,
        SUB_SYSTEM_DONT_COLLIDE_WITH_MASK = (1 << SUB_SYSTEM_DONT_COLLIDE_WITH_BITS) - 1,
        SYSTEM_GROUP_MASK = (1 << SYSTEM_GROUP_BITS) - 1,
    };
};

}  // namespace hknpGroupCollisionFilterTypes

template <class CONFIG>
class hknpGroupCollisionFilterBase : public hknpCollisionFilter {
public:
    typedef unsigned int Mask;
    static unsigned int calcFilterInfo(int layer, int systemGroup = 0, int subSystemId = 0, int subSystemDontCollideWith = 0);
    static int getLayerFromFilterInfo(unsigned int filterInfo);
    static int setLayer(unsigned int filterInfo, int newLayer);
    static int getSystemGroupFromFilterInfo(unsigned int filterInfo);
    static int getSubSystemIdFromFilterInfo(unsigned int filterInfo);
    static int getSubSystemDontCollideWithFromFilterInfo(unsigned int filterInfo);
    HK_DECLARE_CLASS_ALLOCATOR(hknpGroupCollisionFilterBase);
    static const hkClass &staticClass();
    hknpGroupCollisionFilterBase(hkFinishLoadedObjectFlag flag) : hknpCollisionFilter(flag) {}
    hknpGroupCollisionFilterBase();
    void enableCollisionsBetween(int, int);
    void disableCollisionsBetween(int, int);
    void enableCollisionsUsingBitfield(unsigned int, unsigned int);
    void disableCollisionsUsingBitfield(unsigned int, unsigned int);
    unsigned int _isCollisionEnabled(unsigned int infoA, unsigned int infoB) const;
    int getNewSystemGroup();
    virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const hknpCollisionFilter::FilterInput &shapeInputA, const hknpCollisionFilter::FilterInput &shapeInputB) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData &queryFilterData, const hknpBody &body) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char broadPhaseLayerIndex) const;
    static const hkInternalClassMember Members[];
    __declspec(align(16)) int m_nextFreeSystemGroup;
    unsigned int m_collisionLookupTable[32];
};

class hknpGroupCollisionFilter : public hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16> > {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpGroupCollisionFilter);
    static const hkClass &staticClass();
    hknpGroupCollisionFilter(hkFinishLoadedObjectFlag flag) : hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16> >(flag) {}
    hknpGroupCollisionFilter() { m_type = TYPE_GROUP; }
    static const hkInternalClassMember Members[];
};

#include "havok/physics/physics/collide/filter/group/hknpgroupcollisionfilter.inl"
