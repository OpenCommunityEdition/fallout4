#pragma once
#include "bsaudio/bsaudiodefines.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"

class BSAudioDebugData;
struct BSAudioDebugDataEntry;
class BSGameSound;
class BSISoundCategory;
class BSISoundOutputModel;
class BSTArrayHeapAllocator;
class DebugDataCollector;

struct BSAudioDebugDataEntry {
    BSAudioDebugDataEntry(const BSGameSound &arSnd);
    BSAudioDebugDataEntry();
    const BSISoundOutputModel *pOutputModel;
    const BSISoundCategory *pCategory;
    BSFixedString sDebugID;
    unsigned int uiSoundID;
    unsigned int uiSoundTypeFlags;
    unsigned int uiSize;
    float fLastDist;
    float fMinDist;
    float fMaxDist;
    float fPctPlayed;
    float fVolume;
    unsigned short usStaticAttenuation;
    unsigned short usModelAttenuation;
    unsigned short usSystemAttenuation;
    unsigned short usDistanceAttenuation;
    unsigned short usCategoryAtten;
    bool bPaused;
};

class BSAudioDebugData {
public:
    BSAudioDebugData();
    bool QReady() const;
    void Reset();
    void SetReady();
    void AddSound(BSGameSound &arSnd);
    const BSTArray<BSAudioDebugDataEntry, BSTArrayHeapAllocator> &QSoundArray() const { return SoundArray; }
    BSAudioDebug::DATA_COLLECT_TYPE QDataType() const { return eDataType; }
    void SetDataType(BSAudioDebug::DATA_COLLECT_TYPE aeType) { eDataType = aeType; }
protected:
    BSTArray<BSAudioDebugDataEntry, BSTArrayHeapAllocator> SoundArray;
    BSSpinLock DataReadyLock;
    bool bDataReady;
    BSAudioDebug::DATA_COLLECT_TYPE eDataType;
};

class DebugDataCollector {
public:
    DebugDataCollector(BSAudioDebugData *apData) : pDebugData(apData) {}
    BSContainer::ForEachResult operator()(BSGameSound *apSnd);
    BSContainer::ForEachResult operator()(unsigned int, BSGameSound *);
protected:
    BSAudioDebugData *pDebugData;
};
