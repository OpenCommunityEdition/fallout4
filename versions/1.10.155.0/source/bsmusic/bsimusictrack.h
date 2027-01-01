#pragma once

class BSIMusicTrack {
public:
    enum MUSIC_STATUS {
        MS_INACTIVE,
        MS_PLAYING,
        MS_PAUSED,
        MS_FINISHING,
        MS_FINISHED,
    };
    virtual ~BSIMusicTrack() {}
protected:
    virtual void DoUpdate() = 0;
    virtual void DoPlay() = 0;
    virtual void DoPause() = 0;
    virtual void DoFinish(bool, float) = 0;
    virtual float GetDurationImpl() const = 0;
    virtual unsigned int GetType() const = 0;
    virtual bool TestCanPlay() const { return true; }
    virtual BSIMusicTrack::MUSIC_STATUS GetMusicStatus() const { return eTrackStatus; }
    virtual void DoSetDuckingAttenuation(unsigned short ausDucking) {}
    virtual void DoClearDucking() {}
public:
    BSIMusicTrack() : eTrackStatus(MS_INACTIVE) {}
    void Update() { DoUpdate(); }
    void Play() { DoPlay(); }
    void Pause() { DoPause(); }
    bool CanPlay() const { return TestCanPlay(); }
    void ApplyDuckingAttenuation(unsigned short ausDucking) { DoSetDuckingAttenuation(ausDucking); }
    void ClearDucking() { DoClearDucking(); }
    void Finish(bool abImmediate, float afFadeTime) { DoFinish(abImmediate, afFadeTime); }
    float GetDuration() const { return GetDurationImpl(); }
    unsigned int GetTrackType() const { return GetType(); }
    BSIMusicTrack::MUSIC_STATUS GetStatus() const { return GetMusicStatus(); }
    bool IsInactive() const;
    bool IsPlaying() const { return GetMusicStatus() == MS_PLAYING; }
    bool IsPaused() const { return GetMusicStatus() == MS_PAUSED; }
    bool IsFinishing() const { return GetMusicStatus() == MS_FINISHING; }
    bool IsFinished() const { return GetMusicStatus() == MS_FINISHED; }
protected:
    void SetTrackStatus(BSIMusicTrack::MUSIC_STATUS aeNewStatus) { eTrackStatus = aeNewStatus; }
private:
    BSIMusicTrack::MUSIC_STATUS eTrackStatus;  // 0x8
};
