#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class TBO_InstanceData;
class TESForm;

class TESHealthForm : public BaseFormComponent {
public:
    TESHealthForm();
    virtual ~TESHealthForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    unsigned int GetFormHealth() const { return uiHealth; }
    static unsigned int GetFormHealth(const TESForm *apForm, const TBO_InstanceData *apData);
    void SetFormHealth(unsigned int aiHealth) { uiHealth = aiHealth; }
    static const unsigned int uiComponentType = 'TLHC';
private:
    unsigned int uiHealth;
};
