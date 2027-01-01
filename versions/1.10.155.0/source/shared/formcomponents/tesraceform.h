#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class TESForm;
class TESRace;

class TESRaceForm : public BaseFormComponent {
public:
    virtual bool SwitchRace(TESRace *apRace);
    TESRaceForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    virtual void InitComponent(TESForm *apOwner);
    static TESRace *GetFormRace(TESForm *apForm);
    TESRace *GetFormRace() const { return pFormRace; }
    static const char *GetFormRaceEditorID(TESForm *apForm);
    const char *GetFormRaceEditorID();
    void SetFormRace(TESRace *apRace) { pFormRace = apRace; }
    static const unsigned int uiComponentType = 'CARC';
private:
    TESRace *pFormRace;
};
