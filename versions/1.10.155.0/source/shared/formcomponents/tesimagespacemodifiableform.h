#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class TESForm;
class TESImageSpaceModifier;

class TESImageSpaceModifiableForm : public BaseFormComponent {
public:
    TESImageSpaceModifiableForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm *apOwner);
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    TESImageSpaceModifier *GetFormImageSpaceModifying() const { return pFormImageSpaceModifying; }
    void SetFormImageSpaceModifying(TESImageSpaceModifier *apMod) { pFormImageSpaceModifying = apMod; }
    static const unsigned int uiComponentType = 'MSIC';
protected:
    TESImageSpaceModifier *pFormImageSpaceModifying;
};
