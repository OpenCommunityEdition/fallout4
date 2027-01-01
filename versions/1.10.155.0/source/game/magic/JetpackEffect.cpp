#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140c60630
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c60640 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c60640

// @f4 0x140c60680
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c60690 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c60690

// @f4 0x140c606d0
// JetpackEffect::JetpackEffect   jetpackeffect.cpp:69
namespace f4m_140c606e0 {
struct Object;

struct SoundHandle
{
    uint32_t low; // +0x0
    uint32_t high; // +0x4
};

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xa0];
    void* __restrict ma8; // +0xa8
    unsigned int mb0; // +0xb0
    uint8_t padb4[4u];
    void* __restrict mb8; // +0xb8
    uint8_t mc0; // +0xc0
    uint8_t padc1[0x7u];
    void* mc8; // +0xc8
    uint32_t md0; // +0xd0
    uint32_t md4; // +0xd4
    uint8_t md8; // +0xd8
    uint8_t padd9[0x3u];
    SoundHandle mdc; // +0xdc
};

extern uint8_t DAT_142d2faf8[];
extern char DAT_142d2fc10[];
extern unsigned char DAT_142d2fc28[];
extern uint32_t DAT_142d2fc78[];
extern SoundHandle BSSoundHandle_NullHandle;
void ValueModifierEffect_ctor(void*) throw();
void* JetpackEffect_ctor(Object* apArg1)
{
    ValueModifierEffect_ctor(apArg1);
    apArg1->mb0 = 0xffffffff;
    (&apArg1->m0)[0] = DAT_142d2faf8;
    (&apArg1->mc0)[0] = 1;
    (&apArg1->ma8)[0] = DAT_142d2fc10;
    (&apArg1->mb8)[0] = DAT_142d2fc28;
    apArg1->mc8 = DAT_142d2fc78;
    apArg1->md0 = 0;
    apArg1->md4 = 0;
    apArg1->md8 = 0;
    apArg1->mdc = BSSoundHandle_NullHandle;
    return apArg1;
}
}   // namespace f4m_140c606e0

// @f4 0x140c60750
// JetpackEffect::Instantiate   jetpackeffect.cpp:127
namespace f4m_140c60760 {
// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The thread's current allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's allocation context for a scope.  src: reasoned name
struct AllocationContextScope {
    uint32_t saved;

    AllocationContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~AllocationContextScope() { etMemContextS = saved; }
};

// src: reasoned name
struct Owner;
// src: reasoned name
struct Source;
// src: reasoned name
struct Settings;
// The created object (0xe8 bytes).  src: reasoned name
struct Created;

Created* JetpackEffect_ctor(void* memory, Owner* owner, Source* source, Settings* settings) throw();

// Creates the object in allocation context 0x5c.
Created* JetpackEffect_Instantiate(Owner* owner, Source* source, Settings* settings)
{
    AllocationContextScope scope(0x5c);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xe8, 0, false);
    return memory ? JetpackEffect_ctor(memory, owner, source, settings) : 0;
}
}   // namespace f4m_140c60760

// @f4 0x140c60810
// JetpackEffect::FinishLoadGame   jetpackeffect.cpp:137
namespace f4m_140c60820 {
extern "C" void ActiveEffect_FinishLoadGame(void* self);
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" void BSTEventSource_RegisterSink(void* self, void* ptr);
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* DAT_1458d0898;

struct Cls_140c60820 {
    uint8_t unk00[0x58];
    void* ptr58;
    uint8_t unk60[0x68];
    uint8_t unkC8;
};

extern "C" void JetpackEffect_FinishLoadGame(Cls_140c60820* self)
{
    ActiveEffect_FinishLoadGame(self);
    void* p = self->ptr58;
    if (p != nullptr) {
        void* r = MagicTarget_GetTargetAsActor(p);
        if (r != nullptr && r == TESObjectREFR_pPlayerRefr) {
            BSTEventSource_RegisterSink(static_cast<uint8_t*>(DAT_1458d0898) + 0x70, &self->unkC8);
        }
    }
}
}   // namespace f4m_140c60820

// @f4 0x140c60870
// JetpackEffect::Revert   jetpackeffect.cpp:149
namespace f4m_140c60880 {
void ActiveEffect_Revert(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void JetpackEffect_Revert(char* arg0)
{
    ActiveEffect_Revert(arg0);
    char* value2 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[23](arg0);
}
}   // namespace f4m_140c60880

// @f4 0x140c608a0
// JetpackEffect::ProcessEvent   jetpackeffect.cpp:161
namespace f4m_140c608b0 {
uint64_t JetpackEffect_JetpackStop(uint64_t);

uint32_t JetpackEffect_ProcessEvent(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
    if (value1 == 0) {
        return 0;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0x10);
    if (value2 == 0) {
        return 0;
    }
    JetpackEffect_JetpackStop((arg1 + 0xffffffffffffff38ULL));
    return 0;
}
}   // namespace f4m_140c608b0

// @f4 0x140c60d00
// JetpackEffect::JetpackStop   jetpackeffect.cpp:257
namespace f4m_140c60d10 {
class BSFixedString {
public:
    const char* data;
    BSFixedString() throw();
    ~BSFixedString() throw();
};
class BGSAction;
class TESObjectREFR;

class ActionInput {
public:
    enum ACTIONPRIORITY { Normal = 2 };
    struct Data {
        union {
            float f;
            unsigned u;
        };
        Data(float value) : f(value) {}
    };

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data) throw();

public:
    virtual ~ActionInput() throw();
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    unsigned ePriority;
    Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
    BSFixedString AnimEvent, TargetAnimEvent;
    unsigned iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned uiSequenceIndex;
    ActionOutput() throw() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() throw() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, Data data) throw()
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, Data data) throw()
        : BGSActionData(priority, source, action, target, data) {}
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};
class bhkCharacterController;
class Actor : public TESObjectREFR {
public:
    bhkCharacterController* GetCharController() const throw();
};

class hknpCharacterState {
public:
    enum hknpCharacterStateType { kStateOnGround, kStateJetpack = 6 };
};
class hknpCharacterContext {
public:
    hknpCharacterState::hknpCharacterStateType getState() const throw();
    char data[0x60];
};
class bhkCharacterController {
public:
    void GetPosition(NiPoint3& arPos) const throw();
    char pad000[0x2a0];
    hknpCharacterContext Context;
    unsigned iFlags;
    hknpCharacterState::hknpCharacterStateType eWantState;
    float fVelocityTime, fRotMod, fRotModTime, fCalculatePitchTimer, fAcrobatics, fCenter, fWaterHeight, fJumpHeight;
    float fFallStartHeight;
    float fFallTime;
};

namespace JetpackUtils {
BGSAction* GetActionPostJetpack() throw();
}

class BSSoundHandle {
public:
    unsigned uiID;
    bool bAssumeSuccess;
    char eState;
};
extern bool BSSoundHandle_Stop(BSSoundHandle* self) throw();  // BSSoundHandle::Stop (not in the symbol map)
extern BSSoundHandle BSSoundHandle_NullHandle;

class ValueModifierEffect {
public:
    char pad000[0xa8];

protected:
    Actor* GetTarget() throw();
};
class BSInputEventSingleUser {
public:
    char pad[0x20];
};
class MenuModeChangeEvent;
template <class T>
class BSTEventSink {
public:
    void* vtbl;
};

class JetpackEffect : public ValueModifierEffect, public BSInputEventSingleUser, public BSTEventSink<MenuModeChangeEvent> {
public:
    float fVelocityModAccumulated;
    float fJetpackActiveTime;
    bool bJetpackThrustActive;
    BSSoundHandle JetpackThrustSound;

    void JetpackStop();
};

// src: PC_PDB_2019 0x140c60d10
void JetpackEffect::JetpackStop()
{
    Actor* pTarget = GetTarget();
    if (pTarget) {
        bhkCharacterController* pController = pTarget->GetCharController();
        if (pController) {
            if (pController->Context.getState() == hknpCharacterState::kStateJetpack) {
                NiPoint3 vpos;
                pController->GetPosition(vpos);
                pController->eWantState = hknpCharacterState::hknpCharacterStateType(2);
                pController->fFallStartHeight = vpos.z;
                BGSAction* pAction = JetpackUtils::GetActionPostJetpack();
                TESActionData actionData(ActionInput::Normal, pTarget, pAction, 0, ActionInput::Data(0));
                actionData.DoIt();
                pController->fFallTime = -(fVelocityModAccumulated * 0.00145574531f);
            }
            BSSoundHandle_Stop(&JetpackThrustSound);
            JetpackThrustSound = BSSoundHandle_NullHandle;
            bJetpackThrustActive = false;
            pController->iFlags &= ~0x8000u;
        }
    }
}
}   // namespace f4m_140c60d10

// @f4 0x140c60f70
// JetpackEffect::Start   jetpackeffect.cpp:75
namespace f4m_140c60f80 {
extern "C" void ValueModifierEffect_Start(void* self);
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" void BSTEventSource_RegisterSink(void* self, void* ptr);
extern "C" void BSInputEventQueue_RestartTimeCount(void* self, void* ptr);
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* DAT_1458d0898;
extern "C" void* DAT_145a5fa60;

struct Cls_140c60f80 {
    uint8_t unk00[0x58];
    void* ptr58;
    uint8_t unk60[0x48];
    uint8_t unkA8[0x20];
    uint8_t unkC8[0x8];
};

extern "C" void JetpackEffect_Start(Cls_140c60f80* self)
{
    ValueModifierEffect_Start(self);
    void* p = self->ptr58;
    if (p != nullptr) {
        void* r = MagicTarget_GetTargetAsActor(p);
        if (r != nullptr && r == TESObjectREFR_pPlayerRefr) {
            BSTEventSource_RegisterSink(static_cast<uint8_t*>(DAT_1458d0898) + 0x70, self->unkC8);
        }
    }
    BSInputEventQueue_RestartTimeCount(DAT_145a5fa60, self->unkA8);
}
}   // namespace f4m_140c60f80

// @f4 0x140c60fd0
// JetpackEffect::Finish   jetpackeffect.cpp:115
namespace f4m_140c60fe0 {
class MagicTarget;
class JetpackActor;
extern JetpackActor* TESObjectREFR_pPlayerRefr;   // the player actor
extern uint8_t* DAT_1458d0898;        // the object whose +0x70 member is updated

// src: RTTI (.?AVJetpackEffect@@, an ActiveEffect); fields from this function
struct JetpackEffectView {
    uint8_t unk00[0x58];
    MagicTarget* target;     // 58
    uint8_t unk60[0x68];
    uint8_t unkC8[0x10];     // C8
    bool unkD8;              // D8
};

void ValueModifierEffect_Finish(JetpackEffectView* effect);                  // the base effect's step
JetpackActor* MagicTarget_GetTargetAsActor(MagicTarget* target);              // the target's actor
void JetpackEffect_JetpackStop(JetpackEffectView* effect);                  // the step when +0xD8 is set
void BSTEventSource_UnregisterSink(void* member, void* value);                  // updates the member with the effect's value

// src: RTTI (slot 23 of JetpackEffect's vtable); the function's name is not known. Runs the base step; for a target
// actor, runs JetpackEffect_JetpackStop when +0xD8 is set and, for the player, updates DAT_1458d0898's +0x70 member with +0xC8.
void JetpackEffect_Finish(JetpackEffectView* effect)
{
    ValueModifierEffect_Finish(effect);
    if (effect->target) {
        JetpackActor* actor = MagicTarget_GetTargetAsActor(effect->target);
        if (actor) {
            if (effect->unkD8) {
                JetpackEffect_JetpackStop(effect);
            }
            if (actor == TESObjectREFR_pPlayerRefr) {
                BSTEventSource_UnregisterSink(DAT_1458d0898 + 0x70, effect->unkC8);
            }
        }
    }
}
}   // namespace f4m_140c60fe0

// @f4 0x140c61040
// JetpackEffect::RegisterHandlers   jetpackeffect.cpp:395
namespace f4m_140c61050 {
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" void BSTEventSource_RegisterSink(void* self, void* arg);
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* DAT_1458d0898;

extern "C" void JetpackEffect_RegisterHandlers(void* self)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x58);
    if (p != nullptr) {
        void* r = MagicTarget_GetTargetAsActor(p);
        if (r != nullptr && r == TESObjectREFR_pPlayerRefr) {
            void* base = DAT_1458d0898;
            BSTEventSource_RegisterSink(reinterpret_cast<uint8_t*>(base) + 0x70, reinterpret_cast<uint8_t*>(self) + 0xC8);
        }
    }
}
}   // namespace f4m_140c61050

// @f4 0x140c61090
// JetpackEffect::UnregisterHandlers   jetpackeffect.cpp:408
namespace f4m_140c610a0 {
struct Object;
struct Type_1458d0898;

struct Memberc8_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x58];
	unsigned __int64 u58;
	char pad60[0x68];
	Memberc8_Object kc8;
	unsigned char ud8;
};

struct Member70_Type_1458d0898
{
	char data[0x8];
};

struct Type_1458d0898
{
	char pad00[0x70];
	Member70_Type_1458d0898 k70;
};

extern unsigned __int64 TESObjectREFR_pPlayerRefr;
extern Type_1458d0898* DAT_1458d0898;
unsigned __int64 MagicTarget_GetTargetAsActor(unsigned __int64);
void JetpackEffect_JetpackStop(Object*);
void BSTEventSource_UnregisterSink(void*, void*);

void JetpackEffect_UnregisterHandlers(Object* apThis)
{
	unsigned __int64 v0 = apThis->u58;
	if (v0)
	{
	unsigned __int64 r0 = MagicTarget_GetTargetAsActor(v0);
	if (r0)
	{
	if (apThis->ud8)
	{
	JetpackEffect_JetpackStop(apThis);
	}
	if (r0 == TESObjectREFR_pPlayerRefr)
	{
	BSTEventSource_UnregisterSink(&DAT_1458d0898->k70, &apThis->kc8);
	}
	}
	}
}
}   // namespace f4m_140c610a0

// @f4 0x140c61470
// <lambda_b6dc79e670394917b81541e963d26da9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c61480 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b6dc79e6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c61480

// @f4 0x140c614f0
// <lambda_9dab45135ce3395767bd497b0522d168>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c61500 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9dab4513_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c61500

// @f4 0x140c61580
// <lambda_c9e70329c720328a9a56e69d25df8f8d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c61590 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c9e70329_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c61590

// @f4 0x140c615a0
// <lambda_c9e70329c720328a9a56e69d25df8f8d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c615b0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_c9e70329(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c615b0

// @f4 0x140c615f0
// <lambda_9e9998f3219e51ad272895cc1f8ebdeb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c61600 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9e9998f3_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c61600

// @f4 0x140c61640
// <lambda_9e9998f3219e51ad272895cc1f8ebdeb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c61650 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9e9998f3(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c61650

// @f4 0x140c61700
// JetpackEffect::`scalar deleting destructor'
namespace f4m_140c61710 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Object
{
	char pad00[0xb8];
	void** pVtableb8;
	char padc0[0x8];
	void** pVtablec8;
};
extern void* DAT_142d189b0[];
extern void* DAT_142c5fba8[];
void ActiveEffect_dtor(Object* apThis);

Object* JetpackEffect_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtablec8 = DAT_142d189b0;
	apThis->pVtableb8 = DAT_142c5fba8;
	ActiveEffect_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140c61710

// @f4 0x142a96500
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a96510 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a96510

// @f4 0x142a96530
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a96540 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a96540

// @f4 0x142a96540
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a96550 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a96550()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a96550

// @f4 0x142a96590
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a965a0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a965a0

// @f4 0x142a965a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a965b0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a965b0

// @f4 0x142a965b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a965c0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a965c0

// @f4 0x142a965c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a965d0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a965d0

// @f4 0x142a965e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a965f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a965f0

// @f4 0x142a96600
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a96610 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a96610

// @f4 0x142a96610
// `anonymous namespace'::`dynamic initializer for 'JetpackRegistrar''   jetpackeffect.cpp:57
namespace f4m_142a96620 {
extern unsigned char DAT_145a6a460[];

void ActiveEffect_CheckTargetActorsOnly();
void JetpackEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_JetpackRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a460, 48, JetpackEffect_Instantiate, 0, ActiveEffect_CheckTargetActorsOnly);
}
}   // namespace f4m_142a96620

// @f4 0x142a96640
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a96650 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a96650

// @f4 0x142a96660
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a96670 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a96670

// @f4 0x142a96680
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a96690 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a96690

// @f4 0x142a966a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a966b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a966b0

// @f4 0x142a966c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a966d0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6a484;
extern float DAT_145a6a488;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6a484 = fBS2HkScaleSC_f;
	DAT_145a6a488 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a966d0

// @f4 0x142a966f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a96700 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6a474;
extern float DAT_145a6a478;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6a474 = fHk2BSScaleSC;
	DAT_145a6a478 = fHk2BSScaleSC;
}
}   // namespace f4m_142a96700

// @f4 0x142bd52b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd52c0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd52c0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd52c0

// @f4 0x142bd5310
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd5320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd5320

// @f4 0x142bd5320
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd5330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd5330

// @f4 0x142bd5330
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd5340 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd5340
