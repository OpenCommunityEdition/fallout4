#include "bssystem/bsfixedstring.h"
#include "game/dialogue/dialogueresponse.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"

DialogueResponse::DialogueResponse() : pAnimFaceArchType(0), uiPercent(0), pSpeakerIdle(0), pListenIdle(0), pVoiceSound(0),
                                   bSoundLip(false) {}

void DialogueResponse::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    char pstring[1000];
    apLoadGameBuffer->LoadStringA(pstring);
    cText << pstring;
    apLoadGameBuffer->LoadStringA(pstring);
    strVoice << pstring;
    apLoadGameBuffer->LoadData(&bUseEmotion, 1);
    apLoadGameBuffer->LoadFormID(pSpeakerIdle);
    apLoadGameBuffer->LoadFormID(pListenIdle);
    apLoadGameBuffer->LoadFormID(pVoiceSound);
    apLoadGameBuffer->LoadData(&bSoundLip, 1);
    apLoadGameBuffer->LoadData(&uiPercent, 2);
    apLoadGameBuffer->LoadFormID(pAnimFaceArchType);
    apLoadGameBuffer->LoadData(&bEndonSceneEnd, 1);
}
