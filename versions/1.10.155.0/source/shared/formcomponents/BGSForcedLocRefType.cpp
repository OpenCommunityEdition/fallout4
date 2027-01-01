#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsforcedlocreftype.h"
#include "shared/formcomponents/tesform.h"

BGSForcedLocRefType::BGSForcedLocRefType() : pForcedType(0) {}

void BGSForcedLocRefType::InitializeDataComponent() {
    pForcedType = 0;
}

void BGSForcedLocRefType::ClearDataComponent() {}

void BGSForcedLocRefType::CopyComponent(BaseFormComponent *apCopyFC, TESForm *apForm) {
    if (apCopyFC->GetFormComponentType() == 0x524C4643)
        pForcedType = static_cast<BGSForcedLocRefType *>(apCopyFC)->pForcedType;
}
