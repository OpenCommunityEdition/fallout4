#pragma once
#include "shared/tesforms/gameplay/bgsmusictrack.h"

class TESFile;

class BGSMusicSilenceTrack : public BGSMusicTrack {
public:
    static unsigned int GetTrackTypeS();
    BGSMusicSilenceTrack();
    virtual void Load(TESFile * apFile);
private:
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool, float);
    virtual unsigned int GetType() const;
    virtual float GetDurationImpl() const;
    float fDuration;  // 0x18
    unsigned __int64 uiPlayTime;  // 0x20
    unsigned __int64 uiPauseTime;  // 0x28
};
