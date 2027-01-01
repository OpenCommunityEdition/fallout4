#pragma once
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/physics2012/utilities/dynamics/savecontactpoints/hkpsavecontactpointsutil.h"

class hkpEntity;
struct hkContainerHeapAllocator;
template <class T> struct hkMapOperations;

namespace {

class hkEntitySelectorAll : public hkpSaveContactPointsUtil::EntitySelector {
public:
    virtual unsigned int isEntityOk(const hkpEntity *);
};

class hkEntitySelectorListed : public hkpSaveContactPointsUtil::EntitySelector {
public:
    hkEntitySelectorListed(hkpEntity **, int);
    virtual unsigned int isEntityOk(const hkpEntity *);
private:
    hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator> m_map;
};

}  // namespace `anonymous-namespace'
