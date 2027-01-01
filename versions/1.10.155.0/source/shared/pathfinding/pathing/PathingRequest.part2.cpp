#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>
#include <cstdint>

// @f4 0x14077b5f0
// PathingRequest::GetType   pathingrequest.cpp:47
namespace f4m_14077b600 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequest_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequest", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_14077b600

// @f4 0x14077b630
// PathingRequest::GetClassType   pathingrequest.cpp:54
namespace f4m_14077b640 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequest_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequest", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_14077b640

// @f4 0x14077b9e0
// BSTDerivedCreator<PathingRequest,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_14077b9f0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cffe88[];
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingRequest_ctor(Result1*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x140, 0, false));
	if (r1)
	{
	BSPathingRequest_ctor(r1);
	r1->pVtable = DAT_142cffe88;
	return r1;
	}
	return r1;
}
}   // namespace f4m_14077b9f0

// @f4 0x142a65a70
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequest''   pathingrequest.cpp:21
namespace f4m_142a65a80 {
struct PathingTypeRegistration;

extern uint32_t icrc;
extern PathingTypeRegistration DAT_145a07440;
void BSCRC32_GenerateCRC(uint32_t* hash, const char* name, uint32_t length, uint32_t seed);
void AutoRegisterSmartPtrDerivedPathingType_ctor(PathingTypeRegistration* registration, uint32_t typeHash);
void destroy_autoRegisterPathingRequest();
int atexit_f(void (*cleanup)());

void init_autoRegisterPathingRequest()
{
    if (icrc == 0)
        BSCRC32_GenerateCRC(&icrc, "PathingRequest", 0, 0);

    AutoRegisterSmartPtrDerivedPathingType_ctor(&DAT_145a07440, icrc);
    atexit_f(destroy_autoRegisterPathingRequest);
}
}   // namespace f4m_142a65a80

// @f4 0x142bbe220
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequest''
namespace f4m_142bbe230 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07440;

void destroy_autoRegisterPathingRequest()
{
    DAT_145a07440 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe230
