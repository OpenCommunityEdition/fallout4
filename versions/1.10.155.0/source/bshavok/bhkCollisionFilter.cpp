#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bssystem/bsfixedstring.h"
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

void bhkCollisionFilter::SetMultiLayerCollision(COL_LAYER aeA, unsigned __int64 auiLayerBits) {
    unsigned __int64 uilayerAFlag = 1;
    unsigned __int64 uicurrentFlag = uilayerAFlag << aeA;
    iLayerFlagA[aeA] = auiLayerBits;
    unsigned __int64 *bits = iLayerFlagA;
    unsigned __int64 count = 47;
    do {
        if (auiLayerBits & uilayerAFlag)
            *bits |= uicurrentFlag;
        else
            *bits &= ~uicurrentFlag;
        uilayerAFlag += uilayerAFlag;
        ++bits;
        --count;
    } while (count);
}

bool bhkCollisionFilter::FindLayerByName(const BSFixedString &arName, COL_LAYER &areLayerValue) const {
    bool bfound = false;
    for (unsigned int ui = 0; ui < 64 && !bfound; ++ui) {
        if (operator==(arName, LayerNameA[ui])) {
            bfound = true;
            areLayerValue = static_cast<COL_LAYER>(ui);
        }
    }
    return bfound;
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
