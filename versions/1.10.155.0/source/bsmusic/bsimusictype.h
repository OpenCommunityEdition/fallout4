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
    virtual ~BSIMusicType() {}
#ifdef BETAVERSION
    virtual const char * GetDebugName() const { return "N/A"; }
#endif
protected:
    void SetTypeStatus(BSIMusicTrack::MUSIC_STATUS aeNewStatus) { eTypeStatus = aeNewStatus; }
    bool GetFlag(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }
    void SetFlag(unsigned int auiFlag, bool abValue) {
        if (abValue)
            uiFlags |= auiFlag;
        else
            uiFlags &= ~auiFlag;
    }
    unsigned int GetFlags() const;
public:
    BSIMusicType() :
        uiFlags(0),
        ucPriority(50),
        ucPadding(0),
        usDucksOtherMusicBy(0),
        fFadeTime(0.0f),
        uiCurrentTrackIndex(0),
        eTypeStatus(BSIMusicTrack::MS_INACTIVE) {
    }
    unsigned char QPriority() const { return ucPriority; }
    void SetPriority(unsigned char);
    unsigned short QDucksOtherMusicBy() const { return usDucksOtherMusicBy; }
    void SetDucksOtherMusicBy(unsigned short);
    void Update() { DoUpdate(); }
    void Prepare() { DoPrepare(); }
    void Play() { DoPlay(); }
    void Pause() { DoPause(); }
    void Finish(bool abImmediate) { DoFinish(abImmediate); }
    void ApplyDuckingAttenuation(unsigned short ausDucking) { DoApplyDuckingAttenuation(ausDucking); }
    void ClearDucking() { DoClearDucking(); }
    bool QInactive() const { return eTypeStatus == BSIMusicTrack::MS_INACTIVE; }
    bool QPlaying() const { return eTypeStatus == BSIMusicTrack::MS_PLAYING; }
    bool QPaused() const { return eTypeStatus == BSIMusicTrack::MS_PAUSED; }
    bool QFinishing() const { return eTypeStatus == BSIMusicTrack::MS_FINISHING; }
    bool QFinished() const { return eTypeStatus == BSIMusicTrack::MS_FINISHED; }
    bool QPlaysOnce() const { return ((uiFlags & 1)) ? true : false; }
    bool QAbruptTransition() const { return (uiFlags & 2) ? true : false; }
    bool QCycleTracks() const { return (uiFlags & 4) ? true : false; }
    bool QUseTrackOrder() const { return (uiFlags & 8) ? true : false; }
    bool QRemovalQueued() const { return (uiFlags & 0x10) ? true : false; }
    bool QPlaysOverCurrent() const { return (uiFlags & 0x20) ? true : false; }
    bool QDoesntQueue() const { return (uiFlags & 0x40) ? true : false; }
    void SetPlaysOnce(bool);
    void SetAbruptTransition(bool);
    void SetCycleTracks(bool);
    void SetUseTrackOrder(bool);
    void SetRemovalQueued(bool aVal) {
        if (aVal)
            uiFlags |= 0x10;
        else
            uiFlags &= ~0x10;
    }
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
