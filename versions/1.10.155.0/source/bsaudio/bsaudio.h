#pragma once

class BSAudioListener;
class BSFixedString;
class BSGameSound;
class BSIReverbType;
class NiPoint3;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
namespace BSAudioMonitor { class Receiver; }
namespace BSResource { struct ID; }

namespace BSAudioMonitor {

class Receiver {
    BSAudioMonitor::Receiver & operator=(const BSAudioMonitor::Receiver &);
public:
    Receiver(const float & arfAmplitude) : rfAmplitude(arfAmplitude) {}
    float QAmplitude() const { return rfAmplitude; }
    static BSAudioMonitor::Receiver NoMonitor;
private:
    const float & rfAmplitude;  // 0x0
};

class Request {
public:
    Request(unsigned int auiID, float afSendLevel);
    Request() : fSendLevel(0.0f), usMonitorID(0) {}
    float QSendLevel() const { return fSendLevel; }
    unsigned int QID() const { return usMonitorID; }
private:
    float fSendLevel;  // 0x0
    unsigned short usMonitorID;  // 0x4
};

}  // namespace BSAudioMonitor

class BSAudio {
public:
    virtual ~BSAudio();
    virtual bool Init();
    virtual void Shutdown();
    virtual BSGameSound * GetGameSound(const BSResource::ID &) = 0;
    virtual void ReleaseGameSound(BSGameSound *) = 0;
    virtual const BSFixedString & GetSystemName() = 0;
    virtual void ApplyReverbType(unsigned char, const BSIReverbType *, unsigned __int64);
    virtual void SetSpeedOfSound(float);
    virtual void PostGameSoundUpdates();
    virtual unsigned int CreateMonitor(float) { return 0; }
    virtual void ReleaseMonitor(unsigned int) {}
    virtual const BSAudioMonitor::Receiver GetReceiver(unsigned int) { return BSAudioMonitor::Receiver::NoMonitor; }
    virtual void GetDeviceInfo(BSStringT<char, -1, DynamicMemoryManagementPol> &);
    const BSAudioListener * GetListener() const;
    BSAudioListener * GetListener() { return pListener; }
    const NiPoint3 & GetListenerPosition() const;
    const NiPoint3 & GetListenerFront() const;
    const NiPoint3 & GetListenerTop() const;
    bool IsInitialized() const;
    unsigned int QOutputChannels() { return uiOutputChannels; }
protected:
    BSAudio();
    BSAudioListener * pListener;  // 0x8
    unsigned int uiOutputChannels;  // 0x10
    bool bInitialized;  // 0x14
};
