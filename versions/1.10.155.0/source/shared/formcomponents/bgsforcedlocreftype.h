#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class BGSLocationRefType;
class TESForm;

class BGSForcedLocRefType : public BaseFormComponent {
public:
    BGSForcedLocRefType();
    static unsigned int GetComponentType();
    virtual unsigned int GetFormComponentType() const { return 'RLFC'; }
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm *apForm);
    BGSLocationRefType *QForcedType() const { return pForcedType; }
    virtual void CopyComponent(BaseFormComponent *) {}
    virtual void CopyComponent(BaseFormComponent *apCopyFC, TESForm *apForm);
    static const unsigned int uiComponentType = 'RLFC';
protected:
    BGSLocationRefType *pForcedType;
};
