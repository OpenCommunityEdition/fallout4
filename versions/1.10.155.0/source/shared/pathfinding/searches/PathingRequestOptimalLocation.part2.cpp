#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x140797960
// PathingRequestOptimalLocation::PathingRequestOptimalLocation   pathingrequestoptimallocation.cpp:25
namespace f4m_140797970 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};
extern void* DAT_142d01068[];
void PathingRequest_ctor(Object* apThis);

Object* PathingRequestOptimalLocation_ctor(Object* apThis)
{
	PathingRequest_ctor(apThis);
	apThis->pVtable = DAT_142d01068;
	apThis->u140 = 0x43000000;
	apThis->u144 = 0x45000000;
	apThis->u148 = 0x43000000;
	apThis->u14c = 0x45000000;
	return apThis;
}
}   // namespace f4m_140797970

// @f4 0x1407979b0
// PathingRequestOptimalLocation::PathingRequestOptimalLocation   pathingrequestoptimallocation.cpp:36
namespace f4m_1407979c0 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};

struct Source
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};

void PathingRequest_ctor_2(Object* apThis, Source* apOther);
extern void* DAT_142d01068[];

Object* PathingRequestOptimalLocation_ctor_2(Object* apThis, Source* apOther)
{
	PathingRequest_ctor_2(apThis, apOther);
	apThis->pVtable = DAT_142d01068;
	apThis->u140 = apOther->u140;
	apThis->u144 = apOther->u144;
	apThis->u148 = apOther->u148;
	apThis->u14c = apOther->u14c;
	return apThis;
}
}   // namespace f4m_1407979c0

// @f4 0x140797a20
// PathingRequestOptimalLocation::operator=   pathingrequestoptimallocation.cpp:46
namespace f4m_140797a30 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestOptimalLocation_op_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140797a30

// @f4 0x140797a50
// PathingRequestOptimalLocation::CopyTo   pathingrequestoptimallocation.cpp:56
namespace f4m_140797a60 {
// The base of every pathing request (0x140 bytes; its fields are not known here).
struct PathingRequest
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	void* unkF8;
	void* unk100;
	void* unk108;
	void* unk110;
	void* unk118;
	void* unk120;
	void* unk128;
	void* unk130;
	void* unk138;

	void BSPathingRequest_CopyTo(PathingRequest* a_target);
};

// A request for the best location near a target.
struct PathingRequestOptimalLocation : PathingRequest
{
	uint32_t unk140;  // 140
	uint32_t unk144;  // 144
	uint32_t unk148;  // 148
	uint32_t unk14C;  // 14C

	void PathingRequestOptimalLocation_CopyTo(PathingRequestOptimalLocation* a_target);
};

// Copies the request into a_target (virtual slot 2): the base part through the base's copy, then this class's fields.
void PathingRequestOptimalLocation::PathingRequestOptimalLocation_CopyTo(PathingRequestOptimalLocation* a_target)
{
	PathingRequest::BSPathingRequest_CopyTo(a_target);
	a_target->unk140 = unk140;
	a_target->unk144 = unk144;
	a_target->unk148 = unk148;
	a_target->unk14C = unk14C;
}
}   // namespace f4m_140797a60

// @f4 0x140797ab0
// PathingRequestOptimalLocation::GetType   pathingrequestoptimallocation.cpp:69
namespace f4m_140797ac0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestOptimalLocation_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestOptimalLocation", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140797ac0

// @f4 0x140797af0
// PathingRequestOptimalLocation::GetClassType   pathingrequestoptimallocation.cpp:76
namespace f4m_140797b00 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestOptimalLocation_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestOptimalLocation", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140797b00

// @f4 0x140797b30
// PathingRequestOptimalLocation::Write   pathingrequestoptimallocation.cpp:87
namespace f4m_140797b40 {
uint64_t PathingRequest_Write();
class DispatchInterface140797b40_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140797b40_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140797b40_45 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140797b40_60 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t PathingRequestOptimalLocation_Write(uint64_t arg1, uint64_t arg2)
{
    PathingRequest_Write();
    const float value3 = *reinterpret_cast<const float*>(arg1 + 0x140);
    reinterpret_cast<DispatchInterface140797b40_23*>(arg2)->Invoke(value3);
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x144);
    reinterpret_cast<DispatchInterface140797b40_34*>(arg2)->Invoke(value6);
    const float value9 = *reinterpret_cast<const float*>(arg1 + 0x148);
    reinterpret_cast<DispatchInterface140797b40_45*>(arg2)->Invoke(value9);
    const float value12 = *reinterpret_cast<const float*>(arg1 + 0x14c);
    return reinterpret_cast<DispatchInterface140797b40_60*>(arg2)->Invoke(value12);
}
}   // namespace f4m_140797b40

// @f4 0x140797ba0
// PathingRequestOptimalLocation::Read   pathingrequestoptimallocation.cpp:102
namespace f4m_140797bb0 {
uint64_t PathingRequest_Read();
class DispatchInterface140797bb0_22 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140797bb0_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140797bb0_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140797bb0_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t PathingRequestOptimalLocation_Read(uint64_t arg1, uint64_t arg2)
{
    PathingRequest_Read();
    reinterpret_cast<DispatchInterface140797bb0_22*>(arg2)->Invoke(arg1 + 0x140);
    reinterpret_cast<DispatchInterface140797bb0_32*>(arg2)->Invoke(arg1 + 0x144);
    reinterpret_cast<DispatchInterface140797bb0_42*>(arg2)->Invoke(arg1 + 0x148);
    return reinterpret_cast<DispatchInterface140797bb0_5c*>(arg2)->Invoke(arg1 + 0x14c);
}
}   // namespace f4m_140797bb0

// @f4 0x140797ef0
// PathingRequestOptimalLocation::`scalar deleting destructor'
namespace f4m_140797f00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestOptimalLocation_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_140797f00

// @f4 0x140797f50
// BSTDerivedCreator<PathingRequestOptimalLocation,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140797f60 {
extern uint8_t DAT_142d01068[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void PathingRequest_ctor(uint64_t);

uint64_t * BSTDerivedCreator_Create(void)

{
  uint64_t *destination1;
  
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(0x150),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    PathingRequest_ctor((uint64_t)(destination1));
    *(uint32_t *)(destination1 + 0x28) = 0x43000000;
    *destination1 = (uint64_t)DAT_142d01068;
    *(uint32_t *)((int64_t)destination1 + 0x144) = 0x45000000;
    *(uint32_t *)(destination1 + 0x29) = 0x43000000;
    *(uint32_t *)((int64_t)destination1 + 0x14c) = 0x45000000;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_140797f60

// @f4 0x142a664f0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestOptimalLocation''   pathingrequestoptimallocation.cpp:19
namespace f4m_142a66500 {
extern int icrc;
extern unsigned char DAT_145a075f0[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestOptimalLocation();

void init_autoRegisterPathingRequestOptimalLocation()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestOptimalLocation", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a075f0, icrc);
    atexit_f(destroy_autoRegisterPathingRequestOptimalLocation);
}
}   // namespace f4m_142a66500

// @f4 0x142bbe5a0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestOptimalLocation''
namespace f4m_142bbe5b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a075f0;

void destroy_autoRegisterPathingRequestOptimalLocation()
{
    DAT_145a075f0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe5b0
