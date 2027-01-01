#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/xinisetting.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptcompiler.h"
#include "shared/tesforms/gameplay/tesscriptrunmanager.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern bool bProcessScripts;

SettingT<INISettingCollection> fQuestScriptDelayTime("fQuestScriptDelayTime:MAIN", 5.0f);

void ScriptLocals::InitializeData(Script *apScript) {
    ClearActionList();
    ClearVariableList();
    m_pMasterScript = apScript;
    if (apScript)
        m_pLocalList = apScript->CreateLocalList();
}

Script::~Script() {
    Script::ClearData();
}

void Script::InitItemImpl() {
    InitItem(this);
}

void Script::RunScriptEffectStart(TESObjectREFR *apTargetRef, ScriptLocals *apEffectLocals) {
    ScriptRunManager::Instance()->Run(this, apTargetRef, apEffectLocals, 0, false, true, false, 0.0f);
}

void Script::RunScriptEffectFinish(TESObjectREFR *apTargetRef, ScriptLocals *apEffectLocals) {
    ScriptRunManager::Instance()->Run(this, apTargetRef, apEffectLocals, 0, false, false, true, 0.0f);
}

void Script::RunScriptEffectUpdate(TESObjectREFR *apTargetRef, ScriptLocals *apEffectLocals, float afSecondsElapsed) {
    ScriptRunManager::Instance()->Run(this, apTargetRef, apEffectLocals, 0, false, false, false, afSecondsElapsed);
}

bool Script::CompilePartialScript(ScriptCompiler *apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR *apOwnerObject) {
    AutoMemContext memContext(MC_VM_SYSTEM, true, __FILE__, __LINE__);
    return apCompiler->CompilePartialScript(this, apOwnerObject, aeCompilerIndex, false) && m_header.dataSize != 0;
}

void Script::SetProcessScripts(bool abProcessScripts) {
    bProcessScripts = abProcessScripts;
}

bool Script::GetProcessScripts() {
    return bProcessScripts;
}
