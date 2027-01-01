#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsfeatureditemmessage.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgsmessage.h"

BGSFeaturedItemMessage::BGSFeaturedItemMessage() : pFeaturedItemMessage(0) {}

BGSFeaturedItemMessage::~BGSFeaturedItemMessage() {
    pFeaturedItemMessage = 0;
}

void BGSFeaturedItemMessage::InitializeDataComponent() {
    pFeaturedItemMessage = 0;
}

void BGSFeaturedItemMessage::ClearDataComponent() {
    pFeaturedItemMessage = 0;
}

void BGSFeaturedItemMessage::CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner) {
    if (apCopyFC)
        pFeaturedItemMessage = static_cast<BGSFeaturedItemMessage *>(apCopyFC)->pFeaturedItemMessage;
}

BGSMessage *BGSFeaturedItemMessage::GetFeaturedItemMessage(TESForm *apForm) {
    BGSFeaturedItemMessage *pFeaturedItemMessage2 = dynamic_cast<BGSFeaturedItemMessage *>(apForm);
    if (pFeaturedItemMessage2)
        return pFeaturedItemMessage2->pFeaturedItemMessage;
    return 0;
}
