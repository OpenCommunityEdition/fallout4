#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cfd1d0
// BSMultiBoundCapsule::RegisterStreamables   bsmultiboundcapsule.cpp:96
namespace f4m_141cfd1e0 {
unsigned char BSMultiBoundShape_RegisterStreamables();

bool BSMultiBoundCapsule_RegisterStreamables()
{
    unsigned char result = BSMultiBoundShape_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141cfd1e0

// @f4 0x141cfd2e0
// BSMultiBoundCapsule::CreateObject   bsmultiboundcapsule.cpp:143
namespace f4m_141cfd2f0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e34368[];
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundShape_ctor(Result1*);

Result1* BSMultiBoundCapsule_CreateObject()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	BSMultiBoundShape_ctor(r1);
	r1->pVtable = DAT_142e34368;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cfd2f0

// @f4 0x141cfd3f0
// CreateNS_BSMultiBoundCapsule::Create   bsmultiboundcapsule.cpp:146
namespace f4m_141cfd400 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e34368[];
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundShape_ctor(Result1*);

Result1* CreateNS_BSMultiBoundCapsule_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	BSMultiBoundShape_ctor(r1);
	r1->pVtable = DAT_142e34368;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cfd400

// @f4 0x142af5950
// `dynamic initializer for 'BSMultiBoundCapsule::ms_RTTI''   bsmultiboundcapsule.cpp:25
namespace f4m_142af5960 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundCapsule_ms_RTTI;
extern TypeInfo BSMultiBoundShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundCapsule type by name.  src: STRING "BSMultiBoundCapsule"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundCapsule_ms_RTTI, "BSMultiBoundCapsule", &BSMultiBoundShape_ms_RTTI);
}
}   // namespace f4m_142af5960
