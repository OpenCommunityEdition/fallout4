#include "bsmain/setting.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/teswaterform.h"

extern SettingT<GameSettingCollection> sWaterName;

SettingT<GameSettingCollection> sWaterName("sWaterName", "Water");

void TESObjectACTI::InitializeData() {
    pSoundLoop = 0;
    pSoundActivate = 0;
    pWaterForm = 0;
    uiFlags = 0;
}

const char *TESObjectACTI::GetFullName() const {
    if (GetFullNameString().QString() && *GetFullNameString().QString() != 0)
        return GetFullNameString().QString();
    if (pWaterForm) {
        const char *pFullName = pWaterForm->GetFullName();
        if (pFullName && *pFullName != 0)
            return pFullName;
        return sWaterName.String();
    }
    return 0;
}
