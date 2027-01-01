#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bsgamesound.h"
#include "bsaudio/bsisoundcategory.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#endif

namespace BSAudioUtil { short AmplitudeToMillibels(float afAmplitude); }

void BSGameSound::Play() {
    PlayImpl();
}

void BSGameSound::Stop(bool abImmediate) {
    uiStateFlags &= ~GSF_INAUDIBLE_STOP;
    StopImpl(abImmediate);
}

void BSGameSound::SetEmitterPosition(const NiPoint3 &arPosition) {
    BackupPosition = arPosition;
    SetEmitterPositionImpl(arPosition);
}

void BSGameSound::GetEmitterPosition(NiPoint3 &arPosition) const {
    GetEmitterPositionImpl(arPosition);
}

unsigned short BSGameSound::Calc2DAttenuation() const {
    float fcurrVol = FLT_MAX;
    float fresult = 1e-05f;
    bool bResult = pOutputModel && const_cast<BSISoundOutputModel *>(pOutputModel)->GetAttenuatesWithDistance();
    if (bResult)
        fcurrVol = const_cast<BSISoundOutputModel::BSIAttenuationCharacteristics *>(const_cast<BSISoundOutputModel *>(pOutputModel)->GetAttenuation())->GetMaxDistance();
    if (fcurrVol > fDistanceToListener && pOutputModel && const_cast<BSISoundOutputModel *>(pOutputModel)->GetAttenuatesWithDistance())
        fresult = const_cast<BSISoundOutputModel::BSIAttenuationCharacteristics *>(const_cast<BSISoundOutputModel *>(pOutputModel)->GetAttenuation())->GetVolumeFromDistance(fDistanceToListener);
    return -static_cast<int>(BSAudioUtil::AmplitudeToMillibels(fresult));
}

float BSGameSound::GetMaxDistance() const {
    if (pOutputModel && const_cast<BSISoundOutputModel *>(pOutputModel)->GetAttenuatesWithDistance())
        return const_cast<BSISoundOutputModel::BSIAttenuationCharacteristics *>(const_cast<BSISoundOutputModel *>(pOutputModel)->GetAttenuation())->GetMaxDistance();
    return FLT_MAX;
}

bool BSGameSound::OpenResult(bool abResult) {
    unsigned int flags = uiStateFlags;
    if (abResult)
        flags |= 8;
    else
        flags &= ~0x8;
    flags &= ~0x1;
    flags |= 4;
    uiStateFlags = flags;
    if (!abResult) {
        flags |= 0x400;
        uiStateFlags = flags;
    }
    return abResult;
}

bool BSGameSound::IsInCategory(const BSISoundCategory *apCategory, bool abExclusive) const {
    return pCategory && pCategory->Matches(apCategory, abExclusive);
}

float BSGameSound::CalcEffectiveVolumeAmplitude() const {
    return powf(10.0f, static_cast<float>(CalcEffectiveVolumeMillibels()) * 0.0005f);
}

short BSGameSound::CalcEffectiveVolumeMillibels() const {
    float feffectiveVolume = BSAudioManager::QInstance().GetMasterVolume() * fCurrentVolume;
    unsigned short uimodelAttenuation = 0;
    if (pCategory) {
        feffectiveVolume *= const_cast<BSISoundCategory *>(pCategory)->GetCategoryVolume();
        if (!BSAudioManager::QInstance().CategoryAttenOverride(*this, uimodelAttenuation))
            uimodelAttenuation = const_cast<BSISoundCategory *>(pCategory)->GetCategoryAttenuation(BSISoundCategoryUtils::EnumCount);
    }
    int imillibels = BSAudioUtil::AmplitudeToMillibels(feffectiveVolume);
    unsigned short uscategoryAtten = !pOutputModel ? 0 : const_cast<BSISoundOutputModel *>(pOutputModel)->GetStaticAttenuation();
    imillibels -= usSystemAttenuation + usFaderAttenuation + usStaticAttenuation + uscategoryAtten + uimodelAttenuation;
    if (Is3DSound() || Is2DRadiusSound())
        imillibels -= usDistanceAttenuation;
    if (imillibels > 0)
        return 0;
    return imillibels < -10000 ? -10000 : imillibels;
}

bool BSGameSound::Is2DRadiusSound() const {
    bool bResult = uiSoundTypeFlags & 4 ? true : false;
    if (pOutputModel)
        bResult = const_cast<BSISoundOutputModel *>(pOutputModel)->GetAttenuatesWithDistance()
            && const_cast<BSISoundOutputModel *>(pOutputModel)->GetHasSpeakerBias();
    return bResult;
}

bool BSGameSound::Is3DSound() const {
    bool bresult = static_cast<unsigned char>(uiSoundTypeFlags) & 1 ? true : false;
    if (pOutputModel)
        bresult = const_cast<BSISoundOutputModel *>(pOutputModel)->GetAttenuatesWithDistance()
            && const_cast<BSISoundOutputModel *>(pOutputModel)->GetUsesHRTF();
    return bresult;
}

void BSGameSound::OutputModelChangedImpl() {}

void BSGameSound::StartSyncedPlayback(BSGameSound &arBossSound) {
    StartSyncedPlaybackImpl(arBossSound);
}

void BSGameSound::StopSyncedPlayback(BSGameSound &arBossSound) {
    StopSyncedPlaybackImpl(arBossSound);
}

#ifdef BETAVERSION
unsigned int BSGameSound::GetChannels() const {
    return 0;
}

void BSGameSound::GetOutputMatrix(BSScrapArray<float> &arScrapArray) const {}
#endif
