#pragma once
#include "bscore/bscoretypes.h"
#include "shared/formcomponents/tesformdef.h"

class Actor;
class BGSEquipSlot;
class BGSInventoryItem;
class UnequipFormTypeFunctor;

struct MagicEquipParams {
    MagicEquipParams(const BGSEquipSlot * apEquipSlot);
    const BGSEquipSlot * pEquipSlot;  // 0x0
    bool bQueueEquip;  // 0x8
    bool bForceEquip;  // 0x9
};

class UnequipFormTypeFunctor {
    UnequipFormTypeFunctor(const UnequipFormTypeFunctor &);
public:
    UnequipFormTypeFunctor(Actor & arActor, ENUM_FORM_ID aeFormType, bool abMultiple);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
private:
    UnequipFormTypeFunctor & operator=(const UnequipFormTypeFunctor &);
    Actor & rActor;  // 0x0
    ENUM_FORM_ID eFormType;  // 0x8
    bool bMultiple;  // 0xc
};
