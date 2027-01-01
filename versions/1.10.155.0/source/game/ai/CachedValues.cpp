#include "game/ai/cachedvalues.h"

void CachedValues::Copy(CachedValues *apSource) {
    if (apSource) {
        fCachedRadius = apSource->fCachedRadius;
        fCachedWidth = apSource->fCachedWidth;
        fCachedLength = apSource->fCachedLength;
        fCachedForwardLength = apSource->fCachedForwardLength;
        fCachedDPS = apSource->fCachedDPS;
        fCachedEyeLevel = apSource->fCachedEyeLevel;
        fCachedWalkSpeed = apSource->fCachedWalkSpeed;
        fCachedRunSpeed = apSource->fCachedRunSpeed;
        fCachedJogSpeed = apSource->fCachedJogSpeed;
        fCachedFastWalkSpeed = apSource->fCachedFastWalkSpeed;
        uiBooleanValues = apSource->uiBooleanValues;
        iFlags = apSource->iFlags;
    }
}

void CachedValueData::Copy(CachedValueData &arFrom) {
    bDirty = arFrom.bDirty;
    fValue = arFrom.fValue;
}
