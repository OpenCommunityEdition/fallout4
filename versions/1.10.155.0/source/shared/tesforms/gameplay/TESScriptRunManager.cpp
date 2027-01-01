#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptrunmanager.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"

void ScriptRunner::SetError(Script *apScript, SCRIPT_ERROR aeSCRIPT_ERROR) {
    m_error = aeSCRIPT_ERROR;
}

ScriptRunManager::ScriptRunManager() : m_pScriptRunner(0), pCurrentRunner(0) {}
