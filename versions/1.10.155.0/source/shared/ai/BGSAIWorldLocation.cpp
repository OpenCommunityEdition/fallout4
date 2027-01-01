#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/ai/bgsaiworldlocation.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BGSAIWorldLocation::~BGSAIWorldLocation() {
}

void BGSAIWorldLocation::RecycleChildren() const {
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BGSAIWorldLocation::GetAsRef() const {
    return BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(BSUntypedPointerHandle<21, 5>::hNull);
}

bool BGSAIWorldLocation::IsSpherical() const {
    return true;
}

bool BGSAIWorldLocation::IsValid() const {
    if (const_cast<BGSAIWorldLocation *>(this)->GetWorldSpace() || const_cast<BGSAIWorldLocation *>(this)->GetParentCell())
        return true;
    return false;
}

float BGSAIWorldLocation::GetOuterBoundRadius() const {
    return const_cast<BGSAIWorldLocation *>(this)->GetRadius();
}

bool BGSAIWorldLocation::IsAirborne() const {
    return false;
}

float BGSAIWorldLocation::GetHeight() const {
    return const_cast<BGSAIWorldLocation *>(this)->GetRadius();
}

void BGSAIWorldLocation::SaveLocation(const IAIWorldLocation *apLocation, BGSSaveFormBuffer *apSaveGameBuffer) {
    bool bhasLocation = apLocation != 0;
    if (1 == 1)
        apSaveGameBuffer->SaveData(&bhasLocation, 1, 0);
    else
        apSaveGameBuffer->SaveDataEndian(&bhasLocation, 1, 1, 0);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(const_cast<IAIWorldLocation *>(apLocation)->QType().QString(), 0);
        const_cast<IAIWorldLocation *>(apLocation)->SaveGame(apSaveGameBuffer);
    }
}
