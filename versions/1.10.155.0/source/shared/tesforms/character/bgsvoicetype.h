#pragma once
#include "bscore/bsstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/tesnpcdef.h"

class BGSVoiceType;
class TESFile;
template <class T, int U> class DynamicMemoryManagementPol;

struct VOICE_TYPE_DATA {
    void Endian();
    char cFlags;  // 0x0
};

class BGSVoiceType : public TESForm {
public:
    static bool FFF_IsGenderAppropriate(TESForm *, __int64);
    BGSVoiceType();
    virtual ~BGSVoiceType();
    virtual bool Load(TESFile * apFile);
    bool GetAllowDefaultDialogue();
    void SetAllowDefaultDialogue(bool);
    SEX GetSex();
    void SetSex(SEX aeSex);
    virtual bool SetFormEditorID(const char *);
    virtual const char * GetFormEditorID() const;
    static BGSVoiceType * QDefaultVoiceType(SEX aeSex);
    static const unsigned int uiTypeID;
private:
    VOICE_TYPE_DATA Data;  // 0x20
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;  // 0x28
};
