#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesbipedmodelform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formcomponents/testexture.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/world/tesobjectrefr.h"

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

const char *TESBipedModelForm::GetIcon(SEX aeSex) {
    if (!inventoryIcon[aeSex].GetTextureNameLength() && aeSex == SEX_FEMALE)
        aeSex = SEX_MALE;
    return inventoryIcon[aeSex].GetTextureName();
}

void TESBipedModelForm::SetWorldModel(SEX aeSex, const char *apModelName) {
    worldModel[aeSex].SetModel(apModelName);
}
