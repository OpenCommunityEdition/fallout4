#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class BGSEquipSlot;
class BGSEquipType;
class BGSObjectInstance;
class TBO_InstanceData;
class TESForm;

class BGSEquipType : public BaseFormComponent {
public:
    enum EQUIPPED_ITEM_TYPE {
        EIT_START = 24,
        EIT_SPELL = 24,
        EIT_SHIELD,
        EIT_TORCH,
        EIT_COUNT,
    };
    virtual BGSEquipSlot *GetEquipSlot(const TBO_InstanceData *arObject) const { return pEquipSlot; }
    virtual void SetEquipSlot(BGSEquipSlot *apSlot) { pEquipSlot = apSlot; }
    BGSEquipType();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm *apForm);
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    static const BGSEquipSlot *GetEquipSlot(const BGSObjectInstance &arObject, unsigned int auiSlotIndex);
    static const BGSEquipSlot *GetEquipSlot(const BGSObjectInstance &arObject);
    static BGSEquipType *GetFormAsEquipType(TESForm *apForm);
    static BGSEquipSlot *GetEquipSlotForForm(TESForm *apForm, const TBO_InstanceData *apData);
    static unsigned int GetEquipSlotIndex(const BGSObjectInstance &arObject, const BGSEquipSlot *apEquipSlot);
    static short GetEquipTypeID(TESForm *apForm);
    static const char *GetEquipTypeName(BGSEquipType::EQUIPPED_ITEM_TYPE aeEquipType);
    static const char *GetEquipTypeShortName(BGSEquipType::EQUIPPED_ITEM_TYPE aeEquipType);
    static const unsigned int uiComponentType = 'TQEC';
protected:
    BGSEquipSlot *pEquipSlot;
};
