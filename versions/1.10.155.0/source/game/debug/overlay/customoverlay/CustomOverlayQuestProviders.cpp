#include <functional>
#include "bscore/bsstring.h"
#include "bscore/memorymanager.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlayproviders.h"
#include "game/debug/overlay/customoverlay/customoverlayquestproviders.local.h"
#include "game/debug/overlay/customoverlay/customoverlayutils.h"
#include "scaleform/src/gfx/gfx_moviedef.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/tesobjectrefr.h"

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\CustomOverlay\\CustomOverlayQuestProviders.cpp"

namespace CustomOverlay { namespace {

const BSFixedString sEnabledCommandC("Enabled");

const BSFixedString sStateCommandC("State");

const BSFixedString sCurrentStageCommandC("CurrentStage");

const BSFixedString sStageDoneCommandC("StageDone");

const BSFixedString sPriorityCommandC("Priority");

const BSFixedString sAliasCommandC("Alias");

const BSFixedString sTrueC("True");

const BSFixedString sFalseC("False");

const BSFixedString sStoppedC("Stopped");

const BSFixedString sWaitingForStage("Waiting for stage");

const BSFixedString sWaitingForPromotion("Waiting for promotion");

const BSFixedString sRunningC("Running");

const BSFixedString sEnabledC("Enabled");

const BSFixedStringCS sNoneC("None");

const BSFixedStringCS sNotAQuestErrorC("Not a quest");

const BSFixedStringCS sUnknownCommandErrorC("Unknown display command");

const BSFixedStringCS sMalformedStringErrorC("Malformed display string");

const BSFixedStringCS sUnknownAliasErrorC("Unknown alias");

const BSFixedStringCS sUnknownAliasTypeErrorC("Unknown alias type");

const BSFixedStringCS sOutOfRangeIndexErrorC("Out of range index");

const BSFixedStringCS sOutOfRangeStageErrorC("Out of range stage");

const BSFixedStringCS sInvalidStageErrorC("Invalid stage number");

Command StringToCommand(const BSFixedString &asCommand) {
    Command ecommand = Invalid;
    if (asCommand == sEnabledCommandC)
        ecommand = Enabled;
    else if (asCommand == sStateCommandC)
        ecommand = State;
    else if (asCommand == sCurrentStageCommandC)
        ecommand = CurrentStage;
    else if (asCommand == sStageDoneCommandC)
        ecommand = StageDone;
    else if (asCommand == sPriorityCommandC)
        ecommand = Priority;
    else if (asCommand == sAliasCommandC)
        ecommand = Alias;
    return ecommand;
}

BSFixedString GetQuestState(const TESQuest &aQuest) {
    BSFixedString sretVal(sStoppedC);
    if (aQuest.QIsStopping())
        sretVal = sWaitingForStage;
    else if (aQuest.QWaitingOnPromote())
        sretVal = sWaitingForPromotion;
    else if (aQuest.QRunning())
        sretVal = sRunningC;
    else if (aQuest.QEnabled())
        sretVal = sEnabledC;
    return sretVal;
}

BSFixedStringCS GetFormDisplayString(const TESForm *apForm) {
    BSFixedStringCS sretVal(sNoneC);
    if (apForm) {
        BSStaticStringT<256> sbuffer;
        sbuffer.SPrintF("%s (%08X)", apForm->GetFormEditorID(), apForm->GetFormID());
        sretVal << sbuffer;
    }
    return sretVal;
}

bool CompareQuestState(const TESQuest &aQuest, const BSFixedString &asValue, const ComparisonType aeType, bool &arbResult,
                       const std::function<void(const char *)> &aOutputError) {
    bool bretVal = true;
    BSFixedString squestState = GetQuestState(aQuest);
    switch (aeType) {
    case Equal:
        arbResult = squestState == asValue;
        break;
    case NotEqual:
        arbResult = squestState != asValue;
        break;
    default:
        bretVal = false;
        if (aOutputError)
            aOutputError("Unsupported quest state comparison - only equality or inequality allowed");
        break;
    }
    return bretVal;
}

QuestBoolProvider::QuestBoolProvider() {
}

AutoRegisterProvider<QuestBoolProvider> autoRegisterQuestBool("Quest");

QuestDisplayProvider::QuestDisplayProvider() {
}

AutoRegisterProvider<QuestDisplayProvider> autoRegisterQuestDisplay("Quest");

QuestFormProvider::QuestFormProvider() {
}

AutoRegisterProvider<QuestFormProvider> autoRegisterQuestForm("Quest");

}}  // namespace CustomOverlay
