#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include <type_traits>

// @f4 0x142538ab0
// MovementMessageJump::GetType   movementmessagejump.cpp:62
namespace f4m_142538ac0 {
extern uint32_t icrc;
extern uint32_t DAT_146594af4;

uint32_t BSCRC32_GenerateCRC(uint32_t* id, const char* name, uint32_t flags, void* context);

uint32_t MovementMessageJump_GetType()
{
    uint32_t initializationFlags = DAT_146594af4;
    if ((initializationFlags & 1) == 0)
    {
        DAT_146594af4 = initializationFlags | 1;
        icrc = BSCRC32_GenerateCRC(&icrc, "MovementMessageJump", 0, 0);
        return icrc;
    }
    return icrc;
}
}   // namespace f4m_142538ac0

// @f4 0x142538b00
// MovementMessageJump::GetClassType   movementmessagejump.cpp:70
namespace f4m_142538b10 {
extern uint32_t icrc;
extern uint32_t DAT_146594af4;

uint32_t BSCRC32_GenerateCRC(void*, const char*, int, int);

uint32_t MovementMessageJump_GetClassType()
{
    if ((DAT_146594af4 & 1) == 0) {
        DAT_146594af4 |= 1;
        icrc = BSCRC32_GenerateCRC(&icrc, "MovementMessageJump", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_142538b10

// @f4 0x142538b50
// MovementMessageJump::Write   movementmessagejump.cpp:79
namespace f4m_142538b60 {
// Virtual interface so Slot1 sits at vtable+8 and Slot10 at +0x50 (Q5 flagged).
class V142538b60 {
public:
    virtual void Slot0();
    virtual void Slot1(float);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10(uint32_t);
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls142538b60 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float f18;
    uint8_t f1c;

    void MovementMessageJump_Write(V142538b60* p2);
};

void Cls142538b60::MovementMessageJump_Write(V142538b60* p2)
{
    p2->Slot1(f18);
    p2->Slot10((uint32_t)f1c);
}
}   // namespace f4m_142538b60

// @f4 0x142538b90
// MovementMessageJump::Read   movementmessagejump.cpp:88
namespace f4m_142538ba0 {
// The object whose virtual slots are driven here.  src: reasoned name
struct Target {
    virtual void s0();
    virtual void s1(void* data);
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10(void* data);   // +0x50
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual uint32_t s19();         // +0x98
};

// The owner whose two state blocks are registered.  src: reasoned name
struct Owner {
    char pad00[0x18];
    char state18;      // +0x18
    char pad19[3];
    char state1c;      // +0x1c
};

// Registers the owner's state blocks with the target.  src: reasoned name
void MovementMessageJump_Read(Owner* self, Target* target)
{
    target->s1((char*)self + 0x18);

    if (target->s19() >= 0x13)
        target->s10((char*)self + 0x1c);
}
}   // namespace f4m_142538ba0

// @f4 0x142538c00
// MovementMessageJump::Prepare   movementmessagejump.cpp:107
namespace f4m_142538c10 {
// The object reached through the message's path data; its second virtual
// returns the current float value.  src: reasoned name
struct IMovementValue {
    virtual void Unused0();
    virtual float GetValue();        // slot 1, offset 0x08
};

// The holder at message+0x20, with the value source at +0x100.
// src: reasoned name
struct MovementPathData {
    unsigned char pad00[0x100];
    IMovementValue* source;          // 0x100
};

// The message object this virtual is called on.  src: reasoned name
struct MovementMessageJumpData {
    unsigned char pad00[0x20];
    MovementPathData* pathData;      // 0x20
    void* field28;                   // 0x28
    void* actor;                     // 0x30
};

extern "C" float IMovementState_DenormalizeSpeed(void* apActor, float aValue);

// Returns the jump's current value through the result pointer.
// src: reasoned name (MovementMessageJump virtual, vtable slot 10)
bool MovementMessageJump_Prepare(void* self, MovementMessageJumpData* msg, float* result)
{
    (void)self;

    IMovementValue* valueSource = *(IMovementValue**)((char*)msg->pathData + 0x100);
    float value = valueSource->GetValue();
    *result = IMovementState_DenormalizeSpeed(msg->actor, value);
    return true;
}
}   // namespace f4m_142538c10

// @f4 0x142539130
// BSTDerivedCreator<MovementMessageJump,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_142539140 {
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

struct IPathFollowerAction {
    virtual ~IPathFollowerAction();
};

class MovementMessageJump : public MovementMessage, public IPathFollowerAction {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    MovementMessageJump() : jumpState(0) {}
    virtual ~MovementMessageJump();
    unsigned jumpState;
};

template<class Base>
class IBSTCreator {
public:
    virtual Base* Create() const = 0;
};

template <class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x142539140
MovementMessage* BSTDerivedCreator<MovementMessageJump, MovementMessage>::Create() const
{
    return new MovementMessageJump;
}
}   // namespace f4m_142539140

// @f4 0x142b3c780
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageJump''   movementmessagejump.cpp:27
namespace f4m_142b3c790 {
extern unsigned char DAT_146594ae8[];
extern uint32_t icrc;
extern uint32_t DAT_146594af4;

void AutoRegisterPathing_ctor(void*, uint32_t);
uint32_t BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessageJump();

void init_autoRegisterMovementMessageJump()
{
    if ((DAT_146594af4 & 1) == 0) {
        DAT_146594af4 |= 1;
        icrc = BSCRC32_GenerateCRC(&icrc, "MovementMessageJump", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_146594ae8, icrc);
    atexit_f(destroy_autoRegisterMovementMessageJump);
}
}   // namespace f4m_142b3c790

// @f4 0x142c031f0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageJump''
namespace f4m_142c03200 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594ae8;

void destroy_autoRegisterMovementMessageJump()
{
    DAT_146594ae8 = &DAT_142d484d8;
}
}   // namespace f4m_142c03200
