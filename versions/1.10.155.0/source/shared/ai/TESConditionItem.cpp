#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x14072bab0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14072bac0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072bac0

// @f4 0x14072bb00
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14072bb10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14072bb10

// @f4 0x14072bb50
// FUNCTION_DATA::~FUNCTION_DATA   tesconditionitem.cpp:143
namespace f4m_14072bb60 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
void MemoryManager_Deallocate(void* pool, void* ptr, int flags) throw();

struct BSFixedString
{
    ~BSFixedString() throw();
};

struct TESParameters
{
    static unsigned int GetParamCount(const struct FUNCTION_DATA& data) throw();
    static bool GetParamIsString(const struct FUNCTION_DATA& data, unsigned int index) throw();
};

struct FUNCTION_DATA
{
    uint16_t iFunction;
    char pad02[6];
    void* pParam[2];

    ~FUNCTION_DATA() throw();
};

// src: PC_PDB_2019 0x14072bb60
FUNCTION_DATA::~FUNCTION_DATA() throw()
{
    unsigned int count = TESParameters::GetParamCount(*this);
    if (count > 2)
        count = 2;
    unsigned int index = 0;
    if (count != 0) {
        void** param = pParam;
        do {
            if (*param && TESParameters::GetParamIsString(*this, index)) {
                BSFixedString* value = (BSFixedString*)*param;
                if (value) {
                    value->~BSFixedString();
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, value, 0);
                }
                *param = nullptr;
            }
            ++index;
            ++param;
        } while (index < count);
    }
}
}   // namespace f4m_14072bb60

// @f4 0x14072bc10
// CONDITION_ITEM_DATA::Copy   tesconditionitem.cpp:160
namespace f4m_14072bc20 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x18];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Arg1 k10;
	unsigned char u28;
	unsigned char u29;
};

struct Member10_Object
{
	char data[0x18];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
	unsigned char u28;
	unsigned char u29;
};

void TESParameters_Copy(void*, void*);

void CONDITION_ITEM_DATA_Copy(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	TESParameters_Copy(&apArg1->k10, &apThis->k10);
	apThis->u28 = (unsigned char)apArg1->u28;
	unsigned char v0 = apArg1->u29;
	apThis->u29 = (unsigned char)v0;
}
}   // namespace f4m_14072bc20

// @f4 0x14072bc60
// CONDITION_ITEM_DATA::Compare   tesconditionitem.cpp:174
namespace f4m_14072bc70 {
struct FUNCTION_DATA
{
    uint32_t function;
    void* argument1;
    void* argument2;
};

class TESGlobal;
struct CONDITION_ITEM_DATA
{
    union { TESGlobal* pGlobal; float fValue; };
    uint32_t hRunOnRef;
    uint32_t uiDataID;
    FUNCTION_DATA FunctionData;
    char iFlags;
    uint8_t eObject;

    bool Compare(const CONDITION_ITEM_DATA& arCompare) const;
};

class TESParameters { public: static bool Compare(const FUNCTION_DATA&, const FUNCTION_DATA&); };

// src: PC_PDB_2019 0x14072bc70
bool CONDITION_ITEM_DATA::Compare(const CONDITION_ITEM_DATA& arCompare) const
{
    bool different = false;
    if (iFlags != arCompare.iFlags ||
        pGlobal != arCompare.pGlobal ||
        eObject != arCompare.eObject ||
        hRunOnRef != arCompare.hRunOnRef ||
        uiDataID != arCompare.uiDataID ||
        TESParameters::Compare(arCompare.FunctionData, FunctionData))
    {
        different = true;
    }
    return different;
}
}   // namespace f4m_14072bc70

// @f4 0x14072bcc0
// CONDITION_ITEM_DATA::GetLinkedKeyword   tesconditionitem.cpp:191
namespace f4m_14072bcd0 {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

// src: reasoned name
struct Result
{
    uint8_t m_auGap00[0x1a];
    uint8_t m_byte1a;  // 0x1a
};

// src: reasoned name
struct Self
{
    uint8_t  m_auGap00[0xc];
    uint32_t m_uField0c;  // 0x0c
    uint8_t  m_auGap10[0x19];
    uint8_t  m_byte29;    // 0x29
};

// src: reasoned name
Result* CONDITION_ITEM_DATA_GetLinkedKeyword(Self* self)
{
    Result* result = NULL;
    if (self->m_byte29 == 4)
    {
        Result* candidate = (Result*)TESForm_GetFormByNumericID(self->m_uField0c);
        if (candidate && candidate->m_byte1a == 4)
            result = candidate;
    }
    return result;
}
}   // namespace f4m_14072bcd0

// @f4 0x14072bd00
// TESConditionItem::TESConditionItem   tesconditionitem.cpp:206
namespace f4m_14072bd10 {
void TESConditionItem_SetDefaultDataForFunction(uint64_t, uint64_t, uint64_t);

uint64_t * TESConditionItem_ctor(uint64_t *argument1)

{
  *argument1 = 0;
  argument1[1] = 0;
  *(uint32_t *)(argument1 + 2) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x14) = 0xffffffff;
  *(uint16_t *)(argument1 + 3) = 0;
  argument1[4] = 0;
  argument1[5] = 0;
  *(uint16_t *)(argument1 + 6) = 0;
  TESConditionItem_SetDefaultDataForFunction((uint64_t)(argument1),(uint64_t)(0x1048),(uint64_t)(0));
  return argument1;
}
}   // namespace f4m_14072bd10

// @f4 0x14072bd50
// TESConditionItem::~TESConditionItem   tesconditionitem.cpp:212
namespace f4m_14072bd60 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUNCTION_DATA_dtor(void*);

void TESConditionItem_dtor(Object* apArg1)
{
    FUNCTION_DATA_dtor(&apArg1->m18);
}
}   // namespace f4m_14072bd60

// @f4 0x14072bd60
// TESConditionItem::Load   tesconditionitem.cpp:1170
namespace f4m_14072bd70 {
// src: PC_PDB_2019 (TESFile::m_currentform)
struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t sFormVersion;
    uint16_t sVCVersion;
};

// The chunk ids this function reads.  src: chunk names in the plugin format
enum CHUNK_ID {
    CHUNK_CTDA = 0x41445443,
    CHUNK_CIS1 = 0x31534943,
    CHUNK_CIS2 = 0x32534943
};

// src: PC_PDB_2019 (field names and offsets)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    char pad000[0x29c];
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// src: modding community (script parameter layout)
struct SCRIPT_PARAMETER {
    const char* pParamName;
    uint32_t eParamType;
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
extern SCRIPT_FUNCTION scriptFunctions[];

class ActorValueInfo {
public:
    char pad00[0x14];
    uint32_t formID;
};

class ActorValue {
public:
    static const ActorValueInfo* RemapActorValueIndex(int aiIndex);
};

// src: modding community
struct FUNCTION_DATA {
    uint16_t function;
    void* pParam[2];
};

// src: modding community
struct CONDITION_ITEM_DATA {
    float fComparisonValue;
    uint32_t pad04;
    uint32_t runOnRef;
    uint32_t dataID;
    FUNCTION_DATA functionData;
    uint8_t condFlags;
    uint8_t object;
};

class TESParameters {
public:
    static bool GetParamIsString(const FUNCTION_DATA& arData, uint32_t auiIndex);
    static void SetParameter(FUNCTION_DATA& arData, uint32_t auiIndex, void* apValue);
};

// The CTDA chunk as stored in the file.  src: reasoned name
struct CONDITION_ITEM_SAVE_DATA {
    // src: reasoned name
    struct FunctionData {
        FunctionData() : function(0) { param[0] = 0; param[1] = 0; }
        uint16_t function;
        uint32_t param[2];
    };
    // src: reasoned name
    struct RefHandle {
        RefHandle() : handle(0) {}
        uint32_t handle;
    };

    uint8_t condFlags;
    float fComparisonValue;
    FunctionData functionData;
    uint8_t object;
    RefHandle runOnRef;
    uint32_t dataID;
};

class TESConditionItem {
public:
    void Load(TESFile* apFile);

    TESConditionItem* pNext;
    CONDITION_ITEM_DATA Data;
};

// src: PC_PDB_2019 0x14072bd70
void TESConditionItem::Load(TESFile* apFile)
{
    if (!apFile) return;
    if (apFile->GetTESChunk() != CHUNK_CTDA) return;

    CONDITION_ITEM_SAVE_DATA saveData;
    apFile->GetChunkData(&saveData, sizeof(saveData));
    Data.functionData.function = saveData.functionData.function;
    Data.functionData.pParam[0] = (void*)(uintptr_t)saveData.functionData.param[0];
    Data.functionData.pParam[1] = (void*)(uintptr_t)saveData.functionData.param[1];
    Data.object = saveData.object;
    Data.fComparisonValue = saveData.fComparisonValue;
    Data.condFlags = saveData.condFlags;
    Data.runOnRef = saveData.runOnRef.handle;
    Data.dataID = saveData.dataID;

    if (apFile->m_currentform.sFormVersion < 0x4e) {
        const SCRIPT_PARAMETER* pParams = scriptFunctions[Data.functionData.function].pParameters;
        if (pParams && pParams[0].eParamType == 5) {
            const ActorValueInfo* pInfo = ActorValue::RemapActorValueIndex((int)(uintptr_t)Data.functionData.pParam[0]);
            Data.functionData.pParam[0] = (void*)(uintptr_t)(pInfo ? pInfo->formID : 0);
        }
    }

    if (TESParameters::GetParamIsString(Data.functionData, 0)) {
        Data.functionData.pParam[0] = 0;
        if (apFile->NextChunk() && apFile->GetTESChunk() == CHUNK_CIS1 && apFile->m_actualChunkSize) {
            char pstring[0x104];
            apFile->GetChunkData(pstring, sizeof(pstring));
            TESParameters::SetParameter(Data.functionData, 0, pstring);
        }
    }
    if (TESParameters::GetParamIsString(Data.functionData, 1)) {
        Data.functionData.pParam[1] = 0;
        if (apFile->NextChunk() && apFile->GetTESChunk() == CHUNK_CIS2 && apFile->m_actualChunkSize > 1) {
            char pstring[0x104];
            apFile->GetChunkData(pstring, sizeof(pstring));
            TESParameters::SetParameter(Data.functionData, 1, pstring);
        }
    }
}
}   // namespace f4m_14072bd70

// @f4 0x14072bf30
// TESConditionItem::InitItem   tesconditionitem.cpp:1241
namespace f4m_14072bf40 {
class BF40Loader;

// A reference handle.
struct BF40Handle {
    uint32_t value;   // 00

    BF40Handle() {}
    explicit BF40Handle(uint32_t value) : value(value) {}
    BF40Handle(const BF40Handle& other) : value(other.value) {}

    BF40Handle& operator=(const BF40Handle& other)
    {
        value = other.value;
        return *this;
    }
};

// A form as this fixup reads it: its type at +0x1A; slot 51 (vtable offset 0x198) gives its reference.
class BF40Form {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void* GetReference();  // 51

    char unk08[0x12];        // 08
    uint8_t formType;        // 1A
};

// The data fixed up after loading.
struct BF40Data {
    char unk00[0x08];        // 00
    BF40Form* form;          // 08 (a form id until fixed up)
    BF40Handle target;       // 10 (a form id, then a handle)
    uint32_t extraID;        // 14
    char unk18[0x18];        // 18
    int8_t flags;            // 30 (bit 1, bit 2: has a form, bit 3)
    uint8_t kind;            // 31
};

extern uint32_t BSUntypedPointerHandle_hNull;  // the invalid handle

void TESParameters_InitItem(BF40Loader* loader, void* part, uint32_t mode);   // fixes up the part at +0x18
void* TESForm_GetFile(BF40Loader* loader, int32_t unk);                 // the loader's id map
void TESForm_AddCompileIndex(uint32_t* formID, void* map);                      // remaps a form id
BF40Form* TESForm_GetFormByNumericID(uint32_t formID);                             // looks a form up
// A reference handle.
struct T93F0Handle {
    uint32_t value;   // 00
};

T93F0Handle* TESObjectREFR_GetHandle(void* reference, T93F0Handle* handle);                 // a reference's handle

inline bool BF40Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (fixes up loaded data; the real name is not known yet).
// After loading: fixes up the part at +0x18, turns the target id into a handle (invalid when it does not name a
// reference), remaps the extra id for kind 4 and resolves the form id (kept only for type 0x0B forms).
void TESConditionItem_InitItem(BF40Data* data, BF40Loader* loader)
{
    uint32_t mode = 0;
    if (BF40Bit(data->flags, 1)) {
        mode = 1;
    } else if (BF40Bit(data->flags, 3)) {
        mode = 2;
    }
    TESParameters_InitItem(loader, data->unk18, mode);
    uint32_t targetID = data->target.value;
    if (targetID) {
        TESForm_AddCompileIndex(&targetID, TESForm_GetFile(loader, -1));
        BF40Form* form = TESForm_GetFormByNumericID(targetID);
        void* reference;
        BF40Handle found;
        const BF40Handle handle = form && (reference = form->GetReference()) != NULL
                                      ? *reinterpret_cast<BF40Handle*>(
                                            TESObjectREFR_GetHandle(reference, reinterpret_cast<T93F0Handle*>(&found)))
                                      : BF40Handle(BSUntypedPointerHandle_hNull);
        data->target = handle;
    }
    if (data->kind == 4 && data->extraID - 1 <= 0xFFFFFFFD) {
        TESForm_AddCompileIndex(&data->extraID, TESForm_GetFile(loader, -1));
    }
    if (BF40Bit(data->flags, 2) && data->form) {
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data->form));
        TESForm_AddCompileIndex(&formID, TESForm_GetFile(loader, -1));
        BF40Form* form = TESForm_GetFormByNumericID(formID);
        data->form = form && form->formType == 0x0B ? form : NULL;
    }
}
}   // namespace f4m_14072bf40

// @f4 0x14072c070
// TESConditionItem::Copy   tesconditionitem.cpp:440
namespace f4m_14072c080 {
extern "C" void TESParameters_Copy(const void* source, void* dest);

// A copyable record with a small payload and a sub-object in the middle.
// src: reasoned name
struct CopiedRecord
{
    uint8_t m_auGap00[8];        // 0x00
    void* m_pField08;            // 0x08
    uint32_t m_uiField10;        // 0x10
    uint32_t m_uiField14;        // 0x14
    uint8_t m_auField18[0x18];   // 0x18
    uint8_t m_ucField30;         // 0x30
    uint8_t m_ucField31;         // 0x31
};

// src: reasoned name — copies the payload and then the sub-object at 0x18.
void CopyRecord(CopiedRecord* self, const CopiedRecord* other)
{
    self->m_pField08 = other->m_pField08;
    self->m_uiField10 = other->m_uiField10;
    self->m_uiField14 = other->m_uiField14;
    TESParameters_Copy(other->m_auField18, self->m_auField18);
    self->m_ucField30 = other->m_ucField30;
    self->m_ucField31 = other->m_ucField31;
}
}   // namespace f4m_14072c080

// @f4 0x14072c0c0
// TESConditionItem::Compare   tesconditionitem.cpp:480
namespace f4m_14072c0d0 {
struct Arg1;
struct Object;

struct Member18_Arg1
{
	char data[0x18];
};

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	Member18_Arg1 k18;
	unsigned char u30;
	unsigned char u31;
};

struct Member18_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	Member18_Object k18;
	unsigned char u30;
	unsigned char u31;
};

unsigned char TESParameters_Compare(void*, void*, Arg1*);

unsigned char TESConditionItem_Compare(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	if (apThis->u30 == (unsigned char)apArg1->u30)
	{
	if (apThis->u8 == apArg1->u8)
	{
	if (apThis->u31 == (unsigned char)apArg1->u31)
	{
	if (apThis->u10 == apArg1->u10)
	{
	if (apThis->u14 == apArg1->u14)
	{
	unsigned char r0 = TESParameters_Compare(&apArg1->k18, &apThis->k18, apArg1);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	}
	}
	}
	}
	}
	return 1;
}
}   // namespace f4m_14072c0d0

// @f4 0x14072c130
// TESConditionItem::SetDefaultDataForFunction   tesconditionitem.cpp:225
namespace f4m_14072c140 {
enum ScriptFunction {
    FunctionBase = 0x1000,
    LastFunction = 0x1331,
    FUNCTION_GET_DISTANCE = 0x1001,
    FUNCTION_GET_STAGE = 0x103a,
    FUNCTION_GET_STAGE_DONE = 0x103b,
    FUNCTION_IS_RAINING = 0x103e,
    FUNCTION_GET_IS_CREATURE = 0x1040,
    FUNCTION_GET_IN_CELL = 0x1043,
    FUNCTION_GET_IS_CLASS = 0x1044,
    FUNCTION_GET_IS_RACE = 0x1045,
    FUNCTION_GET_IS_SEX = 0x1046,
    FUNCTION_GET_IN_FACTION = 0x1047,
    FUNCTION_GET_IS_ID = 0x1048,
    FUNCTION_GET_ALERT = 0x105b,
    FUNCTION_IS_TORCH_OUT = 0x1066,
    FUNCTION_IS_SHIELD_OUT = 0x1067,
    FUNCTION_IS_FACING_UP = 0x106a,
    FUNCTION_GET_KNOCKED_STATE = 0x106b,
    FUNCTION_IS_WAITING = 0x106f,
    FUNCTION_IS_IDLE_PLAYING = 0x1070,
    FUNCTION_GET_IS_USED_ITEM_TYPE = 0x10f7,
    FUNCTION_GET_SCENE_ACTIVE = 0x10f8,
    FUNCTION_IS_WEAPON_OUT = 0x1107,
    FUNCTION_GET_IN_WORLDSPACE = 0x1136,
    FUNCTION_IS_FURN_ENTRYTYPE = 0x11b7,
    FUNCTION_IS_SCENE_ACTION_COMPLETE = 0x1226,
    FUNCTION_IS_FURN_EXITTYPE = 0x127d,
};

struct FunctionData {
    unsigned short function;
    void* parameters[2];
};
struct ConditionItemData {
    union { void* global; float value; };
    unsigned runOnRef, dataID;
    FunctionData functionData;
    signed char flags;
    unsigned char object;

    bool UsesGlobal() const { return ((unsigned(flags) >> 2) & 1) != 0; }
    void SetComparison(unsigned mode, float number) {
        flags = static_cast<signed char>((flags & 31) | (mode << 5));
        if (!UsesGlobal()) value = number;
    }
};
class TESConditionItem {
public:
    TESConditionItem* next;
    ConditionItemData data;
    void SetFunction(int command);
};

// src: reasoned from the script command range and condition-item layout
void TESConditionItem::SetFunction(int command) {
    int index = command;
    if (command >= FunctionBase && command <= LastFunction)
        index = command - FunctionBase;
    else if (command >= 0 && command <= LastFunction - FunctionBase)
        command += FunctionBase;
    if (index < 0 || index > LastFunction - FunctionBase) return;
    memset(&data.functionData, 0, sizeof(data.functionData));
    data.functionData.function = static_cast<unsigned short>(index);
    switch (command) {
    case FUNCTION_GET_DISTANCE:
        data.SetComparison(4, 100.0f);
        break;
    case FUNCTION_GET_KNOCKED_STATE:
        data.SetComparison(1, 0.0f);
        break;
    case FUNCTION_GET_IS_USED_ITEM_TYPE:
        data.functionData.parameters[0] = reinterpret_cast<void*>(43);
        data.SetComparison(0, 1.0f);
        break;
    case FUNCTION_IS_FURN_ENTRYTYPE:
    case FUNCTION_IS_FURN_EXITTYPE:
        data.functionData.parameters[0] = reinterpret_cast<void*>(1);
        data.SetComparison(0, 1.0f);
        break;
    case FUNCTION_GET_STAGE:
    case FUNCTION_GET_STAGE_DONE:
    case FUNCTION_IS_RAINING:
    case FUNCTION_GET_IS_CREATURE:
    case FUNCTION_GET_IN_CELL:
    case FUNCTION_GET_IS_CLASS:
    case FUNCTION_GET_IS_RACE:
    case FUNCTION_GET_IS_SEX:
    case FUNCTION_GET_IN_FACTION:
    case FUNCTION_GET_IS_ID:
    case FUNCTION_GET_ALERT:
    case FUNCTION_IS_TORCH_OUT:
    case FUNCTION_IS_SHIELD_OUT:
    case FUNCTION_IS_FACING_UP:
    case FUNCTION_IS_WAITING:
    case FUNCTION_IS_IDLE_PLAYING:
    case FUNCTION_GET_SCENE_ACTIVE:
    case FUNCTION_IS_WEAPON_OUT:
    case FUNCTION_GET_IN_WORLDSPACE:
    case FUNCTION_IS_SCENE_ACTION_COMPLETE:
        data.SetComparison(0, 1.0f);
        break;
    }
}
}   // namespace f4m_14072c140

// @f4 0x14072c350
// TESConditionItem::SetHasAliasParams   tesconditionitem.cpp:331
namespace f4m_14072c360 {
struct Self
{
    char pad000[0x20];
    void* volatile m_p20;  // 0x20
    void* volatile m_p28;  // 0x28
    char m_b30;            // 0x30
};

void TESConditionItem_SetHasAliasParams(Self* self, unsigned char a2)
{
    int flags = self->m_b30;
    unsigned char bit = (unsigned char)(((unsigned int)flags >> 1) & 1);
    if (a2 == bit)
        return;

    if (a2)
    {
        flags |= 2;
        self->m_b30 = (char)flags;
        self->m_p20 = NULL;
        self->m_p28 = NULL;
        return;
    }

    flags &= ~2;
    self->m_b30 = (char)flags;
    self->m_p20 = NULL;
    self->m_p28 = NULL;
}
}   // namespace f4m_14072c360

// @f4 0x14072c3a0
// TESConditionItem::SetHasPackDataParams   tesconditionitem.cpp:347
namespace f4m_14072c3b0 {
// The owner.  src: reasoned name
struct Self
{
    char pad000[0x20];
    void* volatile m_p20;  // 0x20
    void* volatile m_p28;  // 0x28
    char m_b30;   // 0x30
};

// Sets or clears the third state bit and resets the two pointers.
// src: reasoned name
void TESConditionItem_SetHasPackDataParams(Self* self, unsigned char a2)
{
    int flags = self->m_b30;
    unsigned char bit = (unsigned char)(((unsigned int)flags >> 3) & 1);
    if (a2 == bit)
        return;

    if (a2)
    {
        flags |= 8;
        self->m_b30 = (char)flags;
        self->m_p20 = NULL;
        self->m_p28 = NULL;
        return;
    }

    flags &= ~8;
    self->m_b30 = (char)flags;
    self->m_p20 = NULL;
    self->m_p28 = NULL;
}
}   // namespace f4m_14072c3b0

// @f4 0x14072c3f0
// TESConditionItem::SetValueIsGlobal   tesconditionitem.cpp:363
namespace f4m_14072c400 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x20];
    uint8_t flags;
};

void TESConditionItem_SetValueIsGlobal(Object* object, uint8_t value)
{
    int8_t flags = object->flags;
    uint8_t bit = (static_cast<uint32_t>(flags) >> 2) & 1;
    if (value != bit)
    {
        if (value != 0)
        {
            flags |= 4;
        }
        else
        {
            flags &= ~4;
        }
        object->unknown008 = nullptr;
        object->flags = flags;
    }
}
}   // namespace f4m_14072c400

// @f4 0x14072c430
// TESConditionItem::GetComparisonValue   tesconditionitem.cpp:378
namespace f4m_14072c440 {
// src: PC_PDB_2019 0x14072c440
struct CONDITION_ITEM_DATA { float comparisonValue; uint8_t pad04[0x2C]; };
class TESConditionItem { public: TESConditionItem* pNext; CONDITION_ITEM_DATA Data; float GetComparisonValue() const; };

float TESConditionItem::GetComparisonValue() const {
    int f = *(signed char*)((char*)this + 0x30);
    unsigned int x = (unsigned int)f >> 2;
    if ((unsigned char)x & 1) {
        const float* value = *(const float**)&Data;
        if (value) return value[12];
        return 0.0f;
    }
    return Data.comparisonValue;
}
}   // namespace f4m_14072c440

// @f4 0x14072c460
// TESConditionItem::GetComparisonValueGlobal   tesconditionitem.cpp:395
namespace f4m_14072c470 {
uint64_t TESConditionItem_GetComparisonValueGlobal(uint64_t arg1)
{
    const int8_t value1 = *reinterpret_cast<const int8_t*>(arg1 + 0x30);
    if (!((static_cast<uint8_t>((static_cast<uint32_t>(static_cast<int32_t>(value1)) >> 2)) & 1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        return value2;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_14072c470

// @f4 0x14072c480
// TESConditionItem::SetComparisonValueFloat   tesconditionitem.cpp:407
namespace f4m_14072c490 {
// Reasoned: stores the value at 0x08 unless bit 2 of the signed flag byte at 0x30 is set.
struct FUN_14072c490_Object
{
    void TESConditionItem_SetComparisonValueFloat(float value);
    bool IsBit2() const { return (((uint32_t)flags >> 2) & 1) ? true : false; }

    uint64_t unk00;
    float    value; // 0x08
    uint8_t  unk0C[0x24];
    char     flags; // 0x30
};

void FUN_14072c490_Object::TESConditionItem_SetComparisonValueFloat(float v)
{
    if (!IsBit2())
        value = v;
}
}   // namespace f4m_14072c490

// @f4 0x14072c4a0
// TESConditionItem::SetComparisonValueGlobal   tesconditionitem.cpp:415
namespace f4m_14072c4b0 {
// Reasoned: stores the object at 0x08 only while bit 2 of the signed flag byte at 0x30 is set.
struct FUN_14072c4b0_Object
{
    void TESConditionItem_SetComparisonValueGlobal(void* value);
    bool IsBit2() const { return (((uint32_t)flags >> 2) & 1) ? true : false; }

    uint64_t unk00;
    void*    object; // 0x08
    uint8_t  unk10[0x20];
    char     flags;  // 0x30
};

void FUN_14072c4b0_Object::TESConditionItem_SetComparisonValueGlobal(void* value)
{
    if (IsBit2())
        object = value;
}
}   // namespace f4m_14072c4b0

// @f4 0x14072c4c0
// TESConditionItem::SetComparisonCondition   tesconditionitem.cpp:423
namespace f4m_14072c4d0 {
extern "C" void TESConditionItem_SetComparisonCondition(void* rcx, uint32_t edx)
{
    uint8_t* target = (uint8_t*)rcx + 0x30;

    uint32_t val = 0;
    uint32_t check = edx;
    if (check > 5)
    {
        check = val;
    }

    uint8_t mask = static_cast<uint8_t>(check & 0x1F);
    uint8_t shifted = static_cast<uint8_t>(mask << 5);

    *target = (*target & 0x1F) | shifted;
}
}   // namespace f4m_14072c4d0

// @f4 0x14072c4e0
// TESConditionItem::IsTrue   tesconditionitem.cpp:489
namespace f4m_14072c4f0 {
struct Localm78;

struct Localm78
{
	char pad00[0x70];
};

void ConditionCheckParams_ctor(void*, unsigned __int64, unsigned __int64, unsigned int);
void TESConditionItem_IsTrue(unsigned __int64, void*);

void TESConditionItem_IsTrue_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Localm78 kLocalm78;
	ConditionCheckParams_ctor(&kLocalm78, auiArg1, auiArg2, 0);
	TESConditionItem_IsTrue(auiArg0, &kLocalm78);
}
}   // namespace f4m_14072c4f0

// @f4 0x14072cdf0
// <lambda_2ec5af146c14088da1b810718838d352>::operator()   bgsbasealias.h:166
namespace f4m_14072ce00 {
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
int lambda_2ec5af14_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14072ce00

// @f4 0x14072ce20
// <lambda_2ec5af146c14088da1b810718838d352>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_14072ce30 {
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
int lambda_2ec5af14(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14072ce30

// @f4 0x14072ce60
// <lambda_c9095acc31ca8d0855eff47edbb4097c>::operator()   aiprocess.h:1380
namespace f4m_14072ce70 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_c9095acc_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_14072ce70

// @f4 0x14072ce90
// <lambda_c4c1d9344b7442589e13b971a162a09c>::operator()   aiprocess.h:1395
namespace f4m_14072cea0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_c4c1d934_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14072cea0

// @f4 0x14072cec0
// <lambda_1b9564d467f1b75a7639f778d81855d7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14072ced0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_1b9564d4_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072ced0

// @f4 0x14072cf40
// <lambda_65324b1f12a601281b36b98f2ca0c91d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14072cf50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_65324b1f_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072cf50

// @f4 0x14072d010
// <lambda_8b188edb403ddca377702790d43c9d5a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14072d020 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8b188edb_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14072d020

// @f4 0x14072d060
// <lambda_8b188edb403ddca377702790d43c9d5a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14072d070 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8b188edb(ManagedObject* const& object)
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
}   // namespace f4m_14072d070

// @f4 0x14072d0e0
// <lambda_52c904652fa4cfe78b2ea0c49dafe189>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14072d0f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_52c90465_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14072d0f0

// @f4 0x14072d100
// <lambda_52c904652fa4cfe78b2ea0c49dafe189>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14072d110 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_52c90465(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14072d110

// @f4 0x14072d170
// <lambda_7332c77c3f122f72951b788547bbbf80>::operator()   aiprocess.h:1441
namespace f4m_14072d180 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_7332c77c_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_14072d180

// @f4 0x14072d1b0
// <lambda_299c1fb619e1c2f46391c4ee20c1ee9e>::operator()   aiprocess.h:1453
namespace f4m_14072d1c0 {
void BSTArray_Add_2(void* apArg1);

int lambda_299c1fb6_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_14072d1c0

// @f4 0x14072d1f0
// <lambda_f445f7cfe3b5324e4f6f889cd03d0178>::operator()   aiprocess.h:1441
namespace f4m_14072d200 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_f445f7cf_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14072d200

// @f4 0x142a63820
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a63830 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a63830

// @f4 0x142a63850
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a63860 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a63860

// @f4 0x142a63860
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a63870 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a63870

// @f4 0x142a63870
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a63880 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a63880

// @f4 0x142a63880
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a63890 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a63890

// @f4 0x142a63890
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a638a0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a638a0

// @f4 0x142a638a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a638b0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a638b0

// @f4 0x142a638b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a638c0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a638c0

// @f4 0x142a638c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a638d0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a638d0

// @f4 0x142a638e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a638f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a638f0

// @f4 0x142a63900
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a63910 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a63910

// @f4 0x142a63910
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a63920 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a63920

// @f4 0x142a63930
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a63940 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a63940

// @f4 0x142a63950
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a63960 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a63960

// @f4 0x142a63970
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a63980 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a63980

// @f4 0x142a63990
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a639a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a639a0

// @f4 0x142a639b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a639c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05d84;
extern float DAT_145a05d88;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a05d84 = fBS2HkScaleSC_f;
    DAT_145a05d88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a639c0

// @f4 0x142a639e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a639f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05d74;
extern float DAT_145a05d78;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a05d74 = fHk2BSScaleSC;
    DAT_145a05d78 = fHk2BSScaleSC;
}
}   // namespace f4m_142a639f0

// @f4 0x142bbcfe0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbcff0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bbcff0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bbcff0

// @f4 0x142bbd040
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbd050 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbd050

// @f4 0x142bbd050
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbd060 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbd060

// @f4 0x142bbd060
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbd070 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbd070

// @f4 0x142bbd070
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbd080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbd080

// @f4 0x142bbd080
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbd090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbd090

// @f4 0x142bbd090
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbd0a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbd0a0
