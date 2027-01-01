#pragma once
#include "bsaudio/bsaudio.h"

class BSFixedString;
class BSGameSound;
class BSIReverbType;
struct IXAudio2;
struct IXAudio2MasteringVoice;
struct IXAudio2SourceVoice;
struct IXAudio2VoiceCallback;
struct tWAVEFORMATEX;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class BSTSmallArray;
template <class T, int U> class DynamicMemoryManagementPol;
namespace BSAudioMonitor { class Receiver; class Request; }
namespace BSResource { struct ID; }

class BSXAudio2Audio : public BSAudio {
protected:
    virtual BSGameSound * GetGameSound(const BSResource::ID & arFile);
    virtual void ReleaseGameSound(BSGameSound * apSound);
    virtual const BSFixedString & GetSystemName();
public:
    BSXAudio2Audio();
    virtual ~BSXAudio2Audio();
    const unsigned char (&QX3DAudioHandle())[20] const;
    IXAudio2MasteringVoice * QMasteringVoice(bool aProtected) const;
    unsigned int QChannelMask() const;
    IXAudio2 * QXAudio2InstancePtr() const;
    IXAudio2SourceVoice * GetCompatableSourceVoice(const tWAVEFORMATEX * apFormat, const BSTSmallArray<BSAudioMonitor::Request, 3> & arMonitorsA, IXAudio2VoiceCallback * apCallbackInterface, bool abMusicVoice, unsigned char aucDesiredReverb, bool aProtected);
    void ReleaseSourceVoice(IXAudio2SourceVoice * apVoice);
    void PatchVoiceToReverbIndex(IXAudio2SourceVoice * apVoice, const unsigned int auiSrcChannels, const BSTSmallArray<BSAudioMonitor::Request, 3> & arMonitorsA, unsigned char aucDesiredReverb, float afReverbLevel, bool aProtected);
    void SetReverbSendOnVoice(IXAudio2SourceVoice * apVoice, const unsigned int auiVoiceChannelsC, const float afSendLevelC, unsigned char aucDesiredReverb, bool aProtected);
    void SetMonitorSendOnVoice(IXAudio2SourceVoice * apVoice, unsigned int auiInChannels, unsigned int auiMonitorID, float afSendLevel, bool aProtected);
    virtual bool Init();
    virtual void Shutdown();
    virtual void ApplyReverbType(unsigned char aucReverbIndex, const BSIReverbType * apReverb, unsigned __int64 auiTransitionMS);
    virtual unsigned int CreateMonitor(float afDecayHalflife);
    virtual void ReleaseMonitor(unsigned int auiMonitorID);
    virtual const BSAudioMonitor::Receiver GetReceiver(unsigned int auiMonitorID);
    virtual void SetSpeedOfSound(float afSpeedUnitsPerSec);
    virtual void GetDeviceInfo(BSStringT<char, -1, DynamicMemoryManagementPol> & arInfoString);
    static void InitSDM();
    static void KillSDM();
protected:
    unsigned char X3DInstance[20];  // 0x18
};
