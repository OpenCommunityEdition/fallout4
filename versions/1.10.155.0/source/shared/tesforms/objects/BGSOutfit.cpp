#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/bgsoutfit.h"

bool BGSOutfit::CanFormTypeBeInOutfit(ENUM_FORM_ID aeType) {
    return aeType == ARMO_ID || aeType == LVLI_ID;
}
