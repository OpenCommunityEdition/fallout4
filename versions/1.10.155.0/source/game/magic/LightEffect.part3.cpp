#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"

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
