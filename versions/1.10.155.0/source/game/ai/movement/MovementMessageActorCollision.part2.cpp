#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f3b190
// MovementMessageActorCollision::GetType   movementmessageactorcollision.cpp:52
namespace f4m_140f3b1a0 {
extern uint32_t icrc;
extern uint32_t DAT_145ad3b0c;

uint32_t BSCRC32_GenerateCRC(void*, const char*, int, int);

uint32_t MovementMessageActorCollision_GetType()
{
    if ((DAT_145ad3b0c & 1) == 0) {
        DAT_145ad3b0c |= 1;
        icrc = BSCRC32_GenerateCRC(&icrc, "MovementMessageActorCollision", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140f3b1a0

// @f4 0x140f3b1e0
// MovementMessageActorCollision::GetClassType   movementmessageactorcollision.cpp:60
namespace f4m_140f3b1f0 {
extern uint32_t icrc;
extern uint32_t DAT_145ad3b0c;

uint32_t BSCRC32_GenerateCRC(void*, const char*, int, int);

uint32_t MovementMessageActorCollision_GetClassType()
{
    if ((DAT_145ad3b0c & 1) == 0) {
        DAT_145ad3b0c |= 1;
        icrc = BSCRC32_GenerateCRC(&icrc, "MovementMessageActorCollision", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140f3b1f0

// @f4 0x140f3b920
// BSTDerivedCreator<MovementMessageActorCollision,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_140f3b930 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct MessageHeader {
    MessageHeader() : type(0) {}

    uint32_t type;
};

struct ActorRef {
    ActorRef() : handle(0) {}

    uint32_t handle;
};

class MovementMessageActorCollision : public MessageHeader {
public:
    MovementMessageActorCollision() {}
    virtual ~MovementMessageActorCollision();

    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    uint32_t unk0c;
    ActorRef actor;
};

// Creates an actor-collision movement message.
MovementMessageActorCollision* BSTDerivedCreator_Create() {
    return new MovementMessageActorCollision();
}
}   // namespace f4m_140f3b930

// @f4 0x142aaf650
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageActorCollision''   movementmessageactorcollision.cpp:24
namespace f4m_142aaf660 {
extern unsigned char DAT_145ad3b00[];
extern uint32_t icrc;
extern uint32_t DAT_145ad3b0c;

void AutoRegisterPathing_ctor(void*, uint32_t);
uint32_t BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessageActorCollision();

void init_autoRegisterMovementMessageActorCollision()
{
    if ((DAT_145ad3b0c & 1) == 0) {
        DAT_145ad3b0c |= 1;
        icrc = BSCRC32_GenerateCRC(&icrc, "MovementMessageActorCollision", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_145ad3b00, icrc);
    atexit_f(destroy_autoRegisterMovementMessageActorCollision);
}
}   // namespace f4m_142aaf660

// @f4 0x142be54a0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageActorCollision''
namespace f4m_142be54b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_145ad3b00;

void destroy_autoRegisterMovementMessageActorCollision()
{
    DAT_145ad3b00 = &DAT_142d484d8;
}
}   // namespace f4m_142be54b0
