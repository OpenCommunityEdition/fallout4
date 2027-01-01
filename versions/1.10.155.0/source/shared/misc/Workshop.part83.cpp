#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"

// @f4 0x140242210
// PowerUtils::PowerGrid::GatherCurrentlyPowered   workshop.cpp:2539
namespace f4m_140242220 {
struct Form_140242220;

struct IdArray_140242220
{
	uint32_t* data;         // 0x00
	uint32_t capacity;
	uint32_t pad;
	uint32_t size;          // 0x10
	uint32_t* begin() { return size == 0 ? 0 : data; }
	uint32_t* end() { return size == 0 ? 0 : data + size; }
};

struct Owner_140242220
{
	char pad00[0x50];
	IdArray_140242220 ids;      // 0x50
	void PowerUtils_PowerGrid_GatherCurrentlyPowered(void* ctx);
};

Form_140242220* TESForm_GetFormByNumericID(uint32_t id);
void BSTBTreePolicy_SetAtImpl(void* ctx, Form_140242220** a, Form_140242220** b);

void Owner_140242220::PowerUtils_PowerGrid_GatherCurrentlyPowered(void* ctx)
{
	uint32_t* it = ids.begin();
	uint32_t* last = ids.end();
	for (; it != last; ++it)
	{
		Form_140242220* form = TESForm_GetFormByNumericID(*it);
		if (form)
			BSTBTreePolicy_SetAtImpl(ctx, &form, &form);
	}
}
}   // namespace f4m_140242220
