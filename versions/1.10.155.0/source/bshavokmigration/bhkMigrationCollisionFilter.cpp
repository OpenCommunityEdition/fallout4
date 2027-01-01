#include "bshavokmigration/bhkmigrationcollisionfilter.h"
#include "bshavokmigration/bhkmigrationcollisionfilterdefs.h"

void bhkMigrationCollisionFilter::SetPartCollision(BIPED_PART_MIGRATION aeA, BIPED_PART_MIGRATION aeB, bool abSet) {
    if (abSet) {
        uiPartFlagA[aeA] |= 1 << aeB;
        uiPartFlagA[aeB] |= 1 << aeA;
    } else {
        uiPartFlagA[aeA] &= ~(1 << aeB);
        uiPartFlagA[aeB] &= ~(1 << aeA);
    }
}
