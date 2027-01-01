#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class TESAttackDamageForm : public BaseFormComponent {
public:
    TESAttackDamageForm();
    virtual ~TESAttackDamageForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    unsigned short QAttackDamage() const;
    void SetAttackDamage(unsigned short ausDamage);
    static const unsigned int uiComponentType;
private:
    unsigned short usAttackDamage;  // 0x8
};
