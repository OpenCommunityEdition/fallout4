#include "bsgraphics/bsgraphicsstate.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlaypapyrusproviders.local.h"
#include "game/debug/overlay/customoverlay/customoverlayproviders.h"
#include "game/debug/overlay/customoverlay/customoverlayutils.h"
#include "shared/nvflex/timer.h"

namespace CustomOverlay { namespace {

const BSFixedString sHasScriptCommandC("HasScript");

const BSFixedString sVariableCommandC("Var");

const BSFixedString sTimerCommandC("Timer");

const BSFixedString sGameTimerCommandC("GameTimer");

const BSFixedString sStateCommandC("State");

const BSFixedString sEmptyStateComparisonC("\"\"");

const BSFixedStringCS sMissingFormErrorC("No form");

const BSFixedStringCS sMalformedStringErrorC("Malformed display string");

const BSFixedStringCS sUnknownCommandErrorC("Unknown command");

const BSFixedStringCS sMissingScriptErrorC("Missing script");

const BSFixedStringCS sMissingVariableErrorC("Missing variable");

const BSFixedStringCS sNotAutoPropertyErrorC("Not an auto property");

const BSFixedStringCS sFailedToGetValueErrorC("Failed to get value");

const BSFixedStringCS sMalformedVariableC("Malformed variable");

const BSFixedStringCS sVariableIsntArrayC("Variable isn't array");

const BSFixedStringCS sArrayIndexOutOfRangeC("Array index out of range");

const BSFixedStringCS sVariableIsntStructC("Variable isn't struct");

const BSFixedStringCS sStructVarNameInvalidC("Struct variable name invalid");

const BSFixedStringCS sInvalidTimerIDErrorC("Invalid timer ID");

const BSFixedStringCS sTimerNotRunningErrorC("Timer not running");

Command StringToCommand(const BSFixedString &asCommand) {
    Command ecommand = Invalid;
    if (asCommand == sHasScriptCommandC)
        ecommand = HasScript;
    else if (asCommand == sVariableCommandC)
        ecommand = Var;
    else if (asCommand == sTimerCommandC)
        ecommand = Timer;
    else if (asCommand == sGameTimerCommandC)
        ecommand = GameTimer;
    else if (asCommand == sStateCommandC)
        ecommand = State;
    return ecommand;
}

PapyrusBoolProvider::PapyrusBoolProvider() {
}

AutoRegisterProvider<PapyrusBoolProvider> autoRegisterPapyrusBool("Papyrus");

PapyrusDisplayProvider::PapyrusDisplayProvider() {
}

AutoRegisterProvider<PapyrusDisplayProvider> autoRegisterPapyrusDisplay("Papyrus");

PapyrusFormProvider::PapyrusFormProvider() {
}

AutoRegisterProvider<PapyrusFormProvider> autoRegisterPapyrusForm("Papyrus");

}}  // namespace CustomOverlay
