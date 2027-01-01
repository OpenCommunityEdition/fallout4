#include "game/debug/debugtextpages/debugtextweapon.h"
#include "shared/tesforms/world/tesobjectrefr.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextWeapon, "Weapon")

DebugTextWeapon::DebugTextWeapon(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}
