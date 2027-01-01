#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/bgsmod_property.h"

bool BGSMod::Property::Mod::Compare(const BGSMod::Property::Mod &arMod) const {
    bool bdiff;
    if (eOp != arMod.eOp || eType != arMod.eType || uiTarget != arMod.uiTarget || sStep != arMod.sStep) {
        bdiff = true;
    } else {
        bdiff = false;
        switch (eType) {
        case 3:
        case 4:
            bdiff = Data.pform != arMod.Data.pform;
            break;
        case 0:
        case 2:
        case 5:
            bdiff = Data.fv.iFormID != arMod.Data.fv.iFormID;
            break;
        case 1: {
            float fOther = arMod.Data.mm.Min.f;
            float fThis = Data.mm.Min.f;
            bool bClose;
            if (fThis > fOther)
                bClose = fThis - fOther < 0.001f;
            else
                bClose = fOther - fThis < 0.001f;
            bdiff = !bClose;
            break;
        }
        case 6:
            bdiff = Data.fv.iFormID != arMod.Data.fv.iFormID || Data.fv.fValue != arMod.Data.fv.fValue;
            break;
        }
    }
    return bdiff;
}

namespace BGSMod { namespace Property {

TESForm *Mod::GetPairForm() const {
    return TESForm::GetFormByNumericID(Data.mm.Min.i);
}

}}  // namespace BGSMod::Property
