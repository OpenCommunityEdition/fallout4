#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142567840
// PathFollowerStateUpdateData::PathFollowerStateUpdateData   ipathfollowerstate.cpp:58
namespace f4m_142567850 {
struct Arg1;
struct Type1_0;
struct Object;
struct Arg2;
struct Type4_0;
class Arg3;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x8];
	volatile long u8;
};

struct Member10_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Type1_0* p20;
	Type4_0* p28;
	Arg3* p30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	float f48;
	float f4c;
	float f50;
};

struct Arg2
{
	Type4_0* p0;
};

struct Type4_0
{
	volatile long u0;
};

class Arg3
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3(Object*);
	virtual void V4(void*);
};



Object* PathFollowerStateUpdateData_ctor(Object* apThis, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, float afArg6, float afArg7, float afArg8)
{
	apThis->p20 = apArg1->p0;
	Type1_0* v0 = (Type1_0*)apArg1->p0;
	if (v0)
	{
	_InterlockedIncrement(&v0->u8);
	}
	apThis->p28 = apArg2->p0;
	Type4_0* v1 = (Type4_0*)apArg2->p0;
	if (v1)
	{
	_InterlockedIncrement(&v1->u0);
	}
	apThis->u38 = auiArg4;
	apThis->p30 = apArg3;
	apThis->f48 = afArg6;
	apThis->f4c = afArg7;
	apThis->u40 = auiArg5;
	apThis->f50 = afArg8;
	apArg3->V3(apThis);
	apThis->p30->V4(&apThis->k10);
	return apThis;
}
}   // namespace f4m_142567850

// @f4 0x142b40640
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b40650 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b40650

// @f4 0x142b40660
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b40670 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b40670

// @f4 0x142b40680
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b40690 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b40690
