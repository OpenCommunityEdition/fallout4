#include "f4_common.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESObjectREFR.h"
#include <cstdarg>
#include <cstdio>
#include "MemoryManager.h"
#include <algorithm>
#include <intrin.h>
#include <cstdint>
#include <cstring>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140556520
// ScriptRunner::InitActionList   tesscriptrunmanager.cpp:227
namespace f4m_140556530 {
class TESGlobal;
class TESObject;

// src: PC_PDB_2019 callee signature and reasoned layout of a script reference.
struct SCRIPT_REFERENCED_OBJECT
{
    char editorID[16];
    TESForm* form;
    unsigned int variableIndex;
};

// src: Reasoned name for the script header and its bytecode length.
struct SCRIPT_HEADER
{
    unsigned int variableCount;
    unsigned int referenceCount;
    unsigned int dataLength;
    unsigned int lastID;
    bool isQuestScript;
    bool isMagicEffectScript;
    bool isCompiled;
};

// src: PC_PDB_2019 base and callee signature. The bytecode fields follow the script header.
class Script : public TESForm
{
public:
    SCRIPT_REFERENCED_OBJECT* GetReferencedObject(unsigned int index, ScriptLocals* locals);

    SCRIPT_HEADER header;
    char* text;
    const char* data;
};

// src: PDB 1.10.155 expression parser types and working buffers.
enum EXPRESSION_ERROR : int;
enum EXPRESSION_OPERATORS : int;

struct ExpressionOperand
{
    char Type;
    union
    {
        int eoLong;
        float eoDouble;
    } uValue;
};

template <class T, int Capacity>
struct Stack
{
    T items[Capacity];
    int top;
};

class CExpression;
void CExpression_dtor(CExpression* expression);

class CExpression
{
public:
    CExpression();

private:
    EXPRESSION_ERROR m_ExpressionError;
    char m_Infix[512];
    char m_Postfix[512];
    Stack<EXPRESSION_OPERATORS, 64> m_charStack;
    Stack<ExpressionOperand, 32> m_operandStack;
};

// src: PC_PDB_2019 callee signature. The opcodes identify begin blocks and explicit references.
enum SCRIPT_OUTPUT
{
    kBeginBlock = 0x10,
    kReference = 0x1c
};

// src: Reasoned names for the command descriptor and its block execution callback.
struct SCRIPT_FUNCTION
{
    typedef bool (*Execute)(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                            Script*, ScriptLocals*, float&, unsigned int&);

    const char* name;
    const char* shortName;
    unsigned int opcode;
    const char* helpText;
    bool needsParent;
    unsigned short parameterCount;
    const SCRIPT_PARAMETER* parameters;
    Execute execute;
    void (*parse)();
    void (*evaluate)();
    unsigned int flags;
};

extern SCRIPT_FUNCTION scriptBlocks[];
extern const char DAT_142ca2860[];
extern const char DAT_142ca28b0[];

// src: PC_PDB_2019 GetFunctionDef declaration.
class ScriptCompiler
{
public:
    static SCRIPT_FUNCTION* GetFunctionDef(SCRIPT_OUTPUT opcode);
};

enum SCRIPT_ERROR : int;

// src: PC_PDB_2019 ScriptRunner layout.
class ScriptRunner
{
public:
    bool InitActionList(Script* apScript, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerVars);

protected:
    void ScriptError(Script* script, const char* format, ...);

private:
    TESObjectREFR* m_currentContainer;
    TESObject* m_currentObject;
    ScriptLocals* m_currentVars;
    TESGlobal* m_global;
    Script* m_scriptRunning;
    SCRIPT_ERROR m_error;
    EXPRESSION_ERROR m_expError;
    int m_ifNested;
    int m_ifFlags[10];
    bool m_bScriptErrorFound;
    bool m_bStopObjectScriptExecution;
};

// src: PC_PDB_2019 0x140556530
bool ScriptRunner::InitActionList(Script* apScript, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerVars)
{
    if (!apScript)
        return false;

    // src: Reasoned name for the form flag that gates execution of compiled scripts.
    const unsigned char initializedFlag = static_cast<unsigned char>(apScript->iFormFlags >> 3);
    if (!(initializedFlag & 1) || m_scriptRunning)
        return false;

    m_scriptRunning = apScript;
    CExpression ce;

    // src: Reasoned names for the bytecode cursor, line metadata and command context.
    unsigned int offset = 0;
    if (apOwnerObject)
        m_currentObject = reinterpret_cast<TESObject*>(apOwnerObject->data.pObjectReference);
    else
        m_currentObject = nullptr;
    m_currentVars = apOwnerVars;
    TESObjectREFR* target = nullptr;
    int linesToSkip = 0;

    while (offset < apScript->header.dataLength)
    {
        m_global = nullptr;
        const char* data = apScript->data;
        const bool skipping = linesToSkip != 0;
        SCRIPT_OUTPUT opcode = static_cast<SCRIPT_OUTPUT>(*reinterpret_cast<const short*>(data + offset));
        offset += sizeof(short);

        if (opcode == kReference)
        {
            const int referenceIndex = *reinterpret_cast<const short*>(data + offset);
            bool localReference = false;
            offset += sizeof(short);
            if (!skipping)
            {
                SCRIPT_REFERENCED_OBJECT* reference = apScript->GetReferencedObject(referenceIndex, m_currentVars);
                if (reference)
                {
                    localReference = reference->variableIndex > 0;
                    TESForm* form = reference->form;
                    if (form)
                        target = dynamic_cast<TESObjectREFR*>(form);
                }
            }

            data = apScript->data;
            opcode = static_cast<SCRIPT_OUTPUT>(*reinterpret_cast<const short*>(data + offset));
            offset += sizeof(short);
            if (!skipping && !target && !localReference)
            {
                SCRIPT_FUNCTION* function = ScriptCompiler::GetFunctionDef(opcode);
                if (function)
                    ScriptError(apScript, DAT_142ca2860, function->name, apScript->GetFormEditorID());
                else
                    ScriptError(apScript, DAT_142ca28b0, apScript->GetFormEditorID());
                apScript->header.dataLength = 0;
                break;
            }
        }
        else
        {
            target = nullptr;
        }

        int lineLength = *reinterpret_cast<const short*>(data + offset);
        offset += sizeof(short);
        if (linesToSkip)
        {
            --linesToSkip;
        }
        else
        {
            unsigned int argumentOffset = offset;
            TESObjectREFR* executionTarget = target;
            if (!executionTarget)
                executionTarget = apOwnerObject;
            target = executionTarget;

            if (opcode == kBeginBlock)
            {
                const int block = *reinterpret_cast<const short*>(data + argumentOffset);
                argumentOffset += sizeof(short);
                if (static_cast<unsigned int>(block) > 35)
                    break;

                const int bodyLength = *reinterpret_cast<const int*>(data + argumentOffset);
                argumentOffset += sizeof(int);
                SCRIPT_FUNCTION::Execute execute = scriptBlocks[block].execute;
                if (scriptBlocks[block].needsParent && !target)
                    break;
                if (!execute)
                    break;

                float result;
                if (execute(scriptBlocks[block].parameters, data, executionTarget, m_currentContainer, apScript,
                            m_currentVars, result, argumentOffset))
                {
                    lineLength += bodyLength;
                    for (int i = 0; i < 0; ++i) {} // Q14: never-run loop, kept for the alignment of the next block
                }
                else
                    break;
            }
        }
        offset += lineLength;
    }

    m_scriptRunning = nullptr;
    CExpression_dtor(&ce);
    return true;
}
}   // namespace f4m_140556530

// @f4 0x1405571b0
// ScriptRunner::GetNextLine   tesscriptrunmanager.cpp:318
#pragma push_macro("V")
namespace f4m_1405571c0 {
// src: PC_PDB_2019 0x1405571c0
// Reads the next script opcode, optional reference, and line size from the
// compiled data stream; resolves a reference object when not skipping.

enum SCRIPT_OUTPUT
{
	SCRIPT_OUTPUT_FLOW_REFERENCE_FUNCTION = 28
};

enum SCRIPT_ERROR
{
	SCRIPT_ERROR_NONE = 0
};

enum EXPRESSION_ERROR
{
	EXPRESSION_ERROR_NONE = 0
};

class TESObject;
class TESGlobal;
class ScriptLocals;
class TESForm;

struct SCRIPT_REFERENCED_OBJECT
{
	unsigned char _pad00[0x10];
	TESForm* pForm;
	unsigned int m_uiFormID;
};

struct SCRIPT_FUNCTION
{
	const char* pFunctionName;
};

class ScriptCompiler
{
public:
	static SCRIPT_FUNCTION* GetFunctionDef(SCRIPT_OUTPUT aeExpression);
};

class TESForm
{
public:
#define V(n) virtual void* _pad##n()
	V(0); V(1); V(2); V(3); V(4); V(5); V(6); V(7); V(8); V(9);
	V(10); V(11); V(12); V(13); V(14); V(15); V(16); V(17); V(18); V(19);
	V(20); V(21); V(22); V(23); V(24); V(25); V(26); V(27); V(28); V(29);
	V(30); V(31); V(32); V(33); V(34); V(35); V(36); V(37); V(38); V(39);
	V(40); V(41); V(42); V(43); V(44); V(45); V(46); V(47); V(48); V(49);
	V(50); V(51); V(52); V(53); V(54); V(55); V(56); V(57);
#undef V
	virtual const char* GetName();

	unsigned char _pad08[8];
	unsigned int uiFormFlags;
};

class Script : public TESForm
{
public:
	SCRIPT_REFERENCED_OBJECT* GetReferencedObject(unsigned int aiIndex, ScriptLocals* apScriptLocals);

	unsigned char _pad18[0x10];
	unsigned int dataSize;
	unsigned char _pad2c[0x14];
	char* m_data;
};

extern const char g_142ca2860[];
extern const char g_142ca28b0[];

class ScriptRunner
{
public:
	TESObjectREFR* m_currentContainer;
	TESObject* m_currentObject;
	ScriptLocals* m_currentVars;
	TESGlobal* m_global;
	Script* m_scriptRunning;
	SCRIPT_ERROR m_error;
	EXPRESSION_ERROR m_expError;
	int m_ifNested;
	int m_ifFlags[10];
	bool m_bScriptErrorFound;
	bool m_bStopObjectScriptExecution;

protected:
	bool GetNextLine(
		Script* apScript,
		SCRIPT_OUTPUT& aeNextExp,
		unsigned int& auiDataOffset,
		int& aiLineSize,
		TESObjectREFR** appRefObject,
		bool abSkip);
	void ScriptError(Script* apScript, const char* text, ...);
};

bool ScriptRunner::GetNextLine(
	Script* apScript,
	SCRIPT_OUTPUT& aeNextExp,
	unsigned int& auiDataOffset,
	int& aiLineSize,
	TESObjectREFR** appRefObject,
	bool abSkip)
{
	aiLineSize = 0;
	aeNextExp = static_cast<SCRIPT_OUTPUT>(
		*reinterpret_cast<short*>(apScript->m_data + auiDataOffset));
	auiDataOffset += 2;

	if (aeNextExp == SCRIPT_OUTPUT_FLOW_REFERENCE_FUNCTION)
	{
		bool bIsRefVar = false;
		int iRefIndex = *reinterpret_cast<short*>(apScript->m_data + auiDataOffset);
		auiDataOffset += 2;

		if (!abSkip)
		{
			SCRIPT_REFERENCED_OBJECT* pScriptRefObj =
				apScript->GetReferencedObject(static_cast<unsigned int>(iRefIndex), m_currentVars);
			if (pScriptRefObj)
			{
				unsigned int uiFormID = pScriptRefObj->m_uiFormID;
				TESForm* pForm = pScriptRefObj->pForm;
				bIsRefVar = uiFormID > 0;
				if (pForm)
					*appRefObject = dynamic_cast<TESObjectREFR*>(pForm);
			}
		}

		aeNextExp = static_cast<SCRIPT_OUTPUT>(
			*reinterpret_cast<short*>(apScript->m_data + auiDataOffset));
		auiDataOffset += 2;

		if (!abSkip && !*appRefObject && !bIsRefVar)
		{
			SCRIPT_FUNCTION* pFunctionDef = ScriptCompiler::GetFunctionDef(aeNextExp);
			if (pFunctionDef)
			{
				ScriptError(
					apScript,
					g_142ca2860,
					pFunctionDef->pFunctionName,
					apScript->GetName());
			}
			else
			{
				ScriptError(apScript, g_142ca28b0, apScript->GetName());
			}
			return false;
		}
	}
	else
	{
		*appRefObject = 0;
	}

	aiLineSize = *reinterpret_cast<short*>(apScript->m_data + auiDataOffset);
	auiDataOffset += 2;
	return true;
}
}   // namespace f4m_1405571c0
#pragma pop_macro("V")

// @f4 0x140557330
// ScriptRunner::EndianNextLine   tesscriptrunmanager.cpp:904
namespace f4m_140557340 {
// src: PC_PDB_2019 0x140557340

enum SCRIPT_OUTPUT {
    SCRIPT_OUTPUT_REF = 0x1c
};

class TESForm {
public:
    virtual void unk00();
};

class TESObjectREFR : public TESForm {
public:
    virtual void unk08();
};

class Script : public TESForm {
public:
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void fn20();
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual void fn90();
    virtual void fn98();
    virtual void fna0();
    virtual void fna8();
    virtual void fnb0();
    virtual void fnb8();
    virtual void fnc0();
    virtual void fnc8();
    virtual void fnd0();
    virtual void fnd8();
    virtual void fne0();
    virtual void fne8();
    virtual void fnf0();
    virtual void fnf8();
    virtual void fn100();
    virtual void fn108();
    virtual void fn110();
    virtual void fn118();
    virtual void fn120();
    virtual void fn128();
    virtual void fn130();
    virtual void fn138();
    virtual void fn140();
    virtual void fn148();
    virtual void fn150();
    virtual void fn158();
    virtual void fn160();
    virtual void fn168();
    virtual void fn170();
    virtual void fn178();
    virtual void fn180();
    virtual void fn188();
    virtual void fn190();
    virtual void fn198();
    virtual void fn1a0();
    virtual void fn1a8();
    virtual void fn1b0();
    virtual void fn1b8();
    virtual void fn1c0();
    virtual void fn1c8();
    virtual void* GetFormEditorID();
    uint8_t unk08[0x38];
    uint8_t* pData;
};

struct SCRIPT_REFERENCED_OBJECT {
    void* vtbl;
    uint8_t unk08[0x8];
    TESForm* pForm;
    int32_t uiVariableID;
};

struct SCRIPT_FUNCTION {
    const char* pFunctionName;
};

class ScriptRunner {
public:
    uint8_t unk00[0x10];
    void* m_currentVars;

protected:
    bool EndianNextLine(Script* apScript, SCRIPT_OUTPUT& aeNextExp, unsigned int& auiDataOffset, int& aiLineSize, TESObjectREFR** appRefObject);
};

extern const char DAT_142ca2860[];
extern const char DAT_142ca28b0[];

SCRIPT_REFERENCED_OBJECT* Script_GetReferencedObject(Script*, int32_t, void*);
SCRIPT_FUNCTION* ScriptCompiler_GetFunctionDef(int32_t);
void ScriptRunner_ScriptError_f(ScriptRunner*, Script*, const char*, void*);
void ScriptRunner_ScriptError_f(ScriptRunner*, Script*, const char*, const char*, void*);

bool ScriptRunner::EndianNextLine(Script* apScript, SCRIPT_OUTPUT& aeNextExp, unsigned int& auiDataOffset, int& aiLineSize, TESObjectREFR** appRefObject)
{
    aiLineSize = 0;
    aeNextExp = (SCRIPT_OUTPUT)*(const int16_t*)(apScript->pData + auiDataOffset);
    auiDataOffset += 2;

    if (aeNextExp == SCRIPT_OUTPUT_REF) {
        int32_t id = *(const int16_t*)(apScript->pData + auiDataOffset);
        auiDataOffset += 2;
        SCRIPT_REFERENCED_OBJECT* found;
        found = Script_GetReferencedObject(apScript, id, m_currentVars);
        if (found != 0)
            if (found->pForm != 0)
                *appRefObject = dynamic_cast<TESObjectREFR*>(found->pForm);
        aeNextExp = (SCRIPT_OUTPUT)*(const int16_t*)(apScript->pData + auiDataOffset);
        auiDataOffset += 2;

        if (*appRefObject == 0 && (found == 0 || found->uiVariableID == 0)) {
            SCRIPT_FUNCTION* func = ScriptCompiler_GetFunctionDef(aeNextExp);
            if (func != 0)
                ScriptRunner_ScriptError_f(this, apScript, DAT_142ca2860, func->pFunctionName, apScript->GetFormEditorID());
            else
                ScriptRunner_ScriptError_f(this, apScript, DAT_142ca28b0, apScript->GetFormEditorID());
            return false;
        }
    } else {
        *appRefObject = 0;
    }

    aiLineSize = *(const int16_t*)(apScript->pData + auiDataOffset);
    auiDataOffset += 2;
    return true;
}
}   // namespace f4m_140557340

// @f4 0x1405574b0
// ScriptRunner::ScriptError   tesscriptrunmanager.cpp:804
#pragma push_macro("_CRT_SECURE_NO_WARNINGS")
namespace f4m_1405574c0 {
#define _CRT_SECURE_NO_WARNINGS

// src: PDB 1.10.155
struct ScriptHeader {
    int dataSize; // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct Script {
    char pad_0[0x28]; // 40 bytes padding before m_header
    ScriptHeader m_header;
};

// src: PDB 1.10.155
struct ScriptRunner {
    char pad_0[0x5c]; // 92 bytes padding before m_bScriptErrorFound
    bool m_bScriptErrorFound; // at offset 0x5c, src: PDB 1.10.155
};

// Function matches ScriptRunner_ScriptError_f, 71 bytes
// src: PDB 1.10.155
void ScriptRunner_ScriptError(ScriptRunner* this_, Script* apScript, const char* text, ...)
{
    char buffer[0x108]; // 264 bytes, placed at rsp+0x20
    va_list ArgList;
    va_start(ArgList, text);
    vsprintf(buffer, text, ArgList);
    apScript->m_header.dataSize = 0;
    this_->m_bScriptErrorFound = true;
}
}   // namespace f4m_1405574c0
#pragma pop_macro("_CRT_SECURE_NO_WARNINGS")

// @f4 0x140557500
// ScriptRunManager::~ScriptRunManager   tesscriptrunmanager.cpp:986
namespace f4m_140557510 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void ScriptRunManager_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u0 = 0;
	apThis->u8 = 0;
	return;
	}
	apThis->u8 = 0;
}
}   // namespace f4m_140557510

// @f4 0x140557570
// ScriptRunManager::Instance   tesscriptrunmanager.cpp:966
namespace f4m_140557580 {
extern int DAT_1459da298;
extern void* instance_f;
extern void* DAT_1459da290;
void atexit_f(void (*)());
void Instance_2_destroy_instance();

void* ScriptRunManager_Instance()
{
    if ((DAT_1459da298 & 1) == 0)
    {
        DAT_1459da298 = DAT_1459da298 | 1;
        instance_f = 0;
        DAT_1459da290 = 0;
        atexit_f(Instance_2_destroy_instance);
    }
    return &instance_f;
}
}   // namespace f4m_140557580

// @f4 0x1405575c0
// ScriptRunManager::Run   tesscriptrunmanager.cpp:1036
namespace f4m_1405575d0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern long irunningscripts;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
struct Script;
struct ScriptLocals;
struct TESObject;
struct TESTopicInfo;
struct TESObjectREFR;
struct ScriptRunner {
  TESObjectREFR *currentContainer;
  TESObject *currentObject;
  ScriptLocals *currentVars;
  TESTopicInfo *currentInfo;
  Script *runningScript;
  int scriptError, expressionError, depth;
  int ifFlags[10];
  bool failed, stopped;
  ScriptRunner() {
    depth = 0;
    scriptError = 0;
    expressionError = 0;
    std::fill_n(reinterpret_cast<char *>(ifFlags), sizeof(ifFlags), char());
    currentContainer = 0;
    currentObject = 0;
    currentVars = 0;
    currentInfo = 0;
    runningScript = 0;
    failed = false;
  }
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
  }
  static void operator delete(void *p) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p, false);
  }
  bool ScriptRunner_Run(Script *, TESObjectREFR *, ScriptLocals *, TESObjectREFR *,
                     bool, bool, bool, float);
};
// src: New Vegas ScriptRunManager::Run and Fallout 4 script execution callers.
struct ScriptRunManager {
  ScriptRunner *cached, *current;
  bool Run(Script *script, TESObjectREFR *owner, ScriptLocals *locals,
           TESObjectREFR *container, bool partial, bool effectStart,
           bool effectFinish, float secondsElapsed);
};
bool ScriptRunManager::Run(Script *script, TESObjectREFR *owner,
                           ScriptLocals *locals, TESObjectREFR *container,
                           bool partial, bool effectStart, bool effectFinish,
                           float secondsElapsed) {
  bool result;
  if (_InterlockedIncrement(&irunningscripts) == 1) {
    if (!cached)
      cached = new ScriptRunner;
    current = cached;
    result = current->ScriptRunner_Run(script, owner, locals, container, partial,
                                    effectStart, effectFinish, secondsElapsed);
    current = 0;
  } else {
    ScriptRunner *next = new ScriptRunner;
    ScriptRunner *previous = current;
    current = next;
    result = next->ScriptRunner_Run(script, owner, locals, container, partial,
                                 effectStart, effectFinish, secondsElapsed);
    current = previous;
    delete next;
  }
  _InterlockedDecrement(&irunningscripts);
  return result;
}
}   // namespace f4m_1405575d0

// @f4 0x140557810
// ScriptRunManager::InitActionList   tesscriptrunmanager.cpp:1078
namespace f4m_140557820 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
class Script;
class ScriptLocals;
struct TESObject;
struct TESTopicInfo;
class TESObjectREFR;
struct ScriptRunner {
  TESObjectREFR *currentContainer;
  TESObject *currentObject;
  ScriptLocals *currentVars;
  TESTopicInfo *currentInfo;
  Script *runningScript;
  int scriptError, expressionError, depth;
  int ifFlags[10];
  bool failed, stopped;
  ScriptRunner() {
    depth = 0;
    scriptError = 0;
    expressionError = 0;
    std::fill_n(reinterpret_cast<char *>(ifFlags), sizeof(ifFlags), char());
    currentContainer = 0;
    currentObject = 0;
    currentVars = 0;
    currentInfo = 0;
    runningScript = 0;
    failed = false;
  }
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
  }
  static void operator delete(void *p) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p, false);
  }
  bool InitActionList(Script *apScript, TESObjectREFR *apOwnerObject,
                      ScriptLocals *apOwnerVars);
};

struct ScriptRunManager {
  ScriptRunner *m_pScriptRunner, *pCurrentRunner;
  bool InitActionList(Script *apScript, TESObjectREFR *apOwnerObject,
                      ScriptLocals *apOwnerVars);
};

// src: PC_PDB_2019 0x140557820
bool ScriptRunManager::InitActionList(Script *apScript,
                                      TESObjectREFR *apOwnerObject,
                                      ScriptLocals *apOwnerVars) {
  if (!m_pScriptRunner)
    m_pScriptRunner = new ScriptRunner;
  if (m_pScriptRunner->runningScript) {
    ScriptRunner *runner = new ScriptRunner;
    runner->InitActionList(apScript, apOwnerObject, apOwnerVars);
    delete runner;
  } else {
    m_pScriptRunner->InitActionList(apScript, apOwnerObject, apOwnerVars);
  }
  return true;
}
}   // namespace f4m_140557820

// @f4 0x1405579b0
// ScriptRunManager::Endian   tesscriptrunmanager.cpp:1111
namespace f4m_1405579c0 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];

class MemoryManager {
protected:
    static void UpdateInitState(char* mem, uint32_t* state);
public:
    void* Allocate(uint64_t size, uint32_t align, bool aligned);
    void Deallocate(void* ptr, bool aligned);
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

class Script;

class ScriptRunner {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* active;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t unk30;
    uint8_t unk34[40];
    uint8_t unk5C;
    uint8_t pad5D[3];

    ScriptRunner() {
        unk2C = 0;
        unk30 = 0;
        unk28 = 0;
        memset(unk34, 0, sizeof(unk34));
        unk00 = 0;
        unk08 = 0;
        unk10 = 0;
        unk18 = 0;
        active = nullptr;
        unk5C = 0;
    }

    void Endian(Script* script);

    static void* operator new(size_t sz) {
        return MemoryManager::GetSingleton()->Allocate(sz, 0, false);
    }
    static void operator delete(void* p) {
        MemoryManager::GetSingleton()->Deallocate(p, false);
    }
};

void ScriptRunManager_Endian(ScriptRunner** runnerPtr, Script* script) {
    if (!*runnerPtr) {
        *runnerPtr = new ScriptRunner();
    }
    ScriptRunner* runner = *runnerPtr;
    if (runner->active) {
        ScriptRunner* tmp = new ScriptRunner();
        tmp->Endian(script);
        delete tmp;
    } else {
        runner->Endian(script);
    }
}
}   // namespace f4m_1405579c0

// @f4 0x140557b50
// <lambda_5d2862b52039e3baf4e31357fc39d16c>::operator()   bgsbasealias.h:166
namespace f4m_140557b60 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_5d2862b5_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140557b60

// @f4 0x140557b80
// <lambda_5d2862b52039e3baf4e31357fc39d16c>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140557b90 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_5d2862b5(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140557b90

// @f4 0x140557bc0
// <lambda_a2723ad34e946fbb5578c4baef1b509b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140557bd0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a2723ad3_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140557bd0

// @f4 0x140557c40
// <lambda_ee1c6f23cbca6408b7ff368a51146c9f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140557c50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_ee1c6f23_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140557c50

// @f4 0x140557cd0
// <lambda_e6c696ed0950f18c63da581118970b4d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140557ce0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_e6c696ed_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140557ce0

// @f4 0x140557cf0
// <lambda_e6c696ed0950f18c63da581118970b4d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140557d00 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_e6c696ed(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140557d00

// @f4 0x140557d40
// <lambda_c4b3395032d75add853490fef58b715e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140557d50 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_c4b33950_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140557d50

// @f4 0x140557d90
// <lambda_c4b3395032d75add853490fef58b715e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140557da0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c4b33950(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140557da0

// @f4 0x140557e30
// ScriptLocals::`scalar deleting destructor'
namespace f4m_140557e40 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void ScriptLocals_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ScriptLocals_scalar_deleting_destructor(void* object, uint32_t flags)
{
    ScriptLocals_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140557e40

// @f4 0x1429d2370
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_1429d2380 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429d2380()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_1429d2380

// @f4 0x1429d23c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d23d0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429d23d0

// @f4 0x1429d23d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429d23e0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d23e0

// @f4 0x1429d23e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d23f0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d23f0

// @f4 0x1429d23f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429d2400 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429d2400

// @f4 0x1429d2400
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d2410 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d2410

// @f4 0x142b6cb60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6cb70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b6cb70

// @f4 0x142b6cb70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b6cb80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b6cb80

// @f4 0x142b6cb80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6cb90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b6cb90

// @f4 0x142b6cb90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b6cba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b6cba0

// @f4 0x142b6cba0
// `ScriptRunManager::Instance'::`2'::`dynamic atexit destructor for 'instance''
namespace f4m_142b6cbb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* instance_f;
extern void* DAT_1459da290;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void Instance_2_destroy_instance()
{
    void* value = instance_f;
    if (value != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        instance_f = 0;
    }
    DAT_1459da290 = 0;
}
}   // namespace f4m_142b6cbb0
