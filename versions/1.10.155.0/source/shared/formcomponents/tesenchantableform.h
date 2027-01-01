#pragma once
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/magic/magicsystemdefs.h"

class EnchantmentItem;
class ExtraDataList;
class TESForm;

class TESEnchantableForm : public BaseFormComponent {
public:
    virtual MagicSystem::CastingType GetCastingType() const;
    TESEnchantableForm();
    static unsigned int GetComponentType();
    void SetCastingType(MagicSystem::CastingType aeCastingType);
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm * apOwner);
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    EnchantmentItem * QBaseEnchanting() const;
    void SetBaseEnchanting(EnchantmentItem * apEnch);
    unsigned short QBaseCharge() const;
    void SetBaseCharge(unsigned short ausAmount);
    static EnchantmentItem * GetFormEnchanting(TESForm * apForm, const ExtraDataList * apExtra);
    static unsigned short GetFormBaseCharge(TESForm * apForm, const ExtraDataList * apExtra);
    static const unsigned int uiComponentType;
private:
    EnchantmentItem * pFormEnchanting;  // 0x8
    unsigned short eCastingType;  // 0x10
    unsigned short iAmountofEnchantment;  // 0x12
};
