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
