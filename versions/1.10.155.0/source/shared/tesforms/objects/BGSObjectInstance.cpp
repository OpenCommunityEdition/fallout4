#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"

BGSObjectInstance::BGSObjectInstance(const BGSObjectInstance &arCopy) : pObject(arCopy.pObject), spInstanceData(arCopy.spInstanceData) {}

BGSObjectInstance &BGSObjectInstance::operator=(const BGSObjectInstance &arCopy) {
    pObject = arCopy.pObject;
    spInstanceData = arCopy.spInstanceData;
    return *this;
}

void BGSObjectInstance::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    SaveGame(apSaveGameBuffer, apSaveGameBuffer->GetReference(), false);
}

void BGSObjectInstance::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    LoadGame(apLoadGameBuffer, apLoadGameBuffer->GetReference());
}
