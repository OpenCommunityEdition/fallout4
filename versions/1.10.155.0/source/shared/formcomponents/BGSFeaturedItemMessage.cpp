#include "shared/formcomponents/bgsfeatureditemmessage.h"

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
