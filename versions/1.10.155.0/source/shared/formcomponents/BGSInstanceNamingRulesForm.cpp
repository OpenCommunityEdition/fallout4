#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsinstancenamingrulesform.h"

void BGSInstanceNamingRulesForm::InitializeDataComponent() {
    ClearDataComponent();
}

void BGSInstanceNamingRulesForm::ClearDataComponent() {
    pInstanceNamingRules = 0;
}

void BGSInstanceNamingRulesForm::CopyComponent(BaseFormComponent *apCopyFC) {
    BGSInstanceNamingRulesForm *pInstanceNamingRulesForm = dynamic_cast<BGSInstanceNamingRulesForm *>(apCopyFC);
    if (pInstanceNamingRulesForm)
        pInstanceNamingRules = pInstanceNamingRulesForm->pInstanceNamingRules;
}
