#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include <type_traits>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140795b80
// PathingRequestFlyOrbit::GetType   pathingrequestflyorbit.cpp:65
namespace f4m_140795b90 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFlyOrbit_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyOrbit", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140795b90

// @f4 0x140795bc0
// PathingRequestFlyOrbit::GetClassType   pathingrequestflyorbit.cpp:71
namespace f4m_140795bd0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFlyOrbit_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyOrbit", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140795bd0

// @f4 0x140795c00
// PathingRequestFlyOrbit::Write   pathingrequestflyorbit.cpp:81
namespace f4m_140795c10 {
// The stream a pathing request writes itself to.
class BSPathingStreamWrite {
public:
    virtual ~BSPathingStreamWrite();
    virtual void WriteFloat(float value);
    virtual void WriteSlot2();
    virtual void WriteSlot3();
    virtual void WriteUInt32(uint32_t value);
};

void PathingRequestFly_Write(void* request, BSPathingStreamWrite* stream);

class PathingRequestFlyOrbit {
public:
    void SaveToStream(BSPathingStreamWrite* stream);

    uint8_t unknown000[0x160];
    float orbitRadius;
    uint32_t orbitDirection;
};

// src: RTTI (PathingRequestFlyOrbit, virtual function slot 3); reasoned name
void PathingRequestFlyOrbit::SaveToStream(BSPathingStreamWrite* stream)
{
    PathingRequestFly_Write(this, stream);
    stream->WriteFloat(orbitRadius);
    stream->WriteUInt32(orbitDirection);
}
}   // namespace f4m_140795c10

// @f4 0x140795c50
// PathingRequestFlyOrbit::Read   pathingrequestflyorbit.cpp:94
namespace f4m_140795c60 {
uint64_t PathingRequestFly_Read();
class DispatchInterface140795c60_22 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140795c60_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint32_t PathingRequestFlyOrbit_Read(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    PathingRequestFly_Read();
    reinterpret_cast<DispatchInterface140795c60_22*>(arg2)->Invoke(arg1 + 0x160);
    outputValue1 = 0;
    reinterpret_cast<DispatchInterface140795c60_38*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value7 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x164) = value7;
    return value7;
}
}   // namespace f4m_140795c60

// @f4 0x140796000
// BSTDerivedCreator<PathingRequestFlyOrbit,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140796010 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x158];
	unsigned __int64 u160;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d00cd8[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingRequestFly_ctor(Result1*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x168, 0, false));
	if (r1)
	{
	PathingRequestFly_ctor(r1);
	r1->u160 = 0;
	r1->pVtable = DAT_142d00cd8;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140796010

// @f4 0x142a663b0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestFlyOrbit''   pathingrequestflyorbit.cpp:18
namespace f4m_142a663c0 {
extern int icrc;
extern unsigned char DAT_145a075b0[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestFlyOrbit();

void init_autoRegisterPathingRequestFlyOrbit()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyOrbit", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a075b0, icrc);
    atexit_f(destroy_autoRegisterPathingRequestFlyOrbit);
}
}   // namespace f4m_142a663c0

// @f4 0x142bbe560
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestFlyOrbit''
namespace f4m_142bbe570 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a075b0;

void destroy_autoRegisterPathingRequestFlyOrbit()
{
    DAT_145a075b0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe570
