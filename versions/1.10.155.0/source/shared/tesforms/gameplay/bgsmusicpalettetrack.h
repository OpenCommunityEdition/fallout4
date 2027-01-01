#pragma once
#include "bscore/bstarray.h"
#include "shared/tesforms/gameplay/bgsmusictrack.h"

class BSIMusicTrack;
class BSTArrayHeapAllocator;
class TESFile;
class TESForm;

class BGSMusicPaletteTrack : public BGSMusicTrack {
public:
    static unsigned int GetTrackTypeS();
    BGSMusicPaletteTrack();
    virtual void Load(TESFile * apFile);
    virtual void InitItem(TESForm * apOwner);
private:
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool abImmediate, float afFadeTime);
    virtual unsigned int GetType() const;
    virtual float GetDurationImpl() const;
    static const unsigned char ucMaxLayerCountC;
    BSTArray<BSIMusicTrack *, BSTArrayHeapAllocator> pLayersA[3];  // 0x18
    int pPlayingIndexA[3];  // 0x60
    float fDuration;  // 0x6c
    float fFadeOutTime;  // 0x70
    unsigned __int64 uiPlayTime;  // 0x78
    unsigned __int64 uiPauseTime;  // 0x80
};
