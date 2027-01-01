#pragma once

class BSSystemUtilitiesStrings;

class BSSystemUtilitiesStrings {
public:
    enum STRING {
        STRING_RETRY,
        STRING_AUTOSAVE_WARNING,
        STRING_GAME_DATA_INSUFFICIENT_SPACE,
        STRING_GAME_DATA_CORRUPT,
        STRING_SAVE_DATA_CREATE_NEW,
        STRING_SAVE_DATA_INSUFFICIENT_SPACE,
        STRING_SAVE_DATA_OWNERSHIP_WARNING,
        STRING_DISC_EJECT,
        STRING_DIRTY_DISC,
        STRING_AWARDS_LOADING,
        STRING_AWARDS_INSTALLING,
        STRING_AWARDS_REINSTALLING,
        STRING_AWARDS_CONFIGURING,
        STRING_AWARDS_UPDATING,
        STRING_NPDRM_INSTALLING,
        STRING_GAME_CONTENT_INSTALLING,
        NUM_STRINGS,
    };
    virtual ~BSSystemUtilitiesStrings();
    virtual void Initialize();
    virtual void Destroy();
    static BSSystemUtilitiesStrings & QInstance();
    void SetString(BSSystemUtilitiesStrings::STRING aeType, const char * apcString);
    const char * QString(BSSystemUtilitiesStrings::STRING);
protected:
    BSSystemUtilitiesStrings();
    char * pcStrings[16];  // 0x8
};
