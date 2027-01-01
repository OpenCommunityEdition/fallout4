#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/tesobjectarma.h"

SettingT<INISettingCollection> bCalculateArmorMeshAndTextureFileCounts("bCalculateArmorMeshAndTextureFileCounts:General", true);
SettingT<INISettingCollection> bUseLooseScalingFiles("bUseLooseScalingFiles:General", false);

const char *TESObjectARMA::GetBipedModel(SEX aeSex) {
    SEX index = aeSex;
    if (aeSex == SEX_FEMALE) {
        unsigned int length = bipedModel[1].GetModelLength();
        if (!length)
            index = SEX_MALE;
    }
    BGSModelMaterialSwap *model = &bipedModel[index];
    if (model)
        return model->GetModel();
    return "";
}

void TESObjectARMA::SetBipedModel(SEX aeSex, const char *apModelName) {
    BGSModelMaterialSwap *pElement = &bipedModel[aeSex];
    pElement->SetModel(apModelName);
    UpdateBipedFacebonesModel(aeSex, true);
}

unsigned int TESObjectARMA::GetTextureCount(SEX aeSex) const {
    if (pSkinTextureSwapListsA[aeSex])
        return pSkinTextureSwapListsA[aeSex]->QSizeOfArray();
    return 0;
}
