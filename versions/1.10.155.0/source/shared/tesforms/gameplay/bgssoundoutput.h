#pragma once
#include "bscore/bstobjectarena.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bscore/bsassert.h"
#include "shared/formcomponents/tesform.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\tesforms\\gameplay\\BGSSoundOutput.h"

class BGSAudioEffectChain;
class BGSSoundOutput;
class BSIAudioEffectChain;
class TESFile;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;

class BGSSoundOutput : public TESForm, public BSISoundOutputModel {
public:
    struct SpeakerArrays {
        enum SOURCE {
            MONO,
            STEREO_BEGIN,
            STEREO_LEFT = 1,
            STEREO_RIGHT,
        };
        SpeakerArrays(const BGSSoundOutput::SpeakerArrays &);
        SpeakerArrays() { memcpy_s(OutputsA, sizeof(OutputsA), defaultA, sizeof(defaultA)); }
        bool operator==(const BGSSoundOutput::SpeakerArrays &) const;
        bool operator!=(const BGSSoundOutput::SpeakerArrays &) const;
        const BGSSoundOutput::SpeakerArrays::SOURCE QArrayIndexForChannel(unsigned int auiSrcChannels, unsigned int auiChannel) const {
            BSASSERT(113, auiSrcChannels <= 2 && auiChannel < 2, "Attempting to get output index for invalid channel");
            SOURCE eindex = MONO;
            if (auiSrcChannels == 2)
                eindex = static_cast<SOURCE>(auiChannel + 1);
            return eindex;
        }
        const unsigned char (&QArrayForChannel(unsigned int auiSrcChannels, unsigned int auiChannel) const)[8] {
            BSASSERT(129, auiSrcChannels <= 2, "Requesting output array for source with too many channels");
            return OutputsA[QArrayIndexForChannel(auiSrcChannels, auiChannel)];
        }
        static const unsigned char defaultA[3][8];
    private:
        unsigned char OutputsA[3][8];
    };
    enum SPEAKER_OUTPUT_MODE {
        USES_HRTF,
        USES_SPEAKER_BIAS,
        COUNT,
    };
    struct DynamicAttenuationCharacteristics : public BSISoundOutputModel::BSIAttenuationCharacteristics {
        struct DataType {
            float fFadeInStart;
            float fFadeInEnd;
            float fFadeOutStart;
            float fFadeOutEnd;
            unsigned char ucFadeInCurveA[4];
            unsigned char ucFadeOutCurveA[4];
        };
        DynamicAttenuationCharacteristics();
        virtual float GetMaxDistance() const;
        virtual void GetAttenCurve(BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint> &arAttenCurveA) const;
        virtual float GetVolumeFromDistance(float afDistance) const;
        bool QUsesFadeInCurve() const { return 0.0f != Data.fFadeInEnd; }
        bool operator!=(const BGSSoundOutput::DynamicAttenuationCharacteristics &) const;
        bool operator==(const BGSSoundOutput::DynamicAttenuationCharacteristics &) const;
        static const unsigned int uiFadePointsCS = 4;
        static const unsigned char ucDefaultFadeInAS[0];
        static const unsigned char ucDefaultFadeOutAS[0];
        BGSSoundOutput::DynamicAttenuationCharacteristics::DataType Data;
    };
    typedef unsigned char SpeakerArray[8];
private:
    BGSSoundOutput(const BGSSoundOutput &);
public:
    BGSSoundOutput();
    virtual ~BGSSoundOutput();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    bool QUsesHRTF() const { return eMode == USES_HRTF; }
    bool QHasSpeakerBias() const { return eMode == USES_SPEAKER_BIAS; }
    bool QAttenuatesWithDistance() const { return uiFlags & 1; }
    bool QCanRumble() const { return (uiFlags >> 1) & 1; }
    bool QUseDoppler() const { return (uiFlags >> 2) & 1; }
    bool QUseSoSDelay() const { return (uiFlags >> 3) & 1; }
    bool QPlayerOPM() const { return (uiFlags >> 4) & 1; }
    const bool QPlayThroughController() const { return (uiFlags & 0x20) ? true : false; }
    bool QVoiceCausesDucking() const { return (uiFlags >> 6) & 1; }
    bool QVoiceAvoidsDucking() const { return (uiFlags >> 7) & 1; }
    unsigned char QReverbSendLevel() const { return (uiFlags >> 24); }
    unsigned short QStaticAttenuation() const;
    void SetMode(BGSSoundOutput::SPEAKER_OUTPUT_MODE aeNewMode) { eMode = aeNewMode; }
    void SetAttenuatesWithDistance(bool);
    void SetCanRumble(bool);
    void SetUseDoppler(bool);
    void SetUseSoSDelay(bool);
    void SetPlayerOPM(bool);
    void SetTryPlayThroughController(bool);
    void SetVoiceCausesDucking(bool);
    void SetVoiceAvoidsDucking(bool);
    void SetReverbSendLevel(unsigned char aNewLevel) {
        uiFlags &= 0xFFFFFF;
        uiFlags |= aNewLevel << 24;
    }
    void SetStaticAttenuation(unsigned short);
    const BGSSoundOutput::DynamicAttenuationCharacteristics *QAttenuation() const;
    float GetMaxAudibleDistance() const { return pAttenuation ? pAttenuation->GetMaxDistance() : FLT_MAX; }
protected:
    virtual bool DoGetUsesHRTF() const;
    virtual bool DoGetHasSpeakerBias() const;
    virtual unsigned int DoGetSupportedInputChannels() const;
    virtual bool DoGetAttenuatesWithDistance() const;
    virtual bool DoGetUseDoppler() const;
    virtual bool DoGetUseSoSDelay() const;
    virtual const BSISoundOutputModel::BSIAttenuationCharacteristics *DoGetAttenuation() const;
    virtual bool DoGetSpeakerBias(unsigned int auiSrcChannels, unsigned int auiChannel, float (&arLevelA)[8]) const;
    virtual bool DoGetAudibility(float afDistance) const;
    virtual float DoGetReverbSendLevel() const;
    virtual bool DoGetSupportsMonitor(unsigned int auiMonitorID) const;
    virtual unsigned short DoGetStaticAttenuation() const;
    virtual const BSIAudioEffectChain *DoGetEffectChain() const;
    virtual const char *DoGetDebugID() const;
    virtual bool DoGetTryPlayThroughController() const;
private:
    BGSSoundOutput &operator=(const BGSSoundOutput &);
    static const unsigned int SOFLAG_MASK = 0xFFFFFF;
    static const unsigned int SOFLAG_ATTENUATES = 1;
    static const unsigned int SOFLAG_CAN_RUMBLE = 2;
    static const unsigned int SOFLAG_USES_DOPPLER = 4;
    static const unsigned int SOFLAG_USES_SOS_DELAY = 8;
    static const unsigned int SOFLAG_PLAYER_OPM = 16;
    static const unsigned int SOFLAG_TRY_PLAY_THROUGH_CONTROLLER = 32;
    static const unsigned int SOFLAG_CAUSES_DUCKING = 64;
    static const unsigned int SOFLAG_AVOIDS_DUCKING = 128;
    static const unsigned int uiMaxSupportedInputChannelsC = 2;
public:
    static const unsigned int uiTypeID = SOPM_ID;
private:
    BGSSoundOutput::DynamicAttenuationCharacteristics *pAttenuation;
    BGSSoundOutput::SpeakerArrays *pSpeakerOutputArrays;
    BGSAudioEffectChain *pEffectChain;
    unsigned int uiFlags;
    BGSSoundOutput::SPEAKER_OUTPUT_MODE eMode;
    unsigned short uiStaticAttenuation;
};
