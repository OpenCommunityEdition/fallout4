#include <float.h>
#include "bsanimation/bsspeedsampledata.h"

BSSpeedSampleStateData::BSSpeedSampleStateData() : iState(-1), fDirectionMin(FLT_MAX), fDirectionMax(-FLT_MAX), fInputSpeedMin(FLT_MAX),
                                               fInputSpeedMax(-FLT_MAX) {}

#ifdef BETAVERSION
BSSpeedSampleStateData &BSSpeedSampleStateData::operator=(const BSSpeedSampleStateData &arCopyFrom) {
    arCopyFrom.DirSampleA.CopyTo(DirSampleA);
    iState = arCopyFrom.iState;
    fDirectionMin = arCopyFrom.fDirectionMin;
    fDirectionMax = arCopyFrom.fDirectionMax;
    fInputSpeedMin = arCopyFrom.fInputSpeedMin;
    fInputSpeedMax = arCopyFrom.fInputSpeedMax;
    return *this;
}

BSSpeedSampleStateData::DirectionSampleData &BSSpeedSampleStateData::DirectionSampleData::operator=(const BSSpeedSampleStateData::DirectionSampleData &arCopyFrom) {
    arCopyFrom.SpeedSampleA.CopyTo(SpeedSampleA);
    fDirection = arCopyFrom.fDirection;
    return *this;
}
#endif
