#include "bsaudio/bsisounddescriptor.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/tescondition.h"
#include "shared/tesforms/gameplay/bgssounddescriptor.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/gameplay/bgsstandardsounddef.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bssystem/bsfixedstring.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#endif

extern NiPointer<PlayerCharacter> pPlayer;

#ifdef BETAVERSION
extern BSFixedString freqShiftTag;
extern BSFixedString freqVarTag;
extern BSFixedString statAttVarTag;
extern BSFixedString statAttTag;
extern BSFixedString flagsTag;
extern BSFixedString outputModelTag;
namespace BGSJSONUtil { TESForm *FormFromValue(const Json::Value &, ENUM_FORM_ID); }
#endif

namespace {

bool TestConditions(TESCondition *apConditions) {
    return !apConditions || apConditions->IsTrue(pPlayer, pPlayer);
}

unsigned int PositioningFlagforOutputModel(const BGSSoundOutput *apOutputModel) {
    unsigned int uiflag = 2;
    if (apOutputModel && apOutputModel->QAttenuatesWithDistance())
        uiflag = apOutputModel->QUsesHRTF() ? 1 : 4;
    return uiflag;
}

}  // namespace

BGSStandardSoundDef::BGSStandardSoundDef() : pConditions(0), pOutputModel(0), uiFlags(0), uiLastResolvedTo(0xFFFFFFFF) {}

namespace {

// The loop flags of old files have moved.
void ConvertLoopFlags(unsigned int &aruiFlags) {
    if (aruiFlags & 0x10) {
        aruiFlags ^= 0x10;
        aruiFlags |= 0x800;
    }
    if (aruiFlags & 0x2000000) {
        aruiFlags ^= 0x2000000;
        aruiFlags |= 0x1000;
    }
    if (aruiFlags & 0x4000000) {
        aruiFlags ^= 0x4000000;
        aruiFlags |= 0x2000;
    }
}

}  // namespace

bool BGSStandardSoundDef::DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution> &arResolutionA,
                                         BSISoundDescriptor::ExtraResolutionData *apData) const {
    arResolutionA.SetSize(1);
    return DoResolve(arResolutionA[0], 0.0f, apData);
}

bool BGSStandardSoundDef::DoAudibilityTest(float afDistance) const {
    if (pOutputModel && pOutputModel->GetAudibility(afDistance)) {
        if (pConditions && !pConditions->IsTrue(pPlayer, pPlayer))
            return false;
        return true;
    }
    return false;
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

namespace {

#ifdef BETAVERSION
BSFixedString freqShiftTag("cFrequencyShift");

BSFixedString freqVarTag("cFrequencyVariance");

BSFixedString statAttVarTag("ucdBStaticAttenuationVariance");

BSFixedString statAttTag("usmBStaticAttenuation");

BSFixedString flagsTag("uiFlags");

BSFixedString outputModelTag("pOutputModel");
#endif

}  // namespace

#ifdef BETAVERSION
void BGSStandardSoundDef::SetFromJSON(const Json::Value &arRoot) {
    Playback.Data.cFrequencyShift = arRoot[freqShiftTag.QString()].asUInt();
    Playback.Data.cFrequencyVariance = static_cast<unsigned char>(arRoot[freqVarTag.QString()].asUInt());
    Playback.Data.ucdBStaticAttenuationVariance = static_cast<unsigned char>(arRoot[statAttVarTag.QString()].asUInt());
    Playback.Data.usmBStaticAttenuation = static_cast<unsigned short>(arRoot[statAttTag.QString()].asUInt());
    uiFlags = arRoot[flagsTag.QString()].asUInt();
    pOutputModel = static_cast<BGSSoundOutput *>(BGSJSONUtil::FormFromValue(arRoot[outputModelTag.QString()], NO_FORM));
}
#endif
