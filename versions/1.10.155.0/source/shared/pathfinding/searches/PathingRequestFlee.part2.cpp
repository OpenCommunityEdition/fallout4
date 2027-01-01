#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x140791fc0
// PathingRequestFlee::GetType   pathingrequestflee.cpp:60
namespace f4m_140791fd0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFlee_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlee", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140791fd0

// @f4 0x140792000
// PathingRequestFlee::GetClassType   pathingrequestflee.cpp:67
namespace f4m_140792010 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFlee_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlee", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140792010

// @f4 0x140792040
// PathingRequestFlee::Write   pathingrequestflee.cpp:78
namespace f4m_140792050 {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
};

struct Object
{
	char pad00[0x140];
	float f140;
};

void PathingRequest_Write();

void PathingRequestFlee_Write(Object* apThis, Arg1* apArg1)
{
	PathingRequest_Write();
	apArg1->V1(apThis->f140);
}
}   // namespace f4m_140792050

// @f4 0x140792080
// PathingRequestFlee::Read   pathingrequestflee.cpp:90
namespace f4m_140792090 {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1(void*);
};

struct Member140_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
};

void PathingRequest_Read();

void PathingRequestFlee_Read(Object* apThis, Arg1* apArg1)
{
	PathingRequest_Read();
	apArg1->V1(&apThis->k140);
}
}   // namespace f4m_140792090

// @f4 0x140792410
// BSTDerivedCreator<PathingRequestFlee,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140792420 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x138];
	unsigned int u140;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d00878[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingRequest_ctor(Result1*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x148, 0, false));
	if (r1)
	{
	PathingRequest_ctor(r1);
	r1->u140 = 0x43000000;
	r1->pVtable = DAT_142d00878;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140792420

// @f4 0x142a660d0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestFlee''   pathingrequestflee.cpp:19
namespace f4m_142a660e0 {
extern int icrc;
extern unsigned char DAT_145a07548[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestFlee();

void init_autoRegisterPathingRequestFlee()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlee", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a07548, icrc);
    atexit_f(destroy_autoRegisterPathingRequestFlee);
}
}   // namespace f4m_142a660e0

// @f4 0x142bbe390
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestFlee''
namespace f4m_142bbe3a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07548;

void destroy_autoRegisterPathingRequestFlee()
{
    DAT_145a07548 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe3a0
