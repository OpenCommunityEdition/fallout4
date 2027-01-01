#pragma once
#include "bsaudio/bsisounddescriptor.h"
#include "bscore/bstarray.h"
#include "shared/tesforms/gameplay/bgssounddescriptor.h"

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
            PlaybackPOD();
            bool operator!=(const BGSStandardSoundDef::SoundPlaybackCharacteristics::PlaybackPOD &) const;
            bool operator==(const BGSStandardSoundDef::SoundPlaybackCharacteristics::PlaybackPOD &) const;
            char cFrequencyShift;  // 0x0
            unsigned char cFrequencyVariance;  // 0x1
            unsigned char ucPriority;  // 0x2
            unsigned char ucdBStaticAttenuationVariance;  // 0x3
            unsigned short usmBStaticAttenuation;  // 0x4
        };
        SoundPlaybackCharacteristics();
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
        static const unsigned char ucMillibelsPerDecibelC;
        BGSStandardSoundDef::SoundPlaybackCharacteristics::PlaybackPOD Data;  // 0x8
    };
    BGSStandardSoundDef();
    virtual ~BGSStandardSoundDef();
    virtual void InitItem(TESForm * apOwner);
    virtual void Load(TESFile * apFile);
    static unsigned int GetTypeS();
    const BGSSoundOutput * QOutputModel() const;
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
    unsigned int QFlags() const;
    void ClearLoopingFlags();
    void SetSimpleLoop();
    void SetFastEnvelopeLoop();
    void SetSlowEnvelopeLoop();
    bool IsLoop() const;
    bool IsEnvelopeLoop() const;
    bool IsFastEnvelopeLoop() const;
    bool IsSlowEnvelopeLoop() const;
protected:
    virtual float DoGetMaxAudibleDistance() const;
    virtual bool DoGetIsLoop() const;
    virtual unsigned int DoGetType() const;
    virtual bool DoAudibilityTest(float afDistance) const;
    virtual bool DoResolve(BSISoundDescriptor::Resolution &, float, BSISoundDescriptor::ExtraResolutionData *) const;
    virtual bool DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution> & arResolutionA, BSISoundDescriptor::ExtraResolutionData * apData) const;
    virtual bool DoGetMultiResolves() const;
    unsigned char QBigRumbleSend() const;
    unsigned char QSmallRumbleSend() const;
    unsigned char QSidechainSend() const;
    void SetBigRumbleSend(unsigned char);
    void SetSmallRumbleSend(unsigned char);
    void SetSidechainSend(unsigned char);
    static const unsigned int uiSidechainSendMaskC;
    static const unsigned int uiSmallRumbleMaskC;
    static const unsigned int uiBigRumbleMaskC;
    static const unsigned int uiRumbleMaskC;
    static const unsigned char ucMaxRumbleSend;
    static const unsigned char ucMaxSidechainSend;
    BSTArray<BSResource::ID, BSTArrayHeapAllocator> FileA;  // 0x18
    BGSStandardSoundDef::SoundPlaybackCharacteristics Playback;  // 0x30
    TESCondition * pConditions;  // 0x40
    BGSSoundOutput * pOutputModel;  // 0x48
    unsigned int uiFlags;  // 0x50
    unsigned int uiLastResolvedTo;  // 0x54
};
