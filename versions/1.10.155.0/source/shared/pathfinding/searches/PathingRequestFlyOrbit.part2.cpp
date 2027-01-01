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

// @f4 0x140795a50
// PathingRequestFlyOrbit::PathingRequestFlyOrbit   pathingrequestflyorbit.cpp:25
namespace f4m_140795a60 {
// src: PC_PDB_2019 0x140795a60

class PathingRequestFly {
public:
    PathingRequestFly();
    virtual ~PathingRequestFly();

    char m_pad[0x158];
};

class PathingRequestFlyOrbit : public PathingRequestFly {
public:
    enum DIRECTION : int {
        kDirection_Default = 0,
    };

    PathingRequestFlyOrbit();

    float fRadius;
    DIRECTION eDirection;
};

PathingRequestFlyOrbit::PathingRequestFlyOrbit()
    : PathingRequestFly()
    , fRadius(0.0f)
    , eDirection(kDirection_Default) {}
}   // namespace f4m_140795a60

// @f4 0x140795a80
// PathingRequestFlyOrbit::PathingRequestFlyOrbit   pathingrequestflyorbit.cpp:34
namespace f4m_140795a90 {
struct PathingRequestFly
{
    const void* dispatch;
    std::aligned_storage<0x158, 8>::type flightState;
};

struct PathingRequestFlyOrbit : PathingRequestFly
{
    float radius;
    uint32_t orbitDirection;

    PathingRequestFlyOrbit* PathingRequestFlyOrbit_ctor(float orbitRadius, uint32_t direction);
};

extern const void* const DAT_142d00cd8[];
void PathingRequestFly_ctor(PathingRequestFly* request);

PathingRequestFlyOrbit* PathingRequestFlyOrbit::PathingRequestFlyOrbit_ctor(float orbitRadius, uint32_t direction)
{
    PathingRequestFly_ctor(this);
    dispatch = DAT_142d00cd8;
    radius = orbitRadius;
    orbitDirection = direction;
    return this;
}
}   // namespace f4m_140795a90

// @f4 0x140795ad0
// PathingRequestFlyOrbit::PathingRequestFlyOrbit   pathingrequestflyorbit.cpp:42
namespace f4m_140795ae0 {
// PathingRequestFlyOrbit_ctor_2: PathingRequestFlyOrbit copy constructor: copies the base request, then the
// orbit parameters.

class PathingRequestFlyOrbit
{
public:
    virtual ~PathingRequestFlyOrbit() {}

    PathingRequestFlyOrbit* PathingRequestFlyOrbit_ctor_2(const PathingRequestFlyOrbit& a_other);
    void PathingRequestFly_ctor_2(const PathingRequestFlyOrbit& a_other);

    unsigned char pad008[0x158];
    unsigned int orbitA;
    unsigned int orbitB;
};

PathingRequestFlyOrbit* PathingRequestFlyOrbit::PathingRequestFlyOrbit_ctor_2(const PathingRequestFlyOrbit& a_other)
{
    PathingRequestFly_ctor_2(a_other);
    this->PathingRequestFlyOrbit::~PathingRequestFlyOrbit();
    orbitA = a_other.orbitA;
    orbitB = a_other.orbitB;
    return this;
}
}   // namespace f4m_140795ae0

// @f4 0x140795b20
// PathingRequestFlyOrbit::operator=   pathingrequestflyorbit.cpp:47
namespace f4m_140795b30 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFlyOrbit_op_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140795b30

// @f4 0x140795b50
// PathingRequestFlyOrbit::CopyTo   pathingrequestflyorbit.cpp:56
namespace f4m_140795b60 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x160];
	unsigned int u160;
	unsigned int u164;
};

struct Arg1
{
	char pad00[0x160];
	unsigned int u160;
	unsigned int u164;
};

void PathingRequestFly_CopyTo();

void PathingRequestFlyOrbit_CopyTo(Object* apThis, Arg1* apArg1)
{
	apArg1->u160 = apThis->u160;
	apArg1->u164 = apThis->u164;
	PathingRequestFly_CopyTo();
}
}   // namespace f4m_140795b60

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

// @f4 0x140795fa0
// PathingRequestFlyOrbit::`scalar deleting destructor'
namespace f4m_140795fb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestFlyOrbit_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_140795fb0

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
