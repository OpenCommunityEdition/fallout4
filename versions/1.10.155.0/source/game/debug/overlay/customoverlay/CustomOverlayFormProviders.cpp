#include <functional>
#include "bscore/bsassert.h"
#include "bscore/bsstring.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlayformproviders.local.h"
#include "game/debug/overlay/customoverlay/customoverlayproviders.h"
#include "game/debug/overlay/customoverlay/customoverlayutils.h"
#include "game/gameenums.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"

#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\CustomOverlay\\CustomOverlayFormProviders.cpp"

namespace CustomOverlay { namespace {

const BSFixedString sIDCommandC("ID");

const BSFixedString sNameCommandC("Name");

const BSFixedString sTypeCommandC("Type");

const BSFixedStringCS sUnknownDisplayStringErrorC("Unknown Form display string");

const BSFixedStringCS sNoneC("None");

bool EqualForCommand(TESForm *apContext, Command aeCommand, const BSFixedString &asValue) {
    bool bretVal = false;
    switch (aeCommand) {
    case ID: {
        char *sendPos = nullptr;
        unsigned int uiformID = strtoul(asValue.QString(), &sendPos, 16);
        bretVal = uiformID == apContext->GetFormID();
        break;
    }
    case Name:
        bretVal = BSFixedString(apContext->GetFormEditorID()) == asValue;
        break;
    case Type:
        bretVal = BSFixedString(formEnumString[apContext->GetFormType()].pFormString) == asValue;
        break;
    default:
        BSASSERT(62, false, "Unknown command type that caller should have checked");
        break;
    }
    return bretVal;
}

Command StringToCommand(const BSFixedString &asCommand) {
    Command ecommand = Invalid;
    if (asCommand == sIDCommandC)
        ecommand = ID;
    else if (asCommand == sNameCommandC)
        ecommand = Name;
    else if (asCommand == sTypeCommandC)
        ecommand = Type;
    return ecommand;
}

FormBoolProvider::FormBoolProvider() {
}

AutoRegisterProvider<FormBoolProvider> autoRegisterFormBool("Form");

bool FormBoolProvider::Convert(TESForm *apContext, const ICustomOverlay *, const BSFixedString &asCondition, bool &arbResult,
                               const std::function<void(const char *)> &aOutputError) const {
    bool bretVal = false;
    if (apContext) {
        BSFixedString scommand;
        BSFixedString scompareValue;
        ComparisonType ecomparisonType;
        if (ParseComparisonString(asCondition, scommand, scompareValue, ecomparisonType)) {
            Command ecommand = StringToCommand(scommand);
            if (ecommand != Invalid) {
                switch (ecomparisonType) {
                case Equal:
                    bretVal = true;
                    arbResult = EqualForCommand(apContext, ecommand, scompareValue);
                    break;
                case NotEqual:
                    bretVal = true;
                    arbResult = !EqualForCommand(apContext, ecommand, scompareValue);
                    break;
                default:
                    if (aOutputError)
                        aOutputError("Unsupported comparison type");
                    break;
                }
            } else if (aOutputError) {
                aOutputError("Malformed comparison string - unknown command");
            }
        } else if (aOutputError) {
            aOutputError("Malformed comparison string");
        }
    } else if (aOutputError) {
        aOutputError("Form bool conversion requires a non-None form");
    }
    return bretVal;
}

FormDisplayProvider::FormDisplayProvider() {
}

AutoRegisterProvider<FormDisplayProvider> autoRegisterFormDisplay("Form");

FormFormProvider::FormFormProvider() {
}

AutoRegisterProvider<FormFormProvider> autoRegisterFormForm("Form");

}}  // namespace CustomOverlay
