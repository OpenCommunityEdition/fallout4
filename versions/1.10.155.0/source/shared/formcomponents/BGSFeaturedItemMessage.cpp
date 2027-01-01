#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsfeatureditemmessage.h"
#include "shared/formcomponents/tesform.h"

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
