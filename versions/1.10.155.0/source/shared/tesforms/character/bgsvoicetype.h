#pragma once
#include "bscore/bsstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/tesnpcdef.h"

class BGSVoiceType;
class TESFile;
template <class T, int U> class DynamicMemoryManagementPol;

struct VOICE_TYPE_DATA {
    void Endian();
    char cFlags;
};

class BGSVoiceType : public TESForm {
public:
    static bool FFF_IsGenderAppropriate(TESForm *, __int64);
    BGSVoiceType();
    virtual ~BGSVoiceType();
    virtual bool Load(TESFile *apFile);
    bool GetAllowDefaultDialogue();
    void SetAllowDefaultDialogue(bool);
    SEX GetSex();
    void SetSex(SEX aeSex);
#ifndef BETAVERSION
    virtual bool SetFormEditorID(const char *apEditorID) {
        cFormEditorID.Set(apEditorID);
        return true;
    }
    virtual const char *GetFormEditorID() const { return cFormEditorID.QString() ? cFormEditorID.QString() : ""; }
#endif
    static BGSVoiceType *QDefaultVoiceType(SEX aeSex);
    static const unsigned int uiTypeID = VTYP_ID;
private:
    VOICE_TYPE_DATA Data;
#ifndef BETAVERSION
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
#endif
};
