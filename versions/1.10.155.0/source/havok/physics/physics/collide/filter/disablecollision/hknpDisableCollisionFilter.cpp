#include "havok/physics/physics/collide/filter/disablecollision/hknpdisablecollisionfilter.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/hknptypes.h"

hknpDisableCollisionFilter hknpDisableCollisionFilter::g_instance;

hknpDisableCollisionFilter *hknpDisableCollisionFilter::getInstancePtr() {
    return &g_instance;
}

int hknpDisableCollisionFilter::filterBodyPairs(const hknpWorld &arHknpWorld, hknpBodyIdPair *apHknpBodyIdPair, int aiValue) const {
    return 0;
}

bool hknpDisableCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum aeEnum, unsigned char aucValue) const {
    return false;
}

bool hknpDisableCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum aeEnum, hknpBodyId aHknpBodyId,
                                                    hknpBodyId aHknpBodyId2) const {
    return false;
}

bool hknpDisableCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum aeEnum, const hknpQueryFilterData &arHknpQueryFilterData,
                                                    const hknpBody &arHknpBody) const {
    return false;
}

bool hknpDisableCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum aeEnum, bool abValue,
                                                    const hknpCollisionFilter::FilterInput &arFilterInput,
                                                    const hknpCollisionFilter::FilterInput &arFilterInput2) const {
    return false;
}
