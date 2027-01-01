#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsnativeterminalform.h"
#include "shared/formcomponents/tesform.h"

void BGSNativeTerminalForm::InitializeDataComponent() {
    ClearDataComponent();
}

void BGSNativeTerminalForm::ClearDataComponent() {
    pTerminal = 0;
}

void BGSNativeTerminalForm::CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner) {
    if (apCopyFC && apCopyFC->GetFormComponentType() == GetFormComponentType())
        pTerminal = static_cast<BGSNativeTerminalForm *>(apCopyFC)->pTerminal;
}
