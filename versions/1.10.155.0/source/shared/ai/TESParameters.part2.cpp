#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "NiObject.h"
#include <string.h>

// @f4 0x14072d490
// TESParameters::InitItem   tesparameters.cpp:91
namespace f4m_14072d4a0 {
// src: modding community (script parameter layout)
struct SCRIPT_PARAMETER {
    const char* pParamName;
    int32_t eParamType;
    bool bOptional;
};

// One 0x50-byte entry of the script function table.  src: modding community
struct SCRIPT_FUNCTION {
    const char* pFunctionName;
    const char* pShortName;
    uint32_t eOutput;
    const char* pHelpString;
    bool bReferenceFunction;
    uint16_t sParamCount;
    SCRIPT_PARAMETER* pParameters;
    void* pExecuteFunction;
    void* pCompileFunction;
    void* pConditionFunction;
    bool bEditorFilter;
    bool bInvalidatesCellList;
};

// The condition function table (indexed by function id).
extern SCRIPT_FUNCTION scriptFunctions_f[];

// One 8-byte entry of the script parameter type table (indexed by parameter type).  src: reasoned name
struct SCRIPT_PARAM_TYPE_INFO {
    int32_t eType;
    bool bFlag4;
    bool bIsForm;
};
extern SCRIPT_PARAM_TYPE_INFO scriptParameterDefs_f[];

// src: PC_PDB_2019
struct FUNCTION_DATA {
    uint16_t iFunction;
    void* pParam[2];
};

// How a condition's form parameters are stored.  src: reasoned name
enum CONDITION_PARAM_TYPE {
    CONDITION_PARAM_TYPE_0,
    CONDITION_PARAM_TYPE_1,
    CONDITION_PARAM_TYPE_2
};

class TESFile;

// src: PC_PDB_2019 (layout); virtual functions: modding community
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
};

class TESForm : public BaseFormComponent {
public:
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void GetFormDetailedString(char* apBuffer, uint32_t auiSize);

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class MagicItem : public TESForm {
};

class FOScriptFunctions {
public:
    static bool GetParamIsTESForm(const FUNCTION_DATA& arFuncData, uint32_t aiParam);
};

class TESParameters {
public:
    static uint32_t GetParamCount(const FUNCTION_DATA& arFuncData) { return scriptFunctions_f[arFuncData.iFunction].sParamCount; }
    static bool GetParamIsTESForm(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        if (arFuncData.iFunction + 0x1000 == 0x1197) return FOScriptFunctions::GetParamIsTESForm(arFuncData, aiParam);
        if (aiParam < GetParamCount(arFuncData)) {
            const int32_t eType = scriptFunctions_f[arFuncData.iFunction].pParameters[aiParam].eParamType;
            if (eType != 0x43) return scriptParameterDefs_f[eType].bIsForm;
        }
        return false;
    }
    static bool GetParamIsReference(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        bool bReference = false;
        if (aiParam < GetParamCount(arFuncData)) {
            switch (scriptFunctions_f[arFuncData.iFunction].pParameters[aiParam].eParamType) {
            case 4:
            case 6:
            case 0x18:
            case 0x1a:
                bReference = true;
                break;
            }
        }
        return bReference;
    }
    static void* GetParameter(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        void* pParam = 0;
        if (GetParamCount(arFuncData) <= 2) {
            pParam = arFuncData.pParam[aiParam];
        } else {
            switch (aiParam) {
            case 0:
                pParam = (void*)(uintptr_t)(uint16_t)(uintptr_t)arFuncData.pParam[0];
                break;
            case 1:
                pParam = (void*)((uintptr_t)arFuncData.pParam[0] >> 16);
                break;
            case 2:
                pParam = arFuncData.pParam[1];
                break;
            }
        }
        return pParam;
    }
    static void SetParameter(FUNCTION_DATA& arFuncData, uint32_t aiParam, void* apValue);
    static void InitItem(TESForm* apOwner, FUNCTION_DATA* apFuncData, CONDITION_PARAM_TYPE aeParamType);
    static bool GetParamDataIsRemapped(const FUNCTION_DATA& arFuncData, uint32_t aiParam, CONDITION_PARAM_TYPE aeParamType);
};

// src: PC_PDB_2019 0x14072d4a0
void TESParameters::InitItem(TESForm* apOwner, FUNCTION_DATA* apFuncData, CONDITION_PARAM_TYPE aeParamType)
{
    if (!apOwner || !apFuncData) return;
    const uint32_t uiCount = GetParamCount(*apFuncData);
    TESFile* pFile = apOwner->GetFile(-1);
    for (uint32_t i = 0; i < uiCount; ++i) {
        uint32_t formID;
        if (GetParamIsTESForm(*apFuncData, i)) {
            if (!GetParamDataIsRemapped(*apFuncData, i, aeParamType)) {
                formID = (uint32_t)(uintptr_t)GetParameter(*apFuncData, i);
                if (formID) {
                    TESForm::AddCompileIndex(formID, pFile);
                    SetParameter(*apFuncData, i, TESForm::GetFormByNumericID(formID));
                    if (GetParameter(*apFuncData, i)) {
                        if (scriptParameterDefs_f[scriptFunctions_f[apFuncData->iFunction].pParameters[i].eParamType].eType == 0xb) {
                            SetParameter(*apFuncData, i, dynamic_cast<MagicItem*>((TESForm*)GetParameter(*apFuncData, i)));
                            if (!GetParameter(*apFuncData, i)) {
                                char ownerstring[0x200];
                                apOwner->GetFormDetailedString(ownerstring, sizeof(ownerstring));
                            }
                        }
                    } else {
                        char ownerstring[0x200];
                        apOwner->GetFormDetailedString(ownerstring, sizeof(ownerstring));
                    }
                }
            }
        } else if (scriptFunctions_f[apFuncData->iFunction].pParameters[i].eParamType == 0x43) {
            formID = (uint32_t)(uintptr_t)GetParameter(*apFuncData, i);
            TESForm::AddCompileIndex(formID, pFile);
            SetParameter(*apFuncData, i, (void*)(uintptr_t)formID);
        }
    }
}
}   // namespace f4m_14072d4a0

// @f4 0x14072d820
// TESParameters::Copy   tesparameters.cpp:307
namespace f4m_14072d830 {
// src: modding community (script parameter layout)
struct SCRIPT_PARAMETER {
    const char* pParamName;
    int32_t eParamType;
    bool bOptional;
};

// One 0x50-byte entry of the script function table.  src: modding community
struct SCRIPT_FUNCTION {
    const char* pFunctionName;
    const char* pShortName;
    uint32_t eOutput;
    const char* pHelpString;
    bool bReferenceFunction;
    uint16_t sParamCount;
    SCRIPT_PARAMETER* pParameters;
    void* pExecuteFunction;
    void* pCompileFunction;
    void* pConditionFunction;
    bool bEditorFilter;
    bool bInvalidatesCellList;
};

// The condition function table (indexed by function id).
extern SCRIPT_FUNCTION scriptFunctions_f[];

// One 8-byte entry of the script parameter type table (indexed by parameter type).  src: reasoned name
struct SCRIPT_PARAM_TYPE_INFO {
    int32_t eType;
    bool bFlag4;
    bool bIsForm;
};
extern SCRIPT_PARAM_TYPE_INFO scriptParameterDefs_f[];

// src: PC_PDB_2019
struct FUNCTION_DATA {
    uint16_t iFunction;
    void* pParam[2];
};

// How a condition's form parameters are stored.  src: reasoned name
enum CONDITION_PARAM_TYPE {
    CONDITION_PARAM_TYPE_0,
    CONDITION_PARAM_TYPE_1,
    CONDITION_PARAM_TYPE_2
};

class TESFile;

// src: PC_PDB_2019 (layout); virtual functions: modding community
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
};

class TESForm : public BaseFormComponent {
public:
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void GetFormDetailedString(char* apBuffer, uint32_t auiSize);

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class MagicItem : public TESForm {
};

void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: modding community
class BSFixedString {
public:
    BSFixedString* BSFixedString_ctor(const BSFixedString& arString);     // copy constructor
    void BSFixedString_dtor();                                            // destructor

    const char* pData;
};

class FOScriptFunctions {
public:
    static bool GetParamIsTESForm(const FUNCTION_DATA& arFuncData, uint32_t aiParam);
};

class TESParameters {
public:
    static uint32_t GetParamCount(const FUNCTION_DATA& arFuncData) { return scriptFunctions_f[arFuncData.iFunction].sParamCount; }
    static bool GetParamIsTESForm(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        if (arFuncData.iFunction + 0x1000 == 0x1197) return FOScriptFunctions::GetParamIsTESForm(arFuncData, aiParam);
        if (aiParam < GetParamCount(arFuncData)) {
            const int32_t eType = scriptFunctions_f[arFuncData.iFunction].pParameters[aiParam].eParamType;
            if (eType != 0x43) return scriptParameterDefs_f[eType].bIsForm;
        }
        return false;
    }
    static bool GetParamIsReference(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        bool bReference = false;
        if (aiParam < GetParamCount(arFuncData)) {
            switch (scriptFunctions_f[arFuncData.iFunction].pParameters[aiParam].eParamType) {
            case 4:
            case 6:
            case 0x18:
            case 0x1a:
                bReference = true;
                break;
            }
        }
        return bReference;
    }
    static void* GetParameter(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        void* pParam = 0;
        if (GetParamCount(arFuncData) <= 2) {
            pParam = arFuncData.pParam[aiParam];
        } else {
            switch (aiParam) {
            case 0:
                pParam = (void*)(uintptr_t)(uint16_t)(uintptr_t)arFuncData.pParam[0];
                break;
            case 1:
                pParam = (void*)((uintptr_t)arFuncData.pParam[0] >> 16);
                break;
            case 2:
                pParam = arFuncData.pParam[1];
                break;
            }
        }
        return pParam;
    }
    static bool GetParamIsString(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        if (aiParam < GetParamCount(arFuncData)) {
            const int32_t eType = scriptFunctions_f[arFuncData.iFunction].pParameters[aiParam].eParamType;
            if (eType == 0 || eType == 0x4a || eType == 0x53) return true;
        }
        return false;
    }
    static void Copy(const FUNCTION_DATA& arFuncData, FUNCTION_DATA& arCopyToFuncData);
    static void SetParameter(FUNCTION_DATA& arFuncData, uint32_t aiParam, void* apValue);
    static void InitItem(TESForm* apOwner, FUNCTION_DATA* apFuncData, CONDITION_PARAM_TYPE aeParamType);
    static bool GetParamDataIsRemapped(const FUNCTION_DATA& arFuncData, uint32_t aiParam, CONDITION_PARAM_TYPE aeParamType);
};

// src: PC_PDB_2019 0x14072d830
void TESParameters::Copy(const FUNCTION_DATA& arFuncData, FUNCTION_DATA& arCopyToFuncData)
{
    uint32_t uiCount = GetParamCount(arCopyToFuncData);
    if (uiCount > 2) uiCount = 2;
    for (uint32_t i = 0; i < uiCount; ++i) {
        if (GetParamIsString(arCopyToFuncData, i)) {
            BSFixedString* pString = (BSFixedString*)arCopyToFuncData.pParam[i];
            if (pString) {
                pString->BSFixedString_dtor();
                GetMemoryManager().Deallocate(pString, false);
            }
            arCopyToFuncData.pParam[i] = 0;
        }
    }

    arCopyToFuncData.iFunction = arFuncData.iFunction;
    uiCount = GetParamCount(arCopyToFuncData);
    if (uiCount > 2) uiCount = 2;
    for (uint32_t i = 0; i < uiCount; ++i) {
        if (GetParamIsString(arFuncData, i)) {
            const BSFixedString* pString = (const BSFixedString*)arFuncData.pParam[i];
            if (pString) {
                void* pMemory = GetMemoryManager().Allocate(sizeof(BSFixedString), 0, false);
                arCopyToFuncData.pParam[i] = pMemory ? ((BSFixedString*)pMemory)->BSFixedString_ctor(*pString) : 0;
            } else {
                arCopyToFuncData.pParam[i] = 0;
            }
        } else {
            arCopyToFuncData.pParam[i] = arFuncData.pParam[i];
        }
    }
}
}   // namespace f4m_14072d830

// @f4 0x14072da20
// TESParameters::Compare   tesparameters.cpp:352
namespace f4m_14072da30 {
// Layouts and names follow the 1.10.155 class data.  // src: PDB 1.10.155

enum SCRIPT_PARAM_TYPE
{
	SCRIPT_PARAM_CHAR = 0x0,
	SCRIPT_PARAM_VM_SCRIPT_VAR = 0x4A,
	SCRIPT_PARAM_VM_REF_OR_ALIAS_SCRIPT = 0x53,
};

struct SCRIPT_PARAMETER
{
	const char* pParamName;
	SCRIPT_PARAM_TYPE eParamType;
	bool bOptional;
};

struct SCRIPT_FUNCTION
{
	const char* pFunctionName;
	const char* pShortName;
	int eOutput;
	const char* pHelpString;
	bool bReferenceFunction;
	unsigned short sParamCount;
	SCRIPT_PARAMETER* pParameters;
	bool (*pExecuteFunction)(const SCRIPT_PARAMETER*, const char*, void*, void*, void*, void*, float*, unsigned int*);
	bool (*pCompileFunction)(const unsigned short, const SCRIPT_PARAMETER*, void*, void*);
	bool (*pConditionFunction)(void*, void*, void*, float*);
	bool bEditorFilter;
	bool bInvalidatesCellList;
};

struct FUNCTION_DATA
{
	unsigned short iFunction;
	void* pParam[2];
};

extern "C" SCRIPT_FUNCTION scriptFunctions_f[];

class TESParameters
{
public:
	static bool Compare(const FUNCTION_DATA& arFuncData, const FUNCTION_DATA& arCompareToFuncData);
};

// src: PC_PDB_2019 0x14072da30
bool TESParameters::Compare(const FUNCTION_DATA& arFuncData, const FUNCTION_DATA& arCompareToFuncData)
{
	if (arCompareToFuncData.iFunction == arFuncData.iFunction)
	{
		bool bDifferent = false;
		for (unsigned int i = 0; i < scriptFunctions_f[arFuncData.iFunction].sParamCount; ++i)
		{
			if (bDifferent || i >= 2)
				return bDifferent;

			if (i < scriptFunctions_f[arFuncData.iFunction].sParamCount
				&& (scriptFunctions_f[arFuncData.iFunction].pParameters[i].eParamType == SCRIPT_PARAM_VM_SCRIPT_VAR
					|| scriptFunctions_f[arFuncData.iFunction].pParameters[i].eParamType == SCRIPT_PARAM_CHAR
					|| scriptFunctions_f[arFuncData.iFunction].pParameters[i].eParamType == SCRIPT_PARAM_VM_REF_OR_ALIAS_SCRIPT))
			{
				const void** pOther = (const void**)arFuncData.pParam[i];
				const void** pParam = (const void**)arCompareToFuncData.pParam[i];
				if (pOther && pParam)
				{
					if (*pOther != *pParam)
						bDifferent = true;
				}
				else if (pOther || pParam)
				{
					bDifferent = true;
				}
			}
			else if (arCompareToFuncData.pParam[i] != arFuncData.pParam[i])
			{
				bDifferent = true;
			}
		}
		return bDifferent;
	}
	return true;
}
}   // namespace f4m_14072da30

// @f4 0x14072db10
// TESParameters::GetParamCount   tesparameters.cpp:385
namespace f4m_14072db20 {
extern unsigned char DAT_1436f6df2[];

uint32_t TESParameters_GetParamCount(uint64_t arg1)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1);
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(reinterpret_cast<uintptr_t>(DAT_1436f6df2) + ((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + (static_cast<uint64_t>(static_cast<uint32_t>(value1)) * 4) + static_cast<uint64_t>(static_cast<uint32_t>(value1)) + (static_cast<uint64_t>(static_cast<uint32_t>(value1)) * 4)) * 8));
    return static_cast<uint32_t>(value2);
}
}   // namespace f4m_14072db20

// @f4 0x14072db30
// TESParameters::GetParamDataIsRemapped   tesparameters.cpp:395
namespace f4m_14072db40 {
// src: modding community (script parameter layout)
struct SCRIPT_PARAMETER {
    const char* pParamName;
    int32_t eParamType;
    bool bOptional;
};

// One 0x50-byte entry of the script function table.  src: modding community
struct SCRIPT_FUNCTION {
    const char* pFunctionName;
    const char* pShortName;
    uint32_t eOutput;
    const char* pHelpString;
    bool bReferenceFunction;
    uint16_t sParamCount;
    SCRIPT_PARAMETER* pParameters;
    void* pExecuteFunction;
    void* pCompileFunction;
    void* pConditionFunction;
    bool bEditorFilter;
    bool bInvalidatesCellList;
};

// The condition function table (indexed by function id).
extern SCRIPT_FUNCTION scriptFunctions_f[];

// One 8-byte entry of the script parameter type table (indexed by parameter type).  src: reasoned name
struct SCRIPT_PARAM_TYPE_INFO {
    int32_t eType;
    bool bFlag4;
    bool bIsForm;
};
extern SCRIPT_PARAM_TYPE_INFO scriptParameterDefs_f[];

// src: PC_PDB_2019
struct FUNCTION_DATA {
    uint16_t iFunction;
    void* pParam[2];
};

// How a condition's form parameters are stored.  src: reasoned name
enum CONDITION_PARAM_TYPE {
    CONDITION_PARAM_TYPE_0,
    CONDITION_PARAM_TYPE_1,
    CONDITION_PARAM_TYPE_2
};

class FOScriptFunctions {
public:
    static bool GetParamIsTESForm(const FUNCTION_DATA& arFuncData, uint32_t aiParam);
};

class TESParameters {
public:
    static uint32_t GetParamCount(const FUNCTION_DATA& arFuncData) { return scriptFunctions_f[arFuncData.iFunction].sParamCount; }
    static bool GetParamIsTESForm(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        if (arFuncData.iFunction + 0x1000 == 0x1197) return FOScriptFunctions::GetParamIsTESForm(arFuncData, aiParam);
        if (aiParam < GetParamCount(arFuncData)) {
            const int32_t eType = scriptFunctions_f[arFuncData.iFunction].pParameters[aiParam].eParamType;
            if (eType != 0x43) return scriptParameterDefs_f[eType].bIsForm;
        }
        return false;
    }
    static bool GetParamIsReference(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        bool bReference = false;
        if (aiParam < GetParamCount(arFuncData)) {
            switch (scriptFunctions_f[arFuncData.iFunction].pParameters[aiParam].eParamType) {
            case 4:
            case 6:
            case 0x18:
            case 0x1a:
                bReference = true;
                break;
            }
        }
        return bReference;
    }
    static bool GetParamDataIsRemapped(const FUNCTION_DATA& arFuncData, uint32_t aiParam, CONDITION_PARAM_TYPE aeParamType);
};

// src: PC_PDB_2019 0x14072db40
bool TESParameters::GetParamDataIsRemapped(const FUNCTION_DATA& arFuncData, uint32_t aiParam, CONDITION_PARAM_TYPE aeParamType)
{
    switch (aeParamType) {
    case CONDITION_PARAM_TYPE_0:
        return false;
    case CONDITION_PARAM_TYPE_1:
        return GetParamIsReference(arFuncData, aiParam);
    case CONDITION_PARAM_TYPE_2:
        if (GetParamIsTESForm(arFuncData, aiParam) && !GetParamIsReference(arFuncData, aiParam)) return false;
        return true;
    }
    return false;
}
}   // namespace f4m_14072db40

// @f4 0x14072dc90
// TESParameters::GetParamIsTESForm   tesparameters.cpp:420
#pragma push_macro("scriptFunctions")
namespace f4m_14072dca0 {
// TESParameters::GetParamIsTESForm // src: PDB 1.10.155
// Script function tables are addressed relative to the module base: one SCRIPT_FUNCTION entry
// per function id (stride 0x50), one SCRIPT_PARAMETER_DEF entry per SCRIPT_PARAM_TYPE (stride 8).

// src: PDB 1.10.155
struct FUNCTION_DATA
{
    unsigned short iFunction;
    void* pParam[2];
};

// src: PDB 1.10.155
typedef int SCRIPT_PARAM_TYPE;

// src: PDB 1.10.155
struct SCRIPT_PARAMETER
{
    const char* pParamName;
    SCRIPT_PARAM_TYPE eParamType;
    bool bOptional;
};

// src: PDB 1.10.155
struct SCRIPT_PARAMETER_DEF
{
    SCRIPT_PARAM_TYPE eParamType;
    bool bCanBeVariable;
    bool bReferencedObject;
};

// src: PDB 1.10.155
struct SCRIPT_FUNCTION
{
    const char* pFunctionName;
    const char* pShortName;
    int eOutput;
    const char* pHelpString;
    bool bReferenceFunction;
    unsigned short sParamCount;
    const SCRIPT_PARAMETER* pParameters;
    void* pExecuteFunction;   // bool (__fastcall*)(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float*, unsigned int*)
    void* pCompileFunction;   // bool (__fastcall*)(const unsigned short, const SCRIPT_PARAMETER*, SCRIPT_LINE*, ScriptCompileData*)
    void* pConditionFunction; // bool (__fastcall*)(ConditionCheckParams*, void*, void*, float*)
    bool bEditorFilter;
    bool bInvalidatesCellList;
};

extern "C" char __ImageBase;
bool __fastcall FOScriptFunctions_GetParamIsTESForm(const FUNCTION_DATA* arFuncData, unsigned int aiParam); // FOScriptFunctions::GetParamIsTESForm // src: PDB 1.10.155

// scriptFunctions // src: PDB 1.10.155
#define scriptFunctions ((SCRIPT_FUNCTION*)((char*)&__ImageBase + 0x36F6DD0))

bool __fastcall TESParameters_GetParamIsTESForm(const FUNCTION_DATA* arFuncData, unsigned int aiParam)
{
    unsigned int iFunction = arFuncData->iFunction;
    if (iFunction + 0x1000 == 0x1197)
        return FOScriptFunctions_GetParamIsTESForm(arFuncData, aiParam);

    if (aiParam < scriptFunctions[iFunction].sParamCount)
    {
        const SCRIPT_PARAMETER* pParameters = scriptFunctions[iFunction].pParameters;
        SCRIPT_PARAM_TYPE eParamType = pParameters[aiParam].eParamType;
        if (eParamType != 0x43)
            return *(const bool*)((const char*)&__ImageBase + eParamType * sizeof(SCRIPT_PARAMETER_DEF) + 0x37110E5); // scriptParameterDefs[eParamType].bReferencedObject
    }
    return false;
}
}   // namespace f4m_14072dca0
#pragma pop_macro("scriptFunctions")

// @f4 0x14072dcf0
// TESParameters::GetParamIsReference   tesparameters.cpp:446
namespace f4m_14072dd00 {
// The lookup table; entries are 0x50 bytes (ten 8-byte words).  src: reasoned name
extern "C" char scriptFunctions_f[];

// One element of the per-entry array.  src: reasoned name
struct Elem
{
    char pad000[0x08];
    int m_i8;  // 0x08
    char pad00c[0x04];
};

// The owner.  src: reasoned name
struct Self
{
    unsigned short m_w0;  // 0x00
};

// Tests whether the index maps to an allowed value.
// src: reasoned name
bool TESParameters_GetParamIsReference(Self* self, unsigned int a2)
{
    unsigned long long i = (unsigned long long)self->m_w0 * 10;
    char* base = scriptFunctions_f;
    if (a2 < *(unsigned short*)(base + i * 8 + 0x22))
    {
        unsigned int v = (unsigned int)((Elem*)*(int**)(base + i * 8 + 0x28))[a2].m_i8;
        if (v <= 0x1a)
        {
            if (v == 4 || v == 6 || v == 24 || v == 26)
                return true;
        }
    }
    return false;
}
}   // namespace f4m_14072dd00

// @f4 0x14072dd40
// TESParameters::GetParamIsScriptVariable   tesparameters.cpp:471
namespace f4m_14072dd50 {
struct SubEntry
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint8_t unknown00C[0x4];
};

struct Record
{
    uint8_t unknown000[0x22];
    uint16_t count;
    uint8_t unknown024[0x4];
    SubEntry* entries;
    uint8_t unknown030[0x20];
};

extern Record scriptFunctions_f[];

bool TESParameters_GetParamIsScriptVariable(uint16_t* object, unsigned int index)
{
    if (index < scriptFunctions_f[*object].count &&
        scriptFunctions_f[*object].entries[index].unknown008 == 0x16)
        return true;
    return false;
}
}   // namespace f4m_14072dd50

// @f4 0x14072dd80
// TESParameters::GetParamIsVMScriptVariable   tesparameters.cpp:481
namespace f4m_14072dd90 {
struct Item
{
    uint8_t  m_auGap00[8];
    uint32_t m_uType;      // 0x08
    uint8_t  m_auGap0c[4];
};

struct TableEntry
{
    uint8_t  m_auGap00[0x22];
    uint16_t m_uCount;     // 0x22
    uint8_t  m_auGap24[4];
    Item*    m_pItems;     // 0x28
    uint8_t  m_auGap30[0x20];
};

struct Self
{
    uint16_t m_uField0;    // 0x00
};

extern "C" TableEntry scriptFunctions_f[];

bool TESParameters_GetParamIsVMScriptVariable(Self* self, uint32_t idx)
{
    uint32_t n = self->m_uField0;
    if (idx < scriptFunctions_f[n].m_uCount)
    {
        Item* p = scriptFunctions_f[n].m_pItems;
        if (p[idx].m_uType == 0x4a)
            return true;
    }
    return false;
}
}   // namespace f4m_14072dd90

// @f4 0x14072ddc0
// TESParameters::GetParamIsVMRefOrAliasScript   tesparameters.cpp:491
namespace f4m_14072ddd0 {
// One 0x10-byte lookup entry; the compared kind is at +8.  src: reasoned name
struct LookupEntry {
    uint64_t pad00;    // 0x00
    uint32_t kind;     // 0x08
    uint32_t pad0c;    // 0x0c
};

// One 0x50-byte table record: a 16-bit count at +0x22 and the entry array at +0x28.
// src: reasoned name
struct TableRecord {
    uint8_t pad00[0x22];   // 0x00
    uint16_t count;        // 0x22
    uint8_t pad24[4];      // 0x24
    LookupEntry* entries;  // 0x28
    uint8_t pad30[0x20];   // 0x30
};

// The global record table.  src: reasoned name
extern "C" TableRecord scriptFunctions_f[];

// Checks whether the indexed entry in the keyed record has kind 0x53.
// src: reasoned name
bool TESParameters_GetParamIsVMRefOrAliasScript(uint16_t* key, uint32_t index)
{
    return index < scriptFunctions_f[*key].count &&
           scriptFunctions_f[*key].entries[index].kind == 0x53;
}
}   // namespace f4m_14072ddd0

// @f4 0x14072de00
// TESParameters::GetParamIsString   tesparameters.cpp:501
namespace f4m_14072de10 {
struct Entry
{
    uint8_t unknown000[8];
    uint32_t unknown008;
    uint8_t unknown00c[4];
};

struct Group
{
    uint8_t unknown000[0x22];
    uint16_t count;
    uint8_t unknown024[4];
    Entry* entries;
    uint8_t unknown030[0x20];
};

extern Group scriptFunctions_f[];

bool TESParameters_GetParamIsString(const uint16_t* object, uint32_t index)
{
    uint16_t kind = *object;
    if (index < scriptFunctions_f[kind].count)
    {
        uint32_t value = scriptFunctions_f[kind].entries[index].unknown008;
        if (value == 0 || value == 0x4a || value == 0x53)
            return true;
    }
    return false;
}
}   // namespace f4m_14072de10

// @f4 0x14072de50
// TESParameters::GetParameter   tesparameters.cpp:513
namespace f4m_14072de60 {
// The data a script function call carries: its function index and two parameter slots.
struct Object_14072de60 {
    uint16_t iFunction;
    void* pParam[2];
};

class Object2_14072de60 {
public:
    static void* GetParameter(const Object_14072de60& arFuncData, unsigned int auiParam);
};

// One entry of the script function table, keyed by function index.
struct FunctionInfo_14072de60 {
    uint16_t paramCount;
    char unk02[0x4e];
};

extern FunctionInfo_14072de60 DAT_1436f6df2[];

// src: PC_PDB_2019 0x14072de60
void* Object2_14072de60::GetParameter(const Object_14072de60& arFuncData, unsigned int auiParam)
{
    void* result = 0;
    if (DAT_1436f6df2[arFuncData.iFunction].paramCount <= 2) {
        result = arFuncData.pParam[auiParam];
    } else {
        // More than two parameters: they are packed into the slots.
        switch (auiParam) {
        case 0:
            result = (void*)(uint64_t)*(const uint16_t*)&arFuncData.pParam[0];
            break;
        case 1:
            result = (void*)((uint64_t)arFuncData.pParam[0] >> 16);
            break;
        case 2:
            result = arFuncData.pParam[1];
            break;
        }
    }
    return result;
}
}   // namespace f4m_14072de60

// @f4 0x14072dea0
// TESParameters::SetParameter   tesparameters.cpp:540
namespace f4m_14072deb0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// A condition function parameter's description (16 bytes): its type at +0x08.
struct ConditionParamInfo {
    const char* name;   // 00
    uint32_t type;      // 08 (0, 0x4A and 0x53 are strings)
    uint32_t unk0C;     // 0C
};

// A condition function's description (0x50 bytes): the parameter count at +0x22 and the parameters at +0x28.
struct ConditionFunctionInfo {
    char unk00[0x22];              // 00
    uint16_t paramCount;           // 22
    char unk24[0x04];              // 24
    ConditionParamInfo* params;    // 28
    char unk30[0x20];              // 30
};

// A pooled string handle (BSFixedString).
struct ConditionString {
    void* handle;   // 00
};

// A condition's function and its parameters.
struct ConditionData {
    uint16_t function;   // 00
    char unk02[0x06];    // 02
    void* params[2];     // 08
};

extern ConditionFunctionInfo scriptFunctions_f[];  // the condition functions

void* op_new(size_t size);                                      // allocates from the engine heap
ConditionString* BSFixedString_ctor_2(ConditionString* string, const char* text);  // BSFixedString's constructor from text
void BSFixedString_op_assign(ConditionString* string, const ConditionString* other);  // BSFixedString's assignment
void BSFixedString_dtor(ConditionString* string);                             // BSFixedString's destructor

// src: reasoned name (sets a condition parameter; the real name is not known yet).
// Sets one parameter of a condition. Functions with more than two parameters pack the first two as 16-bit halves
// and keep the third whole. Otherwise a string parameter keeps its own heap string (made, reassigned or freed when
// the text is empty), and any other parameter is stored as given.
void TESParameters_SetParameter(ConditionData* condition, uint32_t index, void* value)
{
    const uint16_t function = condition->function;
    if (scriptFunctions_f[function].paramCount <= 2) {
        if (index < scriptFunctions_f[function].paramCount) {
            const uint32_t type = scriptFunctions_f[function].params[index].type;
            if (type == 0x4A || type == 0 || type == 0x53) {
                ConditionString** slot = reinterpret_cast<ConditionString**>(&condition->params[index]);
                ConditionString* string = *slot;
                const char* text = static_cast<const char*>(value);
                if (text && *text) {
                    if (!string) {
                        void* memory = op_new(sizeof(ConditionString));
                        *slot = memory ? BSFixedString_ctor_2(static_cast<ConditionString*>(memory), text) : NULL;
                    } else {
                        ConditionString temporary;
                        BSFixedString_op_assign(string, BSFixedString_ctor_2(&temporary, text));
                        BSFixedString_dtor(&temporary);
                    }
                } else if (string) {
                    BSFixedString_dtor(string);
                    if (DAT_1438cce00 != 2) {
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    DAT_1438cc980.Deallocate(string, false);
                    *slot = NULL;
                }
                return;
            }
        }
        condition->params[index] = value;
        return;
    }
    switch (index) {
    case 0:
        *reinterpret_cast<uint64_t*>(&condition->params[0]) =
            (*reinterpret_cast<uint64_t*>(&condition->params[0]) & 0xFFFF0000) | static_cast<uint16_t>(reinterpret_cast<uintptr_t>(value));
        break;
    case 1:
        *reinterpret_cast<uint64_t*>(&condition->params[0]) =
            (*reinterpret_cast<uint64_t*>(&condition->params[0]) & 0xFFFF) | (reinterpret_cast<uint64_t>(value) << 16);
        break;
    case 2:
        condition->params[1] = value;
        break;
    }
}
}   // namespace f4m_14072deb0

// @f4 0x14072e030
// TESParameters::SplitParameter   tesparameters.cpp:591
namespace f4m_14072e040 {
struct Arg1;
struct Arg2;

struct Arg1
{
	unsigned short u0;
};

struct Arg2
{
	unsigned short u0;
};



void TESParameters_SplitParameter(unsigned int auiArg0, Arg1* apArg1, Arg2* apArg2)
{
	apArg1->u0 = (unsigned short)auiArg0;
	apArg2->u0 = (unsigned short)((unsigned int)auiArg0 >> 0x10);
}
}   // namespace f4m_14072e040

// @f4 0x14072e050
// <lambda_9e2c02eea3cc071fa46259eb5919d449>::<lambda_9e2c02eea3cc071fa46259eb5919d449>   bsqueuedresourcecollection.h:216
namespace f4m_14072e060 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_9e2c02ee_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14072e060

// @f4 0x14072e060
// <lambda_9e2c02eea3cc071fa46259eb5919d449>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14072e070 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_9e2c02ee_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072e070

// @f4 0x14072e0e0
// <lambda_4b05d4aa8f4a56cd6795081f77c10bd1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14072e0f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_4b05d4aa_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072e0f0

// @f4 0x14072e160
// <lambda_e6eae850b8c02d24db9f14135ccf39f4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14072e170 {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    ResourcePriorityQueue& GetPriorityQueue()
    {
        const size_t priorityQueueOffset = 0x200;
        return *reinterpret_cast<ResourcePriorityQueue*>(reinterpret_cast<char*>(this) + priorityQueueOffset);
    }
};

extern ResourceManager* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;

    bool lambda_e6eae850_op_call(Resource* const& entry) const;
};

bool SetResourcePriority::lambda_e6eae850_op_call(Resource* const& entry) const
{
    Resource* resource = entry;
    if (resource)
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->GetPriorityQueue(), resource, priority);
    return false;
}
}   // namespace f4m_14072e170

// @f4 0x14072e1f0
// <lambda_f28db5848107a956a749a39efc462f6c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14072e200 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f28db584_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14072e200

// @f4 0x14072e210
// <lambda_f28db5848107a956a749a39efc462f6c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14072e220 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_f28db584(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14072e220

// @f4 0x14072e240
// <lambda_62537c59a9a8c92cc353d16545916af2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14072e250 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14072e250 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14072e250 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14072e250* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry14072e250* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_62537c59_op_call(void* context, Entry14072e250** item)
{
    EntryManager14072e250* manager = DAT_1458cd0a0;
    Entry14072e250* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14072e250

// @f4 0x14072e290
// <lambda_62537c59a9a8c92cc353d16545916af2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14072e2a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_62537c59(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14072e2a0

// @f4 0x14072e310
// <lambda_ddb6788fe4d3cfba6d8b45a09162b5a7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14072e320 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ddb6788f_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14072e320

// @f4 0x14072e360
// <lambda_ddb6788fe4d3cfba6d8b45a09162b5a7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14072e370 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ddb6788f(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14072e370

// @f4 0x142a63a10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a63a20 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a63a20

// @f4 0x142a63a20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a63a30 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a63a30

// @f4 0x142a63a30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a63a40 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a63a40

// @f4 0x142a63a40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a63a50 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a63a50

// @f4 0x142a63a50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a63a60 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a63a60

// @f4 0x142a63a60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a63a70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a63a70

// @f4 0x142a63a70
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142a63a80 {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    return atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142a63a80

// @f4 0x142a63aa0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142a63ab0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142a63ab0

// @f4 0x142a63ad0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142a63ae0 {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    return atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142a63ae0

// @f4 0x142a63b00
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142a63b10 {
struct BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    return atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142a63b10

// @f4 0x142a63b30
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142a63b40 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142a63b40

// @f4 0x142a63b60
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142a63b70 {
struct BSFixedString;
extern BSFixedString sUserFlagConditional_f;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void ScriptShared_destroy_sUserFlagConditional();
int atexit_f(void (*function)());

// Builds the global "conditional" string and schedules its release.  src: STRING "conditional"
int ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor_2(&sUserFlagConditional_f, "conditional");
    return atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142a63b70

// @f4 0x142bbd0a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbd0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbd0b0

// @f4 0x142bbd0b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbd0c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbd0c0

// @f4 0x142bbd0c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbd0d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbd0d0

// @f4 0x142bbd0d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbd0e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbd0e0

// @f4 0x142bbd0e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbd0f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbd0f0

// @f4 0x142bbd0f0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bbd100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bbd100

// @f4 0x142bbd100
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bbd110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bbd110

// @f4 0x142bbd110
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bbd120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bbd120

// @f4 0x142bbd120
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bbd130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bbd130

// @f4 0x142bbd130
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bbd140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bbd140

// @f4 0x142bbd140
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bbd150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bbd150
