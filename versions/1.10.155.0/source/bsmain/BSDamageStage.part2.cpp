#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x141cc0790
// BSDamageStage::CreateClone   bsdamagestage.cpp:32
namespace f4m_141cc07a0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e2fb08[];
void MemoryManager_UpdateInitState(void*, void*);
void BSRangeNode_ctor(Result1*);
void BSRangeNode_CopyMembers(unsigned __int64, Result1*, unsigned __int64);

Result1* BSDamageStage_CreateClone(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x150, 0x10, true));
	Result1* v0;
	if (r1)
	{
	BSRangeNode_ctor(r1);
	r1->pVtable = DAT_142e2fb08;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	BSRangeNode_CopyMembers(auiArg0, v0, auiArg1);
	return v0;
}
}   // namespace f4m_141cc07a0

// @f4 0x141cc0850
// BSDamageStage::RegisterStreamables   bsdamagestage.cpp:97
namespace f4m_141cc0860 {
unsigned char BSRangeNode_RegisterStreamables();

bool BSDamageStage_RegisterStreamables()
{
    unsigned char result = BSRangeNode_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141cc0860

// @f4 0x141cc0890
// BSDamageStage::CreateObject   bsdamagestage.cpp:132
namespace f4m_141cc08a0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e2fb08[];
void MemoryManager_UpdateInitState(void*, void*);
void BSRangeNode_ctor(Result1*);

Result1* BSDamageStage_CreateObject()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x150, 0x10, true));
	if (r1)
	{
	BSRangeNode_ctor(r1);
	r1->pVtable = DAT_142e2fb08;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cc08a0

// @f4 0x142af48b0
// `dynamic initializer for 'BSDamageStage::ms_RTTI''   bsdamagestage.cpp:22
namespace f4m_142af48c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDamageStage_ms_RTTI;
extern TypeInfo BSRangeNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDamageStage type by name.  src: STRING "BSDamageStage"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSDamageStage_ms_RTTI, "BSDamageStage", &BSRangeNode_ms_RTTI);
}
}   // namespace f4m_142af48c0
