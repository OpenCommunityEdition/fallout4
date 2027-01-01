#pragma once
#include "bsdevices/bsgamepad.h"

class BSSysInfoSystemUtility;

class BSSysInfoSystemUtility {
public:
    enum LANGUAGE {
        LANGUAGE_NONE,
        LANGUAGE_ENGLISH,
        LANGUAGE_FRENCH,
        LANGUAGE_ITALIAN,
        LANGUAGE_GERMAN,
        LANGUAGE_SPANISH,
        LANGUAGE_MEXICAN_SPANISH,
        LANGUAGE_POLISH,
        LANGUAGE_JAPANESE,
        LANGUAGE_DUTCH,
        LANGUAGE_PORTUGUESE,
        LANGUAGE_BRAZILIAN_PORTUGUESE,
        LANGUAGE_RUSSIAN,
        LANGUAGE_KOREAN,
        LANGUAGE_CHINESE_TRADITIONAL,
        LANGUAGE_CHINESE_SIMPLIFIED,
        LANGUAGE_FINNISH,
        LANGUAGE_SWEDISH,
        LANGUAGE_DANISH,
        LANGUAGE_NORWEGIAN,
        LANGUAGE_UNKNOWN,
        MAX_LANGUAGES,
    };
    virtual ~BSSysInfoSystemUtility();
private:
    virtual void DoInitialize() {}
    virtual void DoDestroy() {}
public:
    static BSSysInfoSystemUtility & QInstance();
    void Initialize();
    void Destroy();
    static BSSysInfoSystemUtility::LANGUAGE GetLanguage(const char * const apLanguage);
    static BSSysInfoSystemUtility::LANGUAGE GetEFIGSLanguage(const BSSysInfoSystemUtility::LANGUAGE aLang);
    BSSysInfoSystemUtility::LANGUAGE QLanguage();
    const char * QLanguageString();
    unsigned int QGamepadButtonAssignment(BSGamepad::Button);
    static unsigned int QGamepadButtonDefaultAssignment(BSGamepad::Button);
protected:
    BSSysInfoSystemUtility();
public:
    static const char * const LanguageStringsA[0];
protected:
    static unsigned int stuiDefaultGamepadButtonAssignment[16];
    BSSysInfoSystemUtility::LANGUAGE eLanguage;  // 0x8
    unsigned int uiGamepadButtonAssignment[16];  // 0xc
};
