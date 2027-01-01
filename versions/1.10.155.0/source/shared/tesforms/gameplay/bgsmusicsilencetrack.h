#pragma once
#include "shared/tesforms/gameplay/bgsmusictrack.h"

class TESFile;

class BGSMusicSilenceTrack : public BGSMusicTrack {
public:
    static unsigned int GetTrackTypeS();
    BGSMusicSilenceTrack() : fDuration(0.0f), uiPlayTime(0), uiPauseTime(0) {}
    virtual void Load(TESFile *apFile);
private:
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool, float);
    virtual unsigned int GetType() const { return GetTrackTypeS(); }
    virtual float GetDurationImpl() const { return fDuration; }
    float fDuration;
    unsigned __int64 uiPlayTime;
    unsigned __int64 uiPauseTime;
};
