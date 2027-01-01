#pragma once
#include "bscore/memorycontexttracker.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/misc/bgslocalizedstring.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\formcomponents\\TESFullName.h"

class TESFile;
class TESForm;
class TESFullName;

class TESFullName : public BaseFormComponent {
public:
    virtual unsigned int GetFullNameLength() const { return strFullName.QLength(); }
    virtual const char *GetFullName() const { return strFullName.QString(); }
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    bool CompareComponent(BaseFormComponent *apCompareFC);
    static unsigned int GetFullNameLength(TESForm *apObj);
    static const char *GetFullName(const TESForm *apObj);
    const BGSLocalizedString &GetFullNameString() const { return strFullName; }
    void SetFullName(const char *apFullName) {
        AutoMemContext kcontext(MC_GAME_FORMS, true, BS_FILE, 67);
        strFullName.SetString(apFullName);
    }
    static void LoadFullNameChunk(TESFullName *apFullName, TESFile *apFile);
    static void ClearSparseFullNames();
    static void SetSparseFullName(TESForm *apForm, const BGSLocalizedString &arString);
    static const unsigned int uiComponentType = 'NLFC';
private:
    BGSLocalizedString strFullName;
};
