#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <type_traits>

// @f4 0x140c5ca30
// DualValueModifierEffect::DualValueModifierEffect   dualvaluemodifiereffect.cpp:42
namespace f4m_140c5ca40 {
// src: PDB 1.10.155
struct Actor;
struct MagicItem;
struct EffectItem;
struct ActorValueInfo;

// src: PDB 1.10.155
struct EffectSetting {
    char pad0[0xcc];
    float fSecondaryAVWeight;                 // 0xcc
    char pad1[0x28];                          // 0xd0..
    const ActorValueInfo* pSecondaryAV;       // 0xf8
};

// ValueModifierEffect ctor.  src: PDB 1.10.155
extern void ValueModifierEffect_ctor(void* self, Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
// ActiveEffect::QEffectSetting.  src: PDB 1.10.155
extern EffectSetting* ActiveEffect_QEffectSetting(void* self);

// DualValueModifierEffect_vtbl.  src: PDB 1.10.155
extern const unsigned char DAT_142d2f018[];

// src: PDB 1.10.155
struct ValueModifierEffect {
    const void* __vftable;                    // 0x00
    char pad[0xa0];                           // 0x08..
};

// src: PDB 1.10.155
struct DualValueModifierEffect : ValueModifierEffect {
    const ActorValueInfo* pSecondaryActorValue; // 0xa8
    float fSecondaryAVWeight;                   // 0xb0
};

// DualValueModifierEffect::DualValueModifierEffect  src: PDB 1.10.155
DualValueModifierEffect* DualValueModifierEffect_ctor(DualValueModifierEffect* self, Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ValueModifierEffect_ctor(self, apCaster, apSpell, apEffect);
    self->__vftable = DAT_142d2f018;
    self->pSecondaryActorValue = ActiveEffect_QEffectSetting(self)->pSecondaryAV;
    EffectSetting* setting = ActiveEffect_QEffectSetting(self);
    if (setting->pSecondaryAV != nullptr) {
        self->fSecondaryAVWeight = _mm_cvtss_f32(_mm_load_ss(&setting->fSecondaryAVWeight));
        return self;
    }
    self->fSecondaryAVWeight = _mm_cvtss_f32(_mm_setzero_ps());
    return self;
}
}   // namespace f4m_140c5ca40

// @f4 0x140c5cab0
// DualValueModifierEffect::AdjustForPerks   dualvaluemodifiereffect.cpp:51
namespace f4m_140c5cac0 {
struct Object;
struct Localm18;
struct Localm28;
class Type3_8;
class Type4_8;

struct Memberb0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x48];
	unsigned __int64 u48;
	char pad50[0x60];
	Memberb0_Object kb0;
};

struct Localm18
{
	char pad00[0x8];
	Type4_8* p8;
};

struct Localm28
{
	char pad00[0x8];
	Type3_8* p8;
};

class Type3_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type4_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

unsigned __int64 MagicTarget_GetTargetAsActor(unsigned __int64);
void ActiveEffect_AdjustForPerks(Object*, unsigned __int64, unsigned __int64);
void BGSObjectInstance_ctor(void*, unsigned __int64, unsigned int);
void BGSEntryPoint_HandleEntryPoint(unsigned int, unsigned __int64, void*, void*, void*);

void DualValueModifierEffect_AdjustForPerks(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Localm28 kLocalm28;
	Localm18 kLocalm18;
	unsigned __int64 v0;
	if (auiArg2)
	{
	unsigned __int64 r0 = MagicTarget_GetTargetAsActor(auiArg2);
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	ActiveEffect_AdjustForPerks(apThis, auiArg1, auiArg2);
	if (auiArg1)
	{
	BGSObjectInstance_ctor(&kLocalm18, apThis->u48, 0);
	BGSObjectInstance_ctor(&kLocalm28, v0, 0);
	BGSEntryPoint_HandleEntryPoint(0x1f, auiArg1, &kLocalm18, &kLocalm28, &apThis->kb0);
	Type3_8* v1 = kLocalm28.p8;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V0(1);
	}
	}
	Type4_8* v2 = kLocalm18.p8;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
	}
}
}   // namespace f4m_140c5cac0

// @f4 0x140c5cb90
// DualValueModifierEffect::SaveGame   dualvaluemodifiereffect.cpp:120
namespace f4m_140c5cba0 {
// Saves the effect as any active effect, then the value at +0xB0.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSaveFormBuffer); its data, capacity and position fields are named in our own words
class BGSSaveFormBuffer
{
public:
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t size);   // grows the buffer to hold a size

    // Appends a value to the buffer.
    template <class T>
    void Write(T value)
    {
        uint32_t end = position + sizeof(T);
        if (end > capacity)
            BGSSaveGameBuffer_ExpandBuffer(end);
        *reinterpret_cast<T*>(data + position) = value;
        position = end;
    }

    unsigned char unknown000[0x8];
    char* data;          // 008
    uint32_t capacity;   // 010
    uint32_t position;   // 014
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    void ActiveEffect_SaveGame(BGSSaveFormBuffer* buffer) const;   // the active effect's own SaveGame
};

// src: RTTI (DualValueModifierEffect; base ValueModifierEffect); the value is named by its offset
class DualValueModifierEffect : public ActiveEffect
{
public:
    void DualValueModifierEffect_SaveGame(BGSSaveFormBuffer* buffer) const;   // SaveGame

    unsigned char unknown008[0xA8];
    float unknown0B0;   // 0B0
};

void DualValueModifierEffect::DualValueModifierEffect_SaveGame(BGSSaveFormBuffer* buffer) const
{
    ActiveEffect::ActiveEffect_SaveGame(buffer);
    buffer->Write(unknown0B0);
}
}   // namespace f4m_140c5cba0

// @f4 0x140c5cd40
// DualValueModifierEffect::GetSecondaryMagnitude   dualvaluemodifiereffect.cpp:105
namespace f4m_140c5cd50 {
extern float DAT_142c48d60;

class EffectSetting
{
public:
    uint8_t pad70[0x70];
    uint32_t flags;
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void* Slot1();
    virtual void* Slot2();
    virtual void* Slot3();
    virtual void* Slot4();
    virtual void* Slot5();
    virtual void* Slot6();
    virtual void* Slot7();
    virtual void* Slot8();
    virtual void* Slot9();
    virtual void* Slot10();
    virtual void* Slot11();
    virtual void* Slot12();
    virtual void* Slot13();
    virtual void* Slot14();
    virtual void* Slot15();
    virtual void* Slot16();
    virtual void* Slot17();
    virtual void* Slot18();
    virtual void* Slot19();
    virtual void* Slot20();
    virtual void* Slot21();
    virtual void* Slot22();
    virtual void* Slot23();
    virtual void* Slot24();
    virtual void* Slot25();
    virtual void* Slot26();
    virtual void* Slot27();
    virtual void* Slot28();
    virtual void* Slot29();
    virtual void* Slot30();
    virtual void* Slot31();
    virtual void* Slot32();
    virtual void* Slot33();
    virtual void* Slot34();
    virtual float GetPrimaryMagnitude() const;
    EffectSetting* QEffectSetting() const;
    float GetMagnitude() const;
};

// src: PC_PDB_2019 0x140c5cd50
class DualValueModifierEffect : public ActiveEffect
{
public:
    float GetSecondaryMagnitude() const;
};

float DualValueModifierEffect::GetSecondaryMagnitude() const
{
    const EffectSetting* setting = QEffectSetting();
    uint32_t flags = setting->flags;
    uint32_t shifted = flags >> 10;
    uint8_t bit = static_cast<uint8_t>(shifted);
    if (bit & 1)
        return DAT_142c48d60;
    return GetPrimaryMagnitude() * GetMagnitude();
}
}   // namespace f4m_140c5cd50

// @f4 0x140c5d0e0
// <lambda_378dad363c94b76f59129fddb6b046c0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5d0f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_378dad36_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5d0f0

// @f4 0x140c5d290
// <lambda_84b7e148144fcca745cec8cb27a7a852>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5d2a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5d2a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5d2a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5d2a0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c5d2a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_84b7e148_op_call(void* context, Entry140c5d2a0** item)
{
    EntryManager140c5d2a0* manager = DAT_1458cd0a0;
    Entry140c5d2a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5d2a0

// @f4 0x140c5d350
// DualValueModifierEffect::`scalar deleting destructor'
namespace f4m_140c5d360 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DualValueModifierEffect;

void ActiveEffect_dtor(DualValueModifierEffect* object);  // DualValueModifierEffect's destructor

// src: RTTI (slot 0 of DualValueModifierEffect's vtable, .?AVDualValueModifierEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DualValueModifierEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c5d360

// @f4 0x142a95c80
// `anonymous namespace'::`dynamic initializer for 'dualValueRegistrar''   dualvaluemodifiereffect.cpp:33
namespace f4m_142a95c90 {
extern unsigned char DAT_145a6a2d0[];

void DualValueModifierEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void ValueModifierEffect_CheckTarget();

void init_dualValueRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6a2d0, 5, DualValueModifierEffect_Instantiate, 0, ValueModifierEffect_CheckTarget);
}
}   // namespace f4m_142a95c90
