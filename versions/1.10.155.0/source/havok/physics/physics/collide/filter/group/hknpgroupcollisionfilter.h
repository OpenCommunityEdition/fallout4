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
};

}  // namespace hknpGroupCollisionFilterTypes

template <class CONFIG>
class hknpGroupCollisionFilterBase : public hknpCollisionFilter {
public:
    typedef unsigned int Mask;
    static unsigned int calcFilterInfo(int, int, int, int);
    static int getLayerFromFilterInfo(unsigned int);
    static int setLayer(unsigned int, int);
    static int getSystemGroupFromFilterInfo(unsigned int);
    static int getSubSystemIdFromFilterInfo(unsigned int);
    static int getSubSystemDontCollideWithFromFilterInfo(unsigned int);
    HK_DECLARE_CLASS_ALLOCATOR(hknpGroupCollisionFilterBase);
    static const hkClass &staticClass();
    hknpGroupCollisionFilterBase(hkFinishLoadedObjectFlag);
    hknpGroupCollisionFilterBase();
    void enableCollisionsBetween(int, int);
    void disableCollisionsBetween(int, int);
    void enableCollisionsUsingBitfield(unsigned int, unsigned int);
    void disableCollisionsUsingBitfield(unsigned int, unsigned int);
    unsigned int _isCollisionEnabled(unsigned int, unsigned int) const;
    int getNewSystemGroup();
    virtual int filterBodyPairs(const hknpWorld &, hknpBodyIdPair *, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const hknpCollisionFilter::FilterInput &, const hknpCollisionFilter::FilterInput &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData &, const hknpBody &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const;
    static const hkInternalClassMember Members[];
    __declspec(align(16)) int m_nextFreeSystemGroup;
    unsigned int m_collisionLookupTable[32];
};

class hknpGroupCollisionFilter : public hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16> > {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpGroupCollisionFilter);
    static const hkClass &staticClass();
    hknpGroupCollisionFilter(hkFinishLoadedObjectFlag);
    hknpGroupCollisionFilter();
    static const hkInternalClassMember Members[];
};
