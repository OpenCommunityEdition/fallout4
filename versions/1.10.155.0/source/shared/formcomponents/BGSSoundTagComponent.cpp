#include "bscore/bsspinlock.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgssoundtagcomponent.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/bgssoundtagset.h"

namespace {

BSSpinLock ComponentMapLock;

}  // namespace

BGSSoundTagComponent::BGSSoundTagComponent() {}

BGSSoundTagComponent::~BGSSoundTagComponent() {
    BGSSoundTagComponent::ClearDataComponent();
}

unsigned int BGSSoundTagComponent::GetFormComponentType() const {
    return 0x43544143;
}

void BGSSoundTagComponent::InitializeDataComponent() {}

void BGSSoundTagComponent::CopyComponent(BaseFormComponent *a0) {}

BGSSoundDescriptorForm *BGSSoundTagComponent::LookupTag(const BSFixedString &arTag) const {
    BGSSoundTagSet *pTagSet = GetTagSet();
    if (pTagSet)
        return pTagSet->LookupTag(arTag);
    return 0;
}
