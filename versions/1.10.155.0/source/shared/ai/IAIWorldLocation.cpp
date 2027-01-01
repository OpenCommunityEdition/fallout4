#include "bssystem/bsfixedstring.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/ai/iaiworldlocation.h"

namespace IAIWorldLocationSaveLoadUtils {

void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer, const IAIWorldLocation *apLocation) {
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

}  // namespace IAIWorldLocationSaveLoadUtils
