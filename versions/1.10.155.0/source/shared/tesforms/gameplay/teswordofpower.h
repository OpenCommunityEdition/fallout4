#pragma once
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/misc/bgslocalizedstring.h"

class TESFile;

class TESWordOfPower : public TESForm, public TESFullName {
public:
    TESWordOfPower();
    virtual ~TESWordOfPower();
    virtual bool Load(TESFile * apFile);
    const char * GetTranslation() const;
    unsigned int GetTranslationLength() const;
    void SetTranslation(const char *);
    static const unsigned int uiTypeID;
protected:
    BGSLocalizedString Translation;  // 0x30
};
