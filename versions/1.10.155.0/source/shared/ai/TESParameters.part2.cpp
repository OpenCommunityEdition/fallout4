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
