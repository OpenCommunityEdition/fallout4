#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include <DirectXMath.h>
#include <intrin.h>

// @f4 0x142548040
// MovementHandlerAgentAnglePassThrough::UpdateSmallDelta   movementhandleragentanglepassthrough.cpp:63
namespace f4m_142548050 {
// src: modding community (NiPoint3)
struct AnglePassPoint3 {
    float x;
    float y;
    float z;
};

// src: reasoned layout: the agent's owner (slot 4 fills a point: its current angles)
class AnglePassOwner {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void GetAngles(AnglePassPoint3& angles);  // slot 4
};

// src: reasoned layout from this function: the movement parameters (limits at +0xA0, +0xA8, +0xC4)
struct AnglePassParameters {
    uint8_t unk00[0xa0];
    float limitX;    // A0
    float unkA4;
    float limitZ;    // A8
    uint8_t unkAC[0xc4 - 0xac];
    float unkC4;     // C4
};

// src: reasoned layout from this function: the output angles (+0x10 and +0x18)
struct AnglePassOutput {
    uint8_t unk00[0x10];
    float x;        // 10
    float unk14;
    float z;        // 18
};

// src: reasoned layout: what the handler is given (the parameters, then the output)
struct AnglePassContext {
    AnglePassParameters* parameters;  // 00
    AnglePassOutput* output;          // 08
};

float MovementUtils_ComputeRotationFromDelta(float value, float limit, float rate);  // limits one angle

// src: RTTI (.?AVMovementHandlerAgentAnglePassThrough@@; the owner pointer sits just before this part)
struct AnglePassThroughView {
    AnglePassOwner* owner;  // -08
    void* vtable;           // 00 (this)
};

// src: RTTI (slot 2 of MovementHandlerAgentAnglePassThrough's vtable); the function's name is not known. Passes the
// owner's current angles through, each limited by the parameters, into the output.
void MovementHandlerAgentAnglePassThrough_UpdateSmallDelta(void* handler, AnglePassContext* context)
{
    AnglePassThroughView* view = reinterpret_cast<AnglePassThroughView*>(static_cast<char*>(handler) - 8);
    AnglePassPoint3 angles;
    view->owner->GetAngles(angles);
    context->output->z = MovementUtils_ComputeRotationFromDelta(angles.z, context->parameters->limitZ, context->parameters->unkC4);
    context->output->x = MovementUtils_ComputeRotationFromDelta(angles.x, context->parameters->limitX, context->parameters->unkC4);
}
}   // namespace f4m_142548050

// @f4 0x1425483f0
// BSTDerivedCreator<MovementHandlerAgentAnglePassThrough,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_142548400 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentAnglePassThrough@@6B@
extern const void* const DAT_143034888[];
// src: RTTI vtable ??_7MovementHandlerAgentAnglePassThrough@@6BIMovementHandlerAgent@@@
extern const void* const DAT_143034900[];

// MovementHandlerAgentAnglePassThrough (src: RTTI), 0x20 bytes
struct MovementHandlerAgentAnglePassThrough {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentAnglePassThrough* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentAnglePassThrough)
MovementHandlerAgentAnglePassThrough* CreateMovementHandlerAgentAnglePassThrough()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentAnglePassThrough* object = static_cast<MovementHandlerAgentAnglePassThrough*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(MovementHandlerAgentAnglePassThrough), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = DAT_143034888;
        object->vtableIMovementHandlerAgent = DAT_143034900;
        return object;
    }
    return 0;
}
}   // namespace f4m_142548400

// @f4 0x142c039f0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentAnglePassThrough''
namespace f4m_142c03a00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594de0;

void destroy_autoRegisterMovementHandlerAgentAnglePassThrough()
{
    DAT_146594de0 = &DAT_142c69048;
}
}   // namespace f4m_142c03a00
