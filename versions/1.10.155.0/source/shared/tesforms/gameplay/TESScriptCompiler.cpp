#include <string.h>
#include <windows.h>
#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"
#include "bspathfinding/movementlargedelta.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptcompiler.h"
#include "shared/tesforms/gameplay/tesscriptcompiler.local.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"
#include "shared/tesforms/objects/tesobjectdef.h"

extern SCRIPT_FUNCTION scriptConsole[522];
extern SCRIPT_FUNCTION scriptFunctions[819];

void ScriptCompiler::VerifyParameters(SCRIPT_FUNCTION *apFunctionArray, int aiCount) {}

ScriptCompiler::ScriptCompiler() {}

ScriptCompiler::~ScriptCompiler() {}

bool ScriptCompiler::CompileFullScript(Script *apScript, COMPILER_NAME index) {
    ScriptCompileData compileData;
    compileData.input = apScript->GetText();
    compileData.eCompilerIndex = index;
    compileData.pCurrentScript = apScript;
    compileData.bIsPartialScript = false;
    return Compile(apScript, &compileData);
}

namespace {

void CleanText(char *pDest, unsigned int auiDestSize, const char *pSrc) {
    for (const char *pread = pSrc; *pread && static_cast<unsigned int>(pread - pSrc) < auiDestSize - 1; ++pread, ++pDest) {
        if (*pread == '%')
            *pDest = '0';
        else
            *pDest = *pread;
    }
    *pDest = '\0';
}

}  // namespace

int axtoi(char *hexStg) {
    int n = 0;
    int m = 0;
    int intValue = 0;
    int digit[12];
    while (n < 8) {
        if (!hexStg[n])
            break;
        if (hexStg[n] > ')' && hexStg[n] < '@') {
            digit[n] = hexStg[n] & 0xF;
        } else if (hexStg[n] >= 'a' && hexStg[n] <= 'f') {
            digit[n] = (hexStg[n] & 0xF) + 9;
        } else if (hexStg[n] >= 'A' && hexStg[n] <= 'F')
            digit[n] = (hexStg[n] & 0xF) + 9;
        else
            break;
        ++n;
    }
    int count = n;
    m = n - 1;
    for (n = 0; n < count; ++n) {
        intValue |= digit[n] << (m << 2);
        --m;
    }
    return intValue;
}

SCRIPT_REFERENCED_OBJECT *ScriptCompileData::GetReferencedObject(unsigned int aiIndex) {
    if (!aiIndex)
        return 0;
    if (aiIndex > header.refObjectCount)
        return 0;
    unsigned int aiCount = 1;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT *> *pList = GetReferencedObjectList();
    while (pList && !pList->IsEmpty() && aiCount < aiIndex) {
        aiCount++;
        pList = pList->GetNext();
    }
    return pList ? pList->GetItem() : 0;
}

SCRIPT_FUNCTION *ScriptCompiler::GetFunctionDef(SCRIPT_OUTPUT aeExpression) {
    if (aeExpression >= START_OF_CONSOLE_SECTION && aeExpression <= FUNCTION_GET_ORBIS_MOD_INFO)
        return &scriptConsole[aeExpression - 256];
    if (aeExpression >= START_OF_FUNCTION_SECTION && aeExpression <= FUNCTION_IS_IN_ROBOT_WORKBENCH)
        return &scriptFunctions[aeExpression - 0x1000];
    return 0;
}

bool ScriptCompiler::VerifyBlocks(ScriptCompileData *apCompileData) {
    bool bInsideBlock = false;
    for (BSSimpleList<SCRIPT_LINE *> *pList = apCompileData->GetScriptLineList(); pList && (pList->GetNext()
        || pList->GetItem()); pList = pList->GetNext()) {
        SCRIPT_LINE *pCurrentLine = pList->GetItem();
        switch (pCurrentLine->sExpression) {
        case START_OF_FLOW_SECTION:
            if (bInsideBlock) {
                apCompileData->uiLastLineNumber = pCurrentLine->uiLineNumber;
                ScriptError(apCompileData, "Nested begin/end blocks are not allowed.");
                return false;
            }
            bInsideBlock = true;
            break;
        case FLOW_END:
            if (!bInsideBlock) {
                apCompileData->uiLastLineNumber = pCurrentLine->uiLineNumber;
                ScriptError(apCompileData, "End without matching Begin.");
                return false;
            }
            bInsideBlock = false;
            break;
        case FLOW_SHORT:
        case FLOW_LONG:
        case FLOW_FLOAT:
        case FLOW_SCRIPTNAME:
        case FLOW_REF:
            break;
        default:
            if (!bInsideBlock) {
                apCompileData->uiLastLineNumber = pCurrentLine->uiLineNumber;
                ScriptError(apCompileData, "All script commands must be inside a begin/end block.");
                return false;
            }
            break;
        }
    }
    return true;
}

int ScriptCompiler::CountBlockLines(ScriptCompileData *apCompileData, SCRIPT_LINE *apStartingLine) {
    int done = 0;
    int count = 0;
    for (BSSimpleList<SCRIPT_LINE *> *pList = apCompileData->GetScriptLineList(); pList && (pList->GetNext()
        || pList->GetItem()); pList = pList->GetNext()) {
        if (count)
            return done;
        SCRIPT_LINE *pCurrentLine = pList->GetItem();
        if (pCurrentLine->uiLineNumber > apStartingLine->uiLineNumber) {
            switch (pCurrentLine->sExpression) {
            case START_OF_FLOW_SECTION:
                ScriptError(apCompileData, "Nested begin/end blocks are not allowed.");
                return -1;
            case FLOW_END:
                count = 1;
                break;
            case FLOW_SHORT:
            case FLOW_LONG:
            case FLOW_FLOAT:
                break;
            case SCRIPT_DONE:
                ScriptError(apCompileData, "Begin without matching end starting on line %u.", apStartingLine->uiLineNumber);
                return -1;
            default:
                ++done;
                break;
            }
        }
    }
    if (count)
        return done;
    ScriptError(apCompileData, "Mismatched begin/end block starting on line %u.", apStartingLine->uiLineNumber);
    return -1;
}

int ScriptCompiler::CountIfLines(ScriptCompileData *apCompileData, SCRIPT_LINE *apStartingLine) {
    int count = 0;
    int done = 0;
    int nested = 0;
    for (BSSimpleList<SCRIPT_LINE *> *pList = apCompileData->GetScriptLineList(); pList && (pList->GetNext() || pList->GetItem())
        && !nested; pList = pList->GetNext()) {
        SCRIPT_LINE *pCurrentLine = pList->GetItem();
        if (pCurrentLine->uiLineNumber > apStartingLine->uiLineNumber) {
            switch (pCurrentLine->sExpression) {
            case FLOW_SHORT:
            case FLOW_LONG:
            case FLOW_FLOAT:
                break;
            case FLOW_IF:
                ++done;
                ++count;
                if (done >= 10) {
                    ScriptError(apCompileData, "Max nesting of %d exceeded.", 10);
                    return -1;
                }
                break;
            case FLOW_ELSE:
            case FLOW_ELSEIF:
                if (!done)
                    nested = 1;
                else
                    ++count;
                break;
            case FLOW_ENDIF:
                if (!done) {
                    nested = 1;
                } else {
                    --done;
                    ++count;
                }
                break;
            case SCRIPT_DONE:
                ScriptError(apCompileData, "Mismatched if/else/endif.");
                return -1;
            default:
                ++count;
                break;
            }
        }
    }
    if (nested)
        return count;
    ScriptError(apCompileData, "Mismatched if/else/endif block starting on line %u.", apStartingLine->uiLineNumber);
    return -1;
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
