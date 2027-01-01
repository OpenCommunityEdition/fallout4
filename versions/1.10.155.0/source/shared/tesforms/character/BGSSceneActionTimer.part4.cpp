#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <type_traits>
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <memory>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14059ccc0
// BGSSceneActionTimer::~BGSSceneActionTimer   bgssceneactiontimer.cpp:109
namespace f4m_14059ccd0 {
// Object whose vtable is installed here (src: RTTI BGSSceneAction).
struct BGSSceneAction {
    const void* const* vtable;
};

// vtable of BGSSceneAction (src: RTTI .?AVBGSSceneAction@@)
extern const void* const DAT_142c6b658[];

// src: RTTI (constructor of BGSSceneAction with nothing to do but install its vtable)
void ConstructBGSSceneAction(BGSSceneAction* object)
{
    object->vtable = DAT_142c6b658;
}
}   // namespace f4m_14059ccd0

// @f4 0x14059cf50
// BGSSceneActionTimer::ClearData   bgssceneactiontimer.cpp:159
namespace f4m_14059cf60 {
extern uint16_t TESQuestStage_usInvalidStageIndexC;

void BGSSceneAction_ClearData(void*);
void BGSSceneActionTimer_SetQuestStage(void*, uint32_t);

void BGSSceneActionTimer_ClearData(void* object)
{
    BGSSceneAction_ClearData(object);
    BGSSceneActionTimer_SetQuestStage(object, TESQuestStage_usInvalidStageIndexC);
}
}   // namespace f4m_14059cf60

// @f4 0x14059cf80
// BGSSceneActionTimer::Copy   bgssceneactiontimer.cpp:315
namespace f4m_14059cf90 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
};

struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
};

void BGSSceneAction_Copy();
unsigned short BGSSceneActionTimer_GetQuestStage(Arg1*);
void BGSSceneActionTimer_SetQuestStage(Object*, unsigned int);

void BGSSceneActionTimer_Copy(Object* apThis, Arg1* apArg1)
{
	BGSSceneAction_Copy();
	apThis->u20 = apArg1->u20;
	unsigned int v0 = apArg1->u20;
	unsigned short r1 = BGSSceneActionTimer_GetQuestStage(apArg1);
	BGSSceneActionTimer_SetQuestStage(apThis, (unsigned short)r1);
	unsigned int v1 = apArg1->u24;
	apThis->u24 = v1;
}
}   // namespace f4m_14059cf90

// @f4 0x14059d1e0
// BGSSceneActionTimer::GetActionType   bgssceneactiontimer.cpp:309
namespace f4m_14059d1f0 {
// src: RTTI .?AVBGSSceneActionTimer@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSSceneActionTimer {
public:
    virtual uint32_t BGSSceneActionTimer_GetActionType();  // vtable slot 8
};

// Returns the constant 2 for this class.
uint32_t BGSSceneActionTimer::BGSSceneActionTimer_GetActionType()
{
    return 2;
}
}   // namespace f4m_14059d1f0

// @f4 0x14059d3a0
// BGSSceneActionTimer::ResetActionData   bgssceneactiontimer.cpp:239
namespace f4m_14059d3b0 {
// Resets the timer action: the values at +0x28, +0x2C and +0x2D to zero, then the scene action's own reset.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSceneAction)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    void BGSSceneAction_Revert();   // the scene action's own reset at slot 0B
    void BGSSceneAction_ResetActionData();   // the scene action's own reset at slot 0D
};

// src: RTTI (BGSSceneActionTimer); the fields are named by their offset
class BGSSceneActionTimer : public BGSSceneAction
{
public:
    void BGSSceneActionTimer_ResetActionData();

    unsigned char unknown008[0x20];
    uint32_t unknown028;   // 028
    bool unknown02C;       // 02C
    bool unknown02D;       // 02D
    unsigned char unknown02E[0x2];
    uint32_t unknown030;   // 030
};

void BGSSceneActionTimer::BGSSceneActionTimer_ResetActionData()
{
    unknown028 = 0;
    unknown02C = false;
    unknown02D = false;
    BGSSceneAction::BGSSceneAction_ResetActionData();
}
}   // namespace f4m_14059d3b0

// @f4 0x14059d3c0
// BGSSceneActionTimer::LoadGame   bgssceneactiontimer.cpp:251
namespace f4m_14059d3d0 {
struct Object;

struct Member28_Object
{
	char data[0x4];
};

struct Member2c_Object
{
	char data[0x1];
};

struct Member2d_Object
{
	char data[0x3];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
	Member2c_Object k2c;
	Member2d_Object k2d;
	Member30_Object k30;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void BGSSceneAction_LoadGame(Object*, unsigned __int64, unsigned __int64);

void BGSSceneActionTimer_LoadGame(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg2, &apThis->k28, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg2, &apThis->k2d, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg2, &apThis->k2c, 1, 1);
	BGSSceneAction_LoadGame(apThis, auiArg1, auiArg2);
	BGSLoadGameBuffer_LoadDataEndian(auiArg2, &apThis->k30, 4, 4);
}
}   // namespace f4m_14059d3d0

// @f4 0x14059d540
// BGSSceneActionTimer::Revert   bgssceneactiontimer.cpp:273
namespace f4m_14059d550 {
// Resets the timer action: the values at +0x28, +0x2C, +0x2D and +0x30 to zero, then the scene action's own reset.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSceneAction)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    void BGSSceneAction_Revert();   // the scene action's own reset at slot 0B
    void BGSSceneAction_ResetActionData();   // the scene action's own reset at slot 0D
};

// src: RTTI (BGSSceneActionTimer); the fields are named by their offset
class BGSSceneActionTimer : public BGSSceneAction
{
public:
    void BGSSceneActionTimer_Revert();

    unsigned char unknown008[0x20];
    uint32_t unknown028;   // 028
    bool unknown02C;       // 02C
    bool unknown02D;       // 02D
    unsigned char unknown02E[0x2];
    uint32_t unknown030;   // 030
};

void BGSSceneActionTimer::BGSSceneActionTimer_Revert()
{
    unknown028 = 0;
    unknown02C = false;
    unknown02D = false;
    unknown030 = 0;
    BGSSceneAction::BGSSceneAction_Revert();
}
}   // namespace f4m_14059d550

// @f4 0x14059e1e0
// `anonymous namespace'::SceneActionResultsCallBack::`scalar deleting destructor'
namespace f4m_14059e1f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void REFREventCallbacks_IEventCallback_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* SceneActionResultsCallBack_scalar_deleting_destructor(void* object, uint32_t flags)
{
    REFREventCallbacks_IEventCallback_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14059e1f0

// @f4 0x14059e540
// `anonymous namespace'::SceneActionResultsCallBack::GetType   bgssceneactiontimer.cpp:61
namespace f4m_14059e550 {
extern void* DAT_1459daa30;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459daa30.
void* SceneActionResultsCallBack_GetType()
{
    return &DAT_1459daa30;
}
}   // namespace f4m_14059e550
