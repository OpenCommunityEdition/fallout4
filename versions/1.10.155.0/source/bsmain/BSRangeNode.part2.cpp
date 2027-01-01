#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x141cbfe90
// BSRangeNode::RegisterStreamables   bsrangenode.cpp:127
namespace f4m_141cbfea0 {
unsigned char NiNode_RegisterStreamables();

bool BSRangeNode_RegisterStreamables()
{
    unsigned char result = NiNode_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141cbfea0

// @f4 0x141cbffd0
// BSRangeNode::CreateObject   bsrangenode.cpp:178
namespace f4m_141cbffe0 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x138];
	unsigned int u140;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e2f448[];
void MemoryManager_UpdateInitState(void*, void*);
void BSNiNode_ctor(Result1*);

Result1* BSRangeNode_CreateObject()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x150, 0x10, true));
	if (r1)
	{
	BSNiNode_ctor(r1);
	r1->u140 = 0xff000001;
	r1->pVtable = DAT_142e2f448;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cbffe0

// @f4 0x142af4850
// `dynamic initializer for 'BSRangeNode::ms_RTTI''   bsrangenode.cpp:23
namespace f4m_142af4860 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSRangeNode_ms_RTTI;
extern TypeInfo BSNiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSRangeNode type by name.  src: STRING "BSRangeNode"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSRangeNode_ms_RTTI, "BSRangeNode", &BSNiNode_ms_RTTI);
}
}   // namespace f4m_142af4860
