#include "f4_common.h"
#include <stdlib.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1404c61e0
// FOScriptFunctions::GetParamIsTESForm   foscriptfunctions.cpp:54
namespace f4m_1404c61f0 {
// Script function descriptor.  src: PC_PDB_2019 0x1404c61f0
struct FUNCTION_DATA {
	unsigned short iFunction;
	unsigned char unk02[6];
	// PDB: void*[16B] pParam at +8; this function reads the first dword.
	unsigned int pParam[4];
};

class FOScriptFunctions {
public:
	// True when parameter aiParam is a TESForm-typed slot.
	// src: PC_PDB_2019 0x1404c61f0
	static bool GetParamIsTESForm(FUNCTION_DATA const& arFuncData, unsigned int aiParam);
};

// Accepted parameter type values: 0-3, 9, 10.
bool FOScriptFunctions::GetParamIsTESForm(FUNCTION_DATA const& arFuncData, unsigned int aiParam)
{
	bool bIsForm = false;
	if (aiParam == 1) {
		switch (arFuncData.pParam[0]) {
		case 0:
		case 1:
		case 2:
		case 3:
		case 9:
		case 10:
			bIsForm = true;
			break;
		}
	}
	return bIsForm;
}
}   // namespace f4m_1404c61f0

// @f4 0x1404c6200
// FOScriptFunctions::GetVATSValueFunction   foscriptfunctions.cpp:79
namespace f4m_1404c6210 {
struct QueryOwner;
struct QueryArea;
struct QueryResult;

// Iterator over the cells a query touches.
struct CellIterator
{
    uint8_t iteratorData[0x70];
};

bool Script_ParseParameters(QueryOwner* owner, void* request, void* filter, QueryArea* area, void* first, void* second, void* third,
                   int* column, int* row);
void ConditionCheckParams_ctor(CellIterator* iterator, QueryArea* area);
bool FOScriptFunctions_GetVATSValueConditionFunction(CellIterator* iterator, int64_t column, int64_t row, QueryResult* result);

// Resolves the cell the request starts in, then runs the query from there; false if the start cannot be found.
bool FOScriptFunctions_GetVATSValueFunction(QueryOwner* owner, void* request, QueryArea* area, void* first, void* second, void* third, QueryResult* result,
                   void* filter)
{
    int column = 0;
    int row = 0;
    if (!Script_ParseParameters(owner, request, filter, area, first, second, third, &column, &row))
        return false;

    CellIterator iterator;
    ConditionCheckParams_ctor(&iterator, area);
    return FOScriptFunctions_GetVATSValueConditionFunction(&iterator, column, row, result);
}
}   // namespace f4m_1404c6210

// @f4 0x1404c6870
// <lambda_135283281c7d01d95142e432efbc7a89>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404c6880 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_13528328_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c6880

// @f4 0x1404c6970
// <lambda_b6a1f49a241c03374b2a84322c4538ff>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404c6980 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b6a1f49a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c6980

// @f4 0x1404c6a00
// <lambda_ea4cfa799bea0fccf99c40122137c374>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404c6a10 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_ea4cfa79_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404c6a10

// @f4 0x1404c6a20
// <lambda_ea4cfa799bea0fccf99c40122137c374>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404c6a30 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_ea4cfa79(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404c6a30

// @f4 0x1404c6b20
// <lambda_0c93692c769376be895c4447647eccd3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404c6b30 {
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

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_0c93692c_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404c6b30

// @f4 0x1429d0c70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d0c80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d0c80

// @f4 0x1429d0c80
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_1429d0c90 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_f(void (*)());
void BSAttachTechniques_destroy_AttachTechniqueM();

void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_1429d0c90

// @f4 0x1429d0ce0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d0cf0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d0cf0

// @f4 0x1429d0d00
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d0d10 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d0d10

// @f4 0x1429d0d20
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d0d30 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d0d30

// @f4 0x1429d0d40
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d0d50 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d0d50

// @f4 0x1429d0d60
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d0d70 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1459d9cd4;
extern "C" float DAT_1459d9cd8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1459d9cd4 = v;
    DAT_1459d9cd8 = v;
}
}   // namespace f4m_1429d0d70

// @f4 0x1429d0d90
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d0da0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1459d9cc4;
extern "C" float DAT_1459d9cc8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1459d9cc4 = v;
    DAT_1459d9cc8 = v;
}
}   // namespace f4m_1429d0da0

// @f4 0x142b6c190
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6c1a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b6c1a0

// @f4 0x142b6c1a0
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142b6c1b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436f06c8;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_1436f06c8); }
}   // namespace f4m_142b6c1b0
