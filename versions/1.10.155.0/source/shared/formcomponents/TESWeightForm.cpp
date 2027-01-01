#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesweightform.h"
#ifdef BETAVERSION
#include "sdk/jsoncpp/include/json/json.h"

namespace TESWeightFormJSON { namespace { extern const char *WEIGHT_JSON_NAME; } }
#endif

TESWeightForm::TESWeightForm() : fWeight(0.0f) {}

TESWeightForm::~TESWeightForm() {}

void TESWeightForm::InitializeDataComponent() {
    fWeight = 0.0f;
}

void TESWeightForm::ClearDataComponent() {}

void TESWeightForm::CopyComponent(BaseFormComponent *apCopyFC) {
    TESWeightForm *pWeightForm = dynamic_cast<TESWeightForm *>(apCopyFC);
    if (pWeightForm)
        fWeight = pWeightForm->fWeight;
}

namespace TESWeightFormJSON {

#ifdef BETAVERSION
void ApplyValues(TESWeightForm *apWeight, const Json::Value &arRoot) {
    if (arRoot.isMember(WEIGHT_JSON_NAME))
        apWeight->SetFormWeight(arRoot[WEIGHT_JSON_NAME].asFloat());
}
#endif

}  // namespace TESWeightFormJSON
