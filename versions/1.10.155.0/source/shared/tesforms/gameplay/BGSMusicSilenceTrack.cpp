#include "bsmusic/bsimusictrack.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsmusicsilencetrack.h"
#include "shared/tesforms/gameplay/bgsmusictrack.h"

void BGSMusicSilenceTrack::DoFinish(bool, float) {
    SetTrackStatus(MS_FINISHED);
}

void BGSMusicSilenceTrack::Load(TESFile *apFile) {
    CHUNK_ID chunkid = apFile->GetTESChunk();
    while (chunkid) {
        if (IsConditionChunk(chunkid)) {
            LoadConditions(apFile);
        } else if (chunkid == FLTV_ID)
            apFile->GetChunkData(&fDuration, 4);
        if (!apFile->NextChunk())
            break;
        chunkid = apFile->GetTESChunk();
    }
}
