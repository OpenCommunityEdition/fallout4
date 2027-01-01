#include "shared/tesforms/objects/tesobjectcont.h"
#include "shared/tesforms/world/tesobjectrefr.h"

void TESObjectCONT::InitializeData() {
    Data.cContFlags = 0;
    pOpenSound = 0;
    pCloseSound = 0;
    pTakeAllSound = 0;
    pContainsOnlyList = 0;
}

void TESObjectCONT::HandleOpenStart(TESObjectREFR *apREFR, TESObjectREFR *apREFR2, bool abValue) {
    if (!abValue && pOpenSound && apREFR)
        apREFR->PlayOneShotSoundAtRef(*pOpenSound);
}

void TESObjectCONT::HandleCloseStart(TESObjectREFR *apREFR, TESObjectREFR *apREFR2, bool abValue) {
    if (!abValue && pCloseSound && apREFR)
        apREFR->PlayOneShotSoundAtRef(*pCloseSound);
}
