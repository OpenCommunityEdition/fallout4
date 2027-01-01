#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"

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
