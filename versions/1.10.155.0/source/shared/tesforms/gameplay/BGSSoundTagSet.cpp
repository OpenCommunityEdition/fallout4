#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/bgssoundtagset.h"

BGSSoundTagSet::~BGSSoundTagSet() {}

BGSSoundTagSet::TagMapTESFileHelper::TagMapTESFileHelper(const BSFixedString &asTag, BGSSoundDescriptorForm *apDescriptor) : sTag(asTag) {
    if (apDescriptor)
        uiDescriptorFormID = apDescriptor->GetFormID();
    else
        uiDescriptorFormID = 0;
}
