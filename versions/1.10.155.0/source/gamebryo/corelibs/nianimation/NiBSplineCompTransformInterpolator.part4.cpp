#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <cfloat>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141c38020
// NiBSplineCompTransformInterpolator::NiBSplineCompTransformInterpolator   nibsplinecomptransforminterpolator.cpp:30
namespace f4m_141c38030 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x58];
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
};

extern void* DAT_142e21318[];
void NiBSplineTransformInterpolator_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

Object* NiBSplineCompTransformInterpolator_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	NiBSplineTransformInterpolator_ctor(apThis, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	apThis->pVtable = DAT_142e21318;
	apThis->u60 = 0x7f7fffff7f7fffff;
	apThis->u68 = 0x7f7fffff7f7fffff;
	apThis->u70 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace f4m_141c38030

// @f4 0x142af1680
// `dynamic initializer for 'NiBSplineCompTransformInterpolator::ms_RTTI''   nibsplinecomptransforminterpolator.cpp:21
namespace f4m_142af1690 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineCompTransformInterpolator_ms_RTTI;
extern TypeInfo NiBSplineTransformInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineCompTransformInterpolator type by name.  src: STRING "NiBSplineCompTransformInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineCompTransformInterpolator_ms_RTTI, "NiBSplineCompTransformInterpolator", &NiBSplineTransformInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1690
