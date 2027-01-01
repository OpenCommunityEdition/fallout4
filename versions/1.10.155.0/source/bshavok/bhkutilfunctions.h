#pragma once
#include "bscore/bsscraparray.h"

class bhkPhysicsSystem;

namespace bhkUtilFunctions {

namespace AttachCollisionObjectsMassMode {

enum Enum {
    REBUILD_MASS_PROPERTIES,
    REBUILD_MASS_PROPERTIES_AND_USE_CUMULATIVE_MASS,
    KEEP_MASS_PROPERTIES,
};

}  // namespace AttachCollisionObjectsMassMode

namespace DetachCollisionObjectsMassMode {

enum Enum {
    RESTORE_SYSTEM_MASS,
    KEEP_CURRENT_MASS,
};

}  // namespace DetachCollisionObjectsMassMode

struct SystemIndexData {
    SystemIndexData();
    bhkPhysicsSystem * pOldSystem;  // 0x0
    BSScrapArray<unsigned int> BodyIdxA;  // 0x8
};

}  // namespace bhkUtilFunctions
