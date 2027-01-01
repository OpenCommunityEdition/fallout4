#pragma once
#include "bsaudio/bsisoundoutputmodel.h"
#include "shared/formcomponents/tesform.h"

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
        SpeakerArrays();
        bool operator==(const BGSSoundOutput::SpeakerArrays &) const;
        bool operator!=(const BGSSoundOutput::SpeakerArrays &) const;
        const BGSSoundOutput::SpeakerArrays::SOURCE QArrayIndexForChannel(unsigned int auiSrcChannels, unsigned int auiChannel) const;
        const unsigned char (&QArrayForChannel(unsigned int auiSrcChannels, unsigned int auiChannel))[8] const;
        static const unsigned char defaultA[3][8];
    private:
        unsigned char OutputsA[3][8];  // 0x0
    };
    enum SPEAKER_OUTPUT_MODE {
        USES_HRTF,
        USES_SPEAKER_BIAS,
        COUNT,
    };
    struct DynamicAttenuationCharacteristics : public BSISoundOutputModel::BSIAttenuationCharacteristics {
        struct DataType {
            float fFadeInStart;  // 0x0
            float fFadeInEnd;  // 0x4
            float fFadeOutStart;  // 0x8
            float fFadeOutEnd;  // 0xc
            unsigned char ucFadeInCurveA[4];  // 0x10
            unsigned char ucFadeOutCurveA[4];  // 0x14
        };
        DynamicAttenuationCharacteristics();
        virtual float GetMaxDistance() const;
        virtual void GetAttenCurve(BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32> & arAttenCurveA) const;
        virtual float GetVolumeFromDistance(float afDistance) const;
        bool QUsesFadeInCurve() const;
        bool operator!=(const BGSSoundOutput::DynamicAttenuationCharacteristics &) const;
        bool operator==(const BGSSoundOutput::DynamicAttenuationCharacteristics &) const;
        static const unsigned int uiFadePointsCS;
        static const unsigned char ucDefaultFadeInAS[0];
        static const unsigned char ucDefaultFadeOutAS[0];
        BGSSoundOutput::DynamicAttenuationCharacteristics::DataType Data;  // 0x8
    };
    typedef unsigned char SpeakerArray[8];
private:
    BGSSoundOutput(const BGSSoundOutput &);
public:
    BGSSoundOutput();
    virtual ~BGSSoundOutput();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    bool QUsesHRTF() const;
    bool QHasSpeakerBias() const;
    bool QAttenuatesWithDistance() const;
    bool QCanRumble() const;
    bool QUseDoppler() const;
    bool QUseSoSDelay() const;
    bool QPlayerOPM() const;
    const bool QPlayThroughController() const;
    bool QVoiceCausesDucking() const;
    bool QVoiceAvoidsDucking() const;
    unsigned char QReverbSendLevel() const;
    unsigned short QStaticAttenuation() const;
    void SetMode(BGSSoundOutput::SPEAKER_OUTPUT_MODE aeNewMode);
    void SetAttenuatesWithDistance(bool);
    void SetCanRumble(bool);
    void SetUseDoppler(bool);
    void SetUseSoSDelay(bool);
    void SetPlayerOPM(bool);
    void SetTryPlayThroughController(bool);
    void SetVoiceCausesDucking(bool);
    void SetVoiceAvoidsDucking(bool);
    void SetReverbSendLevel(unsigned char aNewLevel);
    void SetStaticAttenuation(unsigned short);
    const BGSSoundOutput::DynamicAttenuationCharacteristics * QAttenuation() const;
    float GetMaxAudibleDistance() const;
protected:
    virtual bool DoGetUsesHRTF() const;
    virtual bool DoGetHasSpeakerBias() const;
    virtual unsigned int DoGetSupportedInputChannels() const;
    virtual bool DoGetAttenuatesWithDistance() const;
    virtual bool DoGetUseDoppler() const;
    virtual bool DoGetUseSoSDelay() const;
    virtual const BSISoundOutputModel::BSIAttenuationCharacteristics * DoGetAttenuation() const;
    virtual bool DoGetSpeakerBias(unsigned int auiSrcChannels, unsigned int auiChannel, float (&arLevelA)[8]) const;
    virtual bool DoGetAudibility(float afDistance) const;
    virtual float DoGetReverbSendLevel() const;
    virtual bool DoGetSupportsMonitor(unsigned int auiMonitorID) const;
    virtual unsigned short DoGetStaticAttenuation() const;
    virtual const BSIAudioEffectChain * DoGetEffectChain() const;
    virtual const char * DoGetDebugID() const;
    virtual bool DoGetTryPlayThroughController() const;
private:
    BGSSoundOutput & operator=(const BGSSoundOutput &);
    static const unsigned int SOFLAG_MASK;
    static const unsigned int SOFLAG_ATTENUATES;
    static const unsigned int SOFLAG_CAN_RUMBLE;
    static const unsigned int SOFLAG_USES_DOPPLER;
    static const unsigned int SOFLAG_USES_SOS_DELAY;
    static const unsigned int SOFLAG_PLAYER_OPM;
    static const unsigned int SOFLAG_TRY_PLAY_THROUGH_CONTROLLER;
    static const unsigned int SOFLAG_CAUSES_DUCKING;
    static const unsigned int SOFLAG_AVOIDS_DUCKING;
    static const unsigned int uiMaxSupportedInputChannelsC;
public:
    static const unsigned int uiTypeID;
private:
    BGSSoundOutput::DynamicAttenuationCharacteristics * pAttenuation;  // 0x28
    BGSSoundOutput::SpeakerArrays * pSpeakerOutputArrays;  // 0x30
    BGSAudioEffectChain * pEffectChain;  // 0x38
    unsigned int uiFlags;  // 0x40
    BGSSoundOutput::SPEAKER_OUTPUT_MODE eMode;  // 0x44
    unsigned short uiStaticAttenuation;  // 0x48
};
