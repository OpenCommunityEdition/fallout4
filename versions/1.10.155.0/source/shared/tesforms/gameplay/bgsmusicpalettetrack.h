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
    virtual void Load(TESFile *apFile);
    virtual void InitItem(TESForm *apOwner);
private:
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool abImmediate, float afFadeTime);
    virtual unsigned int GetType() const { return GetTrackTypeS(); }
    virtual float GetDurationImpl() const { return fDuration; }

    template <class Functor>
    void ForEachPlayingSubTrack(Functor &arFunc) {
        for (unsigned int i = 0; i < ucMaxLayerCountC; ++i) {
            if (pPlayingIndexA[i] >= 0)
                arFunc(pLayersA[i][pPlayingIndexA[i]]);
        }
    }

    template <class Functor>
    void ForEachSubTrack(Functor &arFunc) {
        for (unsigned int i = 0; i < ucMaxLayerCountC; ++i)
            pLayersA[i].ForEach(arFunc);
    }

    static const unsigned char ucMaxLayerCountC = 3;
    BSTArray<BSIMusicTrack *, BSTArrayHeapAllocator> pLayersA[3];
    int pPlayingIndexA[3];
    float fDuration;
    float fFadeOutTime;
    unsigned __int64 uiPlayTime;
    unsigned __int64 uiPauseTime;
};
