#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include <memory>
#include "MemoryManager.h"
#include <new>

// @f4 0x140fc3080
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fc3090 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc3090

// @f4 0x140fc30d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fc30e0 {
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
}   // namespace f4m_140fc30e0

// @f4 0x140fc3120
// MissileProjectile::MissileProjectile   missileprojectile.cpp:78
namespace f4m_140fc3130 {
// src: PC_PDB_2019 0x140fc3130

class BSHandleRefObject : public NiRefObject {};
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); virtual int ProcessEvent(const Event&, void*); };
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner
{
public:
    char pad_0060[0x110 - 0x60];
};

class Projectile : public TESObjectREFR
{
public:
    Projectile();
    char pad_0110[0x270 - 0x110];
};

class NiMatrix3 { public: NiMatrix3(const NiMatrix3& m) { _mm_store_ps(entry[0], _mm_load_ps(m.entry[0])); _mm_store_ps(entry[1], _mm_load_ps(m.entry[1])); _mm_store_ps(entry[2], _mm_load_ps(m.entry[2])); } __declspec(align(16)) float entry[3][4]; };
class bhkNPCollisionObject;
template<class T> class NiPointer { public: NiPointer() {} NiPointer& operator=(T* p) { m_pObject = p; return *this; } T* m_pObject; };
enum ImpactResult { IR_NONE = 0 };

extern NiMatrix3 NiMatrix3_IDENTITY;
extern NiPoint3 NiPoint3_ZERO;

inline void Assign(NiPoint3& d, const NiPoint3& s) { d.x = s.x; d.y = s.y; d.z = s.z; }
class MissileProjectile : public Projectile
{
public:
    MissileProjectile();
    NiMatrix3 DismemberedLimbRotation;      // 0x270
    NiPoint3 DismemberedLimbOffset;         // 0x2a0
    NiPointer<bhkNPCollisionObject> spModelCollision; // 0x2b0
    ImpactResult eImpactResult;             // 0x2b8
    bool bWaitingToInitialize3D;            // 0x2bc
    bool bDeferProcessImpale;               // 0x2bd
};

MissileProjectile::MissileProjectile()
    : DismemberedLimbRotation(NiMatrix3_IDENTITY)
{
    Assign(DismemberedLimbOffset, NiPoint3_ZERO);
    spModelCollision = 0; eImpactResult = IR_NONE; bWaitingToInitialize3D = false; bDeferProcessImpale = false;
    cFormType = 0x42;
}
}   // namespace f4m_140fc3130

// @f4 0x140fc3390
// MissileProjectile::~MissileProjectile   missileprojectile.cpp:102
namespace f4m_140fc33a0 {
// src: RTTI (FlameProjectile vtables: TESForm, BSHandleRefObject, event sinks, IAnimationGraphManagerHolder,
// IKeywordFormBase, ActorValueOwner)
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BGSInventoryListEvent { struct Event; };

class TESForm
{
public:
    virtual void FormSlot0() = 0;
    char pad08[0x1a - 8];
    uint8_t formType;                   // 0x1a
    char pad1b[0x20 - 0x1b];
};

class BSHandleRefObject
{
public:
    virtual void RefSlot0() = 0;
    uint32_t refCount;                  // 0x28
    uint32_t pad2c;
};

template <class Event>
class BSTEventSink
{
public:
    virtual void SinkSlot0() = 0;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void HolderSlot0() = 0;
};

class IKeywordFormBase
{
public:
    virtual void KeywordSlot0() = 0;
};

class ActorValueOwner
{
public:
    virtual void ValueSlot0() = 0;
};

class Projectile_FUN_140fc9df0 : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner
{
public:
    ~Projectile_FUN_140fc9df0() throw();
    char pad60[0xe0 - 0x60];
    void* data0e0;                      // 0xe0
    char pade8[0x2b0 - 0xe8];
};

struct Counted_140fc33a0
{
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;             // 0x08
};

struct Settings_140fc33a0
{
    char pad00[0xc0];
    uint32_t flags;                     // 0xc0
    bool IsBit8() const { return (flags >> 8) & 1; }
};

struct Owner_140fc33a0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Notify(void* item);    // 0x1e8
};

struct Item_140fc33a0
{
    char pad00[0x28];
    Owner_140fc33a0* owner;             // 0x28
};

class MissileProjectile;
extern const char FixedStrings_strPinnedLimb[];
Settings_140fc33a0* Projectile_GetProjectileBase(Projectile_FUN_140fc9df0* self) throw();
void* TESObjectREFR_Get3D(Projectile_FUN_140fc9df0* self) throw();
Item_140fc33a0* BSUtilities_GetObjectByName(void* owner, const char* name, bool a, bool b) throw();
void TESObjectREFR_Predestroy(Projectile_FUN_140fc9df0* self) throw();

class MissileProjectile : public Projectile_FUN_140fc9df0
{
public:
    virtual ~MissileProjectile() throw();
    Counted_140fc33a0* held;            // 0x2b0
};

MissileProjectile::~MissileProjectile() throw()
{
    Settings_140fc33a0* settings = Projectile_GetProjectileBase(this);
    if (settings->IsBit8())
    {
        if (TESObjectREFR_Get3D(this))
        {
            bool one = true;
            Item_140fc33a0* item = BSUtilities_GetObjectByName(TESObjectREFR_Get3D(this), FixedStrings_strPinnedLimb, one, one);
            if (item)
                item->owner->Notify(item);
        }
    }
    TESObjectREFR_Predestroy(this);
    Counted_140fc33a0* p = held;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        p->Destroy();
}
}   // namespace f4m_140fc33a0

// @f4 0x140fc3480
// MissileProjectile::IsMissileProjectile   missileprojectile.cpp:119
namespace f4m_140fc3490 {
class ArrowProjectile;

bool MissileProjectile_IsMissileProjectile(const ArrowProjectile*)
{
    return true;
}
}   // namespace f4m_140fc3490

// @f4 0x140fc3490
// MissileProjectile::Process3D   missileprojectile.cpp:150
namespace f4m_140fc34a0 {
// src: RTTI (NiRTTI: a name and the parent class's RTTI)
struct NiRTTI_140fc34a0
{
    const char*             name;   // 0x00
    const NiRTTI_140fc34a0* parent; // 0x08
};

extern const NiRTTI_140fc34a0 NiNode_ms_RTTI; // the RTTI the object must derive from

// src: modding community (NiObject: GetRTTI is virtual slot 2)
struct NiObject_140fc34a0
{
    virtual void unk00();
    virtual void unk01();
    virtual const NiRTTI_140fc34a0* GetRTTI() const; // slot 2
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk2A();
    virtual void unk2B();
    virtual void unk2C();
    virtual void Update(uint32_t flags); // slot 45
};

// The reference whose 3D is checked.
struct Reference_140fc34a0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk2A();
    virtual void unk2B();
    virtual void unk2C();
    virtual void unk2D();
    virtual void unk2E();
    virtual void unk2F();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk3A();
    virtual void unk3B();
    virtual void unk3C();
    virtual void unk3D();
    virtual void unk3E();
    virtual void unk3F();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk4A();
    virtual void unk4B();
    virtual void unk4C();
    virtual void unk4D();
    virtual void unk4E();
    virtual void unk4F();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52();
    virtual void unk53();
    virtual void unk54();
    virtual void unk55();
    virtual void unk56();
    virtual void unk57();
    virtual void unk58();
    virtual void unk59();
    virtual void unk5A();
    virtual void unk5B();
    virtual void unk5C();
    virtual void unk5D();
    virtual void unk5E();
    virtual void unk5F();
    virtual void unk60();
    virtual void unk61();
    virtual void unk62();
    virtual void unk63();
    virtual void unk64();
    virtual void unk65();
    virtual void unk66();
    virtual void unk67();
    virtual void unk68();
    virtual void unk69();
    virtual void unk6A();
    virtual void unk6B();
    virtual void unk6C();
    virtual void unk6D();
    virtual void unk6E();
    virtual void unk6F();
    virtual void unk70();
    virtual void unk71();
    virtual void unk72();
    virtual void unk73();
    virtual void unk74();
    virtual void unk75();
    virtual void unk76();
    virtual void unk77();
    virtual void unk78();
    virtual void unk79();
    virtual void unk7A();
    virtual void unk7B();
    virtual void unk7C();
    virtual void unk7D();
    virtual void unk7E();
    virtual void unk7F();
    virtual void unk80();
    virtual void unk81();
    virtual void unk82();
    virtual void unk83();
    virtual void unk84();
    virtual void unk85();
    virtual void unk86();
    virtual void unk87();
    virtual void unk88();
    virtual void unk89();
    virtual void unk8A();
    virtual void unk8B();
    virtual NiObject_140fc34a0* Get3D() const; // slot 140

    void MissileProjectile_Process3D();
};

// Updates the reference's 3D when it derives from the wanted class.
void Reference_140fc34a0::MissileProjectile_Process3D()
{
    NiObject_140fc34a0* object = Get3D();
    if (object)
    {
        for (const NiRTTI_140fc34a0* rtti = object->GetRTTI(); rtti; rtti = rtti->parent)
        {
            if (rtti == &NiNode_ms_RTTI)
            {
                object->Update(0);
                return;
            }
        }
    }
}
}   // namespace f4m_140fc34a0

// @f4 0x140fc4310
// MissileProjectile::InitHavok   missileprojectile.cpp:999
namespace f4m_140fc4320 {
// src: PC_PDB_2019 0x140fc4320

class NiAVObject;

class bhkNPCollisionObject
{
public:
	void** __vtbl;
	volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
	T* m_pObject;
};

namespace bhkUtilFunctions
{
	bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

class Projectile
{
public:
	virtual void InitHavok();

	char pad0[0x270 - 8];
};
static_assert(sizeof(Projectile) == 0x270, "Projectile size");

class MissileProjectile : public Projectile
{
public:
	char pad270[0x2B0 - 0x270];
	NiPointer<bhkNPCollisionObject> spModelCollision; // 0x2B0
	uint32_t eImpactResult;                             // 0x2B8
	bool bWaitingToInitialize3D;                        // 0x2BC
	bool bDeferProcessImpale;                           // 0x2BD
	char pad2BE[0x2C0 - 0x2BE];

protected:
	virtual void InitHavok();
};
static_assert(sizeof(MissileProjectile) == 0x2C0, "MissileProjectile size");

// src: PC_PDB_2019 0x140fc4320
void MissileProjectile::InitHavok()
{
	NiAVObject* pNode = ((NiAVObject* (*)(MissileProjectile*))(*(void***)this)[0x460 / 8])(this);
	if (pNode && !spModelCollision.m_pObject)
	{
		bhkNPCollisionObject* pCollision =
			bhkUtilFunctions::FindFirstCollisionObject(pNode);

		bhkNPCollisionObject* pOld = spModelCollision.m_pObject;
		if (pOld != pCollision)
		{
			if (pCollision)
				_InterlockedIncrement(&pCollision->m_uiRefCount);
			spModelCollision.m_pObject = pCollision;
			if (pOld)
			{
				if (!_InterlockedDecrement(&pOld->m_uiRefCount))
					((void (*)(bhkNPCollisionObject*))(*(void***)pOld)[1])(pOld);
			}
		}
	}

	Projectile::InitHavok();
}
}   // namespace f4m_140fc4320

// @f4 0x140fc4380
// MissileProjectile::DetachHavok   missileprojectile.cpp:993
namespace f4m_140fc4390 {
void Projectile_DetachHavok();

void MissileProjectile_DetachHavok(void)
{
    Projectile_DetachHavok();
    return;
}
}   // namespace f4m_140fc4390

// @f4 0x140fc4390
// MissileProjectile::InitializeImpl   missileprojectile.cpp:133
namespace f4m_140fc43a0 {
class ArrowProjectile;

// src: RTTI (slot 226 of ArrowProjectile's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MissileProjectile_InitializeImpl(ArrowProjectile* object)
{
}
}   // namespace f4m_140fc43a0

// @f4 0x140fc43a0
// MissileProjectile::GetKillOnCollision   missileprojectile.cpp:123
namespace f4m_140fc43b0 {
struct Object;

struct Object
{
	char pad00[0x120];
	unsigned int u120;
	char pad124[0x13c];
	unsigned __int64 u260;
	char pad268[0x50];
	unsigned int u2b8;
};



unsigned char MissileProjectile_GetKillOnCollision(Object* apThis)
{
	if (apThis->u2b8 == 1)
	{
	unsigned __int64 v0 = apThis->u260 >> 0x26;
	if (!((unsigned char)(v0) & 1) || apThis->u120 >= 3)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140fc43b0

// @f4 0x140fc43d0
// MissileProjectile::GetAllowMovement   missileprojectile.cpp:127
namespace f4m_140fc43e0 {
struct Object;

struct Object
{
	char pad00[0x2b8];
	unsigned int u2b8;
};

unsigned char Projectile_GetAllowMovement();

unsigned char MissileProjectile_GetAllowMovement(Object* apThis)
{
	unsigned char r0 = Projectile_GetAllowMovement();
	if (!(unsigned char)r0)
	{
	if (apThis->u2b8 != 3)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace f4m_140fc43e0

// @f4 0x140fc46b0
// MissileProjectile::Handle3DLoaded   missileprojectile.cpp:138
namespace f4m_140fc46c0 {
uint64_t MissileProjectile_Handle3DLoaded(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x260);
    *reinterpret_cast<uint64_t*>(arg1 + 0x260) = ((value1 & 0xffffffffffffdfd4ULL) | 0x8040);
    return ((value1 & 0xffffffffffffdfd4ULL) | 0x8040);
}
}   // namespace f4m_140fc46c0

// @f4 0x140fc46e0
// MissileProjectile::SaveGame   missileprojectile.cpp:882
namespace f4m_140fc46f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x270];
    unsigned char m270;
    uint8_t pad271[0x2f];
    float m2a0;
    float m2a4;
    float m2a8;
    uint8_t pad2ac[0xc];
    unsigned char m2b8;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
    unsigned int m10;
    int m14;
};

struct Object3
{
    float m0;
    float m4;
    float m8;
};

extern "C" void Projectile_SaveGame(void*, void*);
extern "C" void BGSSaveGameBuffer_SaveData(void*, void*, unsigned int, unsigned int);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void*, unsigned int);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void*, void*, unsigned int, unsigned int, unsigned int);

void MissileProjectile_SaveGame(Object* apArg1, Object2* apArg2)
{
    Projectile_SaveGame(apArg1, apArg2);
    BGSSaveGameBuffer_SaveData(apArg2, &apArg1->m270, 0x30, 0);
    unsigned int newSize = apArg2->m14 + 0xc;
    float x = apArg1->m2a0;
    float y = apArg1->m2a4;
    float z = apArg1->m2a8;
    if (newSize > apArg2->m10)
    {
        BGSSaveGameBuffer_ExpandBuffer(apArg2, newSize);
    }
    unsigned int oldSize = apArg2->m14;
    Object3* dst = (Object3*)((uint8_t*)apArg2->m8 + oldSize);
    (&dst->m0)[0] = x;
    (&dst->m4)[0] = y;
    (&dst->m8)[0] = z;
    (&apArg2->m14)[0] = newSize;
    BGSSaveGameBuffer_SaveDataEndian(apArg2, &apArg1->m2b8, 4, 4, 0);
}
}   // namespace f4m_140fc46f0

// @f4 0x140fc47b0
// MissileProjectile::LoadGame   missileprojectile.cpp:892
namespace f4m_140fc47c0 {
struct SaveStream;
struct Projectile;

struct ProjectileLoadState
{
    uint8_t stateBlock[48];
    float position[3];
    float velocity[3];
    uint32_t stateFlags;
};

void Projectile_LoadGame(Projectile* projectile, SaveStream* stream);
void BGSLoadGameBuffer_LoadData(SaveStream* stream, void* destination, uint32_t size);
void BGSLoadGameBuffer_LoadDataEndian(SaveStream* stream, void* destination, uint32_t size, uint32_t alignment);

struct Projectile
{
    ProjectileLoadState& LoadState()
    {
        const size_t stateOffset = 0x270;
        return *reinterpret_cast<ProjectileLoadState*>(reinterpret_cast<char*>(this) + stateOffset);
    }

    void MissileProjectile_LoadGame(SaveStream* stream);
};

void Projectile::MissileProjectile_LoadGame(SaveStream* stream)
{
    Projectile_LoadGame(this, stream);
    ProjectileLoadState& state = LoadState();
    BGSLoadGameBuffer_LoadData(stream, state.stateBlock, sizeof(state.stateBlock));
    BGSLoadGameBuffer_LoadDataEndian(stream, state.position, sizeof(state.position), sizeof(state.position[0]));
    BGSLoadGameBuffer_LoadDataEndian(stream, &state.stateFlags, sizeof(state.stateFlags), sizeof(state.stateFlags));
}
}   // namespace f4m_140fc47c0

// @f4 0x140fc4820
// MissileProjectile::InitLoadGame   missileprojectile.cpp:903
namespace f4m_140fc4830 {
void Projectile_InitLoadGame();

void MissileProjectile_InitLoadGame(void)
{
    Projectile_InitLoadGame();
    return;
}
}   // namespace f4m_140fc4830

// @f4 0x140fc4830
// MissileProjectile::FinishLoadGame   missileprojectile.cpp:910
namespace f4m_140fc4840 {
// Finishes loading a missile from a save: the projectile's own part, then either continues once its 3D exists or
// marks it as waiting for its 3D.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSLoadFormBuffer;
class NiAVObject;

// src: RTTI (Projectile); slots 0x10-0x458 are not used here and are named by their offsets.
class Projectile
{
public:
    virtual ~Projectile();
    virtual void unknownVirtual008();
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
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual NiAVObject* Get3D() const;                   // src: CommonLibF4 TESObjectREFRs.h, slot 8C

    void Projectile_FinishLoadGame(BGSLoadFormBuffer* buffer);       // Projectile::FinishLoadGame, the base class's own

    unsigned char unknown008[0x2B4];
    bool waitingToInitialize3D;                          // src: CommonLibF4 Projectiles.h
};

// src: RTTI (MissileProjectile)
class MissileProjectile : public Projectile
{
public:
    void MissileProjectile_FinishLoadGame(BGSLoadFormBuffer* buffer);
    void MissileProjectile_Initialize3D();
};

void MissileProjectile::MissileProjectile_FinishLoadGame(BGSLoadFormBuffer* buffer)
{
    Projectile::Projectile_FinishLoadGame(buffer);
    if (Get3D())
        MissileProjectile_Initialize3D();
    else
        waitingToInitialize3D = true;
}
}   // namespace f4m_140fc4840

// @f4 0x140fc4870
// MissileProjectile::Revert   missileprojectile.cpp:922
namespace f4m_140fc4880 {
// src: PC_PDB_2019 0x140fc4880 (declaration types; members are read and written at byte offsets)

extern uint8_t FixedStrings_strPinnedLimb[];
uint8_t* BSUtilities_GetObjectByName(uint8_t*, uint8_t*, bool, bool);
void Projectile_Revert(uint8_t*, uint8_t*);

void MissileProjectile_Revert(uint8_t* self, uint8_t* a1)
{
    uint64_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t r3;
    uint8_t* t4;
    uint64_t t5;
    uint64_t r6;
    uint8_t* t7;
    uint8_t* r8;
    Projectile_Revert(self, a1);
    t0 = *(uint64_t*)(self);
    *(uint32_t*)(self + 0x2b8) = 0;
    r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x460))(self);
    if ((r1 != (uint64_t)0)) {
        t2 = *(uint64_t*)(self);
        r3 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t2 + 0x460))(self);
        t4 = *(uint8_t**)((uint8_t*)(uint8_t*)t2 + 0x460);
        t5 = *(uint64_t*)((uint8_t*)(uint8_t*)r3);
        r6 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x20))(r3);
        t7 = *(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x20);
        if ((r6 != (uint64_t)0)) {
            r8 = BSUtilities_GetObjectByName((uint8_t*)r6, FixedStrings_strPinnedLimb, true, true);
            if (((uint64_t)r8 != (uint64_t)0)) {
                ((void (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)r6) + 0x1e8))(r6, r8);
                return;
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_140fc4880

// @f4 0x140fc4900
// MissileProjectile::ShouldReorient   missileprojectile.cpp:955
namespace f4m_140fc4910 {
// The object reached through the projectile's slot at +0xe0.  src: reasoned name
struct Node
{
    uint8_t  pad000[0xc0];
    uint32_t fieldc0;   // +0xc0
};

// Returns the object that holds the flags.  src: reasoned name
extern "C" Node* Projectile_GetProjectileBase(void* self);

// Tests the flag at bit 13.  src: reasoned name
bool MissileProjectile_ShouldReorient(void* self)
{
    return ((Projectile_GetProjectileBase(self)->fieldc0 & 0x2000) >> 13) ? true : false;
}
}   // namespace f4m_140fc4910

// @f4 0x140fc4a70
// MissileProjectile::Initialize3D   missileprojectile.cpp:934
namespace f4m_140fc4a80 {
class BGSProjectile
{
public:
    uint64_t unk00[24];
    uint32_t flags; // 0xc0
};

class bhkNPCollisionObject;

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

class TESObjectREFR
{
public:
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
    uint8_t pad1b[5];
    BSHandleRefObject handleRef; // 0x20
};

template <class T>
struct NiPointerHolder
{
    T* ptr;

    void Release()
    {
        ptr->handleRef.DecRefCount();
    }
};

struct ImpactData
{
    uint8_t unk00[0x20];
    uint32_t collideeHandle; // 0x20
};

struct GlobalState
{
    uint8_t unk00[0x360];
    uint32_t flags; // 0x360
};

extern GlobalState* pSaveLoadGame;

bool BSPointerHandleManagerInterface_GetSmartPointer(uint32_t& handle, TESObjectREFR*& outRef);

class Projectile
{
public:
    BGSProjectile* GetProjectileBase() const;

    uint8_t unk00[0x110];
    ImpactData* impactsData; // 0x110
    uint32_t impactsCapacity; // 0x118
    uint32_t pad11c;
    uint32_t impactsSize; // 0x120
    uint8_t unk124[0x2b8 - 0x124];
};

class MissileProjectile : public Projectile
{
public:
    int32_t eImpactResult; // 0x2b8
    bool bWaitingToInitialize3D; // 0x2bc
    bool bDeferProcessImpale; // 0x2bd

protected:
    void MakeClutter(bhkNPCollisionObject* collision);
    void ProcessImpale();
    void ProcessStick();
    void Initialize3D();
};

// src: PC_PDB_2019 0x140fc4a80
void MissileProjectile::Initialize3D()
{
    BGSProjectile* base = GetProjectileBase();
    if ((static_cast<uint8_t>(base->flags >> 8) & 1) != 0 && impactsSize != 0)
    {
        if (eImpactResult == 3 || eImpactResult == 4)
        {
            TESObjectREFR* spcollidee = 0;
            BSPointerHandleManagerInterface_GetSmartPointer(impactsData->collideeHandle, spcollidee);
            NiPointerHolder<TESObjectREFR> collidee = { spcollidee };
            if (collidee.ptr)
            {
                TESObjectREFR* actor = (collidee.ptr->formType == 0x41) ? collidee.ptr : 0;
                if (actor)
                {
                    ProcessImpale();
                }
                collidee.Release();
            }
        }
    }

    if (eImpactResult == 4)
    {
        ProcessStick();
    }

    if (eImpactResult == 2 || eImpactResult == 4)
    {
        if (bWaitingToInitialize3D || (static_cast<uint8_t>(pSaveLoadGame->flags >> 1) & 1) != 0)
        {
            MakeClutter(0);
        }
    }
}
}   // namespace f4m_140fc4a80

// @f4 0x140fc6240
// <lambda_1b581aab217cf50e9fb30b840b1365f0>::operator()   aiprocess.h:1380
namespace f4m_140fc6250 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_1b581aab_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140fc6250

// @f4 0x140fc6270
// <lambda_f64e8a9a4e7a01d4372a0c0dcafb4cf0>::operator()   aiprocess.h:1395
namespace f4m_140fc6280 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_f64e8a9a_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140fc6280

// @f4 0x140fc6430
// <lambda_818033a2c8d1cc816a989941c113bcf0>::operator()   missileprojectile.cpp:859
namespace f4m_140fc6440 {
// src: reasoned (a save stream with a 32-bit writer in slot 48)
class Stream_140fc6440
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void WriteUInt32(uint32_t value); // slot 48
};

void bhkNPCollisionObject_GetCollisionFilterInfo(Stream_140fc6440* stream, uint16_t* version); // reads the stream's version

// src: reasoned
struct Record_140fc6440
{
    int32_t lambda_818033a2_op_call(Stream_140fc6440* stream);

    uint32_t id; // 0x00
};

// Writes the id in the high half and the stream version in the low half.
int32_t Record_140fc6440::lambda_818033a2_op_call(Stream_140fc6440* stream)
{
    uint32_t value;
    bhkNPCollisionObject_GetCollisionFilterInfo(stream, reinterpret_cast<uint16_t*>(&value));
    value = (uint16_t)value | (id << 16);
    stream->WriteUInt32(value);
    return 0;
}
}   // namespace f4m_140fc6440

// @f4 0x140fc6490
// <lambda_bb802312ebf82b0b94df5e3502418d14>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fc64a0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_bb802312_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc64a0

// @f4 0x140fc6510
// <lambda_8f4f55edd3a2194aeb9f6265f83ef8b0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fc6520 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8f4f55ed_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc6520

// @f4 0x140fc65a0
// <lambda_4e089376bb0132f05438f4221f2a280f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fc65b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140fc65b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140fc65b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140fc65b0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140fc65b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4e089376_op_call(void* context, Entry140fc65b0** item)
{
    EntryManager140fc65b0* manager = DAT_1438ccfd0;
    Entry140fc65b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140fc65b0

// @f4 0x140fc65f0
// <lambda_4e089376bb0132f05438f4221f2a280f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fc6600 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4e089376(ManagedObject* const& object)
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
}   // namespace f4m_140fc6600

// @f4 0x140fc6670
// <lambda_08daad811a72b15da21f140956887202>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fc6680 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_08daad81_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fc6680

// @f4 0x140fc6690
// <lambda_08daad811a72b15da21f140956887202>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fc66a0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_08daad81(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fc66a0

// @f4 0x140fc6740
// <lambda_1bb93d4be4cd9d0cc69117c07cb10809>::operator()   aiprocess.h:1441
namespace f4m_140fc6750 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_1bb93d4b_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140fc6750

// @f4 0x140fc6780
// <lambda_3550a7cfbc59dd72e746465a0252aa7b>::operator()   aiprocess.h:1453
namespace f4m_140fc6790 {
void BSTArray_Add_2(void* apArg1);

int lambda_3550a7cf_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140fc6790

// @f4 0x140fc67c0
// <lambda_ef89354e289612b9ba1873ba451942df>::operator()   aiprocess.h:1441
namespace f4m_140fc67d0 {
struct Form_140fc67d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140fc67d0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140fc67d0** form);

struct Functor_140fc67d0
{
    const uint8_t* formType;
    Collector_140fc67d0** collector;

    uint32_t operator()(Form_140fc67d0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_ef89354e_op_call(Functor_140fc67d0* self, Form_140fc67d0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140fc67d0

// @f4 0x140fc67f0
// Find<Projectile::ImpactData,<lambda_cad4cac8440dfd4015f9e1cbed630f10>,BSTArrayHeapAllocator,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:197
namespace f4m_140fc6800 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt20Stride60FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 24 + 8] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140fc6800

// @f4 0x140fc6a10
// BSVisit::TraverseScenegraphNPCollision<<lambda_818033a2c8d1cc816a989941c113bcf0> >   bsnodevisitation.h:241
namespace f4m_140fc6a20 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_818033a2_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_818033a2_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140fc6a20

// @f4 0x140fc6bd0
// MissileProjectile::`scalar deleting destructor'
namespace f4m_140fc6be0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MissileProjectile;

void MissileProjectile_dtor(MissileProjectile* object);  // MissileProjectile's destructor

// src: RTTI (slot 0 of MissileProjectile's vtable, .?AVMissileProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MissileProjectile* object, unsigned int flags)
{
    MissileProjectile_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fc6be0

// @f4 0x142ab5770
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab5780 {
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
}   // namespace f4m_142ab5780

// @f4 0x142ab57a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab57b0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab57b0

// @f4 0x142ab57b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab57c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab57c0

// @f4 0x142ab57c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142ab57d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab57d0

// @f4 0x142ab57d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab57e0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab57e0

// @f4 0x142ab57e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab57f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab57f0

// @f4 0x142ab57f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ab5800 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ab5800

// @f4 0x142ab5800
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab5810 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142ab5810

// @f4 0x142ab5810
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab5820 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab5820

// @f4 0x142ab5830
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab5840 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab5840

// @f4 0x142ab5850
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142ab5860 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142ab5860

// @f4 0x142ab5870
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab5880 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab5880

// @f4 0x142ab5880
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab5890 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab5890

// @f4 0x142ab58a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab58b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab58b0

// @f4 0x142ab58c0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab58d0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab58d0

// @f4 0x142ab58e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab58f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab58f0

// @f4 0x142ab5900
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab5910 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab5910

// @f4 0x142ab5920
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab5930 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6e94;
extern float DAT_145ad6e98;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6e94 = fBS2HkScaleSC_f;
    DAT_145ad6e98 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab5930

// @f4 0x142ab5950
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab5960 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad6e84;
extern float DAT_145ad6e88;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad6e84 = fHk2BSScaleSC;
    DAT_145ad6e88 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab5960

// @f4 0x142be8a20
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be8a30 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142be8a30

// @f4 0x142be8a80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be8a90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be8a90

// @f4 0x142be8a90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142be8aa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be8aa0

// @f4 0x142be8aa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be8ab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be8ab0

// @f4 0x142be8ab0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be8ac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be8ac0

// @f4 0x142be8ac0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be8ad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be8ad0

// @f4 0x142be8ad0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be8ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142be8ae0
