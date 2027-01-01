#include "bsmain/xinisetting.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/bgssoundkeywordmapping.h"

SettingT<INISettingCollection> fDefaultVATSDescriptorThreshold("fDefaultVATSDescriptorThreshold:Audio", 0.3f);

BGSSoundKeywordMapping::ReverbMapTESFileHelper::ReverbMapTESFileHelper(unsigned int auiReverbClass, BGSSoundDescriptorForm *apDescriptor) : uiReverbClass(auiReverbClass) {
    if (apDescriptor)
        uiDescriptorFormID = apDescriptor->GetFormID();
    else
        uiDescriptorFormID = 0;
}
