#pragma once
#include "shared/sharedenums.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"

class Script;
class ScriptLocals;
class ScriptRunManager;
class ScriptRunner;
class TESGlobal;
class TESObject;
class TESObjectREFR;

class ScriptRunner {
public:
    ScriptRunner();
    void StopObjectScriptExecution();
    bool Run(Script *apScript, TESObjectREFR *apOwnerObject, ScriptLocals *apOwnerVars, TESObjectREFR *apOwnerContainer,
             bool abIsPartialScript, bool abScriptEffectStart, bool abScriptEffectFinish, float afSecondsElapsed);
    bool InitActionList(Script *apScript, TESObjectREFR *apOwnerObject, ScriptLocals *apOwnerVars);
    void Endian(Script *apScript);
    bool IsRunning() { return m_scriptRunning != 0; }
protected:
    bool EvaluateLine(Script *apScript, const SCRIPT_OUTPUT aeExp, TESObjectREFR *apFunctionOwner, int &aiLineSize,
                      const unsigned int auiDataOffset, unsigned int &aiSkipLines, const unsigned int auiCurrentLine, bool abEndian,
                      bool abActionInit);
    bool GetNextLine(Script *apScript, SCRIPT_OUTPUT &aeNextExp, unsigned int &auiDataOffset, int &aiLineSize, TESObjectREFR **appRefObject,
                     bool abSkip);
    bool EndianNextLine(Script *apScript, SCRIPT_OUTPUT &aeNextExp, unsigned int &auiDataOffset, int &aiLineSize,
                        TESObjectREFR **appRefObject);
    void SetError(Script *, SCRIPT_ERROR);
    void ScriptError(Script *apScript, const char *text, ...);
private:
    TESObjectREFR *m_currentContainer;
    TESObject *m_currentObject;
    ScriptLocals *m_currentVars;
    TESGlobal *m_global;
    Script *m_scriptRunning;
    SCRIPT_ERROR m_error;
    EXPRESSION_ERROR m_expError;
    int m_ifNested;
    int m_ifFlags[10];
    bool m_bScriptErrorFound;
    bool m_bStopObjectScriptExecution;
};

class ScriptRunManager {
public:
    ~ScriptRunManager();
    static ScriptRunManager *Instance();
    bool Run(Script *apScript, TESObjectREFR *apOwnerObject, ScriptLocals *apOwnerVars, TESObjectREFR *apOwnerContainer,
             bool abIsPartialScript, bool abScriptEffectStart, bool abScriptEffectFinish, float afSecondsElapsed);
    bool InitActionList(Script *apScript, TESObjectREFR *apOwnerObject, ScriptLocals *apOwnerVars);
    void Endian(Script *apScript);
    ScriptRunner *QCurrentScriptRunner();
protected:
    ScriptRunManager();
private:
    ScriptRunner *m_pScriptRunner;
    ScriptRunner *pCurrentRunner;
};
