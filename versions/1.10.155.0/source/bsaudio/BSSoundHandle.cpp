#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bsiaudioeffect.h"
#include "bsaudio/bsisoundcategory.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bsaudio/bssoundhandle.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace {

bool ValidateHandle(unsigned int auiHandleID) {
    return (auiHandleID != 0xFFFFFFFF) ? true : false;
}

}  // namespace

bool BSSoundHandle::Play() {
    if (iSoundID != 0xFFFFFFFF) {
        eState = 1;
        BSAudioManager::QInstance().Play(iSoundID);
        return true;
    }
    return false;
}

bool BSSoundHandle::PlayAfter(unsigned __int64 aiDelay) {
    if (iSoundID != 0xFFFFFFFF) {
        eState = 1;
        BSAudioManager::QInstance().PlayAfter(iSoundID, aiDelay);
        return true;
    }
    return false;
}

bool BSSoundHandle::Pause() {
    if (iSoundID != 0xFFFFFFFF) {
        eState = 3;
        BSAudioManager::QInstance().Pause(iSoundID);
        return true;
    }
    return false;
}

bool BSSoundHandle::Stop() {
    if (iSoundID != 0xFFFFFFFF) {
        eState = 2;
        BSAudioManager::QInstance().Stop(iSoundID);
        return true;
    }
    return false;
}

bool BSSoundHandle::IsPlaying() const {
    if (iSoundID != 0xFFFFFFFF) {
        if (bAssumeSuccess)
            return (eState == 1) ? true : false;
        return BSAudioManager::QInstance().IsPlaying(iSoundID);
    }
    return false;
}

bool BSSoundHandle::IsPaused() const {
    if (iSoundID != 0xFFFFFFFF) {
        if (bAssumeSuccess)
            return (eState == 3) ? true : false;
        return BSAudioManager::QInstance().IsPaused(iSoundID);
    }
    return false;
}

unsigned int BSSoundHandle::GetSoundType() const {
    if (iSoundID != 0xFFFFFFFF)
        return BSAudioManager::QInstance().GetSoundType(iSoundID);
    return 0;
}

void BSSoundHandle::SetSoundCategory(const BSISoundCategory *apCategory, unsigned short ausTransitionOver) {
    if (iSoundID != 0xFFFFFFFF && apCategory)
        BSAudioManager::QInstance().SetSoundCategory(iSoundID, apCategory, ausTransitionOver);
}

void BSSoundHandle::SetOutputModel(const BSISoundOutputModel *apOutputModel) {
    if (iSoundID != 0xFFFFFFFF && apOutputModel)
        BSAudioManager::QInstance().SetSoundOutputModel(iSoundID, apOutputModel);
}

void BSSoundHandle::SetEffectChain(const BSIAudioEffectChain *apEffectChain) {
    if (iSoundID != 0xFFFFFFFF)
        BSAudioManager::QInstance().SetEffectChain(iSoundID, apEffectChain);
}

void BSSoundHandle::SetReverbIndex(unsigned char aucDesiredReverb) {
    if (iSoundID != 0xFFFFFFFF)
        BSAudioManager::QInstance().SetReverbIndex(iSoundID, aucDesiredReverb);
}

bool BSSoundHandle::SetStaticAttenuation(unsigned short aiStaticAttenuation) {
    if (iSoundID != 0xFFFFFFFF) {
        BSAudioManager::QInstance().SetStaticAttenuation(iSoundID, aiStaticAttenuation);
        return true;
    }
    return false;
}

bool BSSoundHandle::SetVolume(float aiNewVolume) {
    if (iSoundID != 0xFFFFFFFF) {
        BSAudioManager::QInstance().SetVolume(iSoundID, aiNewVolume);
        return true;
    }
    return false;
}

bool BSSoundHandle::FadeVolume(float afTargetVolume, unsigned short ausFadeDurMS, unsigned short ausDuckDurMS,
                               unsigned short ausReturnDurMS) {
    if (iSoundID != 0xFFFFFFFF) {
        BSAudioManager::QInstance().FadeVolume(iSoundID, afTargetVolume, ausFadeDurMS, ausDuckDurMS, ausReturnDurMS);
        return true;
    }
    return false;
}

float BSSoundHandle::GetVolume() const {
    if (iSoundID != 0xFFFFFFFF)
        return BSAudioManager::QInstance().GetVolume(iSoundID);
    return 0.0f;
}

bool BSSoundHandle::SetFrequency(float afNewFrequency) {
    if (iSoundID != 0xFFFFFFFF) {
        BSAudioManager::QInstance().SetFrequency(iSoundID, afNewFrequency);
        return true;
    }
    return false;
}

bool BSSoundHandle::SetFrequencyVariance(unsigned char aiFreqVariance) {
    if (iSoundID != 0xFFFFFFFF) {
        BSAudioManager::QInstance().SetFrequencyVariance(iSoundID, aiFreqVariance);
        return true;
    }
    return false;
}

unsigned __int64 BSSoundHandle::GetDuration() const {
    if (iSoundID != 0xFFFFFFFF)
        return BSAudioManager::QInstance().GetDuration(iSoundID);
    return 0;
}

bool BSSoundHandle::SetPosition(const NiPoint3 &arPos) {
    if (iSoundID != 0xFFFFFFFF) {
        BSAudioManager::QInstance().SetPosition(iSoundID, arPos);
        return true;
    }
    return false;
}

bool BSSoundHandle::SetBeamEnd(const NiPoint3 &arPos) {
    if (iSoundID != 0xFFFFFFFF) {
        BSAudioManager::QInstance().SetBeamEnd(iSoundID, arPos);
        return true;
    }
    return false;
}

bool BSSoundHandle::IsValid() const {
    if (iSoundID != 0xFFFFFFFF)
        return BSAudioManager::QInstance().IsValid(iSoundID);
    return false;
}

bool BSSoundHandle::Release(bool abImmediate) {
    if (iSoundID != 0xFFFFFFFF) {
        BSAudioManager::QInstance().Release(iSoundID, abImmediate);
        iSoundID = 0xFFFFFFFF;
        return true;
    }
    return false;
}

bool BSSoundHandle::NonForwardingRelease(bool abImmediate) {
    if (iSoundID != 0xFFFFFFFF) {
        BSAudioManager::QInstance().NonForwardingRelease(iSoundID, abImmediate);
        iSoundID = 0xFFFFFFFF;
        return true;
    }
    return false;
}

bool BSSoundHandle::FadeTo(unsigned short ausTargetAttenuation, unsigned short ausMilliseconds) {
    if (iSoundID != 0xFFFFFFFF) {
        BSAudioManager::QInstance().FadeTo(iSoundID, ausTargetAttenuation, ausMilliseconds, 0);
        return true;
    }
    return false;
}

bool BSSoundHandle::FadeOutAndRelease(unsigned short ausMilliseconds) {
    if (iSoundID != 0xFFFFFFFF) {
        BSAudioManager::QInstance().FadeTo(iSoundID, 4000, ausMilliseconds, 24);
        iSoundID = 0xFFFFFFFF;
        return true;
    }
    return false;
}

void BSSoundHandle::SetCompletionCallback(void (*apfnCallback)(void *, bool), void *apContext) {
    if (!BSAudioManager::QInstance().IsAudioInitialized() && apfnCallback)
        apfnCallback(apContext, false);
    if (iSoundID != 0xFFFFFFFF)
        BSAudioManager::QInstance().SetCompletionCallback(iSoundID, apfnCallback, apContext);
}

void BSSoundHandle::SetObjectToFollow(NiAVObject *apObj) {
    if (iSoundID != 0xFFFFFFFF && apObj) {
        if (pfnAddMovingSoundCallback)
            pfnAddMovingSoundCallback(apObj);
        BSAudioManager::QInstance().SetObjectToFollow(iSoundID, apObj);
    }
}

void BSSoundHandle::ClearFollowedObject() {
    if (iSoundID != 0xFFFFFFFF)
        BSAudioManager::QInstance().ClearFollowedObject(iSoundID);
}

void BSSoundHandle::Seek(unsigned __int64 aiMilliseconds) {
    if (iSoundID != 0xFFFFFFFF)
        BSAudioManager::QInstance().Seek(iSoundID, aiMilliseconds);
}

unsigned int BSSoundHandle::GetPlaybackPosition() const {
    if (iSoundID != 0xFFFFFFFF)
        return BSAudioManager::QInstance().GetPlaybackPosition(iSoundID);
    return 0;
}

void BSSoundHandle::SetFollowsListener(bool abFollowsListener) {
    if (iSoundID != 0xFFFFFFFF)
        BSAudioManager::QInstance().SetAtListener(iSoundID, abFollowsListener);
}

void BSSoundHandle::SetPriority(unsigned char aiPriority) {
    if (iSoundID != 0xFFFFFFFF)
        BSAudioManager::QInstance().SetPriority(iSoundID, aiPriority);
}

void BSSoundHandle::CloneState(unsigned int auiIDToClone) {
    if (iSoundID != 0xFFFFFFFF)
        BSAudioManager::QInstance().CloneSound(auiIDToClone, iSoundID);
}
