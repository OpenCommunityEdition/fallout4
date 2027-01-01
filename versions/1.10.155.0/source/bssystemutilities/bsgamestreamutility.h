#pragma once

class BSGameStreamUtility;

class BSGameStreamUtility {
public:
    virtual ~BSGameStreamUtility();
    virtual bool IsChunkInstalled(unsigned int aChunkId);
protected:
    virtual void doInitialize(bool aSkipStreamInstall, bool aFakeInstallEnabled, unsigned int aFakeInstallETA, unsigned int aFirstChunkId, unsigned int aLastChunkId, bool aSetHighInstallPriority, bool aEmulationMode);
    virtual void doDestroy();
    virtual float doGetInstallProgress();
    virtual bool doGetAllGameDataAvailable();
public:
    static BSGameStreamUtility & QInstance();
    void Initialize(bool aSkipStreamInstall, bool aFakeInstallEnabled, unsigned int aFakeInstallETA, unsigned int aFirstChunkId, unsigned int aLastChunkId, bool aSetHighInstallPriority, bool aEmulationMode) {
        doInitialize(aSkipStreamInstall, aFakeInstallEnabled, aFakeInstallETA, aFirstChunkId, aLastChunkId, aSetHighInstallPriority,
            aEmulationMode);
    }
    void Destroy() { doDestroy(); }
    float GetInstallProgress() { return doGetInstallProgress(); }
    bool IsAllGameDataAvailable() { return doGetAllGameDataAvailable(); }
protected:
    bool EmulationMode;  // 0x8
    bool SkipStreamInstall;  // 0x9
    bool HighPriorityInstallation;  // 0xa
    unsigned int FirstChunkId;  // 0xc
    unsigned int LastChunkId;  // 0x10
#ifdef BETAVERSION
    bool FakeInstallEnabled;  // 0x14
    unsigned int FakeInstallETA;  // 0x18
#endif
#ifdef BETAVERSION
protected:
    float CalculateFakeProgress();
#endif
};
