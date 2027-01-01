#pragma once

class BSDiscBootSystemUtility;

class BSDiscBootSystemUtility {
public:
    enum NOTIFICATION_TYPE {
        NOTIFICATION_TYPE_DISC_INSERT,
        NOTIFICATION_TYPE_DISC_EJECT,
    };
    typedef void (*NotificationCallback)(BSDiscBootSystemUtility::NOTIFICATION_TYPE);
    virtual ~BSDiscBootSystemUtility();
    virtual void Initialize(const char * apcDefaultTitleID, unsigned int auiDefaultParentalLevel, bool abAllowDiscEjectChange);
    virtual void Destroy();
    static BSDiscBootSystemUtility & QInstance();
    void SetTitleID(const char *);
    const char * QTitleID();
    void SetLeadTitleID(const char *);
    const char * QLeadTitleID();
    void SetMultilingual(bool);
    bool QMultilingual();
    void SetParentalLevel(int);
    const int QParentalLevel() const;
    void SetNotificationCallback(void (*)(BSDiscBootSystemUtility::NOTIFICATION_TYPE));
    bool QDiscBooted();
protected:
    BSDiscBootSystemUtility();
    static const unsigned int BSDISCBOOTSYSTEMUTILITY_MAX_TITLE_ID_LENGTH;
    char cTitleID[64];  // 0x8
    char cLeadTitleID[64];  // 0x48
    bool bMultilingual;  // 0x88
    int iParentalLevel;  // 0x8c
    bool bAllowDiscEjectChange;  // 0x90
    void (*pNotificationCallback)(BSDiscBootSystemUtility::NOTIFICATION_TYPE);  // 0x98
    bool bDiscBooted;  // 0xa0
};
