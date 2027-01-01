#pragma once
#include "bsaudio/bsisounddescriptor.h"
#include "bscore/bstarray.h"
#include "shared/tesforms/gameplay/bgssounddescriptor.h"
#ifdef BETAVERSION
namespace Json { class Value; }
#endif

class BGSSoundOutput;
class BSTArrayHeapAllocator;
class TESCondition;
class TESFile;
class TESForm;
template <class T> class BSScrapArray;
namespace BSResource { struct ID; }

class BGSStandardSoundDef : public BGSSoundDescriptor {
public:
    struct SoundPlaybackCharacteristics : public BSISoundDescriptor::BSIPlaybackCharacteristics {
        struct PlaybackPOD {
            PlaybackPOD() : cFrequencyShift(0), cFrequencyVariance(0) {
                ucPriority = 128;
                ucdBStaticAttenuationVariance = 0;
                usmBStaticAttenuation = 0;
            }
            bool operator!=(const BGSStandardSoundDef::SoundPlaybackCharacteristics::PlaybackPOD &) const;
            bool operator==(const BGSStandardSoundDef::SoundPlaybackCharacteristics::PlaybackPOD &) const;
            char cFrequencyShift;
            unsigned char cFrequencyVariance;
            unsigned char ucPriority;
            unsigned char ucdBStaticAttenuationVariance;
            unsigned short usmBStaticAttenuation;
        };
        SoundPlaybackCharacteristics() {}
        virtual char GetFrequencyShift() const;
        void SetFrequencyShift(char);
        virtual unsigned char GetFrequencyVariance() const;
        void SetFrequencyVariance(unsigned char);
        virtual unsigned char GetPriority() const;
        void SetPriority(unsigned char);
        virtual unsigned char GetStaticAttenuationVariancedB() const;
        void SetStaticAttenuationVariancedB(unsigned char);
        virtual unsigned short GetStaticAttenuation() const;
        void SetStaticAttenuation(unsigned short);
        static const unsigned char ucMillibelsPerDecibelC = 100;
        BGSStandardSoundDef::SoundPlaybackCharacteristics::PlaybackPOD Data;
    };
    BGSStandardSoundDef();
    virtual ~BGSStandardSoundDef();
    virtual void InitItem(TESForm *apOwner);
    virtual void Load(TESFile *apFile);
#ifdef BETAVERSION
    virtual void SetFromJSON(const Json::Value &arRoot);
    virtual void GetJSON(Json::Value &arRoot) const;
#endif
    static unsigned int GetTypeS();
    const BGSSoundOutput *QOutputModel() const { return pOutputModel; }
    void SetOutputModel(BGSSoundOutput *);
    char GetFrequencyShift() const;
    void SetFrequencyShift(char);
    char GetFrequencyVariance() const;
    void SetFrequencyVariance(char);
    unsigned char GetPriority() const;
    void SetPriority(unsigned char);
    unsigned char GetStaticAttenuationVariancedB() const;
    void SetStaticAttenuationVariancedB(unsigned char);
    unsigned short GetStaticAttenuation() const;
    void SetStaticAttenuation(unsigned short);
    unsigned int QFlags() const { return uiFlags; }
    void ClearLoopingFlags();
    void SetSimpleLoop();
    void SetFastEnvelopeLoop();
    void SetSlowEnvelopeLoop();
    bool IsLoop() const { return (uiFlags & 0x3800) != 0; }
    bool IsEnvelopeLoop() const;
    bool IsFastEnvelopeLoop() const;
    bool IsSlowEnvelopeLoop() const;
protected:
    virtual float DoGetMaxAudibleDistance() const;
    virtual bool DoGetIsLoop() const;
    virtual unsigned int DoGetType() const;
    virtual bool DoAudibilityTest(float afDistance) const;
    virtual bool DoResolve(BSISoundDescriptor::Resolution &, float, BSISoundDescriptor::ExtraResolutionData *) const;
    virtual bool DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution> &arResolutionA, BSISoundDescriptor::ExtraResolutionData *apData) const;
    virtual bool DoGetMultiResolves() const;
    unsigned char QBigRumbleSend() const { return static_cast<unsigned char>(uiFlags >> 28) & 0xF; }
    unsigned char QSmallRumbleSend() const { return uiFlags >> 24 & 0xF; }
    unsigned char QSidechainSend() const { return (uiFlags >> 16); }
    void SetBigRumbleSend(unsigned char);
    void SetSmallRumbleSend(unsigned char);
    void SetSidechainSend(unsigned char);
    static const unsigned int uiSidechainSendMaskC = 0xFF0000;
    static const unsigned int uiSmallRumbleMaskC = 0xF000000;
    static const unsigned int uiBigRumbleMaskC = 0xF0000000;
    static const unsigned int uiRumbleMaskC = 0xFF000000;
    static const unsigned char ucMaxRumbleSend = 15;
    static const unsigned char ucMaxSidechainSend = 255;
    BSTArray<BSResource::ID, BSTArrayHeapAllocator> FileA;
    BGSStandardSoundDef::SoundPlaybackCharacteristics Playback;
    TESCondition *pConditions;
    BGSSoundOutput *pOutputModel;
    unsigned int uiFlags;
    unsigned int uiLastResolvedTo;
};
