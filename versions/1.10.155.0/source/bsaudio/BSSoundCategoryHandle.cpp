#include "bsaudio/bsaudiodefines.h"
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bsisoundcategory.h"
#include "bsaudio/bssoundcategoryhandle.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

BSSoundCategoryHandle::BSSoundCategoryHandle(BSISoundCategory *apCategory) : pCategory(apCategory) {}

void BSSoundCategoryHandle::Pause(bool abExclusive, unsigned short ausFadeOverMS) {
    if (pCategory)
        BSAudioManager::QInstance().CategoryFade(pCategory, abExclusive ? BSISoundCategoryUtils::ExclusivePauseUnpause :
            BSISoundCategoryUtils::BranchPauseUnpause, 4000, ausFadeOverMS);
}

void BSSoundCategoryHandle::Unpause(bool abExclusive, unsigned short ausFadeOverMS) {
    if (pCategory)
        BSAudioManager::QInstance().CategoryFade(pCategory, abExclusive ? BSISoundCategoryUtils::ExclusivePauseUnpause :
            BSISoundCategoryUtils::BranchPauseUnpause, 0, ausFadeOverMS);
}

void BSSoundCategoryHandle::Mute(bool abExclusive, unsigned short ausFadeOverMS) {
    if (pCategory)
        BSAudioManager::QInstance().CategoryFade(pCategory, abExclusive ? BSISoundCategoryUtils::ExclusiveMuteUnmute :
            BSISoundCategoryUtils::BranchMuteUnmute, 4000, ausFadeOverMS);
}

void BSSoundCategoryHandle::Unmute(bool abExclusive, unsigned short ausFadeOverMS) {
    if (pCategory)
        BSAudioManager::QInstance().CategoryFade(pCategory, abExclusive ? BSISoundCategoryUtils::ExclusiveMuteUnmute :
            BSISoundCategoryUtils::BranchMuteUnmute, 0, ausFadeOverMS);
}

void BSSoundCategoryHandle::FadeTo(bool abExclusive, unsigned short ausAttenuationLevel, unsigned short ausFadeOverMS) {
    if (pCategory)
        BSAudioManager::QInstance().CategoryFade(pCategory, abExclusive ? BSISoundCategoryUtils::ExclusiveAtten :
            BSISoundCategoryUtils::BranchAtten, ausAttenuationLevel, ausFadeOverMS);
}

void BSSoundCategoryHandle::SetVolume(float afVolume) {
    if (pCategory) {
        pCategory->SetCategoryVolume(afVolume);
        BSAudioManager::QInstance().ComposeMessage(MVOLUME_LEVELS_CHANGED, 0, 0, 0, 0, NiPoint3::ZERO);
    }
}

void BSSoundCategoryHandle::SetFrequency(float afFrequencyCoeffecient) {
    if (pCategory) {
        pCategory->SetCategoryFrequency(afFrequencyCoeffecient);
        BSAudioManager::QInstance().ComposeMessage(MCATEGORY_MESSAGE, 4, 0, pCategory, 0, NiPoint3::ZERO);
    }
}
