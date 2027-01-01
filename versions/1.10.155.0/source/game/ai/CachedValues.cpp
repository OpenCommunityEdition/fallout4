#include "bscore/bstarray.h"
#include "game/ai/cachedvalues.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/actorvalue.h"

CachedValues::CachedValues() : fCachedRadius(-1.0f), fCachedWidth(-1.0f), fCachedLength(-1.0f), fCachedForwardLength(-1.0f),
                           fCachedDPS(-1.0f), fCachedEyeLevel(-1.0f), fCachedWalkSpeed(0.0f), fCachedRunSpeed(0.0f), fCachedJogSpeed(0.0f),
                           fCachedFastWalkSpeed(0.0f), uiBooleanValues(0), iFlags(0) {
    pActorValueCache.SetSize(ActorValue::QFullCacheCount());
    pPermanentActorValueCache.SetSize(ActorValue::QPermanentCacheCount());
}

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

void CachedValueData::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(this, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&bDirty, 1, 1);
}

void CachedValueData::Copy(CachedValueData &arFrom) {
    bDirty = arFrom.bDirty;
    fValue = arFrom.fValue;
}

float CachedValues::GetCachedActorValue(const ActorValueInfo &arInfo) {
    if (arInfo.QFullCacheIndex() >= 0)
        return pActorValueCache[arInfo.QFullCacheIndex()].QValue();
    return 0.0f;
}

float CachedValues::GetCachedPermanentActorValue(const ActorValueInfo &arInfo) {
    if (arInfo.QPermanentCacheIndex() >= 0)
        return pPermanentActorValueCache[arInfo.QPermanentCacheIndex()].QValue();
    return 0.0f;
}
