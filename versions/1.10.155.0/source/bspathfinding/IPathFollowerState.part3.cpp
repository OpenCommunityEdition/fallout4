#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142567800
// IPathFollowerState::IPathFollowerState   ipathfollowerstate.cpp:28
namespace f4m_142567810 {
struct DispatchObject142567810 { const void* dispatch; };
extern const char DAT_143036668[];

DispatchObject142567810* IPathFollowerState_ctor(DispatchObject142567810* self)
{
    self->dispatch = DAT_143036668;
    return self;
}
}   // namespace f4m_142567810

// @f4 0x142567820
// IPathFollowerState::~IPathFollowerState   ipathfollowerstate.cpp:33
namespace f4m_142567830 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143036668[];
}

void IPathFollowerState_dtor(void* self)
{
    *(void**)self = DAT_143036668;
}
}   // namespace f4m_142567830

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

// @f4 0x1425678d0
// ICheckEndReachedFunctor::ICheckEndReachedFunctor   ipathfollowerstate.cpp:69
namespace f4m_1425678e0 {
struct DispatchObject1425678e0 { const void* dispatch; };
extern const char DAT_143036690[];

DispatchObject1425678e0* ICheckEndReachedFunctor_ctor(DispatchObject1425678e0* self)
{
    self->dispatch = DAT_143036690;
    return self;
}
}   // namespace f4m_1425678e0

// @f4 0x1425678f0
// ICheckEndReachedFunctor::~ICheckEndReachedFunctor   ipathfollowerstate.cpp:75
namespace f4m_142567900 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143036690[];
}

void ICheckEndReachedFunctor_dtor(void* self)
{
    *(void**)self = DAT_143036690;
}
}   // namespace f4m_142567900

// @f4 0x142567910
// ICheckEndReachedFunctor::SaveGame   ipathfollowerstate.cpp:82
namespace f4m_142567920 {
struct CheckStoppedMovingFunctor;

// src: RTTI (slot 2 of CheckStoppedMovingFunctor's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ICheckEndReachedFunctor_SaveGame(CheckStoppedMovingFunctor* object)
{
}
}   // namespace f4m_142567920

// @f4 0x142567920
// ICheckEndReachedFunctor::LoadGame   ipathfollowerstate.cpp:88
namespace f4m_142567930 {
struct CheckStoppedMovingFunctor;

// src: RTTI (slot 3 of CheckStoppedMovingFunctor's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ICheckEndReachedFunctor_LoadGame(CheckStoppedMovingFunctor* object)
{
}
}   // namespace f4m_142567930

// @f4 0x142567930
// ICheckEndReachedFunctorMapper::~ICheckEndReachedFunctorMapper   ipathfollowerstate.cpp:96
namespace f4m_142567940 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143030760[];
}

void ICheckEndReachedFunctorMapper_dtor(void* self)
{
    *(void**)self = DAT_143030760;
}
}   // namespace f4m_142567940

// @f4 0x142567990
// ICheckEndReachedFunctor::`scalar deleting destructor'
namespace f4m_1425679a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ICheckEndReachedFunctor, vtable slot 0 is its scalar deleting destructor)
class ICheckEndReachedFunctor
{
public:
	virtual ~ICheckEndReachedFunctor() {}

	void* ICheckEndReachedFunctor_scalar_deleting_destructor(unsigned int flags);
};

void* ICheckEndReachedFunctor::ICheckEndReachedFunctor_scalar_deleting_destructor(unsigned int flags)
{
	this->ICheckEndReachedFunctor::~ICheckEndReachedFunctor();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425679a0

// @f4 0x1425679e0
// IPathFollowerState::`scalar deleting destructor'
namespace f4m_1425679f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathFollowerState, vtable slot 0 is its scalar deleting destructor)
class IPathFollowerState
{
public:
	virtual ~IPathFollowerState() {}

	void* IPathFollowerState_scalar_deleting_destructor(unsigned int flags);
};

void* IPathFollowerState::IPathFollowerState_scalar_deleting_destructor(unsigned int flags)
{
	this->IPathFollowerState::~IPathFollowerState();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425679f0

// @f4 0x142b40600
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b40610 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142b40610

// @f4 0x142b40620
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b40630 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b40630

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
