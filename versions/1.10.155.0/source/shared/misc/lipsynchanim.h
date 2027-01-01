#pragma once
#include "bsaudio/bsexternalaudioio.h"
#include "sdk/facefx/fxsdk/inc/fxphonemeenum.h"
#include "shared/facegen/bsfacegendef.h"
#include "shared/tesforms/character/tesnpcdef.h"
#ifdef BETAVERSION
class BSSoundHandle;
class IDebugText;
class TESObjectREFR;
#endif

class BSIStream;
class BSOStream;
class LipSynchAnim;

struct LipHeader {
    enum LIPHEADERFLAGS {
        LIPCOMPRESSED = 1,
        LIPBIGENDIAN,
        LIPHASGESTURES = 4,
        LIPVARTARGETS = 8,
    };
    unsigned int iVersion;  // 0x0
    unsigned int iSize;  // 0x4
    unsigned int iFlags;  // 0x8
};

class LipSynchAnim {
public:
    LipSynchAnim(unsigned int aiNumFrames, int aiStartingFrame, unsigned int auiNumPhonemeTargets, float * apPhonemeStream, bool abHasGestures);
    LipSynchAnim(unsigned int aiNumFrames, int aiStartingFrame, unsigned int auiNumPhonemeTargets, bool abHasGestures);
    ~LipSynchAnim();
    unsigned int QNumPhonemeTargets() const { return uiNumPhonemeTargets; }
    bool QHasGestures() const;
    static LipSynchAnim * LoadFromFile(const char * apFilename);
    static LipSynchAnim * LoadFromStream(BSIStream & arStream);
private:
    bool SaveToFile(BSOStream * apFilename, bool auiNumTargets, unsigned int abCompress, bool abFacegenDefault) const;
public:
    bool SaveToFile(const char * apFilename, unsigned int auiNumTargets, bool abCompress, bool abFacegenDefault) const;
    unsigned int GetNumFrames() const { return iNumFrames; }
    float GetLength() const { return iNumFrames / 30.0f; }
    bool IsOldVersion() const;
    bool GetPhonemesForTime(float afTime, float * apDest, unsigned int auiNumChannels, SEX aeSex);
    BSExternalAudioIO::ExternalLoad * QVoiceData() { return &VoiceData; }
    const float * GetPhonemeFrame(int aiFrame) const;
    float * GetPhonemeFrame(int aiFrame);
    const float * GetModifierFrame(int aiFrame) const;
    float * GetModifierFrame(int aiFrame);
    float GetModifierValue(BS_FACEGEN_MODIFIER aeModifier) const;
    float GetPhonemeValue(OC3Ent::Face::FxPhoneme aePhoneme) const;
#ifdef BETAVERSION
    unsigned int QCurrentFrame() const { return iCurrentFrame; }
    bool QReportPCapScaleWarning() const { return bReportPCapScaleWarning; }
    void SetReportPCapScaleWarning() { bReportPCapScaleWarning = true; }
#endif
private:
    int QStartingFrame() const { return iStartingFrame; }
    float GetStartingDelay() const {
        if (iStartingFrame < 0)
            return static_cast<float>(-iStartingFrame) * 0.033333335f;
        return 0.0f;
    }
    static LipSynchAnim * Scatter(const char * pBuffer, unsigned int nBufferSize, bool abHasGestures, bool abVariableTargets);
    bool Gather(char * pBuffer, unsigned int nBufferSize, bool abCompress) const;
    static bool Decompress(BSIStream & arStream, char * apDest, unsigned int aiBufferSize, unsigned int aiDecompSize);
    bool Compress(char * pBuffer, unsigned int & nBufferSize) const;
    unsigned int iNumFrames;  // 0x0
    int iStartingFrame;  // 0x4
    unsigned int uiNumPhonemeTargets;  // 0x8
    float ** ppPhonemes;  // 0x10
    float ** ppModifiers;  // 0x18
    float * pPhonemes;  // 0x20
    bool bHasGestures;  // 0x28
#ifdef BETAVERSION
    int iCurrentFrame;  // 0x2c
#endif
    unsigned int uiVersionNumber;  // 0x2c
    BSExternalAudioIO::ExternalLoad VoiceData;  // 0x30
#ifdef BETAVERSION
    bool bReportPCapScaleWarning;  // 0x50
#endif
#ifdef BETAVERSION
public:
    void DisplayDebugText(IDebugText &arDebugText, BSSoundHandle ahCurrentSound, TESObjectREFR *apRef);
#endif
};
