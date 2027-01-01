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

// @f4 0x14059e4c0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::SceneActionResultsCallBack>::GetCallbackType   tesobjectrefr_events.h:104
namespace f4m_14059e4d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14059e4d0

// @f4 0x14059e530
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::SceneActionResultsCallBack>::GetNext   tesobjectrefr_events.h:108
namespace f4m_14059e540 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetNext(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_14059e540

// @f4 0x14059eba0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::SceneActionResultsCallBack>::SetNext   tesobjectrefr_events.h:115
namespace f4m_14059ebb0 {
// Replaces the handler stored at +0x58, handing the previous one to the new handler first.

struct Handler58
{
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void TakeOver(Handler58* a_previous);
};

struct Owner58
{
	void*      field00;
	void*      field08;
	void*      field10;
	void*      field18;
	void*      field20;
	void*      field28;
	void*      field30;
	void*      field38;
	void*      field40;
	void*      field48;
	void*      field50;
	Handler58* current;
};

void REFREventCallbacks_ConcreteEventCallbackFactory_SetNext(Owner58* a_this, Handler58* a_new)
{
	if (a_this->current) {
		a_new->TakeOver(a_this->current);
	}
	a_this->current = a_new;
}
}   // namespace f4m_14059ebb0
