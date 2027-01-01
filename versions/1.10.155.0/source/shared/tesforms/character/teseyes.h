#pragma once
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/testexture.h"

class TESFile;

class TESEyes : public TESForm, public TESFullName, public TESTexture {
public:
    TESEyes();
    virtual ~TESEyes();
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    bool IsPlayable();
    void SetPlayable(bool abVal);
    bool CanBeMale();
    void SetCanBeMale(bool abVal);
    bool CanBeFemale();
    void SetCanBeFemale(bool abVal);
private:
    static const unsigned int EYEFLAG_PLAYABLE;
    static const unsigned int EYEFLAG_NO_MALE;
    static const unsigned int EYEFLAG_NO_FEMALE;
protected:
    char cFlags;  // 0x40
};
