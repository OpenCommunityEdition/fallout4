#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkcollisionfilterdefs.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

void bhkCollisionFilter::SetPartCollision(BIPED_PART aeA, BIPED_PART aeB, bool abSet) {
    if (abSet) {
        uiPartFlagA[aeA] |= 1 << aeB;
        uiPartFlagA[aeB] |= 1 << aeA;
    } else {
        uiPartFlagA[aeA] &= ~(1 << aeB);
        uiPartFlagA[aeB] &= ~(1 << aeA);
    }
}

bool bhkCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum queryFilterData, unsigned char body) const {
    return true;
}

bool bhkCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum aeEnum, hknpBodyId aHknpBodyId, hknpBodyId aHknpBodyId2) const {
    return true;
}

bool hknpBSCustomCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum queryFilterData, unsigned char body) const {
    return true;
}

bool hknpBSCustomCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum aeEnum, hknpBodyId aHknpBodyId,
                                                     hknpBodyId aHknpBodyId2) const {
    return true;
}
