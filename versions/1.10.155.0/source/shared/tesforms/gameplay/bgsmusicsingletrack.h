#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstarray.h"
#include "bsresource/bsresourceid.h"
#include "shared/tesforms/gameplay/bgsmusictrack.h"
#ifdef BETAVERSION
#include "bssystem/bsfixedstring.h"
#endif

class BSTArrayHeapAllocator;
class TESFile;

class BGSMusicSingleTrack : public BGSMusicTrack {
public:
    struct LoopData {
        LoopData() : fLoopBegin(0.0f), fLoopEnd(0.0f), uiLoopCount(0) {}
        bool operator==(BGSMusicSingleTrack::LoopData &) const;
        bool operator!=(BGSMusicSingleTrack::LoopData &) const;
        float fLoopBegin;
        float fLoopEnd;
        unsigned int uiLoopCount;
    };
    static unsigned int GetTrackTypeS();
    BGSMusicSingleTrack();
    virtual ~BGSMusicSingleTrack();
    virtual void Load(TESFile *apFile);
private:
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool abImmediate, float afFadeTime);
    virtual unsigned int GetType() const { return GetTrackTypeS(); }
    virtual void DoSetDuckingAttenuation(unsigned short ausDucking);
    virtual void DoClearDucking();
    virtual float GetDurationImpl() const;
    bool ShouldPlayFinale() const { return CuePointsA.QSize() != 0 && FinaleID.QFile() != 0; }
#ifdef BETAVERSION
    BSFixedString Filename;
    BSFixedString FinaleName;
#endif
    BSResource::ID TrackID;
    BSResource::ID FinaleID;
    BSTArray<float, BSTArrayHeapAllocator> CuePointsA;
    unsigned int uiNextCuePoint;
    unsigned int uiLoopsRemaining;
    unsigned int uiLastKnownPlaybackPosition;
    BGSMusicSingleTrack::LoopData *pLoopData;
    BSSoundHandle hTrackHandle;
    BSSoundHandle hFinaleHandle;
};
