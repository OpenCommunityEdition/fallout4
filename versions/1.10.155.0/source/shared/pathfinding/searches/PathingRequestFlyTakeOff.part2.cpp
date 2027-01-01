#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140796090
// PathingRequestFlyTakeOff::PathingRequestFlyTakeOff   pathingrequestflytakeoff.cpp:23
namespace f4m_1407960a0 {
extern char DAT_142d00db8;

struct VtableObject {
    void* vtable;
};

void PathingRequestFly_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PathingRequestFlyTakeOff_ctor(VtableObject* object)
{
    PathingRequestFly_ctor(object);
    object->vtable = &DAT_142d00db8;
    return object;
}
}   // namespace f4m_1407960a0

// @f4 0x1407960c0
// PathingRequestFlyTakeOff::PathingRequestFlyTakeOff   pathingrequestflytakeoff.cpp:29
namespace f4m_1407960d0 {
extern char DAT_142d00db8;

struct VtableObject {
    void* vtable;
};

void PathingRequestFly_ctor_2(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PathingRequestFlyTakeOff_ctor_2(VtableObject* object)
{
    PathingRequestFly_ctor_2(object);
    object->vtable = &DAT_142d00db8;
    return object;
}
}   // namespace f4m_1407960d0

// @f4 0x1407960f0
// PathingRequestFlyTakeOff::operator=   pathingrequestflytakeoff.cpp:34
namespace f4m_140796100 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFlyTakeOff_op_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140796100

// @f4 0x140796120
// PathingRequestFlyTakeOff::CopyTo   pathingrequestflytakeoff.cpp:42
namespace f4m_140796130 {
void PathingRequestFly_CopyTo();

void PathingRequestFlyTakeOff_CopyTo(void)
{
    PathingRequestFly_CopyTo();
    return;
}
}   // namespace f4m_140796130

// @f4 0x140796130
// PathingRequestFlyTakeOff::GetType   pathingrequestflytakeoff.cpp:49
namespace f4m_140796140 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFlyTakeOff_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyTakeOff", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140796140

// @f4 0x140796170
// PathingRequestFlyTakeOff::GetClassType   pathingrequestflytakeoff.cpp:55
namespace f4m_140796180 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFlyTakeOff_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyTakeOff", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140796180

// @f4 0x1407961b0
// PathingRequestFlyTakeOff::Write   pathingrequestflytakeoff.cpp:65
namespace f4m_1407961c0 {
void PathingRequestFly_Write();

void PathingRequestFlyTakeOff_Write(void)
{
    PathingRequestFly_Write();
    return;
}
}   // namespace f4m_1407961c0

// @f4 0x1407961c0
// PathingRequestFlyTakeOff::Read   pathingrequestflytakeoff.cpp:72
namespace f4m_1407961d0 {
void PathingRequestFly_Read();

void PathingRequestFlyTakeOff_Read(void)
{
    PathingRequestFly_Read();
    return;
}
}   // namespace f4m_1407961d0

// @f4 0x1407964d0
// PathingRequestFlyTakeOff::`scalar deleting destructor'
namespace f4m_1407964e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestFlyTakeOff_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1407964e0

// @f4 0x140796530
// BSTDerivedCreator<PathingRequestFlyTakeOff,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140796540 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d00db8[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingRequestFly_ctor(Result1*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x160, 0, false));
	if (r1)
	{
	PathingRequestFly_ctor(r1);
	r1->pVtable = DAT_142d00db8;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140796540

// @f4 0x142a66400
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestFlyTakeOff''   pathingrequestflytakeoff.cpp:18
namespace f4m_142a66410 {
extern int icrc;
extern unsigned char DAT_145a075c0[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestFlyTakeOff();

void init_autoRegisterPathingRequestFlyTakeOff()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyTakeOff", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a075c0, icrc);
    atexit_f(destroy_autoRegisterPathingRequestFlyTakeOff);
}
}   // namespace f4m_142a66410

// @f4 0x142bbe570
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestFlyTakeOff''
namespace f4m_142bbe580 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a075c0;

void destroy_autoRegisterPathingRequestFlyTakeOff()
{
    DAT_145a075c0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe580
