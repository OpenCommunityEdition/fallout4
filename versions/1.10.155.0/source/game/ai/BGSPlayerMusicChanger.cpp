#include "bsmusic/bsmusicevent.h"
#include "game/ai/bgsplayermusicchanger.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"

void BGSPlayerMusicChanger::Revert() {
    BGSMusicType *target = pLastCellMusic;
    if (target) {
        BSMusicEvent kMusicEvent(target, BSMusicEvent::MMT_REMOVE_IMMEDIATE, "");
        BSMusicEvent::ProcessEvent(kMusicEvent);
        pLastCellMusic = 0;
    }
}

void BGSPlayerMusicChanger::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveFormID(pLastCellMusic, 0);
}
