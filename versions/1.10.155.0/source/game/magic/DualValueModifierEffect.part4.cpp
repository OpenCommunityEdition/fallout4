#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <type_traits>

// @f4 0x140c5c990
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5c9a0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5c9a0

// @f4 0x140c5c9e0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5c9f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5c9f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5c9f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5c9f0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c5c9f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140c5c9f0** item)
{
    EntryManager140c5c9f0* manager = DAT_1458cd0a0;
    Entry140c5c9f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5c9f0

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

// @f4 0x140c5cbf0
// DualValueModifierEffect::LoadGame   dualvaluemodifiereffect.cpp:129
namespace f4m_140c5cc00 {
struct Object;

struct Memberb0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0_Object kb0;
};

extern __declspec(thread) unsigned int etMemContextS;
void ActiveEffect_LoadGame(Object*);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void DualValueModifierEffect_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x5c;
	ActiveEffect_LoadGame(apThis);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->kb0, 4, 4);
	etMemContextS = v0;
}
}   // namespace f4m_140c5cc00

// @f4 0x140c5cd30
// DualValueModifierEffect::GetAdditionalActorValue   dualvaluemodifiereffect.cpp:99
namespace f4m_140c5cd40 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void* DualValueModifierEffect_GetAdditionalActorValue(Obj* self) { return self->m_value; }
}   // namespace f4m_140c5cd40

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

// @f4 0x140c5cda0
// DualValueModifierEffect::GetSecondaryAVWeight   dualvaluemodifiereffect.cpp:113
namespace f4m_140c5cdb0 {
// DualValueModifierEffect_GetSecondaryAVWeight: returns the float at +0xB0.
// src: reasoned (name unknown)
struct Object_140c5cdb0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    float    value;  // B0

    float DualValueModifierEffect_GetSecondaryAVWeight();
};

float Object_140c5cdb0::DualValueModifierEffect_GetSecondaryAVWeight()
{
    return value;
}
}   // namespace f4m_140c5cdb0

// @f4 0x140c5cf50
// DualValueModifierEffect::ModifyActorValue   dualvaluemodifiereffect.cpp:83
namespace f4m_140c5cf60 {
struct DualValueModifierEffect;

struct DualValueModifierEffect
{
    void ModifyActorValue(void*, float, void*);

    virtual void unknown000();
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
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void* unknown110();
    virtual float unknown118();

};

void ValueModifierEffect_ModifyActorValue(DualValueModifierEffect*, void*, float, void*);  // ValueModifierEffect::ModifyActorValue (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void DualValueModifierEffect::ModifyActorValue(void* actor, float modifier, void* overrideActorValue)
{
    void* object;
    float amount;

    if (actor != NULL)
    {
        ValueModifierEffect_ModifyActorValue(this, actor, modifier, overrideActorValue);
        object = this->unknown110();
        if (object != NULL)
        {
            amount = this->unknown118();
            ValueModifierEffect_ModifyActorValue(this, actor, amount * modifier, object);
        }
    }
}
}   // namespace f4m_140c5cf60

// @f4 0x140c5cfe0
// <lambda_518bb6ba2a2046a95cacdf69e22e105d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5cff0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_518bb6ba_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5cff0

// @f4 0x140c5d060
// <lambda_c412043a3afc3cc927791789b11aaedc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c5d070 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c412043a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5d070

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

// @f4 0x140c5d170
// <lambda_0948699157bafbe8c3b55e6995a2dcc4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5d180 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_09486991_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c5d180

// @f4 0x140c5d190
// <lambda_0948699157bafbe8c3b55e6995a2dcc4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5d1a0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_09486991(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c5d1a0

// @f4 0x140c5d1e0
// <lambda_ffbf0ad4a5c036add0b5785ba4ed216d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c5d1f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5d1f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5d1f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5d1f0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c5d1f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_ffbf0ad4_op_call(void* context, Entry140c5d1f0** item)
{
    EntryManager140c5d1f0* manager = DAT_1438ccfd0;
    Entry140c5d1f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5d1f0

// @f4 0x140c5d230
// <lambda_ffbf0ad4a5c036add0b5785ba4ed216d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5d240 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ffbf0ad4(ManagedObject* const& object)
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
}   // namespace f4m_140c5d240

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

// @f4 0x140c5d2e0
// <lambda_84b7e148144fcca745cec8cb27a7a852>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c5d2f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_84b7e148(ManagedObject* const& object)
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
}   // namespace f4m_140c5d2f0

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

// @f4 0x142a95bc0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a95bd0 {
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
}   // namespace f4m_142a95bd0

// @f4 0x142a95bf0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a95c00 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a95c00

// @f4 0x142a95c00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a95c10 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a95c10

// @f4 0x142a95c10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a95c20 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a95c20

// @f4 0x142a95c20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a95c30 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a95c30

// @f4 0x142a95c30
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a95c40 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a95c40

// @f4 0x142a95c50
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a95c60 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a95c60

// @f4 0x142a95c70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a95c80 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a95c80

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

// @f4 0x142a95cb0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a95cc0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a95cc0

// @f4 0x142a95cd0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a95ce0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a95ce0

// @f4 0x142a95cf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a95d00 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a95d00

// @f4 0x142a95d10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a95d20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a95d20

// @f4 0x142a95d30
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a95d40 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6a2f4;
extern float DAT_145a6a2f8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6a2f4 = fBS2HkScaleSC_f;
	DAT_145a6a2f8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a95d40

// @f4 0x142a95d60
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a95d70 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6a2e4;
extern float DAT_145a6a2e8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6a2e4 = fHk2BSScaleSC;
	DAT_145a6a2e8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a95d70

// @f4 0x142bd4fe0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd4ff0 {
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
void DestroyNiPtrArray_142bd4ff0() {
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
}   // namespace f4m_142bd4ff0

// @f4 0x142bd5040
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd5050 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd5050

// @f4 0x142bd5050
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd5060 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd5060

// @f4 0x142bd5060
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd5070 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd5070
