#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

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
