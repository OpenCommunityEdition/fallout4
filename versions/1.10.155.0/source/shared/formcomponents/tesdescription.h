#pragma once
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/misc/bgslocalizedstring.h"

class TESDescription;
class TESFile;
class TESForm;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

class TESDescription : public BaseFormComponent {
public:
    TESDescription();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> & arOutString, const TESForm * apForm) const;
    void GetDescriptionFormatted(BSStringT<char, -1, DynamicMemoryManagementPol> & arBuffer, const char * apBeginAngleBracketTag, const char * apEndAngleBracketTag, const TESForm * apForm) const;
    static void LoadDescriptionData(TESDescription * apDesc, TESFile * apFile);
protected:
    unsigned int GetDescriptionFileOffset() const;
    void SetDescriptionFileOffset(unsigned int auiOffset);
    unsigned int GetDescriptionChunkOffset() const;
    void SetDescriptionChunkOffset(unsigned int auiOffset);
    void LoadDescriptionFromFile(BSStringT<char, -1, DynamicMemoryManagementPol> & arOutString, const TESForm * apForm) const;
public:
    static const unsigned int uiComponentType;
private:
    unsigned int uiFileOffset;  // 0x8
    unsigned int uiChunkOffset;  // 0xc
    BGSLocalizedStringDL DescriptionText;  // 0x10
};
