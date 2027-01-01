#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptfunctions_console.local.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

const char *OutputInfoStream::PrefixName(const char *apName) {
    return apName;
}

ShowGlobalHelp::ShowGlobalHelp(char *apHelpSearchString) : pHelpSearchString(apHelpSearchString) {}

}  // namespace

unsigned int GetMemorySizeOfTexture(NiTexture *apTex) {
    return 0;
}

namespace {

AddSpellFunctor::AddSpellFunctor() : uiCount(0) {}

}  // namespace

bool Script::ToggleStaticObjectTessellation(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript, ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    return false;
}
