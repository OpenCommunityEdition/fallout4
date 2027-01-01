#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <stdint.h>

// @f4 0x141c371b0
// NiBSplineCompFloatInterpolator::CopyMembers   nibsplinecompfloatinterpolator.cpp:130
namespace f4m_141c371c0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
};

void NiBSplineFloatInterpolator_CopyMembers();

void NiBSplineCompFloatInterpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBSplineFloatInterpolator_CopyMembers();
	apArg1->u38 = apThis->u38;
	unsigned int v0 = apThis->u3c;
	apArg1->u3c = v0;
}
}   // namespace f4m_141c371c0

// @f4 0x141c373e0
// NiBSplineCompFloatInterpolator::NiBSplineCompFloatInterpolator   nibsplinecompfloatinterpolator.cpp:28
namespace f4m_141c373f0 {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
};
void NiBSplineFloatInterpolator_ctor(Object* apThis);
extern void* DAT_142e20e88[];

Object* NiBSplineCompFloatInterpolator_ctor(Object* apThis)
{
	NiBSplineFloatInterpolator_ctor(apThis);
	apThis->pVtable = DAT_142e20e88;
	apThis->u38 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace f4m_141c373f0

// @f4 0x141c37420
// NiBSplineCompFloatInterpolator::NiBSplineCompFloatInterpolator   nibsplinecompfloatinterpolator.cpp:37
namespace f4m_141c37430 {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
};
void NiBSplineFloatInterpolator_ctor_2(Object* apThis);
extern void* DAT_142e20e88[];

Object* NiBSplineCompFloatInterpolator_ctor_2(Object* apThis)
{
	NiBSplineFloatInterpolator_ctor_2(apThis);
	apThis->pVtable = DAT_142e20e88;
	apThis->u38 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace f4m_141c37430

// @f4 0x141c375d0
// NiBSplineCompFloatInterpolator::`scalar deleting destructor'
namespace f4m_141c375e0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct Object141c375e0;

void NiBSplineInterpolator_dtor(Object141c375e0* object);

// Deleting destructor: destroys the object and frees it when asked to.
Object141c375e0* NiBSplineCompFloatInterpolator_scalar_deleting_destructor(Object141c375e0* object, uint32_t flags)
{
    NiBSplineInterpolator_dtor(object);
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), object, false);
    return object;
}
}   // namespace f4m_141c375e0

// @f4 0x142af1640
// `dynamic initializer for 'NiBSplineCompFloatInterpolator::ms_RTTI''   nibsplinecompfloatinterpolator.cpp:21
namespace f4m_142af1650 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineCompFloatInterpolator_ms_RTTI;
extern TypeInfo NiBSplineFloatInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineCompFloatInterpolator type by name.  src: STRING "NiBSplineCompFloatInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineCompFloatInterpolator_ms_RTTI, "NiBSplineCompFloatInterpolator", &NiBSplineFloatInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1650
