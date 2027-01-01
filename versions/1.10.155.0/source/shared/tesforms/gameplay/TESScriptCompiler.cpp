#include "bspathfinding/movementlargedelta.h"
#include "shared/tesforms/gameplay/tesscriptcompiler.h"
#include "shared/tesforms/gameplay/tesscriptcompiler.local.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"
#include "shared/tesforms/objects/tesobjectdef.h"

void ScriptCompiler::VerifyParameters(SCRIPT_FUNCTION *apFunctionArray, int aiCount) {}

namespace {

FindObjectTypeHelper::FindObjectTypeHelper(const char *apText) : pTextToMatch(apText), eType(OBJECT_COUNT) {}

FindMovementIdleEnumHelper::FindMovementIdleEnumHelper(const char *apText) : pTextToMatch(apText), bMatched(false) {}

}  // namespace
