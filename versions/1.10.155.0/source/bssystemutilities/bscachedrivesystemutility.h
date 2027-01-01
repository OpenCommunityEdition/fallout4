#pragma once

class BSCacheDriveSystemUtility;

enum CACHEDRIVE_STATUS {
    CACHEDRIVE_STATUS_NOT_READY,
    CACHEDRIVE_STATUS_BUSY,
    CACHEDRIVE_STATUS_OK,
    CACHEDRIVE_STATUS_ERROR,
    CACHEDRIVE_STATUS_FULL,
};

class BSCacheDriveSystemUtility {
public:
    virtual ~BSCacheDriveSystemUtility();
private:
    virtual void DoInitialize() {}
    virtual void DoDestroy() {}
    virtual void DoFlush() {}
public:
    static BSCacheDriveSystemUtility & QInstance();
    void Initialize(bool abClearCacheDrive);
    void Destroy();
    bool QActive();
    CACHEDRIVE_STATUS QStatus() const;
    void Flush();
    const char * QPartitionPrefix(unsigned int auiPartitionIndex) const;
    unsigned int QNumPartitions() const;
protected:
    BSCacheDriveSystemUtility();
    static const unsigned int CACHEDRIVE_PATH_MAX;
    const char ** pcPartitionPrefixesA;  // 0x8
    unsigned int uiNumPartitions;  // 0x10
    volatile CACHEDRIVE_STATUS eCacheDriveStatus_;  // 0x14
    bool bIsActive;  // 0x18
    bool bClearOnInit;  // 0x19
};
