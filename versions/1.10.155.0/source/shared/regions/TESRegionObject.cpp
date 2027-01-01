#include <math.h>
#include "shared/regions/tesregionobject.h"

void TESRegionObject::SetSink(float afSink) {
    Data.fSinkBase = afSink;
}

void TESRegionObject::SetSinkVariance(float afSinkVariance) {
    Data.fSinkVariance = fabsf(afSinkVariance);
}

void TESRegionObject::GetAngleVariances(short &asX, short &asY, short &asZ) const {
    asX = Data.sXAngleVariance;
    asY = Data.sYAngleVariance;
    asZ = Data.sZAngleVariance;
}
