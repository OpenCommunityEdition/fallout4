#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TBO_InstanceData;
class TESForm;

class TESValueForm : public BaseFormComponent {
public:
    TESValueForm();
    virtual ~TESValueForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    static int GetFormValue(const TESForm *apForm, const TBO_InstanceData *apData);
    int GetFormValue() const { return iValue; }
    void SetFormValue(int aiValue);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    static const unsigned int uiComponentType = 'LAVC';
private:
    int iValue;
};
