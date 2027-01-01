#include "bscore/bstarray.h"
#include "bsmusic/bsimusictrack.h"
#include "bsmusic/bsimusictype.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"

namespace {

void UnPackPriorityAndDucking(unsigned int auiValue, unsigned char &aucPriority, unsigned short &ausDucking) {
    aucPriority = static_cast<unsigned char>(auiValue);
    ausDucking = static_cast<unsigned short>(auiValue >> 16);
}

}  // namespace

void BGSMusicType::DoUpdate() {
    unsigned int repeatFlag = 1;
    unsigned int completedFlag = 16;
    if (TracksA.QEmpty()) {
        SetTypeStatus(BSIMusicTrack::MS_FINISHED);
        return;
    }
    if (eTypeStatus != BSIMusicTrack::MS_FINISHING && eTypeStatus != BSIMusicTrack::MS_FINISHED
        && (&TracksA.GetFirst())[uiCurrentTrackIndex]->GetStatus() == BSIMusicTrack::MS_FINISHED) {
        if (!GetFlag(repeatFlag)) {
            SetTypeStatus(BSIMusicTrack::MS_INACTIVE);
        } else {
            uiFlags |= completedFlag;
            SetTypeStatus(BSIMusicTrack::MS_FINISHED);
        }
    } else if (QFinishing())
        SetTypeStatus((&TracksA.GetFirst())[uiCurrentTrackIndex]->GetStatus());
    (&TracksA.GetFirst())[uiCurrentTrackIndex]->Update();
}

void BGSMusicType::DoApplyDuckingAttenuation(unsigned short ausDucking) {
    if (uiCurrentTrackIndex < TracksA.QSize())
        (&TracksA.GetFirst())[uiCurrentTrackIndex]->ApplyDuckingAttenuation(ausDucking);
}

void BGSMusicType::DoClearDucking() {
    if (uiCurrentTrackIndex < TracksA.QSize())
        (&TracksA.GetFirst())[uiCurrentTrackIndex]->ClearDucking();
}

void BGSMusicType::DoFinish(bool abImmediate) {
    if (uiCurrentTrackIndex < TracksA.QSize()) {
        BSIMusicTrack *pTrack = (&TracksA.GetFirst())[uiCurrentTrackIndex];
        pTrack->Finish(abImmediate, fFadeTime);
        if (abImmediate) {
            SetTypeStatus(BSIMusicTrack::MS_FINISHED);
            return;
        }
        BSIMusicTrack *pPlaying = (&TracksA.GetFirst())[uiCurrentTrackIndex];
        SetTypeStatus(pPlaying->GetStatus());
    } else {
        SetTypeStatus(BSIMusicTrack::MS_FINISHED);
    }
}

#ifndef BETAVERSION
bool BGSMusicType::SetFormEditorID(const char *apString) {
    cFormEditorID << apString;
    return true;
}
#endif
