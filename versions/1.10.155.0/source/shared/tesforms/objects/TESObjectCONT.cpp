#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsforcedlocreftype.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgsnativeterminalform.h"
#include "shared/formcomponents/bgspropertysheet.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectcont.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace { BaseFormComponent *GetComponentsCONT(TESForm *, unsigned int); }

BGSDefaultObject LootableChestKeyword_DO("LootableChestKeyword_DO", 4,
    "Keyword indicating that a container is a lootable chest and should be tracked as such.");

namespace {

RegisterComponentAccessFunction CONTregister(31, GetComponentsCONT);
BGSDefaultObject DefaultTakeAllSound("DefaultTakeAllSound", 132, "Sound to play for TakeAll on a container if one is not hand tagged.");

}  // namespace

TESObjectCONT::TESObjectCONT() {
    SetFormType(CONT_ID);
    Data.cContFlags = '\0';
    pOpenSound = 0;
    pCloseSound = 0;
    pTakeAllSound = 0;
    pContainsOnlyList = 0;
}

TESObjectCONT::~TESObjectCONT() {
}

void TESObjectCONT::InitializeData() {
    Data.cContFlags = 0;
    pOpenSound = 0;
    pCloseSound = 0;
    pTakeAllSound = 0;
    pContainsOnlyList = 0;
}

COMMAND_REFUSAL_TYPE TESObjectCONT::CalculateDoFavor(Actor *apActor, bool abOwned, TESObjectREFR *apItemActivated,
    float afMoralityMult) const {
    REFR_LOCK *pLock = apItemActivated->GetLock();
    if (abOwned && 2.0f < afMoralityMult) {
        apActor->GetCurrentAIProcess()->ProcessGreet(apActor, DT_FAVORS, DST_FAVOR_MORALITY_REFUSE, pPlayer, 0, false, false, true, false);
        return COMMAND_REFUSAL_MORAL;
    }
    if (pLock && pLock->IsLocked()) {
        bool bResult = apItemActivated->IsAnOwner(apActor, true, true);
        if (!bResult) {
            apActor->GetCurrentAIProcess()->ProcessGreet(apActor, DT_FAVORS, DST_FAVOR_REFUSE, pPlayer, 0, bResult, bResult, true, bResult);
            apActor->GetCurrentAIProcess()->SetDoingCommand(false);
            return COMMAND_REFUSAL_IMPOSSIBLE;
        }
    }
    return COMMAND_REFUSAL_NONE;
}

void TESObjectCONT::HandleOpenStart(TESObjectREFR *apREFR, TESObjectREFR *apREFR2, bool abValue) {
    if (!abValue && pOpenSound && apREFR)
        apREFR->PlayOneShotSoundAtRef(*pOpenSound);
}

void TESObjectCONT::HandleCloseStart(TESObjectREFR *apREFR, TESObjectREFR *apREFR2, bool abValue) {
    if (!abValue && pCloseSound && apREFR)
        apREFR->PlayOneShotSoundAtRef(*pCloseSound);
}
