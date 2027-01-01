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
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    unsigned int GetFormHealth() const;
    static unsigned int GetFormHealth(const TESForm * apForm, const TBO_InstanceData * apData);
    void SetFormHealth(unsigned int aiHealth);
    static const unsigned int uiComponentType;
private:
    unsigned int uiHealth;  // 0x8
};
