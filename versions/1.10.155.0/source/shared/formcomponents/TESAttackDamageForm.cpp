#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesattackdamageform.h"
#ifdef BETAVERSION
#include "sdk/jsoncpp/include/json/json.h"

namespace TESAttackDamageFormJSON { namespace { extern const char *ATTACK_DAMAGE_JSON_NAME; } }
#endif

TESAttackDamageForm::TESAttackDamageForm() : usAttackDamage(0) {}

TESAttackDamageForm::~TESAttackDamageForm() {}

void TESAttackDamageForm::InitializeDataComponent() {
    usAttackDamage = 0;
}

void TESAttackDamageForm::ClearDataComponent() {}

void TESAttackDamageForm::CopyComponent(BaseFormComponent *apCopyFC) {
    TESAttackDamageForm *pAttackDamageForm = dynamic_cast<TESAttackDamageForm *>(apCopyFC);
    if (pAttackDamageForm)
        usAttackDamage = pAttackDamageForm->usAttackDamage;
}

namespace TESAttackDamageFormJSON {

#ifdef BETAVERSION
void ApplyValues(TESAttackDamageForm *apAttackDamage, const Json::Value &arRoot) {
    if (arRoot.isMember(ATTACK_DAMAGE_JSON_NAME))
        apAttackDamage->SetAttackDamage(static_cast<unsigned short>(arRoot[ATTACK_DAMAGE_JSON_NAME].asUInt()));
}
#endif

}  // namespace TESAttackDamageFormJSON
