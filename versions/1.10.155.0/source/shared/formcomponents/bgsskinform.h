#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class TESForm;
class TESObjectARMO;

class BGSSkinForm : public BaseFormComponent {
public:
    BGSSkinForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    virtual void InitComponent(TESForm * apOwner);
    static TESObjectARMO * QFormSkin(TESForm * apForm);
    TESObjectARMO * QFormSkin() const;
    static const char * GetFormSkinEditorID(TESForm * apForm);
    const char * GetFormSkinEditorID();
    void SetFormSkin(TESObjectARMO * apSkin);
    static const unsigned int uiComponentType;
private:
    TESObjectARMO * pFormSkin;  // 0x8
};
