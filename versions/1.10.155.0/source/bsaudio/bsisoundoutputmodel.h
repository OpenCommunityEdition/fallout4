#pragma once

class BSIAudioEffectChain;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;

class BSISoundOutputModel {
public:
    struct BSAttenuationCurvePoint {
        BSAttenuationCurvePoint(float afDistance, float afVolume) : fDistance(afDistance), fVolume(afVolume) {}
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
    bool GetUsesHRTF() const { return DoGetUsesHRTF(); }
    bool GetHasSpeakerBias() const { return DoGetHasSpeakerBias(); }
    bool GetAttenuatesWithDistance() const { return DoGetAttenuatesWithDistance(); }
    bool GetUseDoppler() const { return DoGetUseDoppler(); }
    bool GetUseSoSDelay() const { return DoGetUseSoSDelay(); }
    bool GetAudibility(float afDistance) const { return DoGetAudibility(afDistance); }
    bool GetSpeakerBias(unsigned int auiSrcChannels, unsigned int auiChannel, float (&arLevelA)[8]) const;
    const BSISoundOutputModel::BSIAttenuationCharacteristics * GetAttenuation() const { return DoGetAttenuation(); }
    unsigned int GetSupportedInputChannels() const;
    float GetReverbSendLevel() const { return DoGetReverbSendLevel(); }
    bool GetSupportsMonitor(unsigned int auiMonitorID) const { return DoGetSupportsMonitor(auiMonitorID); }
    unsigned short GetStaticAttenuation() const { return DoGetStaticAttenuation(); }
    const BSIAudioEffectChain * GetEffectChain() const { return DoGetEffectChain(); }
    const char * GetDebugID() const { return DoGetDebugID(); }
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
