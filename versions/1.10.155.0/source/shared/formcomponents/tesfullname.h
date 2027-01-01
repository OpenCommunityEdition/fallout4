#pragma once
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/misc/bgslocalizedstring.h"

class TESFile;
class TESForm;
class TESFullName;

class TESFullName : public BaseFormComponent {
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char * GetFullName() const;
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    bool CompareComponent(BaseFormComponent * apCompareFC);
    static unsigned int GetFullNameLength(TESForm * apObj);
    static const char * GetFullName(const TESForm * apObj);
    const BGSLocalizedString & GetFullNameString() const;
    void SetFullName(const char * apFullName);
    static void LoadFullNameChunk(TESFullName * apFullName, TESFile * apFile);
    static void ClearSparseFullNames();
    static void SetSparseFullName(TESForm * apForm, const BGSLocalizedString & arString);
    static const unsigned int uiComponentType;
private:
    BGSLocalizedString strFullName;  // 0x8
};
