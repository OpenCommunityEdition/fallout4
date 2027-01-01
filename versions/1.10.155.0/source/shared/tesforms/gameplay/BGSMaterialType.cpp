#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"

BGSMaterialType::BGSMaterialType() : pParentType(0), pHavokImpactDataSet(0), uiMaterialID(0), MaterialColor(NiColor::WHITE),
    fBuoyancy(1.0f), uiFlags(0) {
    SetFormType(MATT_ID);
}

void BGSMaterialType::ClearData() {
    BreakableFXModel.ClearDataComponent();
}

const NiColor &BGSMaterialType::GetColorByMaterial(unsigned int auiMaterialCRC) {
    BGSMaterialType *pMaterialFromID = GetMaterialFromID(auiMaterialCRC);
    if (pMaterialFromID)
        return pMaterialFromID->MaterialColor;
    return NiColor::WHITE;
}

bool BGSMaterialType::GetMaterialName(unsigned int auiMaterialCRC, BSFixedString &arMaterialName) {
    BGSMaterialType *prettype = GetMaterialFromID(auiMaterialCRC);
    const BSFixedString *pFixedString;
    if (prettype)
        pFixedString = &prettype->QMaterialName();
    else
        pFixedString = &BSFixedString::QEmptyString();
    arMaterialName = *pFixedString;
    return prettype != 0;
}

const BSFixedString &BGSMaterialType::GetModelForBreakableFX() const {
    return BreakableFXModel.QModelAsFixedString();
}
