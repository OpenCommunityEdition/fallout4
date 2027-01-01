#pragma once
#include "bsmusic/bsimusictrack.h"
#include "shared/formcomponents/tesform.h"

class BGSMusicTrack;
class TESFile;

class BGSMusicTrackFormWrapper : public TESForm, public BSIMusicTrack {
public:
    BGSMusicTrackFormWrapper();
    virtual ~BGSMusicTrackFormWrapper();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
protected:
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool abImmediate, float afFadeTime);
    virtual float GetDurationImpl() const;
    virtual unsigned int GetType() const;
    virtual bool TestCanPlay() const;
    virtual BSIMusicTrack::MUSIC_STATUS GetMusicStatus() const;
    virtual void DoSetDuckingAttenuation(unsigned short ausDucking);
    virtual void DoClearDucking();
private:
    BGSMusicTrack * pTrackImpl;  // 0x30
};
