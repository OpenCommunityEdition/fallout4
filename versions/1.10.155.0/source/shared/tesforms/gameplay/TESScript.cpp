#include <string.h>
#include <windows.h>
#include "bscore/bscoretypes.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bscore/newoverloads.inl"
#include "bsmain/xinisetting.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptcompiler.h"
#include "shared/tesforms/gameplay/tesscriptrunmanager.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"
#include "shared/tesforms/gameplay/tesscriptvariable.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Gameplay\\TESScript.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern bool bProcessScripts;

SettingT<INISettingCollection> fQuestScriptDelayTime("fQuestScriptDelayTime:MAIN", 5.0f);
BSCriticalSection Script::ScriptRefListCrit;

void ScriptLocals::ClearActionList() {
    if (m_pActionList) {
        while (m_pActionList->GetItem()) {
            ACTION_OBJECT *paction = m_pActionList->GetItem();
            m_pActionList->RemoveHead();
            delete paction;
        }
        delete m_pActionList;
        m_pActionList = nullptr;
    }
}

void ScriptLocals::InitializeData(Script *apScript) {
    ClearActionList();
    ClearVariableList();
    m_pMasterScript = apScript;
    if (apScript)
        m_pLocalList = apScript->CreateLocalList();
}

void ScriptLocals::ClearActionFlags() {
    BSSimpleList<ACTION_OBJECT *> *pList = m_pActionList;
    if (pList) {
        unsigned int zero = 0;
        do {
            ACTION_OBJECT *used = pList->GetItem();
            if (!used)
                break;
            BSSimpleList<ACTION_OBJECT *> *next = pList->GetNext();
            used->iFlags = zero;
            pList = next;
        } while (pList);
    }
}

ACTION_OBJECT *ScriptLocals::GetActionObject(TESForm *apActionForm, bool abReturnDefault) {
    if (!m_pActionList)
        return nullptr;

    ACTION_OBJECT *used = nullptr;
    ACTION_OBJECT *defaultAction = nullptr;
    BSSimpleList<ACTION_OBJECT *> *pList = m_pActionList;
    while (pList && pList->GetItem()) {
        ACTION_OBJECT *paction = pList->GetItem();
        if (paction->pForm == apActionForm)
            return paction;
        if (!paction->pForm)
            defaultAction = paction;
        pList = pList->GetNext();
    }

    if (abReturnDefault)
        used = defaultAction;
    return used;
}

Script::~Script() {
    Script::ClearData();
}

void Script::ClearData() {
    char *ref = m_data;
    ourFree(ref);
    ref = m_text;
    ourFree(ref);
    ClearVariableList();
    ClearAllReferenceObjects();
}

void Script::ClearVariableList() {
    BSSimpleList<ScriptVariable *> *plist = GetVariableList();
    while (plist && !plist->IsEmpty()) {
        ScriptVariable *pvariable = plist->GetItem();
        delete pvariable;
        plist->RemoveHead();
    }
}

bool Script::IsPendingDisabledReference(TESObjectREFR *apRef) {
    bool bretval = false;
    ScriptRefListCrit.Enter();
    if (apRef) {
        BSSimpleList<TESObjectREFR *> *pkFirst = &ReferencesToDisable;
        do {
            if (pkFirst->GetItem() == apRef) {
                bretval = true;
                break;
            }
            pkFirst = pkFirst->GetNext();
        } while (pkFirst);
    }
    ScriptRefListCrit.Leave();
    return bretval;
}

bool Script::IsPendingEnabledReference(TESObjectREFR *apRef) {
    bool bretval = false;
    ScriptRefListCrit.Enter();
    if (apRef) {
        for (BSSimpleList<TESObjectREFR *> *pkFirst = &ReferencesToEnable; pkFirst; pkFirst = pkFirst->GetNext()) {
            if (pkFirst->GetItem() == apRef) {
                bretval = true;
                break;
            }
        }
    }
    ScriptRefListCrit.Leave();
    return bretval;
}

bool Script::IsPendingFadeDisabledReference(TESObjectREFR *apRef) {
    bool bretval = false;
    ScriptRefListCrit.Enter();
    if (apRef) {
        for (BSSimpleList<TESObjectREFR *> *pkFirst = &ReferencesToFadeDisable; pkFirst; pkFirst = pkFirst->GetNext()) {
            if (pkFirst->GetItem() == apRef) {
                bretval = true;
                break;
            }
        }
    }
    ScriptRefListCrit.Leave();
    return bretval;
}

void Script::SetCompileData(unsigned int auiDataSize, char *apCompileData) {
    char *old = m_data;
    ourFree(old);
    m_data = 0;
    m_header.dataSize = auiDataSize;
    if (!auiDataSize)
        return;
    unsigned __int64 size = auiDataSize;
    char *block = new char[size];
    ourMemset(block, 0, size);
    m_data = block;
    ourMemcpy(block, apCompileData, m_header.dataSize);
}

bool Script::NeedsUpdate(ScriptCompileData *apCompileData) {
    if (GetFormEditorIDLength() && apCompileData->cScriptName.QLength()) {
        if (BSstricmp(GetFormEditorID(), apCompileData->cScriptName.QString()))
            return true;
    }
    if (m_header.dataSize != apCompileData->header.dataSize)
        return true;
    if (m_header.refObjectCount != apCompileData->header.refObjectCount)
        return true;
    char *compiledScript = apCompileData->pOutput;
    for (unsigned int n = 0; n < m_header.dataSize; ++n, ++compiledScript) {
        if (m_data[n] != *compiledScript)
            return true;
    }
    BSSimpleList<ScriptVariable *> *pOldList = apCompileData->GetVariableList();
    BSSimpleList<ScriptVariable *> *pNewList = GetVariableList();
    unsigned int uiItems = 0;
    for (BSSimpleList<ScriptVariable *> *plist = pOldList; plist; plist = plist->GetNext()) {
        if (plist->GetItem())
            ++uiItems;
    }
    unsigned int count = 0;
    for (BSSimpleList<ScriptVariable *> *node = pNewList; node; node = node->GetNext()) {
        if (node->GetItem())
            ++count;
    }
    if (uiItems != count)
        return true;
    for (; pOldList && pNewList; pOldList = pOldList->GetNext(), pNewList = pNewList->GetNext()) {
        ScriptVariable *pold = pOldList->GetItem();
        ScriptVariable *pnew = pNewList->GetItem();
        if (pold && pnew && pold->Compare(pnew))
            return true;
    }
    BSSimpleList<SCRIPT_REFERENCED_OBJECT *> *theirKeywords = apCompileData->GetReferencedObjectList();
    BSSimpleList<SCRIPT_REFERENCED_OBJECT *> *ourKeywords = GetReferencedObjectList();
    unsigned int uiValue = 0;
    for (BSSimpleList<SCRIPT_REFERENCED_OBJECT *> *pSimpleList = theirKeywords; pSimpleList; pSimpleList = pSimpleList->GetNext()) {
        if (pSimpleList->GetItem())
            ++uiValue;
    }
    unsigned int otherCount = 0;
    for (BSSimpleList<SCRIPT_REFERENCED_OBJECT *> *otherNode = ourKeywords; otherNode; otherNode = otherNode->GetNext()) {
        if (otherNode->GetItem())
            ++otherCount;
    }
    if (uiValue != otherCount)
        return true;
    for (; theirKeywords && ourKeywords; theirKeywords = theirKeywords->GetNext(), ourKeywords = ourKeywords->GetNext()) {
        SCRIPT_REFERENCED_OBJECT *theirs = theirKeywords->GetItem();
        SCRIPT_REFERENCED_OBJECT *ours = ourKeywords->GetItem();
        if (theirs && ours && theirs->pForm != ours->pForm)
            return true;
    }
    return false;
}

void Script::InitItemImpl() {
    InitItem(this);
}

void Script::CopyVariableList(BSSimpleList<ScriptVariable *> *apSource, BSSimpleList<ScriptVariable *> *apDest, Script *apOwner) {
    if (apDest && apSource) {
        for (BSSimpleList<ScriptVariable *> *piter = apSource; piter && !piter->IsEmpty(); piter = piter->GetNext()) {
            ScriptVariable *pcopy = new ScriptVariable(piter->GetItem());
            if (pcopy)
                apDest->AddTail(pcopy);
        }
    }
}

const char *Script::GetVariableName(unsigned int auiID) {
    BSSimpleList<ScriptVariable *> *pList = &listVariables;
    while (pList && pList->GetItem()) {
        ScriptVariable *pVar = pList->GetItem();
        pList = pList->GetNext();
        if (pVar->data.uiID == auiID)
            return pVar->cName.QString();
    }
    return nullptr;
}

// The integers come before the floats in the order that the index counts.
unsigned int Script::ConvertIndexToID(unsigned int auiIndex) {
    unsigned int iCurrentIndex = 0;
    unsigned int iShortCount = 0;
    BSSimpleList<ScriptVariable *> *pList = &listVariables;
    while (pList && pList->GetItem()) {
        ScriptVariable *pVar = pList->GetItem();
        pList = pList->GetNext();
        if (pVar->data.bIsInteger)
            ++iShortCount;
    }

    bool bWantFloat = auiIndex >= iShortCount;
    if (bWantFloat)
        auiIndex -= iShortCount;

    pList = &listVariables;
    while (pList && pList->GetItem()) {
        ScriptVariable *pVar = pList->GetItem();
        pList = pList->GetNext();
        if ((pVar->data.bIsInteger && !bWantFloat) || (!pVar->data.bIsInteger && bWantFloat)) {
            if (iCurrentIndex == auiIndex)
                return pVar->data.uiID;
            ++iCurrentIndex;
        }
    }
    return 0;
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

bool Script::CompileAndRun(ScriptCompiler *apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR *apOwnerObject) {
    AutoMemContext memContext(MC_VM_SYSTEM, true, __FILE__, __LINE__);
    bool bCompilePartialScript = CompilePartialScript(apCompiler, aeCompilerIndex, apOwnerObject);
    if (bCompilePartialScript) {
        if (aeCompilerIndex == SYSTEM_WINDOW_COMPILER)
            m_bSystemOutput = static_cast<unsigned char>(aeCompilerIndex) != 0;
        Run(apOwnerObject, 0, 0, true);
        m_bSystemOutput = false;
        bCompilePartialScript = 1;
    }
    return bCompilePartialScript;
}

bool Script::CompilePartialScript(ScriptCompiler *apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR *apOwnerObject) {
    AutoMemContext memContext(MC_VM_SYSTEM, true, BS_FILE, 1826);
    return apCompiler->CompilePartialScript(this, apOwnerObject, aeCompilerIndex, false) && m_header.dataSize != 0;
}

bool Script::RunPartialScript(COMPILER_NAME aeCompilerIndex, TESObjectREFR *apOwnerObject, ScriptLocals *apOwnerLocals) {
    if (aeCompilerIndex == SYSTEM_WINDOW_COMPILER)
        m_bSystemOutput = static_cast<unsigned char>(aeCompilerIndex) != 0;
    Run(apOwnerObject, apOwnerLocals, 0, true);
    m_bSystemOutput = false;
    return true;
}

void Script::SetProcessScripts(bool abProcessScripts) {
    bProcessScripts = abProcessScripts;
}

bool Script::GetProcessScripts() {
    return bProcessScripts;
}

namespace {

BSContainer::ForEachResult ClearProfilerTimersFunctor(TESForm *apForm) {
    static_cast<Script *>(apForm)->ClearProfilerTimer();
    return BSContainer::Continue;
}

}  // namespace

void Script::PutNumericIDInFloat(const unsigned int &aiID, float &adVal) {
    *reinterpret_cast<unsigned int *>(&adVal) = aiID;
}

void Script::GetNumericIDFromFloat(unsigned int &aiID, const float &adVal) {
    *reinterpret_cast<float *>(&aiID) = adVal;
}
