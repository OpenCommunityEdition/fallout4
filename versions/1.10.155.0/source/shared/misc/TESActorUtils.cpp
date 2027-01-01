#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesraceform.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BGSDefaultObject CompanionDisableMenuAllDO_SC("CompanionDisableMenuAll_DO", KYWD_ID, "Disables all companion-based menu use.");

BGSDefaultObject CompanionDisableMenuCommandDO_SC("CompanionDisableMenuCommand_DO", KYWD_ID,
                                                  "Disables the ability to command a companion.");

BGSDefaultObject CompanionDisableMenuDialogueDO_SC("CompanionDisableMenuDialogue_DO", KYWD_ID,
                                                   "Disables the ability to enter dialogue with a companion.");

BGSDefaultObject CompanionDisableMenuDismissDO_SC("CompanionDisableMenuDismiss_DO", KYWD_ID,
                                                  "Disables the ability to dismiss a companion.");

BGSDefaultObject CompanionDisableMenuTradeDO_SC("CompanionDisableMenuTrade_DO", KYWD_ID, "Disables the ability to trade with a companion.");

BGSDefaultObject FastTravelFlightLandingLinkedRefKeyword_DO("FastTravelFlightLandingLinkedRefKeyword_DO", KYWD_ID,
                                                            "Used to point flying creatures to a perch reference so they don't land right on a map marker.");

BGSDefaultObject PassengerMountCanFastTravel_DO("PassengerMountCanFastTravel_DO", KYWD_ID,
                                                "Used to identify whether a passenger mount is capable of doing fast travel.");

namespace ActorUtils {

bool IsImmobile(const TESObjectREFR &arRef) {
    TESNPC *pnpc = static_cast<TESNPC *>((arRef.GetFormTypeAsChar() == ACHR_ID ? &arRef : 0) ? arRef.GetObjectReference() : 0);
    return pnpc && pnpc->GetRace() && pnpc->GetRace()->IsImmobile();
}

}  // namespace ActorUtils
