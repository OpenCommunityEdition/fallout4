#pragma once
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

template <class T>
class hknpGroupCollisionFilterBase : public hknpCollisionFilter {
    // TODO typedef DEPENDENT Mask
    // TODO calcFilterInfo: DEPENDENT calcFilterInfo(DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT)
    // TODO getLayerFromFilterInfo: DEPENDENT getLayerFromFilterInfo(DEPENDENT)
    // TODO setLayer: DEPENDENT setLayer(DEPENDENT, DEPENDENT)
    // TODO getSystemGroupFromFilterInfo: DEPENDENT getSystemGroupFromFilterInfo(DEPENDENT)
    // TODO getSubSystemIdFromFilterInfo: DEPENDENT getSubSystemIdFromFilterInfo(DEPENDENT)
    // TODO getSubSystemDontCollideWithFromFilterInfo: DEPENDENT getSubSystemDontCollideWithFromFilterInfo(DEPENDENT)
    // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
    // TODO operator new: DEPENDENT * operator new(DEPENDENT)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
    // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
    // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
public:
    static const hkClass & staticClass();
    // TODO hknpGroupCollisionFilterBase: DEPENDENT hknpGroupCollisionFilterBase(hkFinishLoadedObjectFlag)
    // TODO hknpGroupCollisionFilterBase: DEPENDENT hknpGroupCollisionFilterBase()
    // TODO enableCollisionsBetween: DEPENDENT enableCollisionsBetween(DEPENDENT, DEPENDENT)
    // TODO disableCollisionsBetween: DEPENDENT disableCollisionsBetween(DEPENDENT, DEPENDENT)
    // TODO enableCollisionsUsingBitfield: DEPENDENT enableCollisionsUsingBitfield(DEPENDENT, DEPENDENT)
    // TODO disableCollisionsUsingBitfield: DEPENDENT disableCollisionsUsingBitfield(DEPENDENT, DEPENDENT)
    // TODO _isCollisionEnabled: DEPENDENT _isCollisionEnabled(DEPENDENT, DEPENDENT)
    // TODO getNewSystemGroup: DEPENDENT getNewSystemGroup()
    // TODO filterBodyPairs: DEPENDENT filterBodyPairs(const hknpWorld &, hknpBodyIdPair *, DEPENDENT)
    // TODO isCollisionEnabled: DEPENDENT isCollisionEnabled(hknpCollisionQueryType::Enum, DEPENDENT, const hknpCollisionFilter::FilterInput &, const hknpCollisionFilter::FilterInput &)
    // TODO isCollisionEnabled: DEPENDENT isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData &, const hknpBody &)
    // TODO isCollisionEnabled: DEPENDENT isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId)
    // TODO isCollisionEnabled: DEPENDENT isCollisionEnabled(hknpCollisionQueryType::Enum, DEPENDENT)
    static const hkInternalClassMember Members[0];
    // TODO m_nextFreeSystemGroup: its type differs between instantiations, such as int
    // TODO m_collisionLookupTable: its type differs between instantiations, such as ?
};

class hknpGroupCollisionFilter : public hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16> > {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpGroupCollisionFilter(hkFinishLoadedObjectFlag);
    hknpGroupCollisionFilter();
    static const hkInternalClassMember Members[0];
};
