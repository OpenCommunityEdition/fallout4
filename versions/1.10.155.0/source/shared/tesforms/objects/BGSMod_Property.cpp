#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/bgsmod_property.h"

namespace BGSMod { namespace Property {

TESForm *Mod::GetPairForm() const {
    return TESForm::GetFormByNumericID(Data.mm.Min.i);
}

}}  // namespace BGSMod::Property
