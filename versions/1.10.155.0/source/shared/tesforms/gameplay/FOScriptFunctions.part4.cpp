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
