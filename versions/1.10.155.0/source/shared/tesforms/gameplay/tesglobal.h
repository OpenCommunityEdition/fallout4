#pragma once
#include "bscore/bsstring.h"
#include "shared/formcomponents/tesform.h"

class BSFixedString;
class TESFile;
template <class T, int U> class DynamicMemoryManagementPol;

class TESGlobal : public TESForm {
public:
    TESGlobal();
    virtual ~TESGlobal();
    virtual bool SetFormEditorID(const char *);
    virtual const char *GetFormEditorID() const;
    virtual bool Load(TESFile *apFile);
    void SetValue(float afValue) { fValue = afValue; }
    float GetValue() const { return fValue; }
    virtual const char *GetTextForParsedSubTag(const BSFixedString &aSubTag) const;
    static const unsigned int uiTypeID = GLOB_ID;
private:
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
    float fValue;
};
