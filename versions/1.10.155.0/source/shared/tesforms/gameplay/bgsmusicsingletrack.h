#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstarray.h"
#include "bsresource/bsresourceid.h"
#include "shared/tesforms/gameplay/bgsmusictrack.h"

class BSTArrayHeapAllocator;
class TESFile;

class BGSMusicSingleTrack : public BGSMusicTrack {
public:
    struct LoopData {
        LoopData();
        bool operator==(BGSMusicSingleTrack::LoopData &) const;
        bool operator!=(BGSMusicSingleTrack::LoopData &) const;
        float fLoopBegin;  // 0x0
        float fLoopEnd;  // 0x4
        unsigned int uiLoopCount;  // 0x8
    };
    static unsigned int GetTrackTypeS();
    BGSMusicSingleTrack();
    virtual ~BGSMusicSingleTrack();
    virtual void Load(TESFile * apFile);
private:
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool abImmediate, float afFadeTime);
    virtual unsigned int GetType() const;
    virtual void DoSetDuckingAttenuation(unsigned short ausDucking);
    virtual void DoClearDucking();
    virtual float GetDurationImpl() const;
    bool ShouldPlayFinale() const;
    BSResource::ID TrackID;  // 0x18
    BSResource::ID FinaleID;  // 0x24
    BSTArray<float, BSTArrayHeapAllocator> CuePointsA;  // 0x30
    unsigned int uiNextCuePoint;  // 0x48
    unsigned int uiLoopsRemaining;  // 0x4c
    unsigned int uiLastKnownPlaybackPosition;  // 0x50
    BGSMusicSingleTrack::LoopData * pLoopData;  // 0x58
    BSSoundHandle hTrackHandle;  // 0x60
    BSSoundHandle hFinaleHandle;  // 0x68
};
