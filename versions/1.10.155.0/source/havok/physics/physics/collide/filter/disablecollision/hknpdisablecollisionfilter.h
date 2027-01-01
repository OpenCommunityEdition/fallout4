#pragma once
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpBody;
class hknpDisableCollisionFilter;
class hknpWorld;
struct hkInternalClassMember;
struct hknpBodyId;
struct hknpBodyIdPair;
struct hknpQueryFilterData;

class hknpDisableCollisionFilter : public hknpCollisionFilter {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpDisableCollisionFilter(hkFinishLoadedObjectFlag);
    hknpDisableCollisionFilter();
    virtual int filterBodyPairs(const hknpWorld &, hknpBodyIdPair *, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const hknpCollisionFilter::FilterInput &, const hknpCollisionFilter::FilterInput &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData &, const hknpBody &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const;
    static hknpDisableCollisionFilter * getInstancePtr();
    static const hkInternalClassMember Members[0];
    static hknpDisableCollisionFilter g_instance;
};
