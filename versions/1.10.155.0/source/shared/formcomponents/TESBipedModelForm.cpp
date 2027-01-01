#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesbipedmodelform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formcomponents/testexture.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/world/tesobjectrefr.h"

TESBipedModelForm::~TESBipedModelForm() {
    worldModel[0].ClearDataComponent();
    worldModel[1].ClearDataComponent();
    inventoryIcon[0].ClearDataComponent();
    inventoryIcon[1].ClearDataComponent();
    ConstraintTemplate.ClearDataComponent();
}

void TESBipedModelForm::InitializeDataComponent() {
    worldModel[0].InitializeDataComponent();
    worldModel[1].InitializeDataComponent();
    inventoryIcon[0].InitializeDataComponent();
    inventoryIcon[1].InitializeDataComponent();
    ConstraintTemplate.InitializeDataComponent();
}

void TESBipedModelForm::ClearDataComponent() {
    worldModel[0].ClearDataComponent();
    worldModel[1].ClearDataComponent();
    inventoryIcon[0].ClearDataComponent();
    inventoryIcon[1].ClearDataComponent();
    ConstraintTemplate.ClearDataComponent();
}

void TESBipedModelForm::CopyComponent(BaseFormComponent *apCopyFC) {
    TESBipedModelForm *pCopy = dynamic_cast<TESBipedModelForm *>(apCopyFC);
    if (pCopy) {
        worldModel[0].CopyComponent(pCopy->worldModel);
        worldModel[1].CopyComponent(&pCopy->worldModel[1]);
        inventoryIcon[0].CopyComponent(pCopy->inventoryIcon);
        messageIcon[0].CopyComponent(pCopy->messageIcon);
        inventoryIcon[1].CopyComponent(&pCopy->inventoryIcon[1]);
        messageIcon[1].CopyComponent(&pCopy->messageIcon[1]);
        ConstraintTemplate.CopyComponent(&pCopy->ConstraintTemplate);
    }
}

TESBipedModelForm *TESBipedModelForm::GetFormAsBipedModel(TESForm *apForm) {
    if (apForm && apForm->GetFormTypeAsChar() == ARMO_ID)
        return static_cast<TESObjectARMO *>(apForm);
    return 0;
}

BGSModelMaterialSwap *TESBipedModelForm::GetWorldTESModel(TESForm *apObj, TESObjectREFR *apRef) {
    TESBipedModelForm *pbipedModel = dynamic_cast<TESBipedModelForm *>(apObj);
    if (!pbipedModel)
        return 0;
    if (!apRef)
        return &pbipedModel->worldModel[0];
    TESNPC *pownerNPC = apRef->GetOwnerAsNPC();
    SEX esex = pownerNPC ? pownerNPC->GetSex() : SEX_MALE;
    if (!pbipedModel->worldModel[esex].GetModelLength() && esex == SEX_FEMALE)
        esex = SEX_MALE;
    return &pbipedModel->worldModel[esex];
}

BGSModelMaterialSwap *TESBipedModelForm::GetWorldTESModel(SEX aeSex) {
    SEX idx = aeSex;
    unsigned int ok = worldModel[idx].GetModelLength();
    if (!ok && idx == SEX_FEMALE)
        idx = SEX_MALE;
    return &worldModel[idx];
}

const char *TESBipedModelForm::GetWorldModel(SEX aeSex) {
    if (!worldModel[aeSex].GetModelLength()) {
        if (aeSex == SEX_FEMALE)
            aeSex = SEX_MALE;
    }
    return worldModel[aeSex].GetModel();
}

const char *TESBipedModelForm::GetIcon(SEX aeSex) {
    if (!inventoryIcon[aeSex].GetTextureNameLength() && aeSex == SEX_FEMALE)
        aeSex = SEX_MALE;
    return inventoryIcon[aeSex].GetTextureName();
}

void TESBipedModelForm::SetWorldModel(SEX aeSex, const char *apModelName) {
    worldModel[aeSex].SetModel(apModelName);
}
