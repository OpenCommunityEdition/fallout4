#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/gameplay/tesglobal.h"

void BGSComponent::InitializeData() {
    pScrapItem = 0;
    pModScrapScalar = 0;
}

float BGSComponent::GetModScrapItemScalar() const {
    if (pModScrapScalar)
        return pModScrapScalar->GetValue();
    return 1.0f;
}
