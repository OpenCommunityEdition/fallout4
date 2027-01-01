#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class TESAttackDamageForm : public BaseFormComponent {
public:
    TESAttackDamageForm();
    virtual ~TESAttackDamageForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    unsigned short QAttackDamage() const { return usAttackDamage; }
    void SetAttackDamage(unsigned short ausDamage) { usAttackDamage = ausDamage; }
    static const unsigned int uiComponentType = 'FDAC';
private:
    unsigned short usAttackDamage;
};
