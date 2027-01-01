#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>
#include <cstdint>

// @f4 0x14077b560
// PathingRequest::PathingRequest   pathingrequest.cpp:27
namespace f4m_14077b570 {
extern char DAT_142cffe88;

struct VtableObject {
    void* vtable;
};

void BSPathingRequest_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PathingRequest_ctor(VtableObject* object)
{
    BSPathingRequest_ctor(object);
    object->vtable = &DAT_142cffe88;
    return object;
}
}   // namespace f4m_14077b570

// @f4 0x14077b590
// PathingRequest::~PathingRequest   pathingrequest.cpp:33
namespace f4m_14077b5a0 {
struct DispatchObject14077b5a0 { const void* dispatch; };
extern const char DAT_142cffe88[];
void BSPathingRequest_dtor(DispatchObject14077b5a0* self);

void PathingRequest_dtor(DispatchObject14077b5a0* self)
{
    self->dispatch = DAT_142cffe88;
    BSPathingRequest_dtor(self);
}
}   // namespace f4m_14077b5a0

// @f4 0x14077b5b0
// PathingRequest::PathingRequest   pathingrequest.cpp:39
namespace f4m_14077b5c0 {
extern "C" void BSPathingRequest_ctor(void* self);
extern "C" void BSPathingRequest_CopyTo(void* self, void* arg);
extern "C" void* DAT_142cffe88;

extern "C" void* PathingRequest_ctor_2(void* self, void* arg)
{
    BSPathingRequest_ctor(self);
    *(void**)self = &DAT_142cffe88;
    BSPathingRequest_CopyTo(arg, self);
    return self;
}
}   // namespace f4m_14077b5c0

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

// @f4 0x14077b670
// PathingRequest::Write   pathingrequest.cpp:65
namespace f4m_14077b680 {
void BSPathingRequest_Write();

void PathingRequest_Write(void)
{
    BSPathingRequest_Write();
    return;
}
}   // namespace f4m_14077b680

// @f4 0x14077b680
// PathingRequest::Read   pathingrequest.cpp:73
namespace f4m_14077b690 {
void BSPathingRequest_Read();

void PathingRequest_Read(void)
{
    BSPathingRequest_Read();
    return;
}
}   // namespace f4m_14077b690

// @f4 0x14077b980
// PathingRequest::`scalar deleting destructor'
namespace f4m_14077b990 {
struct PathingRequest
{
    const void* const* vtable;
};

struct MemoryManager;
extern const void* const DAT_142cffe88[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSPathingRequest_dtor(PathingRequest* request);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

PathingRequest* PathingRequest_scalar_deleting_destructor(PathingRequest* request, uint32_t deletionFlags)
{
    request->vtable = DAT_142cffe88;
    BSPathingRequest_dtor(request);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, request, false);
    }
    return request;
}
}   // namespace f4m_14077b990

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
