#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include <DirectXMath.h>
#include <intrin.h>

// @f4 0x142548ac0
// MovementHandlerAgentStrafing::MovementHandlerAgentStrafing   movementhandleragentstrafing.cpp:20
namespace f4m_142548ad0 {
extern void* DAT_143034b18[];
extern void* DAT_143034b90[];
void MovementHandlerAgent_ctor(void* apThis);

void** MovementHandlerAgentStrafing_ctor(void** apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis[0] = DAT_143034b18;
	apThis[3] = DAT_143034b90;
	return apThis;
}
}   // namespace f4m_142548ad0

// @f4 0x142548b00
// MovementHandlerAgentStrafing::GetAgentType   movementhandleragentstrafing.cpp:28
namespace f4m_142548b10 {
class BSFixedString;

void BSFixedString_ctor(BSFixedString* string, const char* text); // constructor
void QClassAgentType_2_destroy_typeString();                                         // exit-time destructor of the name
int  atexit_f(void (*function)());                       // atexit

// The function's static name and its "initialised" flag, written out because a static local cannot be
// bound to these addresses by name.
extern BSFixedString typeString_f;
extern uint32_t      DAT_146594e38;

// src: RTTI
class MovementHandlerAgentStrafing
{
public:
    const BSFixedString& MovementHandlerAgentStrafing_GetAgentType();
};

// Returns the agent's name, "Strafing Controller".
const BSFixedString& MovementHandlerAgentStrafing::MovementHandlerAgentStrafing_GetAgentType()
{
    if (!(DAT_146594e38 & 1))
    {
        DAT_146594e38 |= 1;
        BSFixedString_ctor(&typeString_f, "Strafing Controller");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_142548b10

// @f4 0x142548b60
// MovementHandlerAgentStrafing::QClassAgentType   movementhandleragentstrafing.cpp:36
namespace f4m_142548b70 {
extern int DAT_146594e38;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString_2();

void* MovementHandlerAgentStrafing_QClassAgentType()
{
    if ((DAT_146594e38 & 1) == 0)
    {
        DAT_146594e38 = DAT_146594e38 | 1;
        BSFixedString_ctor(typeString_f, "Strafing Controller");
        atexit_f(QClassAgentType_2_destroy_typeString_2);
    }
    return typeString_f;
}
}   // namespace f4m_142548b70

// @f4 0x142548bc0
// MovementHandlerAgentStrafing::GetAgentSaveType   movementhandleragentstrafing.cpp:45
namespace f4m_142548bd0 {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentStrafing_GetAgentSaveType() { return 8; }
}   // namespace f4m_142548bd0

// @f4 0x142548bd0
// MovementHandlerAgentStrafing::QClassAgentSaveType   movementhandleragentstrafing.cpp:53
namespace f4m_142548be0 {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentStrafing_QClassAgentSaveType() { return 8; }
}   // namespace f4m_142548be0

// @f4 0x142548be0
// MovementHandlerAgentStrafing::UpdateSmallDelta   movementhandleragentstrafing.cpp:62
namespace f4m_142548bf0 {
class MovementHandlerAgentStrafing;

void MovementHandlerAgentStrafing_UpdateSmallDelta(MovementHandlerAgentStrafing*)
{
}
}   // namespace f4m_142548bf0

// @f4 0x142548bf0
// MovementHandlerAgentStrafing::UpdateLargeDelta   movementhandleragentstrafing.cpp:70
namespace f4m_142548c00 {
class MovementHandlerAgentStrafing;

void MovementHandlerAgentStrafing_UpdateLargeDelta(MovementHandlerAgentStrafing*)
{
}
}   // namespace f4m_142548c00

// @f4 0x142548ec0
// MovementHandlerAgentStrafing::`scalar deleting destructor'
namespace f4m_142548ed0 {
// Scalar deleting destructor: runs the destructor, then releases the object's storage.
// src: RTTI (virtual function slot 0 of MovementHandlerAgentStrafing)
void MovementHandlerAgent_dtor(void* object);
void MemoryManager_UpdateInitState(void* heap, void* owner);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MovementHandlerAgentStrafing_scalar_deleting_destructor(void* object, uint32_t flags)
{
    MovementHandlerAgent_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142548ed0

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

// @f4 0x142c03a40
// `MovementHandlerAgentStrafing::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c03a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString_2() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c03a50
