#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x140c61820
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c61830 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c61830

// @f4 0x140c61870
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c61880 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c61880 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c61880 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c61880* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c61880* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140c61880** item)
{
    EntryManager140c61880* manager = DAT_1458cd0a0;
    Entry140c61880* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c61880

// @f4 0x140c618c0
// LightEffect::LightEffect   lighteffect.cpp:76
namespace f4m_140c618d0 {
struct Object
{
	void** pVtable;
	char pad08[0x90];
	volatile unsigned __int64 uiValue;
};
extern void* DAT_142d2fdb8[];
void ActiveEffect_ctor(Object* apThis);

Object* LightEffect_ctor(Object* apThis)
{
	ActiveEffect_ctor(apThis);
	apThis->pVtable = DAT_142d2fdb8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_140c618d0

// @f4 0x140c61900
// LightEffect::Instantiate   lighteffect.cpp:315
namespace f4m_140c61910 {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

struct LightEffect {
    void* volatile vtable;
    uint8_t pad[0x90];
    void* volatile m98;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142d2fdb8[];
extern __declspec(thread) int etMemContextS;
void ActiveEffect_ctor(void*, void*, void*, void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

LightEffect* LightEffect_Instantiate(void* apActor, void* apMagicItem, void* apEffectItem)
{
    ContextGuard guard(0x5c);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    LightEffect* obj = (LightEffect*)DAT_1438cc980.Allocate(0xa0, 0, false);
    if (obj)
    {
        ActiveEffect_ctor(obj, apActor, apMagicItem, apEffectItem);
        obj->vtable = (void*)DAT_142d2fdb8;
        obj->m98 = 0;
        return obj;
    }
    return obj;
}
}   // namespace f4m_140c61910

// @f4 0x140c619d0
// LightEffect::SwitchAttachedRoot   lighteffect.cpp:264
namespace f4m_140c619e0 {
struct TargetNode {
    virtual void vf00() throw() {}
    virtual void vf08() throw() {}
    virtual void vf10() throw() {}
    virtual void vf18() throw() {}
    virtual void vf20() throw() {}
    virtual void vf28() throw() {}
    virtual void vf30() throw() {}
    virtual void vf38() throw() {}
    virtual void vf40() throw() {}
    virtual void vf48() throw() {}
    virtual void vf50() throw() {}
    virtual void vf58() throw() {}
    virtual void vf60() throw() {}
    virtual void vf68() throw() {}
    virtual void vf70() throw() {}
    virtual void vf78() throw() {}
    virtual void vf80() throw() {}
    virtual void vf88() throw() {}
    virtual void vf90() throw() {}
    virtual void vf98() throw() {}
    virtual void vfa0() throw() {}
    virtual void vfa8() throw() {}
    virtual void vfb0() throw() {}
    virtual void vfb8() throw() {}
    virtual void vfc0() throw() {}
    virtual void vfc8() throw() {}
    virtual void vfd0() throw() {}
    virtual void vfd8() throw() {}
    virtual void vfe0() throw() {}
    virtual void vfe8() throw() {}
    virtual void vff0() throw() {}
    virtual void vff8() throw() {}
    virtual void vf100() throw() {}
    virtual void vf108() throw() {}
    virtual void vf110() throw() {}
    virtual void vf118() throw() {}
    virtual void vf120() throw() {}
    virtual void vf128() throw() {}
    virtual void vf130() throw() {}
    virtual void vf138() throw() {}
    virtual void vf140() throw() {}
    virtual void vf148() throw() {}
    virtual void vf150() throw() {}
    virtual void vf158() throw() {}
    virtual void vf160() throw() {}
    virtual void vf168() throw() {}
    virtual void vf170() throw() {}
    virtual void vf178() throw() {}
    virtual void vf180() throw() {}
    virtual void vf188() throw() {}
    virtual void vf190() throw() {}
    virtual void vf198() throw() {}
    virtual void vf1a0() throw() {}
    virtual void vf1a8() throw() {}
    virtual void vf1b0() throw() {}
    virtual void vf1b8() throw() {}
    virtual void vf1c0() throw() {}
    virtual void vf1c8() throw() {}
    virtual void Attach(void* obj, bool flag) throw() {}
};

struct HitEffect {
    virtual void vf00() throw() {}
    virtual void vf08() throw() {}
    virtual void vf10() throw() {}
    virtual void vf18() throw() {}
    virtual TargetNode* GetNode() throw() { return nullptr; }
};

void* MagicTarget_GetTargetAsActor(void* p) throw();
void ActiveEffect_ForEachHitEffect(void* self, void* visitor) throw();

extern char DAT_142d2fe98[];
extern char DAT_142d2d348[];

struct AttachLightHitEffectVisitor {
    void* vftable;
    void* unk08;
    HitEffect* unk10;
    bool unk18;

    AttachLightHitEffectVisitor(void* a) : vftable(DAT_142d2fe98), unk08(a), unk10(nullptr), unk18(true) {}
    ~AttachLightHitEffectVisitor() throw() { vftable = DAT_142d2d348; }
};

class ActiveEffect {
public:
    void LightEffect_SwitchAttachedRoot(void* unused, void* arg3);
};

void ActiveEffect::LightEffect_SwitchAttachedRoot(void* unused, void* arg3)
{
    void* p58 = *(void**)((uint8_t*)this + 0x58);
    if (p58 && MagicTarget_GetTargetAsActor(p58) && *(void**)((uint8_t*)this + 0x98)) {
        HitEffect* result = nullptr;
        {
            AttachLightHitEffectVisitor visitor(arg3);
            ActiveEffect_ForEachHitEffect(this, &visitor);
            if (visitor.unk18) {
                result = visitor.unk10;
            }
        }
        if (result) {
            TargetNode* node = result->GetNode();
            if (node) {
                node->Attach(*(void**)((uint8_t*)this + 0x98), true);
            }
        }
    }
}
}   // namespace f4m_140c619e0

// @f4 0x140c61b60
// LightEffect::Update   lighteffect.cpp:90
namespace f4m_140c61b70 {
class MagicTarget;
class LightManager;
class BSLight;
extern LightManager* BSShaderManager_St;   // the light manager
void* ShadowSceneNode_GetLight(LightManager* manager, BSLight* light);           // finds the light in the manager
void ShadowSceneNode_AddLight(LightManager* manager, BSLight* light, bool flag);  // adds the light
void LightEffect_AttachBestLightEffect(void* value);                                       // the actor-side update

// src: reasoned layout from this function: the target actor (a member at +0x110)
struct LightTargetActor {
    uint8_t unk000[0x110];
    uint8_t unk110[8];   // 110
};
class JetpackActor;
JetpackActor* MagicTarget_GetTargetAsActor(MagicTarget* target);  // the target's actor (declared as in this unit's other drafts)

// src: RTTI (.?AVLightEffect@@, an ActiveEffect); fields from this function
struct LightEffectView {
    uint8_t unk00[0x58];
    MagicTarget* target;   // 58
    uint8_t unk60[0x38];
    BSLight* light;        // 98
};

// src: RTTI (slot 5 of LightEffect's vtable); the function's name is not known. With a light, adds it to the light
// manager when the manager lacks it; without one, updates the target actor's +0x110 member.
void LightEffect_Update(LightEffectView* effect)
{
    if (effect->light) {
        LightManager* manager = BSShaderManager_St;
        if (manager && !ShadowSceneNode_GetLight(manager, effect->light)) {
            ShadowSceneNode_AddLight(manager, effect->light, true);
        }
    } else if (effect->target) {
        LightTargetActor* actor = reinterpret_cast<LightTargetActor*>(MagicTarget_GetTargetAsActor(effect->target));
        if (actor) {
            LightEffect_AttachBestLightEffect(actor->unk110);
        }
    }
}
}   // namespace f4m_140c61b70

// @f4 0x140c61be0
// LightEffect::Start   lighteffect.cpp:83
namespace f4m_140c61bf0 {
class LightEffect;

// src: RTTI (slot 22 of LightEffect's vtable); the function's name is not known. It does nothing (an empty virtual function).
void LightEffect_Start(LightEffect* object)
{
}
}   // namespace f4m_140c61bf0

// @f4 0x140c61bf0
// LightEffect::Finish   lighteffect.cpp:112
namespace f4m_140c61c00 {
struct Object;
struct Result1;
class Type2_48;

struct Object
{
	char pad00[0x48];
	Type2_48* p48;
	char pad50[0x8];
	unsigned __int64 u58;
};

struct Member110_Result1
{
	char data[0x8];
};

struct Result1
{
	char pad00[0x110];
	Member110_Result1 k110;
};

class Type2_48
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual unsigned int V107();
};

extern unsigned __int64 pPlayer;
void LightEffect_DetachLight();
Result1* MagicTarget_GetTargetAsActor(unsigned __int64);
void LightEffect_AttachBestLightEffect(void*);
void PlayerCharacter_SetLightTarget(unsigned __int64, unsigned int);

void LightEffect_Finish(Object* apThis)
{
	LightEffect_DetachLight();
	unsigned __int64 v0 = apThis->u58;
	if (v0)
	{
	Result1* r1 = MagicTarget_GetTargetAsActor(v0);
	Result1* v1 = r1;
	if (v1)
	{
	LightEffect_AttachBestLightEffect(&r1->k110);
	}
	}
	unsigned int r3 = apThis->p48->V107();
	if ((unsigned int)r3)
	{
	PlayerCharacter_SetLightTarget(pPlayer, 0);
	return;
	}
}
}   // namespace f4m_140c61c00

// @f4 0x140c61c50
// LightEffect::AttachLight   lighteffect.cpp:204
namespace f4m_140c61c60 {
// src: PC_PDB_2019 0x140c61c60

class NiAVObject {};
class NiLight {};
class BSLight {};
class TESObjectREFR {
public:
    bool HasSpellEffectLight() const;
};

class Actor;

struct ActorVTable {
    char padding[0x460];
    NiAVObject* (*GetAttachNode)(Actor* actor);
};

class Actor {
public:
    ActorVTable* vtable;
};

struct Owner {};
struct RefObject {};

void AddWeightedReference(Owner* owner, RefObject* ref);

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

template <class T>
class NiPointer {
public:
    NiPointer<T>& operator=(T* value);
    T* ptr;
};

class TESObjectLIGH {
public:
    NiLight* GenDynamic(TESObjectREFR* ref, NiAVObject* node, bool first, bool second, bool third, NiPointer<BSLight>* light, float brightness, bool last);
    char padding[0x1a];
    uint8_t lightType;
};

class EffectSetting {
public:
    char padding[0x78];
    TESObjectLIGH* light;
};

// ActiveEffect's fields are modelled up to the light's target and pointer slots.
class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
    char padding[0x58];
    MagicTarget* target;
    char padding2[0x38];
};

class LightEffect : public ActiveEffect {
public:
    NiPointer<NiLight> spPointLight;
protected:
    void AttachLight();
};

extern int DAT_14372d7f0;
extern int LightEffect_iLightCount;

NiAVObject* FindAttachNode_f(LightEffect* effect, NiAVObject* node);

void LightEffect::AttachLight() {
    MagicTarget* const target = this->target;
    Actor* const actor = target ? target->GetTargetAsActor() : 0;
    if (this->spPointLight.ptr) {
        return;
    }
    if (!actor) {
        return;
    }
    if (reinterpret_cast<TESObjectREFR*>(actor)->HasSpellEffectLight()) {
        return;
    }
    if (LightEffect_iLightCount > DAT_14372d7f0) {
        return;
    }
    EffectSetting* const setting = this->QEffectSetting();
    TESObjectLIGH* const light = setting->light;
    if (!light) {
        return;
    }
    if (light->lightType != 0x22) {
        return;
    }
    NiAVObject* const parent = actor->vtable->GetAttachNode(actor);
    NiAVObject* const node = FindAttachNode_f(this, parent);
    if (!node) {
        return;
    }
    NiLight* const newLight = light->GenDynamic(reinterpret_cast<TESObjectREFR*>(actor), node, true, true, false, 0, 0.0f, false);
    this->spPointLight = newLight;
    AddWeightedReference(reinterpret_cast<Owner*>(actor), reinterpret_cast<RefObject*>(this->spPointLight.ptr));
    ++LightEffect_iLightCount;
}
}   // namespace f4m_140c61c60

// @f4 0x140c61d60
// LightEffect::DetachLight   lighteffect.cpp:234
namespace f4m_140c61d70 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};

extern unsigned char LightEffect_iLightCount[];
extern unsigned char TaskQueueInterface_pInstance[];
extern unsigned char BSShaderManager_St[];
__int64 MagicTarget_GetTargetAsActor(__int64);
void TaskQueueInterface_QueueNodeDetach(__int64, __int64);
void TaskQueueInterface_QueueAddOrRemoveLight(__int64, __int64, int, unsigned char);
void ShadowSceneNode_RemoveLight(__int64, __int64);

void LightEffect_DetachLight(__int64 obj, __int64 unused, __int64 unused2, unsigned char unused3)
{
    __int64 value2;
    __int64 value4;
    __int64 ptr;
    __int64 ptr2;
    unsigned int value5;
    int value6;
    __int64 value = *(__int64*)((char*)obj + 0x58);
    if (value != 0) {
        value2 = MagicTarget_GetTargetAsActor(value);
    } else {
        value2 = 0;
    }
    __int64 value3 = *(__int64*)((char*)obj + 0x98);
    if (value3 != 0) {
        value4 = *(__int64*)BSShaderManager_St;
        if (value4 != 0) {
            ShadowSceneNode_RemoveLight(value4, value3);
        }
        ptr = *(__int64*)((char*)obj + 0x98);
        if (*(__int64*)((char*)ptr + 0x28) != 0) {
            TaskQueueInterface_QueueNodeDetach(*(__int64*)TaskQueueInterface_pInstance, ptr);
        }
        if (value2 != 0) {
            TaskQueueInterface_QueueAddOrRemoveLight(*(__int64*)TaskQueueInterface_pInstance, value2, 0, 1);
        }
        ptr2 = *(__int64*)((char*)obj + 0x98);
        if (ptr2 != 0) {
            *(__int64*)((char*)obj + 0x98) = 0;
            value6 = _InterlockedDecrement((long*)((char*)ptr2 + 8));
            if (value6 == 0) {
                ((VObject*)ptr2)->Unk_01();
            }
        }
        value5 = (unsigned int)*(int*)LightEffect_iLightCount - 1;
        *(int*)LightEffect_iLightCount = (int)value5 < 0 ? 0 : value5;
    }
}
}   // namespace f4m_140c61d70

// @f4 0x140c61e20
// LightEffect::AttachBestLightEffect   lighteffect.cpp:297
namespace f4m_140c61e30 {
class ActiveEffect;

// src: reasoned name from the array layout and traversal counter.
struct ActiveEffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    ActiveEffect** begin() const
    {
        ActiveEffect** position = nullptr;
        if (size)
            position = static_cast<ActiveEffect**>(data);
        return position;
    }

    ActiveEffect** end() const
    {
        if (!size)
            return nullptr;
        return static_cast<ActiveEffect**>(data) + size;
    }
};

struct ActiveEffectList {
    ActiveEffectArray effects;
    uint8_t traversalCount;
};

// src: RTTI (class name), reasoned names for the virtual interface.
class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual void TargetSlot1();
    virtual void TargetSlot2();
    virtual void TargetSlot3();
    virtual void TargetSlot4();
    virtual void TargetSlot5();
    virtual void TargetSlot6();
    virtual ActiveEffectList* GetActiveEffectList();
};

// src: RTTI (class name), reasoned names for the observed effect state.
class ActiveEffect {
public:
    virtual ~ActiveEffect();

    uint64_t soundHandle;
    uint64_t soundState;
    void* hitEffect;
    uint64_t casterHandle;
    void* spell;
    void* effect;
    MagicTarget* target;
    void* source;
    void* conditionState;
    void* referenceEffectController;
    uint64_t controllerStateA;
    uint64_t controllerStateB;
    uint64_t controllerStateC;
    uint64_t controllerStateD;
    float elapsedSeconds;
    float duration;
    float magnitude;
    uint32_t flags;
};

// src: RTTI.
class LightEffect : public ActiveEffect {
};

// src: RTTI (class name), reasoned name for the effect archetype.
class EffectSetting {
public:
    enum Archetype {
        kLight = 12
    };

    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t formState;
    const void* nameVtable;
    const char* fullName;
    const void* menuDisplayVtable;
    void* menuDisplayObject;
    const void* keywordVtable;
    const void* keywordInterfaceVtable;
    void* keywords;
    uint64_t keywordCount;
    void* keywordData;
    void* filterValidationFunction;
    void* filterValidationItem;
    uint32_t effectFlags;
    float baseCost;
    void* associatedForm;
    uint32_t associatedSkill;
    uint32_t resistVariable;
    uint32_t numCounterEffects;
    void* castingLight;
    float taperWeight;
    void* hitShader;
    void* enchantShader;
    uint32_t minimumSkill;
    uint32_t spellmakingArea;
    float spellmakingCastingTime;
    float taperCurve;
    float taperDuration;
    float secondActorValueWeight;
    Archetype archetype;
};

EffectSetting* ActiveEffect_QEffectSetting(ActiveEffect* effect);
float ActiveEffect_GetMagnitude(LightEffect* effect);
void LightEffect_AttachLight(LightEffect* effect);
void LightEffect_DetachLight(LightEffect* effect);

// src: reasoned name from the selection of the strongest light effect.
void UpdateStrongestLightEffect(MagicTarget* target)
{
    if (!target)
        return;

    LightEffect* strongest = nullptr;
    ActiveEffectList* list = target->GetActiveEffectList();
    if (!list)
        return;

    ++list->traversalCount;
    ActiveEffect** first = list->effects.begin();
    ActiveEffect** last = list->effects.end();
    for (ActiveEffect** current = first; current != last; ++current) {
        if (*current && ActiveEffect_QEffectSetting(*current)->archetype == EffectSetting::kLight &&
            !(static_cast<uint8_t>((*current)->flags >> 18) & 1)) {
            LightEffect* light = dynamic_cast<LightEffect*>(*current);
            if (strongest) {
                const float strongestMagnitude = ActiveEffect_GetMagnitude(strongest);
                const float lightMagnitude = ActiveEffect_GetMagnitude(light);
                if (strongestMagnitude >= lightMagnitude) {
                    LightEffect_DetachLight(light);
                    continue;
                }
                LightEffect_DetachLight(strongest);
            }
            strongest = light;
        }
    }
    --list->traversalCount;

    if (strongest)
        LightEffect_AttachLight(strongest);
}
}   // namespace f4m_140c61e30

// @f4 0x140c61f60
// LightEffect::FinishLoadGame   lighteffect.cpp:324
namespace f4m_140c61f70 {
// Finishes loading a light effect from a save game: the base effect's own step, then the effect's virtual at
// +0xB0.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class BGSLoadFormBuffer;

// Private stand-ins until include/ has the types; virtual slots that no allowed source names are named by their
// vtable offset.
// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();

    void ActiveEffect_FinishLoadGame(BGSLoadFormBuffer* buffer);   // ActiveEffect's own step of this virtual
};

// src: RTTI (LightEffect)
class LightEffect : public ActiveEffect
{
public:
    void LightEffect_FinishLoadGame(BGSLoadFormBuffer* buffer);
};

void LightEffect::LightEffect_FinishLoadGame(BGSLoadFormBuffer* buffer)
{
    ActiveEffect::ActiveEffect_FinishLoadGame(buffer);
    unknown0B0();
}
}   // namespace f4m_140c61f70

// @f4 0x140c61f90
// LightEffect::Revert   lighteffect.cpp:333
namespace f4m_140c61fa0 {
void ActiveEffect_Revert(void *effect);
void LightEffect_DetachLight(void *effect);

void LightEffect_Revert(void *effect)
{
    ActiveEffect_Revert(effect);
    LightEffect_DetachLight(effect);
}
}   // namespace f4m_140c61fa0

// @f4 0x140c61fc0
// `anonymous namespace'::CheckLightTarget   lighteffect.cpp:49
namespace f4m_140c61fd0 {
// addr: 0x140c61fd0
// src: Fallout 4 PC_PDB_2019 0x140c61fd0 (CheckLightTarget); RTTI (BSHandleRefObject); Gamebryo (NiPointer<T>)

struct BSHandleRefObject_140c61fd0 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct MagicTarget_140c61fd0 {
    void* vtbl;
};

struct Actor_140c61fd0 {
    char pad00[0x20];
    BSHandleRefObject_140c61fd0 handleRef;
    char pad30[0xe0];
    MagicTarget_140c61fd0 magicTarget;
};

template <class T>
struct NiPointer_140c61fd0 {
    T* m_pObject;

    ~NiPointer_140c61fd0() throw() {
        if (m_pObject) {
            BSHandleRefObject_140c61fd0* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct BSPointerHandle_140c61fd0 {
    uint32_t handle;
};

struct MagicItem_140c61fd0 {
    virtual void V000();
    char pad[1];
};

struct MagicItemVtbl_140c61fd0 {
    void* slots[0x6b];
    int (*GetLightType)(MagicItem_140c61fd0* self);
};

struct CheckTargetArgs_140c61fd0 {
    MagicTarget_140c61fd0* pTarget;
    Actor_140c61fd0* pCaster;
    float fMagnitude;
    void* pEffectSetting;
    MagicItem_140c61fd0* pSpell;
};

struct PlayerCharacter_140c61fd0 {
    char pad000[0xbb8];
    BSPointerHandle_140c61fd0 lightTarget;
};

extern PlayerCharacter_140c61fd0* pPlayer;

// MagicTarget::GetTargetAsActor
Actor_140c61fd0* MagicTarget_GetTargetAsActor(MagicTarget_140c61fd0* self) throw();
// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle_140c61fd0& handle, Actor_140c61fd0*& out) throw();
// MagicTarget::Dispel
void MagicTarget_Dispel(MagicTarget_140c61fd0* self, int archetype, Actor_140c61fd0* caster) throw();
// PlayerCharacter::SetLightTarget
void PlayerCharacter_SetLightTarget(PlayerCharacter_140c61fd0* self, Actor_140c61fd0* actor) throw();

bool CheckLightTarget_f(CheckTargetArgs_140c61fd0& arArgs) {
    Actor_140c61fd0* pActor = arArgs.pTarget ? MagicTarget_GetTargetAsActor(arArgs.pTarget) : 0;
    if (pActor && (*(MagicItemVtbl_140c61fd0**)arArgs.pSpell)->GetLightType(arArgs.pSpell)) {
        BSPointerHandle_140c61fd0 handle = pPlayer->lightTarget;
        NiPointer_140c61fd0<Actor_140c61fd0> spcurrentLightTarget;
        {
            Actor_140c61fd0* pRaw = 0;
            BSPointerHandleManagerInterface_GetSmartPointer(handle, pRaw);
            spcurrentLightTarget.m_pObject = pRaw;
        }
        if (spcurrentLightTarget.m_pObject) {
            MagicTarget_Dispel(&spcurrentLightTarget.m_pObject->magicTarget, 12, arArgs.pCaster);
        }
        if (spcurrentLightTarget.m_pObject != pActor) {
            PlayerCharacter_SetLightTarget(pPlayer, pActor);
        }
    }
    return pActor != 0;
}
}   // namespace f4m_140c61fd0

// @f4 0x140c620a0
// `anonymous namespace'::FindAttachNode   lighteffect.cpp:185
namespace f4m_140c620b0 {
extern "C" void* DAT_142d2fe98;
extern "C" void ActiveEffect_ForEachHitEffect(void* self, void* visitor);

struct AttachLightHitEffectVisitor_140c620b0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

extern "C" void* FindAttachNode_f(void* self, void* arg)
{
    AttachLightHitEffectVisitor_140c620b0 visitor;
    visitor.vtable = &DAT_142d2fe98;
    visitor.unk08 = reinterpret_cast<uint64_t>(arg);
    visitor.unk18 = 1;
    visitor.unk10 = 0;
    ActiveEffect_ForEachHitEffect(self, &visitor);
    void* result = 0;
    if (visitor.unk18 != 0) {
        result = reinterpret_cast<void*>(visitor.unk10);
    }
    return result;
}
}   // namespace f4m_140c620b0

// @f4 0x140c62100
// <lambda_1045ff092ec705ae978a26984d04bd63>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c62110 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1045ff09_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c62110

// @f4 0x140c62180
// <lambda_30441d5727aee1d9622d3919edd78c2e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c62190 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_30441d57_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c62190

// @f4 0x140c62200
// <lambda_27896a19aaa6dd03fe83a0b477cbdcb3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c62210 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_27896a19_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c62210

// @f4 0x140c62290
// <lambda_c4bf84cf0184ea31bdd5fb6d814e6003>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c622a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c622a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c622a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c622a0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c622a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_c4bf84cf_op_call(void* context, Entry140c622a0** item)
{
    EntryManager140c622a0* manager = DAT_1438ccfd0;
    Entry140c622a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c622a0

// @f4 0x140c622e0
// <lambda_c4bf84cf0184ea31bdd5fb6d814e6003>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c622f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c4bf84cf(ManagedObject* const& object)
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
}   // namespace f4m_140c622f0

// @f4 0x140c62360
// <lambda_9b38825cc3d0d931ddaf2ba1d2a2f721>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c62370 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9b38825c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c62370

// @f4 0x140c62380
// <lambda_9b38825cc3d0d931ddaf2ba1d2a2f721>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c62390 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_9b38825c(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c62390

// @f4 0x140c623b0
// <lambda_f66c6115ac3decd7e79e1a00941e8898>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c623c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c623c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c623c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c623c0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c623c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_f66c6115_op_call(void* context, Entry140c623c0** item)
{
    EntryManager140c623c0* manager = DAT_1458cd0a0;
    Entry140c623c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c623c0

// @f4 0x140c62400
// <lambda_f66c6115ac3decd7e79e1a00941e8898>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c62410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f66c6115(ManagedObject* const& object)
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
}   // namespace f4m_140c62410

// @f4 0x140c62460
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<LightEffect::AttachBestLightVisitor>   bstarray.h:676
namespace f4m_140c62470 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int LightEffect_AttachBestLightVisitor_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = LightEffect_AttachBestLightVisitor_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c62470

// @f4 0x140c624d0
// ActiveEffectList::ForEach<LightEffect::AttachBestLightVisitor>   magictarget.h:62
namespace f4m_140c624e0 {
class TESObjectREFR;

void BSTArray_ForEach(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach()
{
    unk18++;
    BSTArray_ForEach(this);
    unk18--;
}
}   // namespace f4m_140c624e0

// @f4 0x140c624f0
// MagicTarget::ForEachActiveEffect<LightEffect::AttachBestLightVisitor>   magictarget.h:258
namespace f4m_140c62500 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c62500

// @f4 0x140c62570
// LightEffect::~LightEffect
namespace f4m_140c62580 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x98];
	NiRefObject* p98;
};
void ActiveEffect_dtor(Object* apThis);

void LightEffect_dtor(Object* apThis)
{
	if (NiRefObject* p98 = apThis->p98)
	{
		if (_InterlockedDecrement(&p98->m_uiRefCount) == 0)
			p98->DeleteThis();
	}
	ActiveEffect_dtor(apThis);
}
}   // namespace f4m_140c62580

// @f4 0x140c625a0
// `anonymous namespace'::AttachLightHitEffectVisitor::operator()   lighteffect.cpp:142
namespace f4m_140c625b0 {
// src: PC_PDB_2019 0x140c625b0

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class NiAVObject {
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual void ReservedSlot36();
    virtual void ReservedSlot37();
    virtual void ReservedSlot38();
    virtual void ReservedSlot39();
    virtual void ReservedSlot40();
    virtual void ReservedSlot41();
    virtual void ReservedSlot42();
    virtual void ReservedSlot43();
    virtual void ReservedSlot44();
    virtual void ReservedSlot45();
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
};

class ReferenceEffect {
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual void ReservedSlot36();
    virtual void ReservedSlot37();
    virtual void ReservedSlot38();
    virtual void ReservedSlot39();
    virtual void ReservedSlot40();
    virtual void ReservedSlot41();
    virtual void ReservedSlot42();
    virtual void ReservedSlot43();
    virtual void ReservedSlot44();
    virtual void ReservedSlot45();
    virtual void ReservedSlot46();
    virtual void ReservedSlot47();
    virtual void ReservedSlot48();
    virtual void ReservedSlot49();
    virtual void ReservedSlot50();
    virtual void ReservedSlot51();
    virtual void ReservedSlot52();
    virtual void ReservedSlot53();
    virtual void ReservedSlot54();
    virtual void ReservedSlot55();
    virtual void ReservedSlot56();
    virtual void ReservedSlot57();
    virtual void ReservedSlot58();
    virtual void ReservedSlot59();
    virtual void ReservedSlot60();
    virtual void ReservedSlot61();
    virtual void ReservedSlot62();
    virtual void ReservedSlot63();
    virtual void ReservedSlot64();
    virtual NiAVObject* GetAttachRoot();
    virtual bool IsAttached();
};

extern BSFixedString FixedStrings_strAttachLight;
namespace {
class AttachLightHitEffectVisitor {
public:
    virtual BSContainer::ForEachResult operator()(ReferenceEffect& effect);
    NiAVObject* excludedObject;
    NiAVObject* attachObject;
    bool allAttached;
};

BSContainer::ForEachResult AttachLightHitEffectVisitor::operator()(ReferenceEffect& effect)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (effect.IsAttached()) {
        NiAVObject* object = effect.GetAttachRoot();
        NiAVObject* found = object->GetObjectByName(FixedStrings_strAttachLight);
        if (found)
            object = found;
        if (object && object != excludedObject)
            attachObject = object;
        if (attachObject)
            result = BSContainer::kStop;
    } else {
        allAttached = false;
    }
    return result;
}
}
}   // namespace f4m_140c625b0

// @f4 0x140c62620
// `anonymous namespace'::AttachLightHitEffectVisitor::`scalar deleting destructor'
namespace f4m_140c62630 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachHitEffectVisitor@ActiveEffect@@)
class ActiveEffect {
public:
    class ForEachHitEffectVisitor {
    public:
        virtual ~ForEachHitEffectVisitor() {}
    };
};

// src: RTTI (.?AVAttachLightHitEffectVisitor@?A0xe65fc748@@; in an anonymous namespace in the original)
class AttachLightHitEffectVisitor : public ActiveEffect::ForEachHitEffectVisitor {
public:
    virtual ~AttachLightHitEffectVisitor() {}
};

// src: RTTI (slot 0 of AttachLightHitEffectVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AttachLightHitEffectVisitor* object, unsigned int flags)
{
    object->AttachLightHitEffectVisitor::~AttachLightHitEffectVisitor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c62630

// @f4 0x140c62670
// LightEffect::`scalar deleting destructor'
namespace f4m_140c62680 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void ActiveEffect_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* LightEffect_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[19]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    ActiveEffect_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c62680

// @f4 0x142a96720
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a96730 {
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
}   // namespace f4m_142a96730

// @f4 0x142a96750
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a96760 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a96760

// @f4 0x142a96760
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a96770 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a96770

// @f4 0x142a96770
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a96780 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a96780

// @f4 0x142a96780
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a96790 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a96790

// @f4 0x142a96790
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a967a0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a967a0

// @f4 0x142a967b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a967c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a967c0

// @f4 0x142a967d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a967e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a967e0

// @f4 0x142a967e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a967f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a967f0

// @f4 0x142a96800
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a96810 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a96810

// @f4 0x142a96820
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a96830 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a96830

// @f4 0x142a96840
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a96850 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a96850

// @f4 0x142a96860
// `anonymous namespace'::`dynamic initializer for 'lightRegistrar''   lighteffect.cpp:68
namespace f4m_142a96870 {
extern unsigned char DAT_145a6a4b4[];

void LightEffect_Instantiate();
void CheckLightTarget_f();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_lightRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a4b4, 12, LightEffect_Instantiate, 0, CheckLightTarget_f);
}
}   // namespace f4m_142a96870

// @f4 0x142a96890
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a968a0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6a4d4;
extern float DAT_145a6a4d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6a4d4 = fBS2HkScaleSC_f;
	DAT_145a6a4d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a968a0

// @f4 0x142a968c0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a968d0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6a4c4;
extern float DAT_145a6a4c8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6a4c4 = fHk2BSScaleSC;
	DAT_145a6a4c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a968d0

// @f4 0x142bd5340
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd5350 {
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
void DestroyNiPtrArray_142bd5350() {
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
}   // namespace f4m_142bd5350

// @f4 0x142bd53a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd53b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd53b0

// @f4 0x142bd53b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd53c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd53c0

// @f4 0x142bd53c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd53d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd53d0
