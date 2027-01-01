#pragma once
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/misc/bgslocalizedstring.h"

class TESFile;

class TESWordOfPower : public TESForm, public TESFullName {
public:
    TESWordOfPower();
    virtual ~TESWordOfPower();
    virtual bool Load(TESFile *apFile);
    const char *GetTranslation() const { return Translation.QString(); }
    unsigned int GetTranslationLength() const { return Translation.QLength(); }
    void SetTranslation(const char *);
    static const unsigned int uiTypeID = WOOP_ID;
protected:
    BGSLocalizedString Translation;
};
