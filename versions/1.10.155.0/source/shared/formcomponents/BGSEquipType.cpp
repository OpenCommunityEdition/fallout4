#include "bssystem/bstsmartpointer.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"

BGSEquipType::BGSEquipType() : pEquipSlot(0) {}

void BGSEquipType::InitializeDataComponent() {
    pEquipSlot = 0;
}

void BGSEquipType::ClearDataComponent() {}

void BGSEquipType::CopyComponent(BaseFormComponent *apCopyFC) {
    BGSEquipType *pcopy = dynamic_cast<BGSEquipType *>(apCopyFC);
    if (pcopy)
        SetEquipSlot(pcopy->GetEquipSlot(0));
}

BGSEquipSlot *BGSEquipType::GetEquipSlotForForm(TESForm *apForm, const TBO_InstanceData *apData) {
    BGSEquipSlot *pEquipSlot = 0;
    BGSEquipType *ptype = GetFormAsEquipType(apForm);
    if (ptype)
        pEquipSlot = ptype->GetEquipSlot(apData);
    return pEquipSlot;
}

const BGSEquipSlot *BGSEquipType::GetEquipSlot(const BGSObjectInstance &arObject) {
    TBO_InstanceData *instance = GetPtr(arObject.QInstanceDataPtr());
    const BGSEquipSlot *pEquipSlot = 0;
    BGSEquipType *ptype = GetFormAsEquipType(arObject.QObject());
    if (ptype)
        pEquipSlot = ptype->GetEquipSlot(instance);
    return pEquipSlot;
}

const BGSEquipSlot *BGSEquipType::GetEquipSlot(const BGSObjectInstance &arObject, unsigned int auiSlotIndex) {
    TBO_InstanceData *pTBO_InstanceData = GetPtr(arObject.QInstanceDataPtr());
    BGSEquipType *ptype = GetFormAsEquipType(arObject.QObject());
    if (ptype) {
        BGSEquipSlot *pretslot = ptype->GetEquipSlot(pTBO_InstanceData);
        if (pretslot)
            return pretslot->GetBaseSlot(auiSlotIndex);
    }
    return 0;
}
