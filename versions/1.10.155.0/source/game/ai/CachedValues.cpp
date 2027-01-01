#include "bscore/bstarray.h"
#include "game/ai/cachedvalues.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/ai/actorvalue.h"

namespace { void LoadCachedActorValues(BGSLoadFormBuffer *apLoadGameBuffer, BSTArray<CachedValueData> &arArray, bool abFull); }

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

void CachedValueData::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveData(&fValue, sizeof(fValue), 0);
    apSaveGameBuffer->SaveData(&bDirty, sizeof(bDirty), 0);
}

void CachedValueData::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(this, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&bDirty, 1, 1);
}

void CachedValueData::Copy(CachedValueData &arFrom) {
    bDirty = arFrom.bDirty;
    fValue = arFrom.fValue;
}

void CachedValues::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&iFlags, 4);
    apLoadGameBuffer->LoadData(&uiBooleanValues, 4);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(this), 4);
    apLoadGameBuffer->LoadData(&fCachedWidth, 4);
    apLoadGameBuffer->LoadData(&fCachedLength, 4);
    apLoadGameBuffer->LoadData(&fCachedForwardLength, 4);
    apLoadGameBuffer->LoadData(&fCachedDPS, 4);
    apLoadGameBuffer->LoadData(&fCachedEyeLevel, 4);
    apLoadGameBuffer->LoadData(&fCachedWalkSpeed, 4);
    apLoadGameBuffer->LoadData(&fCachedRunSpeed, 4);
    apLoadGameBuffer->LoadData(&fCachedJogSpeed, 4);
    apLoadGameBuffer->LoadData(&fCachedFastWalkSpeed, 4);
    LoadCachedActorValues(apLoadGameBuffer, pActorValueCache, true);
    LoadCachedActorValues(apLoadGameBuffer, pPermanentActorValueCache, false);
}

float CachedValues::GetCachedActorValue(const ActorValueInfo &arInfo) {
    if (arInfo.QFullCacheIndex() >= 0)
        return pActorValueCache[arInfo.QFullCacheIndex()].QValue();
    return 0.0f;
}

bool CachedValues::IsActorValueDirty(const ActorValueInfo &arInfo) const {
    return arInfo.QFullCacheIndex() >= 0 ? pActorValueCache[arInfo.QFullCacheIndex()].IsDirty() : false;
}

float CachedValues::GetCachedPermanentActorValue(const ActorValueInfo &arInfo) {
    if (arInfo.QPermanentCacheIndex() >= 0)
        return pPermanentActorValueCache[arInfo.QPermanentCacheIndex()].QValue();
    return 0.0f;
}
