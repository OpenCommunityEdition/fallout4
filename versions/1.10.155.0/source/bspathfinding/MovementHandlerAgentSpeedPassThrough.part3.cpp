#include "f4_common.h"
#include <intrin.h>

// @f4 0x142547b40
// MovementHandlerAgentSpeedPassThrough::UpdateSmallDelta   movementhandleragentspeedpassthrough.cpp:65
namespace f4m_142547b50 {
class MovementHandlerAgentSpeedPassThrough;

// src: RTTI (slot 2 of MovementHandlerAgentSpeedPassThrough's vtable); the function's name is not known. Copies the
// 32-bit value at +0x90 of the context's first record into +0x20 of its second record.
void MovementHandlerAgentSpeedPassThrough_UpdateSmallDelta(MovementHandlerAgentSpeedPassThrough* object, char** context)
{
    *reinterpret_cast<unsigned int*>(context[1] + 0x20) = *reinterpret_cast<unsigned int*>(context[0] + 0x90);
}
}   // namespace f4m_142547b50

// @f4 0x142547e90
// BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_142547ea0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentSpeedPassThrough@@6B@
extern const void* const DAT_143034738[];
// src: RTTI vtable ??_7MovementHandlerAgentSpeedPassThrough@@6BIMovementHandlerAgent@@@
extern const void* const DAT_1430347b0[];

// MovementHandlerAgentSpeedPassThrough (src: RTTI), 0x20 bytes
struct MovementHandlerAgentSpeedPassThrough {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentSpeedPassThrough* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentSpeedPassThrough)
MovementHandlerAgentSpeedPassThrough* CreateMovementHandlerAgentSpeedPassThrough()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentSpeedPassThrough* object = static_cast<MovementHandlerAgentSpeedPassThrough*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(MovementHandlerAgentSpeedPassThrough), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = DAT_143034738;
        object->vtableIMovementHandlerAgent = DAT_1430347b0;
        return object;
    }
    return 0;
}
}   // namespace f4m_142547ea0

// @f4 0x142c039d0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentSpeedPassThrough''
namespace f4m_142c039e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594db0;

void destroy_autoRegisterMovementHandlerAgentSpeedPassThrough()
{
    DAT_146594db0 = &DAT_142c69048;
}
}   // namespace f4m_142c039e0
