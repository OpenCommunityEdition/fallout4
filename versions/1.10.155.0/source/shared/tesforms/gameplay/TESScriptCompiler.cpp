#include <windows.h>
#include "bscore/bscoretypes.h"
#include "bspathfinding/movementlargedelta.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/tesscriptcompiler.h"
#include "shared/tesforms/gameplay/tesscriptcompiler.local.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"
#include "shared/tesforms/objects/tesobjectdef.h"

extern SCRIPT_FUNCTION scriptConsole[522];
extern SCRIPT_FUNCTION scriptFunctions[819];

void ScriptCompiler::VerifyParameters(SCRIPT_FUNCTION *apFunctionArray, int aiCount) {}

ScriptCompiler::ScriptCompiler() {}

ScriptCompiler::~ScriptCompiler() {}

SCRIPT_FUNCTION *ScriptCompiler::GetFunctionDef(SCRIPT_OUTPUT aeExpression) {
    if (aeExpression >= START_OF_CONSOLE_SECTION && aeExpression <= FUNCTION_GET_ORBIS_MOD_INFO)
        return &scriptConsole[aeExpression - 256];
    if (aeExpression >= START_OF_FUNCTION_SECTION && aeExpression <= FUNCTION_IS_IN_ROBOT_WORKBENCH)
        return &scriptFunctions[aeExpression - 0x1000];
    return 0;
}

namespace {

FindObjectTypeHelper::FindObjectTypeHelper(const char *apText) : pTextToMatch(apText), eType(OBJECT_COUNT) {}

BSContainer::ForEachResult FindObjectTypeHelper::VisitFactory(const IFormFactory &arFactory) {
    if (_stricmp(pTextToMatch, arFactory.GetObjectName()) == 0) {
        eType = arFactory.GetObjectType();
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

FindMovementIdleEnumHelper::FindMovementIdleEnumHelper(const char *apText) : pTextToMatch(apText), bMatched(false) {}

}  // namespace

bool ScriptCompiler::MessageBoxCompile(unsigned short asParamCount, const SCRIPT_PARAMETER *apParameters, SCRIPT_LINE *apScriptLine,
                                       ScriptCompileData *apCompileData) {
    return MessageBoxCompile(asParamCount, apParameters, apScriptLine, apCompileData, true, false);
}

bool ScriptCompiler::MessageCompile(unsigned short asParamCount, const SCRIPT_PARAMETER *apParameters, SCRIPT_LINE *apScriptLine,
                                    ScriptCompileData *apCompileData) {
    return MessageBoxCompile(asParamCount, apParameters, apScriptLine, apCompileData, false, false);
}

bool ScriptCompiler::OldMessageCompile(unsigned short asParamCount, const SCRIPT_PARAMETER *apParameters, SCRIPT_LINE *apScriptLine,
                                       ScriptCompileData *apCompileData) {
    return MessageBoxCompile(asParamCount, apParameters, apScriptLine, apCompileData, false, true);
}
