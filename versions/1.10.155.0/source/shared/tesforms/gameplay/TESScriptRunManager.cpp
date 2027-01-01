#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptrunmanager.h"

ScriptRunner::ScriptRunner() {
    m_scriptRunning = nullptr;
    m_error = ERROR_SCRIPT_NOERROR;
    m_expError = ERROR_EXPRESSION_NOERROR;
    m_ifNested = 0;
    memset(m_ifFlags, 0, sizeof(m_ifFlags));
    m_currentContainer = nullptr;
    m_currentObject = nullptr;
    m_currentVars = nullptr;
    m_global = nullptr;
    m_bScriptErrorFound = false;
}

void ScriptRunner::SetError(Script *, SCRIPT_ERROR errorCode) {
    m_error = errorCode;
}

ScriptRunManager::ScriptRunManager() {
    m_pScriptRunner = nullptr;
    pCurrentRunner = nullptr;
}
