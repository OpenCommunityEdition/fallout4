#pragma once
#include "bscore/bstarray.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/magic/magicsystemdefs.h"

class TBO_InstanceData;
class EnchantmentItem;
class ExtraDataList;
class TESForm;

class TESEnchantableForm : public BaseFormComponent {
public:
    virtual MagicSystem::CastingType GetCastingType() const { return static_cast<MagicSystem::CastingType>(eCastingType); }
    TESEnchantableForm();
    static unsigned int GetComponentType();
    void SetCastingType(MagicSystem::CastingType aeCastingType) { eCastingType = aeCastingType; }
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm *apOwner);
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    EnchantmentItem *QBaseEnchanting() const { return pFormEnchanting; }
    void SetBaseEnchanting(EnchantmentItem *apEnch) { pFormEnchanting = apEnch; }
    unsigned short QBaseCharge() const { return iAmountofEnchantment; }
    void SetBaseCharge(unsigned short ausAmount) { iAmountofEnchantment = ausAmount; }
    static EnchantmentItem *GetFormEnchanting(TESForm *apForm, const ExtraDataList *apExtra);
    static unsigned short GetFormBaseCharge(TESForm *apForm, const ExtraDataList *apExtra);

    // The enchantments that the instance has from its mods, then the one of the form or of the extra data.
    template <class Functor>
    static void ForEachEnchantingOnForm(TESForm *apForm, const ExtraDataList *apExtra, const TBO_InstanceData *apData,
                                        const Functor &arFunc) {
        TESEnchantableForm *pEF = dynamic_cast<TESEnchantableForm *>(apForm);
        if (pEF) {
            if (!apData && apExtra)
                apData = apExtra->GetInstanceData();
            const BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *pencharray = apData ? apData->GetEnchantmentArray() : 0;
            if (pencharray)
                pencharray->ForEach(arFunc);
            EnchantmentItem *pench = pEF->pFormEnchanting;
            if (!pench && apExtra)
                pench = apExtra->GetEnchantment();
            arFunc(pench);
        }
    }

    static const unsigned int uiComponentType = 'CNEC';
private:
    EnchantmentItem *pFormEnchanting;
    unsigned short eCastingType;
    unsigned short iAmountofEnchantment;
};
