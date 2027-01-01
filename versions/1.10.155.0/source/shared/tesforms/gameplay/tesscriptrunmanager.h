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
    bool Run(Script * apScript, TESObjectREFR * apOwnerObject, ScriptLocals * apOwnerVars, TESObjectREFR * apOwnerContainer, bool abIsPartialScript, bool abScriptEffectStart, bool abScriptEffectFinish, float afSecondsElapsed);
    bool InitActionList(Script * apScript, TESObjectREFR * apOwnerObject, ScriptLocals * apOwnerVars);
    void Endian(Script * apScript);
    bool IsRunning();
protected:
    bool EvaluateLine(Script * apScript, const SCRIPT_OUTPUT aeExp, TESObjectREFR * apFunctionOwner, int & aiLineSize, const unsigned int auiDataOffset, unsigned int & aiSkipLines, const unsigned int auiCurrentLine, bool abEndian, bool abActionInit);
    bool GetNextLine(Script * apScript, SCRIPT_OUTPUT & aeNextExp, unsigned int & auiDataOffset, int & aiLineSize, TESObjectREFR ** appRefObject, bool abSkip);
    bool EndianNextLine(Script * apScript, SCRIPT_OUTPUT & aeNextExp, unsigned int & auiDataOffset, int & aiLineSize, TESObjectREFR ** appRefObject);
    void SetError(Script *, SCRIPT_ERROR);
    void ScriptError(Script * apScript, const char * text, ...);
private:
    TESObjectREFR * m_currentContainer;  // 0x0
    TESObject * m_currentObject;  // 0x8
    ScriptLocals * m_currentVars;  // 0x10
    TESGlobal * m_global;  // 0x18
    Script * m_scriptRunning;  // 0x20
    SCRIPT_ERROR m_error;  // 0x28
    EXPRESSION_ERROR m_expError;  // 0x2c
    int m_ifNested;  // 0x30
    int m_ifFlags[10];  // 0x34
    bool m_bScriptErrorFound;  // 0x5c
    bool m_bStopObjectScriptExecution;  // 0x5d
};

class ScriptRunManager {
public:
    ~ScriptRunManager();
    static ScriptRunManager * Instance();
    bool Run(Script * apScript, TESObjectREFR * apOwnerObject, ScriptLocals * apOwnerVars, TESObjectREFR * apOwnerContainer, bool abIsPartialScript, bool abScriptEffectStart, bool abScriptEffectFinish, float afSecondsElapsed);
    bool InitActionList(Script * apScript, TESObjectREFR * apOwnerObject, ScriptLocals * apOwnerVars);
    void Endian(Script * apScript);
    ScriptRunner * QCurrentScriptRunner();
protected:
    ScriptRunManager();
private:
    ScriptRunner * m_pScriptRunner;  // 0x0
    ScriptRunner * pCurrentRunner;  // 0x8
};
