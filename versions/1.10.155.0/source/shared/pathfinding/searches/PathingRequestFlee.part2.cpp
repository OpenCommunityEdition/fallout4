#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x140791ed0
// PathingRequestFlee::PathingRequestFlee   pathingrequestflee.cpp:26
namespace f4m_140791ee0 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned int uiValue;
};
extern void* DAT_142d00878[];
void PathingRequest_ctor(Object* apThis);

Object* PathingRequestFlee_ctor(Object* apThis)
{
	PathingRequest_ctor(apThis);
	apThis->pVtable = DAT_142d00878;
	apThis->uiValue = 0x43000000;
	return apThis;
}
}   // namespace f4m_140791ee0

// @f4 0x140791f10
// PathingRequestFlee::PathingRequestFlee   pathingrequestflee.cpp:34
namespace f4m_140791f20 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned int u140;
};

struct Source
{
	char pad00[0x140];
	unsigned int u140;
};

void PathingRequest_ctor_2(Object* apThis, Source* apOther);
extern void* DAT_142d00878[];

Object* PathingRequestFlee_ctor_2(Object* apThis, Source* apOther)
{
	PathingRequest_ctor_2(apThis, apOther);
	apThis->pVtable = DAT_142d00878;
	apThis->u140 = apOther->u140;
	return apThis;
}
}   // namespace f4m_140791f20

// @f4 0x140791f50
// PathingRequestFlee::operator=   pathingrequestflee.cpp:40
namespace f4m_140791f60 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFlee_op_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140791f60

// @f4 0x140791f80
// PathingRequestFlee::CopyTo   pathingrequestflee.cpp:50
namespace f4m_140791f90 {
// Copies the request's members to another request of the same kind: as any pathing request, then the value at +0x140.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (PathingRequest)
class PathingRequest
{
public:
    virtual ~PathingRequest();
    void BSPathingRequest_CopyTo(PathingRequest& destination) const;   // the pathing request's own CopyMembers
};

// src: RTTI (PathingRequestFlee); the value is named by its offset
class PathingRequestFlee : public PathingRequest
{
public:
    void PathingRequestFlee_CopyTo(PathingRequestFlee& destination) const;

    unsigned char unknown008[0x138];
    float unknown140;   // 140
};

void PathingRequestFlee::PathingRequestFlee_CopyTo(PathingRequestFlee& destination) const
{
    PathingRequest::BSPathingRequest_CopyTo(destination);
    destination.unknown140 = unknown140;
}
}   // namespace f4m_140791f90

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

// @f4 0x1407923b0
// PathingRequestFlee::`scalar deleting destructor'
namespace f4m_1407923c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestFlee_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PathingRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407923c0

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
