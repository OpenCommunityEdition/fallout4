#pragma once
#include "bscore/bstarray.h"
#include "bsmusic/bsimusictrack.h"

class BSTArrayHeapAllocator;

class BSIMusicType {
protected:
    virtual void DoUpdate() = 0;
    virtual void DoPlay() = 0;
    virtual void DoPause() = 0;
    virtual void DoFinish(bool) = 0;
    virtual void DoApplyDuckingAttenuation(unsigned short ausDucking) {}
    virtual void DoClearDucking() {}
    virtual void DoPrepare() {}
public:
    virtual ~BSIMusicType();
protected:
    void SetTypeStatus(BSIMusicTrack::MUSIC_STATUS aeNewStatus) { eTypeStatus = aeNewStatus; }
    bool GetFlag(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }
    void SetFlag(unsigned int auiFlag, bool abValue);
    unsigned int GetFlags() const;
public:
    BSIMusicType();
    unsigned char QPriority() const { return ucPriority; }
    void SetPriority(unsigned char);
    unsigned short QDucksOtherMusicBy() const { return usDucksOtherMusicBy; }
    void SetDucksOtherMusicBy(unsigned short);
    void Update();
    void Prepare();
    void Play();
    void Pause();
    void Finish(bool abImmediate);
    void ApplyDuckingAttenuation(unsigned short ausDucking);
    void ClearDucking();
    bool QInactive() const { return eTypeStatus == BSIMusicTrack::MS_INACTIVE; }
    bool QPlaying() const { return eTypeStatus == BSIMusicTrack::MS_PLAYING; }
    bool QPaused() const { return eTypeStatus == BSIMusicTrack::MS_PAUSED; }
    bool QFinishing() const { return eTypeStatus == BSIMusicTrack::MS_FINISHING; }
    bool QFinished() const { return eTypeStatus == BSIMusicTrack::MS_FINISHED; }
    bool QPlaysOnce() const;
    bool QAbruptTransition() const;
    bool QCycleTracks() const;
    bool QUseTrackOrder() const;
    bool QRemovalQueued() const;
    bool QPlaysOverCurrent() const;
    bool QDoesntQueue() const;
    void SetPlaysOnce(bool);
    void SetAbruptTransition(bool);
    void SetCycleTracks(bool);
    void SetUseTrackOrder(bool);
    void SetRemovalQueued(bool aVal);
    void SetPlaysOverCurrent(bool);
    void SetDoesntQueue(bool);
protected:
    static const unsigned int MST_PLAYS_ONCE;
    static const unsigned int MST_ABRUPT_TRANSITION;
    static const unsigned int MST_CYCLE_TRACKS;
    static const unsigned int MST_USE_TRACK_ORDER;
    static const unsigned int MST_REMOVAL_QUEUED;
    static const unsigned int MST_PLAYS_OVER;
    static const unsigned int MST_DOESNT_QUEUE;
    static const unsigned char MusicPriorityHighestC;
    static const unsigned char MusicPriorityDefaultC;
    static const unsigned char MusicPriorityLowestC;
    unsigned int uiFlags;  // 0x8
    unsigned char ucPriority;  // 0xc
    unsigned char ucPadding;  // 0xd
    unsigned short usDucksOtherMusicBy;  // 0xe
    float fFadeTime;  // 0x10
    unsigned int uiCurrentTrackIndex;  // 0x14
    BSTArray<unsigned int, BSTArrayHeapAllocator> TrackHistoryA;  // 0x18
    BSTArray<BSIMusicTrack *, BSTArrayHeapAllocator> TracksA;  // 0x30
    BSIMusicTrack::MUSIC_STATUS eTypeStatus;  // 0x48
};
