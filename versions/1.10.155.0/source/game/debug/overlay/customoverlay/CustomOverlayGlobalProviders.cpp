#include "bscore/bssha1.h"
#include "bscore/bsstring.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlayglobalproviders.local.h"
#include "game/debug/overlay/customoverlay/customoverlayproviders.h"
#include "game/debug/overlay/customoverlay/customoverlayutils.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/tesglobal.h"

namespace CustomOverlay { namespace {

const BSFixedString sValueCommandC("Value");

const BSFixedStringCS sUnknownCommandErrorC("Unknown display command");

const BSFixedStringCS sNotAGlobalErrorC("Not a global");

const BSFixedStringCS sNoneC("None");

Command StringToCommand(const BSFixedString &asCommand) {
    Command ecommand = Invalid;
    if (asCommand == sValueCommandC)
        ecommand = Value;
    return ecommand;
}

GlobalBoolProvider::GlobalBoolProvider() {
}

AutoRegisterProvider<GlobalBoolProvider> autoRegisterGlobalBool("Global");

GlobalDisplayProvider::GlobalDisplayProvider() {
}

AutoRegisterProvider<GlobalDisplayProvider> autoRegisterGlobalDisplay("Global");

bool GlobalDisplayProvider::GetDisplayString(TESForm *apContext, const ICustomOverlay *, const BSFixedString &asData, BSFixedStringCS &arsDisplay) const {
    bool bretVal = false;
    if (apContext) {
        TESGlobal *pglobal = apContext->GetFormType() == GLOB_ID ? static_cast<TESGlobal *>(apContext) : nullptr;
        if (pglobal) {
            if (StringToCommand(asData) == Value) {
                BSStaticStringT<256> sbuffer;
                sbuffer.SPrintF("%0.02f", pglobal->GetValue());
                arsDisplay << sbuffer;
                bretVal = true;
            } else {
                arsDisplay = sUnknownCommandErrorC;
            }
        } else {
            arsDisplay = sNotAGlobalErrorC;
        }
    } else {
        arsDisplay = sNoneC;
    }
    return bretVal;
}

}}  // namespace CustomOverlay
