#pragma once
#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "shared/tesforms/character/tesanimgroupdef.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"

class Script;
class ScriptCompileData;
class TESForm;
class TESObjectREFR;
struct SCRIPT_FUNCTION;
struct SCRIPT_LINE;
struct SCRIPT_PARAMETER;
struct SCRIPT_REFERENCED_OBJECT;
struct SCRIPT_WORD;
struct ScriptVariable;

struct SCRIPT_WORD {
    SCRIPT_WORD() {
        uiRefObjectIndex = 0;
        uiVariableID = 0;
        cVariableType = 0;
        eFunctionCode = static_cast<SCRIPT_OUTPUT>(0);
        pForm = 0;
        memset(pText, 0, sizeof(pText));
    }
    char pText[512];
    unsigned int uiRefObjectIndex;
    char cVariableType;
    SCRIPT_OUTPUT eFunctionCode;
    unsigned int uiVariableID;
    TESForm *pForm;
};

struct SCRIPT_LINE {
    SCRIPT_LINE() :
        uiLineNumber(0),
        uiSize(0),
        uiOffset(0),
        uiOutputSize(0),
        eScriptError(ERROR_SCRIPT_NOERROR) {
        memset(&pLine, 0, 512);
        memset(&pOutput, 0, 512);
    }
    unsigned int uiLineNumber;
    char pLine[512];
    unsigned int uiSize;
    unsigned int uiOffset;
    char pOutput[512];
    unsigned int uiOutputSize;
    SCRIPT_OUTPUT sExpression;
    unsigned int uiRefObjectIndex;
    SCRIPT_ERROR eScriptError;
};

class ScriptCompileData {
public:
    ScriptCompileData();
    ~ScriptCompileData();
    bool GetVariable(SCRIPT_WORD *apCurrentWord);
    SCRIPT_REFERENCED_OBJECT *GetReferencedObject(unsigned int aiIndex);
    bool GetReferencedObject(SCRIPT_WORD *apCurrentWord, bool abAddRefVariable, bool abAllowUnknownRef);
    bool VerifyReferencedObjectList();
    BSSimpleList<SCRIPT_LINE *> *GetScriptLineList() { return &listLines; }
    BSSimpleList<SCRIPT_REFERENCED_OBJECT *> *GetReferencedObjectList() { return &listRefObjects; }
    BSSimpleList<ScriptVariable *> *GetVariableList() { return &listVariables; }
    void ClearAllScriptLines();
    void ClearAllReferenceObjects();
    void ClearAllVariables();
    const char *input;
    unsigned int uiInputOffset;
    COMPILER_NAME eCompilerIndex;
    BSString cScriptName;
    SCRIPT_ERROR eLastError;
    bool bIsPartialScript;
    unsigned int uiLastLineNumber;
    char *pOutput;
    unsigned int uiOutputOffset;
    SCRIPT_HEADER header;
    BSSimpleList<ScriptVariable *> listVariables;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT *> listRefObjects;
    Script *pCurrentScript;
private:
    BSSimpleList<SCRIPT_LINE *> listLines;
};

class ScriptCompiler {
public:
    ScriptCompiler();
    ~ScriptCompiler();
    bool CompilePartialScript(Script *apScript, TESObjectREFR *apOwnerObject, COMPILER_NAME index, bool abOnLoad);
    bool CompileFullScript(Script *apScript, COMPILER_NAME index);
    static bool StandardCompile(const unsigned short asParamCount, const SCRIPT_PARAMETER *apParameters, SCRIPT_LINE *apScriptLine,
                                ScriptCompileData *apCompileData);
    static bool MessageBoxCompile(const unsigned short, const SCRIPT_PARAMETER *, SCRIPT_LINE *, ScriptCompileData *, bool, bool);
    static bool MessageBoxCompile(const unsigned short asParamCount, const SCRIPT_PARAMETER *apParameters, SCRIPT_LINE *apScriptLine,
                                  ScriptCompileData *apCompileData);
    static bool MessageCompile(const unsigned short asParamCount, const SCRIPT_PARAMETER *apParameters, SCRIPT_LINE *apScriptLine,
                               ScriptCompileData *apCompileData);
    static bool OldMessageCompile(const unsigned short asParamCount, const SCRIPT_PARAMETER *apParameters, SCRIPT_LINE *apScriptLine,
                                  ScriptCompileData *apCompileData);
    static bool IsValidVariableName(const char *apVarName);
    static void ScriptError(ScriptCompileData *apCompileData, const char *text, ...);
    static SCRIPT_FUNCTION *GetFunctionDef(SCRIPT_OUTPUT aeExpression);
protected:
    bool Compile(Script *apScript, ScriptCompileData *apCompileData);
    bool CompileLine(Script *apScript, ScriptCompileData *apCompileData, SCRIPT_LINE *apScriptLine);
    SCRIPT_OUTPUT GetNextExpression(ScriptCompileData *apCompileData);
    static int GetNextLine(ScriptCompileData *apCompileData, SCRIPT_LINE *pScriptLine);
    bool VerifyBlocks(ScriptCompileData *apCompileData);
    int CountBlockLines(ScriptCompileData *apCompileData, SCRIPT_LINE *apStartingLine);
    int CountIfLines(ScriptCompileData *apCompileData, SCRIPT_LINE *apStartingLine);
    int CountVariablesNeeded();
    int CountButtonsNeeded();
    unsigned int ReplaceVariablesAndFunctions(ScriptCompileData *apCompileData, const SCRIPT_LINE *apScriptLine, char *apPostfix,
                                              char *apExpLine);
    void VerifyParameters(SCRIPT_FUNCTION *apFunctionArray, int aiCount);
    static bool GetFunction(SCRIPT_WORD *apWord);
    ANIM_GROUP_ENUM GetAnimGroup(char *);
    static int GetNextWord(ScriptCompileData *apCompileData, SCRIPT_WORD *apNextWord, const char *apExpLine, unsigned int &auiLineOffset,
                           bool abAllowVariable, bool abAllowUnknownRef);
    static void SkipWhiteSpace(const char *apExpLine, unsigned int &auiLineOffset);
    static bool CheckQuotes(const char *apExpLine, const unsigned int auiLineOffset);
    static bool CheckParentheses(const char *apExpLine, const unsigned int auiLineOffset);
};
