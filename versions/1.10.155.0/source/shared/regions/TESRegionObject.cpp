#include <math.h>
#include "shared/regions/tesregionobject.h"
#include "shared/regions/tesregionobjectlist.h"

TESRegionObject::~TESRegionObject() {
    delete pChildren;
}

bool TESRegionObject::SetDensity(float afDensity) {
    if (afDensity >= 0.0f && afDensity <= 100.0f && afDensity != Data.fDensity) {
        Data.fDensity = afDensity;
        ConstrainData();
        return true;
    }
    return false;
}

bool TESRegionObject::SetCluster(unsigned char acCluster) {
    if (acCluster <= 100 && acCluster != Data.cCluster) {
        Data.cCluster = acCluster;
        ConstrainData();
        return true;
    }
    return false;
}

bool TESRegionObject::SetParentRadius(unsigned short asParentRadius) {
    if (asParentRadius >= Data.sGenerateNearRadius && asParentRadius != Data.sParentRadius) {
        Data.sParentRadius = asParentRadius;
        ConstrainData();
        return true;
    }
    return false;
}

bool TESRegionObject::SetGenerateNearRadius(unsigned short asGenerateNearRadius) {
    if (asGenerateNearRadius != Data.sGenerateNearRadius) {
        Data.sGenerateNearRadius = asGenerateNearRadius;
        ConstrainData();
        return true;
    }
    return false;
}

bool TESRegionObject::SetMinimumZ(float afMinimumZ) {
    if (afMinimumZ != Data.fMinimumZ && afMinimumZ <= Data.fMaximumZ) {
        Data.fMinimumZ = afMinimumZ;
        ConstrainData();
        return true;
    }
    return false;
}

bool TESRegionObject::SetMaximumZ(float afMaximumZ) {
    if (afMaximumZ != Data.fMaximumZ && afMaximumZ >= Data.fMinimumZ) {
        Data.fMaximumZ = afMaximumZ;
        ConstrainData();
        return true;
    }
    return false;
}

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
