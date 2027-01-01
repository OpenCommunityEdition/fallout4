#include "bsmain/xinisetting.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/tesobjectarma.h"

SettingT<INISettingCollection> bCalculateArmorMeshAndTextureFileCounts("bCalculateArmorMeshAndTextureFileCounts:General", true);
SettingT<INISettingCollection> bUseLooseScalingFiles("bUseLooseScalingFiles:General", false);

unsigned int TESObjectARMA::GetTextureCount(SEX aeSex) const {
    if (pSkinTextureSwapListsA[aeSex])
        return pSkinTextureSwapListsA[aeSex]->QSizeOfArray();
    return 0;
}
