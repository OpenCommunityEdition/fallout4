#include "bscore/memorymanager.h"
#include "bsmusic/bsimusictrack.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/tescondition.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsmusictrack.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern NiPointer<PlayerCharacter> pPlayer;

BGSMusicTrack::BGSMusicTrack() : pConditions(0) {}

BGSMusicTrack::~BGSMusicTrack() {
    TESCondition *pConditions2 = pConditions;
    delete pConditions2;
}

bool BGSMusicTrack::TestCanPlay() const {
    if (pConditions) {
        if (pPlayer)
            return pConditions->IsTrue(pPlayer, pPlayer);
        return false;
    }
    return true;
}

void BGSMusicTrack::InitItem(TESForm *apOwner) {
    if (pConditions)
        pConditions->InitItem(apOwner);
}

bool BGSMusicTrack::IsConditionChunk(CHUNK_ID aeChunk) {
    return aeChunk == CITC_ID;
}

void BGSMusicTrack::LoadConditions(TESFile *apFile) {
    TESCondition *pConditions2 = pConditions;
    delete pConditions2;
    TESCondition *pCondition = new TESCondition;
    pConditions = pCondition;
    pCondition->LoadCompact(apFile);
}
