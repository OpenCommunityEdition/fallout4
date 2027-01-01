#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgsfootstep.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"

SettingT<GameSettingCollection> sValidMidairFootsteps("sValidMidairFootsteps", "JumpDown,JumpFall,JumpUp,PowerArmorHardLanding");

BGSFootstep::BGSFootstep() : pImpactSet(0) {
    SetFormType(FSTP_ID);
}

void BGSFootstep::InitItemImpl() {
    if (!GetInitialized()) {
        unsigned int itempInt = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(pImpactSet));
        if (itempInt) {
            AddCompileIndex(itempInt, GetFile(-1));
            pImpactSet = dynamic_cast<BGSImpactDataSet *>(GetFormByNumericID(itempInt));
        }
        SetInitialized(true);
    }
}
