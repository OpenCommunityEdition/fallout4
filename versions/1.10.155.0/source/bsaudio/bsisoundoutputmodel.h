#pragma once

class BSIAudioEffectChain;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;

class BSISoundOutputModel {
public:
    struct BSAttenuationCurvePoint {
        BSAttenuationCurvePoint(float afDistance, float afVolume);
        BSAttenuationCurvePoint();
        float fDistance;  // 0x0
        float fVolume;  // 0x4
    };
    struct BSIAttenuationCharacteristics {
        virtual ~BSIAttenuationCharacteristics();
        virtual float GetMaxDistance() const = 0;
        virtual void GetAttenCurve(BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32> &) const = 0;
        virtual float GetVolumeFromDistance(float) const = 0;
    };
    typedef float OutputChannel[8];
    virtual ~BSISoundOutputModel();
protected:
    virtual bool DoGetUsesHRTF() const = 0;
    virtual bool DoGetHasSpeakerBias() const = 0;
    virtual bool DoGetSpeakerBias(unsigned int, unsigned int, float (&)[8]) const = 0;
    virtual bool DoGetAttenuatesWithDistance() const = 0;
    virtual bool DoGetUseDoppler() const = 0;
    virtual bool DoGetUseSoSDelay() const = 0;
    virtual bool DoGetAudibility(float) const = 0;
    virtual unsigned int DoGetSupportedInputChannels() const = 0;
    virtual const BSISoundOutputModel::BSIAttenuationCharacteristics * DoGetAttenuation() const = 0;
    virtual float DoGetReverbSendLevel() const = 0;
    virtual bool DoGetSupportsMonitor(unsigned int) const = 0;
    virtual unsigned short DoGetStaticAttenuation() const = 0;
    virtual const BSIAudioEffectChain * DoGetEffectChain() const = 0;
    virtual const char * DoGetDebugID() const = 0;
    virtual bool DoGetTryPlayThroughController() const = 0;
public:
    bool GetUsesHRTF() const;
    bool GetHasSpeakerBias() const;
    bool GetAttenuatesWithDistance() const;
    bool GetUseDoppler() const;
    bool GetUseSoSDelay() const;
    bool GetAudibility(float afDistance) const;
    bool GetSpeakerBias(unsigned int auiSrcChannels, unsigned int auiChannel, float (&arLevelA)[8]) const;
    const BSISoundOutputModel::BSIAttenuationCharacteristics * GetAttenuation() const;
    unsigned int GetSupportedInputChannels() const;
    float GetReverbSendLevel() const;
    bool GetSupportsMonitor(unsigned int auiMonitorID) const;
    unsigned short GetStaticAttenuation() const;
    const BSIAudioEffectChain * GetEffectChain() const;
    const char * GetDebugID() const;
    bool GetTryPlayThroughController() const;
    static const unsigned int uiSpeakerIndexFL;
    static const unsigned int uiSpeakerIndexFR;
    static const unsigned int uiSpeakerIndexCen;
    static const unsigned int uiSpeakerIndexLFE;
    static const unsigned int uiSpeakerIndexRL;
    static const unsigned int uiSpeakerIndexRR;
    static const unsigned int uiSpeakerIndexSL;
    static const unsigned int uiSpeakerIndexSR;
    static const unsigned int uiSupportedSpeakers;
};
