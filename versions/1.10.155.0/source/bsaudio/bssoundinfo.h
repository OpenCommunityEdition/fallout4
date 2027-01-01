#pragma once

class BSSoundInfo;

class BSSoundInfo {
    BSSoundInfo(const BSSoundInfo &);
public:
    BSSoundInfo() :
        pNext(0),
        uiDuration(0),
        fFrequency(0.0f),
        fVolume(0.0f),
        iID(0),
        uiSoundType(0),
        uiPlaybackPositionMS(0),
        bIsPlaying(false),
        bIsPaused(false) {
    }
    unsigned int GetID() const { return iID; }
    float GetFrequency() const;
    float GetVolume() const { return fVolume; }
    unsigned int GetType() const { return uiSoundType; }
    unsigned __int64 GetDuration() const { return uiDuration; }
    bool IsPlaying() const { return bIsPlaying; }
    bool IsPaused() const { return bIsPaused; }
    unsigned int QPlaybackPositionMilliseconds() const { return uiPlaybackPositionMS; }
    bool IsClear() const;
    void Clear() { iID = 0; }
    void Set(unsigned int aiID, float afFreq, float afVol, unsigned int auiType, unsigned int auiDuration, bool abIsPlaying, bool abIsPaused, unsigned int auiCurrentPlayPosition) {
        fFrequency = afFreq;
        fVolume = afVol;
        uiSoundType = auiType;
        iID = aiID;
        uiDuration = auiDuration;
        uiPlaybackPositionMS = auiCurrentPlayPosition;
        bIsPlaying = abIsPlaying;
        bIsPaused = abIsPaused;
    }
    BSSoundInfo * GetNext() const { return pNext; }
    void SetNext(BSSoundInfo * apNext) { pNext = apNext; }
private:
    BSSoundInfo & operator=(const BSSoundInfo &);
    static const unsigned int uiInvalidIDC;
public:
    static const BSSoundInfo InvalidSoundInfoC;
private:
    BSSoundInfo * pNext;  // 0x0
    unsigned __int64 uiDuration;  // 0x8
    float fFrequency;  // 0x10
    float fVolume;  // 0x14
    unsigned int iID;  // 0x18
    unsigned int uiSoundType;  // 0x1c
    unsigned int uiPlaybackPositionMS;  // 0x20
    bool bIsPlaying;  // 0x24
    bool bIsPaused;  // 0x25
};
