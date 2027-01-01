#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/physics/physics/collide/filter/pair/hknppaircollisionfilter.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/hknptypes.h"

hknpPairCollisionFilter::hknpPairCollisionFilter(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                 hknpCollisionFilter(aFinishLoadedObjectFlag), m_childFilter(aFinishLoadedObjectFlag) {}

void hknpPairCollisionFilter::clearAll() {
    m_disabledPairs.clear();
}

bool hknpPairCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum aeEnum, unsigned char aucValue) const {
    return !m_childFilter || m_childFilter->isCollisionEnabled(aeEnum, aucValue);
}

bool hknpPairCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum aeEnum, const hknpQueryFilterData &arHknpQueryFilterData,
                                                 const hknpBody &arHknpBody) const {
    return !m_childFilter || m_childFilter->isCollisionEnabled(aeEnum, arHknpQueryFilterData, arHknpBody);
}

bool hknpPairCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum aeEnum, bool abValue,
                                                 const hknpCollisionFilter::FilterInput &arFilterInput,
                                                 const hknpCollisionFilter::FilterInput &arFilterInput2) const {
    return !m_childFilter || m_childFilter->isCollisionEnabled(aeEnum, abValue, arFilterInput, arFilterInput2);
}
