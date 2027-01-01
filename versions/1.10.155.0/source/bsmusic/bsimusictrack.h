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
    virtual ~BSIMusicTrack();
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
    BSIMusicTrack();
    void Update();
    void Play();
    void Pause();
    bool CanPlay() const;
    void ApplyDuckingAttenuation(unsigned short ausDucking);
    void ClearDucking();
    void Finish(bool abImmediate, float afFadeTime);
    float GetDuration() const;
    unsigned int GetTrackType() const;
    BSIMusicTrack::MUSIC_STATUS GetStatus() const;
    bool IsInactive() const;
    bool IsPlaying() const;
    bool IsPaused() const;
    bool IsFinishing() const;
    bool IsFinished() const;
protected:
    void SetTrackStatus(BSIMusicTrack::MUSIC_STATUS aeNewStatus) { eTrackStatus = aeNewStatus; }
private:
    BSIMusicTrack::MUSIC_STATUS eTrackStatus;  // 0x8
};
