#pragma once

class BSMsgDialogSystemUtility;

class BSMsgDialogSystemUtility {
public:
    enum INPUT_STYLE {
        INPUT_STYLE_NONE,
        INPUT_STYLE_CANCEL,
        INPUT_STYLE_OK,
        INPUT_STYLE_OK_CANCEL,
        INPUT_STYLE_YES_NO,
        INPUT_STYLE_YES_NO_CANCEL,
    };
    enum USER_RESPONSE {
        USER_RESPONSE_NONE,
        USER_RESPONSE_OK,
        USER_RESPONSE_YES = 1,
        USER_RESPONSE_NO,
        USER_RESPONSE_CANCEL,
    };
    typedef BSMsgDialogSystemUtility::USER_RESPONSE (*IdleCallback)();
    virtual ~BSMsgDialogSystemUtility();
    virtual BSMsgDialogSystemUtility::USER_RESPONSE RunDialog(const char *, BSMsgDialogSystemUtility::INPUT_STYLE, BSMsgDialogSystemUtility::USER_RESPONSE, unsigned int) {
        return USER_RESPONSE_NONE;
    }
    virtual void DisplayMessage(const char *, unsigned int) {}
    virtual void SetProgressBarText(unsigned int, const char *) {}
    virtual void ResetProgressBar(unsigned int) {}
    virtual void IncrementProgressBar(unsigned int, unsigned int) {}
    static BSMsgDialogSystemUtility & QInstance();
    void SetForceClose(bool);
    void SetIdleCallback(BSMsgDialogSystemUtility::USER_RESPONSE (*apCallback)()) { pIdleCallback = apCallback; }
    BSMsgDialogSystemUtility::USER_RESPONSE (*QIdleCallback())();
protected:
    BSMsgDialogSystemUtility();
    unsigned int iNumProgressBars;  // 0x8
    bool bForceClose;  // 0xc
    BSMsgDialogSystemUtility::USER_RESPONSE (*pIdleCallback)();  // 0x10
};
