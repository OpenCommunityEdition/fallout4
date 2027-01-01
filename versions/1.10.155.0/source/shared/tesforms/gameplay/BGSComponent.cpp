#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/gameplay/tesglobal.h"

BaseFormComponent *GetComponentsCMPO(TESForm *, unsigned int);

namespace {

RegisterComponentAccessFunction CMPOregister(8, GetComponentsCMPO);

}  // namespace

void BGSComponent::InitializeData() {
    pScrapItem = 0;
    pModScrapScalar = 0;
}

float BGSComponent::GetModScrapItemScalar() const {
    if (pModScrapScalar)
        return pModScrapScalar->GetValue();
    return 1.0f;
}
