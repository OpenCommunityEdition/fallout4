#include "bsaudio/bsisounddescriptor.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/tescondition.h"
#include "shared/tesforms/gameplay/bgssounddescriptor.h"
#include "shared/tesforms/gameplay/bgsstandardsounddef.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern NiPointer<PlayerCharacter> pPlayer;

namespace {

bool TestConditions(TESCondition *apConditions) {
    return !apConditions || apConditions->IsTrue(pPlayer, pPlayer);
}

}  // namespace

BGSStandardSoundDef::BGSStandardSoundDef() : pConditions(0), pOutputModel(0), uiFlags(0), uiLastResolvedTo(0xFFFFFFFF) {}

bool BGSStandardSoundDef::DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution> &arResolutionA,
                                         BSISoundDescriptor::ExtraResolutionData *apData) const {
    arResolutionA.SetSize(1);
    return DoResolve(arResolutionA[0], 0.0f, apData);
}

bool BGSStandardSoundDef::DoGetMultiResolves() const {
    return false;
}

char BGSStandardSoundDef::SoundPlaybackCharacteristics::GetFrequencyShift() const {
    return Data.cFrequencyShift;
}

unsigned char BGSStandardSoundDef::SoundPlaybackCharacteristics::GetFrequencyVariance() const {
    return Data.cFrequencyVariance;
}

unsigned char BGSStandardSoundDef::SoundPlaybackCharacteristics::GetPriority() const {
    return Data.ucPriority;
}

unsigned char BGSStandardSoundDef::SoundPlaybackCharacteristics::GetStaticAttenuationVariancedB() const {
    return Data.ucdBStaticAttenuationVariance;
}

unsigned short BGSStandardSoundDef::SoundPlaybackCharacteristics::GetStaticAttenuation() const {
    return Data.usmBStaticAttenuation;
}

bool BGSStandardSoundDef::DoGetIsLoop() const {
    return (uiFlags & 0x3800) != 0;
}
