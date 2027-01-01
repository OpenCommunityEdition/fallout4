#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class BGSTerminal;
class TESForm;

class BGSNativeTerminalForm : public BaseFormComponent {
public:
    BGSNativeTerminalForm();
    virtual unsigned int GetFormComponentType() const { return 'RTNC'; }
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm *apForm);
    virtual void CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner);
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    const BGSTerminal *QTerminal() const { return pTerminal; }
    static const unsigned int uiComponentType = 'RTNC';
protected:
    BGSTerminal *pTerminal;
};
