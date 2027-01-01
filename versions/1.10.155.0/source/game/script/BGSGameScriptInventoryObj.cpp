#include "game/script/bgsgamescriptinventoryobj.h"
#include "game/script/bgsgamevm.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace GameScript {

FormOrInventoryObj::FormOrInventoryObj() : pFormOrContainer(0), usUniqueID(0) {}

FormOrInventoryObj::FormOrInventoryObj(unsigned __int64 ahObj) : pFormOrContainer(0), usUniqueID(0) {
    TESObjectREFR *pREFR = 0;
    GameVM::QInstance().QHandlePolicy().GetInventoryObjOrFormFromHandle(ahObj, pREFR, usUniqueID, pFormOrContainer);
    if (pREFR)
        pFormOrContainer = pREFR;
}

TESForm *FormOrInventoryObj::GetForm() const {
    if (usUniqueID == 0)
        return pFormOrContainer;
    return 0;
}

TESObjectREFR *FormOrInventoryObj::GetContainer() const {
    if (usUniqueID != 0)
        return pFormOrContainer->IsReference();
    return 0;
}

unsigned short FormOrInventoryObj::GetUniqueID() const {
    return usUniqueID;
}

RefrOrInventoryObj::RefrOrInventoryObj() : pRef(0), pContainer(0), usUniqueID(0) {}

RefrOrInventoryObj::RefrOrInventoryObj(unsigned __int64 ahObj) : pRef(0), pContainer(0), usUniqueID(0) {
    GameVM::QInstance().QHandlePolicy().GetInventoryObjFromHandle(ahObj, pContainer, usUniqueID, pRef);
}

bool IsInContainer(const RefrOrInventoryObj &aValue) {
    return aValue.QContainer() && aValue.QUniqueID() != 0;
}

}  // namespace GameScript
