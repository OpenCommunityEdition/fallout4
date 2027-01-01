#include "bsmusic/bsimusictrack.h"
#include "shared/tesforms/gameplay/bgsmusictrack.h"
#include "shared/tesforms/gameplay/bgsmusictrackformwrapper.h"

BGSMusicTrackFormWrapper::~BGSMusicTrackFormWrapper() {
    BGSMusicTrackFormWrapper::ClearData();
}

void BGSMusicTrackFormWrapper::DoUpdate() {
    pTrackImpl->Update();
}

void BGSMusicTrackFormWrapper::DoPlay() {
    pTrackImpl->Play();
}

void BGSMusicTrackFormWrapper::DoPause() {
    pTrackImpl->Pause();
}

void BGSMusicTrackFormWrapper::DoFinish(bool abImmediate, float afFadeTime) {
    pTrackImpl->Finish(abImmediate, afFadeTime);
}

float BGSMusicTrackFormWrapper::GetDurationImpl() const {
    return pTrackImpl->GetDuration();
}

unsigned int BGSMusicTrackFormWrapper::GetType() const {
    return pTrackImpl->GetTrackType();
}

bool BGSMusicTrackFormWrapper::TestCanPlay() const {
    return pTrackImpl->CanPlay();
}

BSIMusicTrack::MUSIC_STATUS BGSMusicTrackFormWrapper::GetMusicStatus() const {
    return pTrackImpl->GetStatus();
}

void BGSMusicTrackFormWrapper::DoSetDuckingAttenuation(unsigned short ausDucking) {
    pTrackImpl->ApplyDuckingAttenuation(ausDucking);
}

void BGSMusicTrackFormWrapper::DoClearDucking() {
    pTrackImpl->ClearDucking();
}
