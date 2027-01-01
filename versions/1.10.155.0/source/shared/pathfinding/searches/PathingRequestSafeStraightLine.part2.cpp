#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1407986e0
// PathingRequestSafeStraightLine::GetType   pathingrequestsafestraightline.cpp:60
namespace f4m_1407986f0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestSafeStraightLine_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestSafeStraightLine", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1407986f0

// @f4 0x140798720
// PathingRequestSafeStraightLine::GetClassType   pathingrequestsafestraightline.cpp:67
namespace f4m_140798730 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestSafeStraightLine_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestSafeStraightLine", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140798730

// @f4 0x140798b00
// BSTDerivedCreator<PathingRequestSafeStraightLine,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140798b10 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x180];
	unsigned __int64 u188;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d01238[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingRequestClosePoint_ctor(Result1*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x190, 0, false));
	if (r1)
	{
	PathingRequestClosePoint_ctor(r1);
	r1->u188 = 0;
	r1->pVtable = DAT_142d01238;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140798b10

// @f4 0x142a66590
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestSafeStraightLine''   pathingrequestsafestraightline.cpp:19
namespace f4m_142a665a0 {
extern int icrc;
extern unsigned char DAT_145a07610[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestSafeStraightLine();

void init_autoRegisterPathingRequestSafeStraightLine()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestSafeStraightLine", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a07610, icrc);
    atexit_f(destroy_autoRegisterPathingRequestSafeStraightLine);
}
}   // namespace f4m_142a665a0

// @f4 0x142bbe5c0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestSafeStraightLine''
namespace f4m_142bbe5d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07610;

void destroy_autoRegisterPathingRequestSafeStraightLine()
{
    DAT_145a07610 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe5d0
