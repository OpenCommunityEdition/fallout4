#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class BGSInstanceNamingRules;
class TESForm;

class BGSInstanceNamingRulesForm : public BaseFormComponent {
public:
    BGSInstanceNamingRulesForm();
    virtual unsigned int GetFormComponentType() const { return 'RNIC'; }
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm *apForm);
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    const BGSInstanceNamingRules *QInstanceNamingRules() const { return pInstanceNamingRules; }
    static const unsigned int uiComponentType = 'RNIC';
protected:
    BGSInstanceNamingRules *pInstanceNamingRules;
};
