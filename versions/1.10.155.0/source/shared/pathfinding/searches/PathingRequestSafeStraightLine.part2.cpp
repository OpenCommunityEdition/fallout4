#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1407985e0
// PathingRequestSafeStraightLine::PathingRequestSafeStraightLine   pathingrequestsafestraightline.cpp:25
namespace f4m_1407985f0 {
struct Object
{
	void** pVtable;
	char pad08[0x180];
	unsigned __int64 uiValue;
};
extern void* DAT_142d01238[];
void PathingRequestClosePoint_ctor(Object* apThis);

Object* PathingRequestSafeStraightLine_ctor(Object* apThis)
{
	PathingRequestClosePoint_ctor(apThis);
	apThis->pVtable = DAT_142d01238;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_1407985f0

// @f4 0x140798620
// PathingRequestSafeStraightLine::PathingRequestSafeStraightLine   pathingrequestsafestraightline.cpp:33
namespace f4m_140798630 {
extern "C" void PathingRequestClosePoint_ctor_2(void* self);
extern "C" void* DAT_142d01238;

extern "C" void* PathingRequestSafeStraightLine_ctor_2(void* self, void* other)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* q = reinterpret_cast<uint8_t*>(other);
    PathingRequestClosePoint_ctor_2(self);
    *reinterpret_cast<void**>(p) = &DAT_142d01238;
    *reinterpret_cast<void**>(p + 0x188) = *reinterpret_cast<void**>(q + 0x188);
    return self;
}
}   // namespace f4m_140798630

// @f4 0x140798670
// PathingRequestSafeStraightLine::operator=   pathingrequestsafestraightline.cpp:40
namespace f4m_140798680 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestSafeStraightLine_op_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140798680

// @f4 0x1407986a0
// PathingRequestSafeStraightLine::CopyTo   pathingrequestsafestraightline.cpp:50
namespace f4m_1407986b0 {
// Copies the request's members to another request of the same kind: as any pathing request, then the value at +0x188.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (PathingRequest)
class PathingRequest
{
public:
    virtual ~PathingRequest();
    void BSPathingRequest_CopyTo(PathingRequest& destination) const;   // the pathing request's own CopyMembers
};

// src: RTTI (PathingRequestSafeStraightLine); the value is named by its offset
class PathingRequestSafeStraightLine : public PathingRequest
{
public:
    void PathingRequestSafeStraightLine_CopyTo(PathingRequestSafeStraightLine& destination) const;

    unsigned char unknown008[0x180];
    uint64_t unknown188;   // 188
};

void PathingRequestSafeStraightLine::PathingRequestSafeStraightLine_CopyTo(PathingRequestSafeStraightLine& destination) const
{
    PathingRequest::BSPathingRequest_CopyTo(destination);
    destination.unknown188 = unknown188;
}
}   // namespace f4m_1407986b0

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

// @f4 0x140798760
// PathingRequestSafeStraightLine::Write   pathingrequestsafestraightline.cpp:78
namespace f4m_140798770 {
void PathingRequest_Write();

void PathingRequestSafeStraightLine_Write(void)
{
    PathingRequest_Write();
    return;
}
}   // namespace f4m_140798770

// @f4 0x140798770
// PathingRequestSafeStraightLine::Read   pathingrequestsafestraightline.cpp:90
namespace f4m_140798780 {
void PathingRequest_Read();

void PathingRequestSafeStraightLine_Read(void)
{
    PathingRequest_Read();
    return;
}
}   // namespace f4m_140798780

// @f4 0x140798a70
// PathingRequestSafeStraightLine::`scalar deleting destructor'
namespace f4m_140798a80 {
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void PathingRequest_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_14078edd0_Ref {
    void* vtable;
    volatile long refCount;
};

extern "C" void* PathingRequestSafeStraightLine_scalar_deleting_destructor(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSPathingLocation_dtor(p + 0x148);

    FUN_14078edd0_Ref* ref = *reinterpret_cast<FUN_14078edd0_Ref**>(p + 0x140);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*ReleaseFn)(FUN_14078edd0_Ref*, int);
            ReleaseFn fn = *reinterpret_cast<ReleaseFn*>(ref->vtable);
            fn(ref, 1);
        }
    }

    PathingRequest_dtor(self);

    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_140798a80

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
