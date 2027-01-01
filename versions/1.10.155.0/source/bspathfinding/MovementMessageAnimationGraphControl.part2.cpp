#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <new>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x1424f5f70
// MovementMessageFreezeDirection::GetType   movementmessageanimationgraphcontrol.cpp:52
namespace f4m_1424f5f80 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageFreezeDirection_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageFreezeDirection", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1424f5f80

// @f4 0x1424f5fb0
// MovementMessageFreezeDirection::GetClassType   movementmessageanimationgraphcontrol.cpp:60
namespace f4m_1424f5fc0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageFreezeDirection_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageFreezeDirection", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1424f5fc0

// @f4 0x1424f5ff0
// MovementMessageFreezeDirection::Write   movementmessageanimationgraphcontrol.cpp:71
namespace f4m_1424f6000 {
struct Target_1424f6000
{
    virtual void v0();
    virtual void SetSpeed(float f);
    virtual void v2(); virtual void v3();
    virtual void SetValue(int v);
};

struct MovementMessageFreezeDirection_FUN_1424f6000
{
    char pad[0x10];
    int value;
    float speed;
    void MovementMessageFreezeDirection_Write(Target_1424f6000* t)
    {
        t->SetValue(value);
        t->SetSpeed(speed);
    }
};

void Use_1424f6000(MovementMessageFreezeDirection_FUN_1424f6000* m, Target_1424f6000* t) { m->MovementMessageFreezeDirection_Write(t); }
}   // namespace f4m_1424f6000

// @f4 0x1424f6030
// MovementMessageFreezeDirection::Read   movementmessageanimationgraphcontrol.cpp:80
namespace f4m_1424f6040 {
class DispatchInterface1424f6040_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424f6040_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t MovementMessageFreezeDirection_Read(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    reinterpret_cast<DispatchInterface1424f6040_23*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value381 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value381;
    if (!(value381 != 3)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    }
    const uint64_t callResult671 = reinterpret_cast<DispatchInterface1424f6040_43*>(arg2)->Invoke(arg1 + 0x14);
    return callResult671;
}
}   // namespace f4m_1424f6040

// @f4 0x1424f63e0
// BSTDerivedCreator<MovementMessageFreezeDirection,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_1424f63f0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    unsigned refCount;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};

class MovementMessageFreezeDirection : public MovementMessage {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    MovementMessageFreezeDirection() : direction(1), duration(0.0f) {}
    virtual ~MovementMessageFreezeDirection();
    int direction;
    float duration;
};

template <class Derived, class Base>
class BSTDerivedCreator {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x1424f63f0
MovementMessage* BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage>::Create() const
{
    return new MovementMessageFreezeDirection;
}
}   // namespace f4m_1424f63f0

// @f4 0x142b3a000
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageFreezeDirection''   movementmessageanimationgraphcontrol.cpp:23
namespace f4m_142b3a010 {
struct MovementMessageRegistration;

extern MovementMessageRegistration DAT_146594718;
extern uint32_t icrc;

void BSCRC32_GenerateCRC(uint32_t* type, const char* name, uint32_t seed, bool reserved);
void AutoRegisterPathing_ctor(MovementMessageRegistration* registration, uint32_t type);
int atexit_f(void (*cleanup)());
void destroy_autoRegisterMovementMessageFreezeDirection();

void init_autoRegisterMovementMessageFreezeDirection()
{
    uint32_t type = icrc;
    if (!type)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageFreezeDirection", 0, false);
        type = icrc;
    }
    AutoRegisterPathing_ctor(&DAT_146594718, type);
    atexit_f(destroy_autoRegisterMovementMessageFreezeDirection);
}
}   // namespace f4m_142b3a010

// @f4 0x142c02590
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageFreezeDirection''
namespace f4m_142c025a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594718;

void destroy_autoRegisterMovementMessageFreezeDirection_2()
{
    DAT_146594718 = &DAT_142d484d8;
}
}   // namespace f4m_142c025a0
