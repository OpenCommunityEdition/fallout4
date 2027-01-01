#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>

// @f4 0x1425357f0
// MovementMessageWarpToLocation::GetType   movementmessagewarptolocation.cpp:56
namespace f4m_142535800 {
extern uint32_t icrc;
void BSCRC32_GenerateCRC(uint32_t* typeId, const char* name, uint32_t flags, uint32_t version);

uint32_t MovementMessageWarpToLocation_GetType()
{
    uint32_t typeId = icrc;
    if (typeId == 0) {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageWarpToLocation", 0, 0);
        typeId = icrc;
    }
    return typeId;
}
}   // namespace f4m_142535800

// @f4 0x142535830
// MovementMessageWarpToLocation::GetClassType   movementmessagewarptolocation.cpp:64
namespace f4m_142535840 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageWarpToLocation_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageWarpToLocation", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_142535840

// @f4 0x142535870
// MovementMessageWarpToLocation::Write   movementmessagewarptolocation.cpp:75
namespace f4m_142535880 {
uint64_t BSPathingLocation_Write(uint64_t);
class DispatchInterface142535880_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142535880_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142535880_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t MovementMessageWarpToLocation_Write(uint64_t arg1, uint64_t arg2)
{
    BSPathingLocation_Write((arg1 + 16));
    const float value3 = *reinterpret_cast<const float*>(arg1 + 0x40);
    reinterpret_cast<DispatchInterface142535880_24*>(arg2)->Invoke(value3);
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x44);
    reinterpret_cast<DispatchInterface142535880_32*>(arg2)->Invoke(value6);
    const float value9 = *reinterpret_cast<const float*>(arg1 + 0x48);
    return reinterpret_cast<DispatchInterface142535880_4a*>(arg2)->Invoke(value9);
}
}   // namespace f4m_142535880

// @f4 0x1425358d0
// MovementMessageWarpToLocation::Read   movementmessagewarptolocation.cpp:84
namespace f4m_1425358e0 {
uint64_t BSPathingLocation_Read(uint64_t);
class DispatchInterface1425358e0_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425358e0_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425358e0_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t MovementMessageWarpToLocation_Read(uint64_t arg1, uint64_t arg2)
{
    BSPathingLocation_Read((arg1 + 16));
    reinterpret_cast<DispatchInterface1425358e0_23*>(arg2)->Invoke(arg1 + 0x40);
    reinterpret_cast<DispatchInterface1425358e0_30*>(arg2)->Invoke(arg1 + 0x44);
    return reinterpret_cast<DispatchInterface1425358e0_47*>(arg2)->Invoke(arg1 + 0x48);
}
}   // namespace f4m_1425358e0

// @f4 0x142535ca0
// BSTDerivedCreator<MovementMessageWarpToLocation,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_142535cb0 {
struct MsgWarp {
    void* vtable;
    uint32_t a;
    uint8_t pad_c[4];
    uint8_t sub[0x30];
    float x;
    float y;
    float z;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_143032d58[];
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void BSPathingLocation_ctor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, size_t, int, bool);

void* BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MsgWarp* obj = (MsgWarp*)MemoryManager_Allocate(DAT_1438cc980, 0x50, 0, false);
    if (obj)
    {
        obj->a = 0;
        ((void**)obj)[0] = (void*)DAT_143032d58;
        BSPathingLocation_ctor(obj->sub);
        obj->x = NiPoint3_ZERO;
        obj->y = DAT_145c08da4;
        obj->z = DAT_145c08da8;
        return obj;
    }
    return obj;
}
}   // namespace f4m_142535cb0

// @f4 0x142b3c4a0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageWarpToLocation''   movementmessagewarptolocation.cpp:24
namespace f4m_142b3c4b0 {
extern int icrc;
extern unsigned char DAT_146594a70[];
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void AutoRegisterPathing_ctor(void*, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessageWarpToLocation();

void init_autoRegisterMovementMessageWarpToLocation()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageWarpToLocation", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_146594a70, icrc);
    atexit_f(destroy_autoRegisterMovementMessageWarpToLocation);
}
}   // namespace f4m_142b3c4b0

// @f4 0x142c03160
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageWarpToLocation''
namespace f4m_142c03170 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594a70;

void destroy_autoRegisterMovementMessageWarpToLocation()
{
    DAT_146594a70 = &DAT_142d484d8;
}
}   // namespace f4m_142c03170
