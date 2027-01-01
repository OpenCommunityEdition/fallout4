#pragma once

class BSSoundInfo;

class BSSoundInfo {
    BSSoundInfo(const BSSoundInfo &);
public:
    BSSoundInfo();
    unsigned int GetID() const;
    float GetFrequency() const;
    float GetVolume() const;
    unsigned int GetType() const;
    unsigned __int64 GetDuration() const;
    bool IsPlaying() const;
    bool IsPaused() const;
    unsigned int QPlaybackPositionMilliseconds() const;
    bool IsClear() const;
    void Clear();
    void Set(unsigned int aiID, float afFreq, float afVol, unsigned int auiType, unsigned int auiDuration, bool abIsPlaying, bool abIsPaused, unsigned int auiCurrentPlayPosition);
    BSSoundInfo * GetNext() const;
    void SetNext(BSSoundInfo * apNext);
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
