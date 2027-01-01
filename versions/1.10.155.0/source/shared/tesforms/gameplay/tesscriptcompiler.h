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
template <class T, int U> class DynamicMemoryManagementPol;

struct SCRIPT_WORD {
    SCRIPT_WORD();
    char pText[512];  // 0x0
    unsigned int uiRefObjectIndex;  // 0x200
    char cVariableType;  // 0x204
    SCRIPT_OUTPUT eFunctionCode;  // 0x208
    unsigned int uiVariableID;  // 0x20c
    TESForm * pForm;  // 0x210
};

struct SCRIPT_LINE {
    SCRIPT_LINE();
    unsigned int uiLineNumber;  // 0x0
    char pLine[512];  // 0x4
    unsigned int uiSize;  // 0x204
    unsigned int uiOffset;  // 0x208
    char pOutput[512];  // 0x20c
    unsigned int uiOutputSize;  // 0x40c
    SCRIPT_OUTPUT sExpression;  // 0x410
    unsigned int uiRefObjectIndex;  // 0x414
    SCRIPT_ERROR eScriptError;  // 0x418
};

class ScriptCompileData {
public:
    ScriptCompileData();
    ~ScriptCompileData();
    bool GetVariable(SCRIPT_WORD * apCurrentWord);
    SCRIPT_REFERENCED_OBJECT * GetReferencedObject(unsigned int aiIndex);
    bool GetReferencedObject(SCRIPT_WORD * apCurrentWord, bool abAddRefVariable, bool abAllowUnknownRef);
    bool VerifyReferencedObjectList();
    BSSimpleList<SCRIPT_LINE *> * GetScriptLineList();
    BSSimpleList<SCRIPT_REFERENCED_OBJECT *> * GetReferencedObjectList();
    BSSimpleList<ScriptVariable *> * GetVariableList();
    void ClearAllScriptLines();
    void ClearAllReferenceObjects();
    void ClearAllVariables();
    const char * input;  // 0x0
    unsigned int uiInputOffset;  // 0x8
    COMPILER_NAME eCompilerIndex;  // 0xc
    BSStringT<char, -1, DynamicMemoryManagementPol> cScriptName;  // 0x10
    SCRIPT_ERROR eLastError;  // 0x20
    bool bIsPartialScript;  // 0x24
    unsigned int uiLastLineNumber;  // 0x28
    char * pOutput;  // 0x30
    unsigned int uiOutputOffset;  // 0x38
    SCRIPT_HEADER header;  // 0x3c
    BSSimpleList<ScriptVariable *> listVariables;  // 0x50
    BSSimpleList<SCRIPT_REFERENCED_OBJECT *> listRefObjects;  // 0x60
    Script * pCurrentScript;  // 0x70
private:
    BSSimpleList<SCRIPT_LINE *> listLines;  // 0x78
};

class ScriptCompiler {
public:
    ScriptCompiler();
    ~ScriptCompiler();
    bool CompilePartialScript(Script * apScript, TESObjectREFR * apOwnerObject, COMPILER_NAME index, bool abOnLoad);
    bool CompileFullScript(Script * apScript, COMPILER_NAME index);
    static bool StandardCompile(const unsigned short asParamCount, const SCRIPT_PARAMETER * apParameters, SCRIPT_LINE * apScriptLine, ScriptCompileData * apCompileData);
    static bool MessageBoxCompile(const unsigned short, const SCRIPT_PARAMETER *, SCRIPT_LINE *, ScriptCompileData *, bool, bool);
    static bool MessageBoxCompile(const unsigned short asParamCount, const SCRIPT_PARAMETER * apParameters, SCRIPT_LINE * apScriptLine, ScriptCompileData * apCompileData);
    static bool MessageCompile(const unsigned short asParamCount, const SCRIPT_PARAMETER * apParameters, SCRIPT_LINE * apScriptLine, ScriptCompileData * apCompileData);
    static bool OldMessageCompile(const unsigned short asParamCount, const SCRIPT_PARAMETER * apParameters, SCRIPT_LINE * apScriptLine, ScriptCompileData * apCompileData);
    static bool IsValidVariableName(const char * apVarName);
    static void ScriptError(ScriptCompileData * apCompileData, const char * text, ...);
    static SCRIPT_FUNCTION * GetFunctionDef(SCRIPT_OUTPUT aeExpression);
protected:
    bool Compile(Script * apScript, ScriptCompileData * apCompileData);
    bool CompileLine(Script * apScript, ScriptCompileData * apCompileData, SCRIPT_LINE * apScriptLine);
    SCRIPT_OUTPUT GetNextExpression(ScriptCompileData * apCompileData);
    static int GetNextLine(ScriptCompileData * apCompileData, SCRIPT_LINE * pScriptLine);
    bool VerifyBlocks(ScriptCompileData * apCompileData);
    int CountBlockLines(ScriptCompileData * apCompileData, SCRIPT_LINE * apStartingLine);
    int CountIfLines(ScriptCompileData * apCompileData, SCRIPT_LINE * apStartingLine);
    int CountVariablesNeeded();
    int CountButtonsNeeded();
    unsigned int ReplaceVariablesAndFunctions(ScriptCompileData * apCompileData, const SCRIPT_LINE * apScriptLine, char * apPostfix, char * apExpLine);
    void VerifyParameters(SCRIPT_FUNCTION * apFunctionArray, int aiCount);
    static bool GetFunction(SCRIPT_WORD * apWord);
    ANIM_GROUP_ENUM GetAnimGroup(char *);
    static int GetNextWord(ScriptCompileData * apCompileData, SCRIPT_WORD * apNextWord, const char * apExpLine, unsigned int & auiLineOffset, bool abAllowVariable, bool abAllowUnknownRef);
    static void SkipWhiteSpace(const char * apExpLine, unsigned int & auiLineOffset);
    static bool CheckQuotes(const char * apExpLine, const unsigned int auiLineOffset);
    static bool CheckParentheses(const char * apExpLine, const unsigned int auiLineOffset);
};
