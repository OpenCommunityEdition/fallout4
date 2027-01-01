#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"

const NiColor &BGSMaterialType::GetColorByMaterial(unsigned int auiMaterialCRC) {
    BGSMaterialType *pMaterialFromID = GetMaterialFromID(auiMaterialCRC);
    if (pMaterialFromID)
        return pMaterialFromID->MaterialColor;
    return NiColor::WHITE;
}

const BSFixedString &BGSMaterialType::GetModelForBreakableFX() const {
    return BreakableFXModel.QModelAsFixedString();
}
