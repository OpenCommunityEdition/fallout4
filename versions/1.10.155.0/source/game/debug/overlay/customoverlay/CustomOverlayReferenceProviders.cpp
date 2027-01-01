#include "bscore/bsassert.h"
#include "bscore/bssha1.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlayproviders.h"
#include "game/debug/overlay/customoverlay/customoverlayreferenceproviders.local.h"
#include "game/debug/overlay/customoverlay/customoverlayutils.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\CustomOverlay\\CustomOverlayReferenceProviders.cpp"

namespace CustomOverlay { namespace {

const BSFixedString sValueCommandC("Value");

const BSFixedString sBaseValueCommandC("BaseValue");

const BSFixedString sValuePercentageCommandC("ValuePercentage");

const BSFixedStringCS sUnknownCommandErrorC("Unknown display command");

const BSFixedStringCS sMalformedStringErrorC("Malformed display string");

const BSFixedStringCS sUnknownValueNameErrorC("Unknown value name");

const BSFixedStringCS sNotAReferenceErrorC("Not a reference");

const BSFixedStringCS sFailedToGetValueErrorC("Failed to get value");

const BSFixedStringCS sNoneC("None");

Command StringToCommand(const BSFixedString &asCommand) {
    Command ecommand = Invalid;
    if (asCommand == sValueCommandC)
        ecommand = Value;
    else if (asCommand == sBaseValueCommandC)
        ecommand = BaseValue;
    else if (asCommand == sValuePercentageCommandC)
        ecommand = ValuePercentage;
    return ecommand;
}

ActorValueInfo *GetInfo(const BSFixedString &asValueName) {
    ActorValueInfo *pinfo = nullptr;
    TESForm *pform = TESForm::GetFormByEditorID(asValueName);
    if (!pform) {
        char *sendPos = nullptr;
        unsigned int uiformID = strtoul(asValueName.QString(), &sendPos, 16);
        pform = TESForm::GetFormByNumericID(uiformID);
    }
    if (pform)
        pinfo = pform->GetFormType() == AVIF_ID ? static_cast<ActorValueInfo *>(pform) : nullptr;
    return pinfo;
}

ReferenceBoolProvider::ReferenceBoolProvider() {
}

AutoRegisterProvider<ReferenceBoolProvider> autoRegisterReferenceBool("Reference");

ReferenceDisplayProvider::ReferenceDisplayProvider() {
}

AutoRegisterProvider<ReferenceDisplayProvider> autoRegisterReferenceDisplay("Reference");

}}  // namespace CustomOverlay
