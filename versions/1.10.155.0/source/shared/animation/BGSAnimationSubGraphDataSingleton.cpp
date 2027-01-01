#include "shared/animation/bgsanimationsubgraphdatasingleton.local.h"

bool RaceSubGraphData::QInUse() const {
    return ucUseCount > 0;
}

void RaceSubGraphData::IncrementUseCount() {
    ++ucUseCount;
}
