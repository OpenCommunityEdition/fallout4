#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include <DirectXMath.h>
#include <intrin.h>

// @f4 0x142548f20
// BSTDerivedCreator<MovementHandlerAgentStrafing,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_142548f30 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentStrafing@@6B@
extern const void* const DAT_143034b18[];
// src: RTTI vtable ??_7MovementHandlerAgentStrafing@@6BIMovementHandlerAgent@@@
extern const void* const DAT_143034b90[];

// MovementHandlerAgentStrafing (src: RTTI), 0x20 bytes
struct MovementHandlerAgentStrafing {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentStrafing* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentStrafing)
MovementHandlerAgentStrafing* CreateMovementHandlerAgentStrafing()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentStrafing* object = static_cast<MovementHandlerAgentStrafing*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(MovementHandlerAgentStrafing), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = DAT_143034b18;
        object->vtableIMovementHandlerAgent = DAT_143034b90;
        return object;
    }
    return 0;
}
}   // namespace f4m_142548f30

// @f4 0x142c03a30
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentStrafing''
namespace f4m_142c03a40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594e28;

void destroy_autoRegisterMovementHandlerAgentStrafing()
{
    DAT_146594e28 = &DAT_142c69048;
}
}   // namespace f4m_142c03a40
