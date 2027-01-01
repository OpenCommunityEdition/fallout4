#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/bgssoundkeywordmapping.h"

extern SettingT<INISettingCollection> fDefaultVATSDescriptorThreshold;

SettingT<INISettingCollection> fDefaultVATSDescriptorThreshold("fDefaultVATSDescriptorThreshold:Audio", 0.3f);

BGSSoundKeywordMapping::~BGSSoundKeywordMapping() {}

void BGSSoundKeywordMapping::InitializeData() {
    pDescriptor = 0;
    pExteriorTail = 0;
    pVATSDescriptor = 0;
    fVATSDescThreshold = fDefaultVATSDescriptorThreshold.Float();
}

BGSSoundKeywordMapping::ReverbMapTESFileHelper::ReverbMapTESFileHelper(unsigned int auiReverbClass, BGSSoundDescriptorForm *apDescriptor) :
                                                                       uiReverbClass(auiReverbClass) {
    if (apDescriptor)
        uiDescriptorFormID = apDescriptor->GetFormID();
    else
        uiDescriptorFormID = 0;
}
