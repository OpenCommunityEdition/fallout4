#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "NiAVObject.h"
#include <cstdlib>
#include <cstring>
#include <new>

// @f4 0x140fa2da0
// BarrierProjectile::BarrierProjectile   barrierprojectile.cpp:53
namespace f4m_140fa2db0 {
// src: PC_PDB_2019 0x140fa2db0
// BarrierProjectile::BarrierProjectile() (Game/AI/Combat/BarrierProjectile.cpp): builds the projectile, clears
// the barrier width and the collision list, and tags the form with the barrier projectile form type.

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* base) throw();                 // BSTArrayBase::BSTArrayBase

// src: RTTI (base classes and their subobject offsets in TESObjectREFR)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();

    void* sourceFiles;              // 08
    uint32_t formFlags;             // 10
    uint32_t formID;                // 14
    uint16_t inGameFormFlags;       // 18
    uint8_t formType;               // 1A
};

class BSHandleRefObject : public NiRefObject
{
public:
    virtual ~BSHandleRefObject();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

// src: RTTI (TESObjectREFR base order)
class TESObjectREFR :
    public TESForm,                                          // 00
    public BSHandleRefObject,                                // 20
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,       // 30
    public BSTEventSink<BSAnimationGraphEvent>,              // 38
    public BSTEventSink<BGSInventoryListEvent::Event>,       // 40
    public IAnimationGraphManagerHolder,                     // 48
    public IKeywordFormBase,                                 // 50
    public ActorValueOwner                                   // 58
{
public:
    virtual ~TESObjectREFR();
};

// src: PC_PDB_2019 (Projectile, 0x270 bytes)
class Projectile : public TESObjectREFR
{
public:
    Projectile();
    virtual ~Projectile();

    char unk060[0x270 - 0x60];
};

// src: PC_PDB_2019 (BarrierProjectile)
class BarrierProjectile : public Projectile
{
public:
    struct CollisionData;

    // BSTArray<CollisionData, BSTArrayHeapAllocator>: the allocator part, then the shared base
    struct CollisionDataAllocator : public BSTArrayHeapAllocator
    {
        CollisionDataAllocator() { BSTArrayHeapAllocator_ctor(this); }
    };

    struct CollisionDataArrayBase : public BSTArrayBase
    {
        CollisionDataArrayBase() { BSTArrayBase_ctor(this); }
    };

    struct CollisionDataArray : public CollisionDataAllocator, public CollisionDataArrayBase
    {
    };

    BarrierProjectile();
    virtual ~BarrierProjectile();

    float fWidth;                        // 270
    CollisionDataArray CollisionDataA;   // 278
};

BarrierProjectile::BarrierProjectile() : fWidth(0.0f)
{
    formType = 0x48;   // barrier projectile form type
}
}   // namespace f4m_140fa2db0

// @f4 0x140fa2e50
// BarrierProjectile::BarrierProjectile   barrierprojectile.cpp:60
namespace f4m_140fa2e60 {
extern void* DAT_142d529e8[];    // ??_7BarrierProjectile@@6B@
extern void* DAT_142d53140[]; // the vtables of the secondary bases
extern void* DAT_142d53158[];
extern void* DAT_142d53170[];
extern void* DAT_142d53188[];
extern void* DAT_142d531a8[];
extern void* DAT_142d53280[];
extern void* DAT_142d532a8[];
extern float DAT_14372d328;   // the scale applied to the strength

void BSTArrayHeapAllocator_ctor(void* allocator); // BSTArrayHeapAllocator constructor
void BSTArrayBase_ctor(void* base);      // BSTArrayBase constructor

// src: RTTI
class BarrierProjectile
{
public:
    BarrierProjectile* BarrierProjectile_ctor(void* data, int32_t strength);
    void               Projectile_ctor(void* data); // the Projectile constructor
    void               TESObjectREFR_SetAngleOnReferenceX(float value);

    void**  vtable;        // 0x000
    uint8_t unk008[0x12];
    uint8_t formType;      // 0x01A
    uint8_t unk01B[5];
    void**  vtable20;      // 0x020
    uint64_t unk028;
    void**  vtable30;      // 0x030
    void**  vtable38;      // 0x038
    void**  vtable40;      // 0x040
    void**  vtable48;      // 0x048
    void**  vtable50;      // 0x050
    void**  vtable58;      // 0x058
    uint8_t unk060[0x210];
    float   strength;      // 0x270
    uint32_t unk274;
    uint8_t collisionBlock[0x10]; // 0x278
    uint8_t collisionSize[0x10];  // 0x288
};

// Constructor: the projectile part, this class's vtables, the scaled strength, the empty collision array, form
// type 0x48.
BarrierProjectile* BarrierProjectile::BarrierProjectile_ctor(void* data, int32_t value)
{
    Projectile_ctor(data);
    vtable = DAT_142d529e8;
    vtable20 = DAT_142d53140;
    vtable30 = DAT_142d53158;
    vtable38 = DAT_142d53170;
    vtable40 = DAT_142d53188;
    vtable48 = DAT_142d531a8;
    vtable50 = DAT_142d53280;
    vtable58 = DAT_142d532a8;
    strength = (float)value * DAT_14372d328;
    BSTArrayHeapAllocator_ctor(collisionBlock);
    BSTArrayBase_ctor(collisionSize);
    formType = 0x48;
    TESObjectREFR_SetAngleOnReferenceX(0.0f);
    return this;
}
}   // namespace f4m_140fa2e60

// @f4 0x140fa3300
// BarrierProjectile::InitHavok   barrierprojectile.cpp:212
namespace f4m_140fa3310 {
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;

    NiTransform() : m_fScale(1.0f) {}
};

class bhkWorld;
struct NiNode;

struct TESObjectCELL
{
    bhkWorld* GetHavokWorld();
};

struct NiAVObject
{
    virtual void niav_slot00() {}
    virtual void niav_slot01() {}
    virtual void niav_slot02() {}
    virtual void niav_slot03() {}
    virtual NiNode* IsNode() { return 0; }
};

struct HavokExtraData
{
    void* vtable;
    uint64_t refCountAndName;
    void* nextExtra;
    uint32_t flags;
};

struct LOADED_REF_DATA
{
    void* handleListHead;
    void* spData3D;
    void* pCurrentWaterType;
    float fRelevantWaterHeight;
    float fCachedRadius;
    uint16_t iFlags;
    int16_t iUnderwaterCount;
};

struct InitHavokTagCreator
{
    InitHavokTagCreator() {}
};

extern "C" HavokExtraData* NiObjectNET_GetOrCreateExtraData(NiAVObject* obj, const void* tag, const InitHavokTagCreator& creator);
extern "C" uint8_t BSXFlags_TagS[];

struct TESObjectREFR
{
    uint64_t formField08;
    uint64_t formField10;
    uint64_t formField18;
    uint64_t formField20;
    uint64_t formField28;
    uint64_t formField30;
    uint64_t formField38;
    uint64_t formField40;
    uint64_t formField48;
    uint64_t formField50;
    uint64_t formField58;
    uint64_t formField60;
    uint64_t formField68;
    uint64_t formField70;
    uint64_t formField78;
    uint64_t formField80;
    uint64_t formField88;
    uint64_t formField90;
    uint64_t formField98;
    uint64_t formFieldA0;
    uint64_t formFieldA8;
    uint64_t formFieldB0;
    TESObjectCELL* pParentCell;
    uint64_t refFieldC0;
    uint64_t refFieldC8;
    uint64_t refFieldD0;
    uint64_t refFieldD8;
    uint64_t refFieldE0;
    uint64_t refFieldE8;
    LOADED_REF_DATA* pLoadedData;

    NiMatrix3& GetOrientation(NiMatrix3& out) const;

    virtual void vslot_000() {}
    virtual void vslot_001() {}
    virtual void vslot_002() {}
    virtual void vslot_003() {}
    virtual void vslot_004() {}
    virtual void vslot_005() {}
    virtual void vslot_006() {}
    virtual void vslot_007() {}
    virtual void vslot_008() {}
    virtual void vslot_009() {}
    virtual void vslot_010() {}
    virtual void vslot_011() {}
    virtual void vslot_012() {}
    virtual void vslot_013() {}
    virtual void vslot_014() {}
    virtual void vslot_015() {}
    virtual void vslot_016() {}
    virtual void vslot_017() {}
    virtual void vslot_018() {}
    virtual void vslot_019() {}
    virtual void vslot_020() {}
    virtual void vslot_021() {}
    virtual void vslot_022() {}
    virtual void vslot_023() {}
    virtual void vslot_024() {}
    virtual void vslot_025() {}
    virtual void vslot_026() {}
    virtual void vslot_027() {}
    virtual void vslot_028() {}
    virtual void vslot_029() {}
    virtual void vslot_030() {}
    virtual void vslot_031() {}
    virtual void vslot_032() {}
    virtual void vslot_033() {}
    virtual void vslot_034() {}
    virtual void vslot_035() {}
    virtual void vslot_036() {}
    virtual void vslot_037() {}
    virtual void vslot_038() {}
    virtual void vslot_039() {}
    virtual void vslot_040() {}
    virtual void vslot_041() {}
    virtual void vslot_042() {}
    virtual void vslot_043() {}
    virtual void vslot_044() {}
    virtual void vslot_045() {}
    virtual void vslot_046() {}
    virtual void vslot_047() {}
    virtual void vslot_048() {}
    virtual void vslot_049() {}
    virtual void vslot_050() {}
    virtual void vslot_051() {}
    virtual void vslot_052() {}
    virtual void vslot_053() {}
    virtual void vslot_054() {}
    virtual void vslot_055() {}
    virtual void vslot_056() {}
    virtual void vslot_057() {}
    virtual void vslot_058() {}
    virtual void vslot_059() {}
    virtual void vslot_060() {}
    virtual void vslot_061() {}
    virtual void vslot_062() {}
    virtual void vslot_063() {}
    virtual void vslot_064() {}
    virtual void vslot_065() {}
    virtual void vslot_066() {}
    virtual void vslot_067() {}
    virtual void vslot_068() {}
    virtual void vslot_069() {}
    virtual void vslot_070() {}
    virtual void vslot_071() {}
    virtual void vslot_072() {}
    virtual void vslot_073() {}
    virtual void vslot_074() {}
    virtual void vslot_075() {}
    virtual void vslot_076() {}
    virtual void vslot_077() {}
    virtual void vslot_078() {}
    virtual void vslot_079() {}
    virtual void vslot_080() {}
    virtual void vslot_081() {}
    virtual void vslot_082() {}
    virtual void vslot_083() {}
    virtual void vslot_084() {}
    virtual void vslot_085() {}
    virtual void vslot_086() {}
    virtual void vslot_087() {}
    virtual void vslot_088() {}
    virtual void vslot_089() {}
    virtual void vslot_090() {}
    virtual void vslot_091() {}
    virtual void vslot_092() {}
    virtual void vslot_093() {}
    virtual void vslot_094() {}
    virtual void vslot_095() {}
    virtual void vslot_096() {}
    virtual void vslot_097() {}
    virtual void vslot_098() {}
    virtual void vslot_099() {}
    virtual void vslot_100() {}
    virtual void vslot_101() {}
    virtual void vslot_102() {}
    virtual void vslot_103() {}
    virtual void vslot_104() {}
    virtual void vslot_105() {}
    virtual void vslot_106() {}
    virtual void vslot_107() {}
    virtual void vslot_108() {}
    virtual void vslot_109() {}
    virtual void vslot_110() {}
    virtual void vslot_111() {}
    virtual void vslot_112() {}
    virtual void vslot_113() {}
    virtual void vslot_114() {}
    virtual void vslot_115() {}
    virtual void vslot_116() {}
    virtual void vslot_117() {}
    virtual void vslot_118() {}
    virtual void vslot_119() {}
    virtual void vslot_120() {}
    virtual void vslot_121() {}
    virtual void vslot_122() {}
    virtual void vslot_123() {}
    virtual void vslot_124() {}
    virtual void vslot_125() {}
    virtual void vslot_126() {}
    virtual void vslot_127() {}
    virtual void vslot_128() {}
    virtual void vslot_129() {}
    virtual void vslot_130() {}
    virtual void vslot_131() {}
    virtual void vslot_132() {}
    virtual void InitHavok() {}
    virtual void vslot_134() {}
    virtual void vslot_135() {}
    virtual void vslot_136() {}
    virtual void vslot_137() {}
    virtual void vslot_138() {}
    virtual void vslot_139() {}
    virtual NiAVObject* Get3D() { return 0; }
};

class BarrierProjectile : public TESObjectREFR
{
public:
    virtual void InitHavok();
};

// src: PC_PDB_2019 0x140fa3310
void BarrierProjectile::InitHavok()
{
    bhkWorld* world;
    if (pParentCell != 0)
        world = pParentCell->GetHavokWorld();
    else
        world = 0;

    NiNode* node = Get3D()->IsNode();
    if (world != 0 && node != 0)
    {
        NiTransform trn;
        GetOrientation(trn.m_Rotate);
        trn.m_fScale = 1.0f;
        HavokExtraData* extra = NiObjectNET_GetOrCreateExtraData(Get3D(), BSXFlags_TagS, InitHavokTagCreator());
        extra->flags |= 2;
    }

    if (pLoadedData != 0)
        pLoadedData->iFlags |= 1;
}
}   // namespace f4m_140fa3310

// @f4 0x140fa33b0
// BarrierProjectile::ProcessImpacts   barrierprojectile.cpp:290
namespace f4m_140fa33c0 {
// Processes the barrier's impacts through the projectile's version, then Projectile_RemoveImpacts, and clears bit 0x400000 of
// the flags; returns the projectile's result.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: RTTI (Projectile), flags after CommonLibF4 Projectiles.h
class Projectile
{
public:
    virtual ~Projectile();

    bool Projectile_ProcessImpacts();   // Projectile::ProcessImpacts (src: CommonLibF4 Projectiles.h, slot D0)
    unsigned char unknown008[0x258];
    uint64_t flags;   // 260
};

// src: RTTI (BarrierProjectile; Projectile first)
class BarrierProjectile : public Projectile
{
public:
    bool ProcessImpacts();   // src: CommonLibF4 Projectiles.h (Projectile slot D0; vtable from the f4decomp symbol map)
    void Projectile_RemoveImpacts();
};

bool BarrierProjectile::ProcessImpacts()
{
    bool result = Projectile_ProcessImpacts();
    Projectile_RemoveImpacts();
    flags &= ~0x400000ull;
    return result;
}
}   // namespace f4m_140fa33c0

// @f4 0x140fa33f0
// BarrierProjectile::UpdateImpl   barrierprojectile.cpp:96
namespace f4m_140fa3400 {
// Updates a barrier projectile: once its age reaches the lifetime its base projectile form gives, it is killed.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESObjectREFRs.h, Projectiles.h and
// TESBoundObjects.h.
// src: RTTI (TESBoundObject)
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};

struct BGSProjectileData
{
    unsigned char unknown00[0x68];
    float lifetime;
};

// src: RTTI (BGSProjectile)
class BGSProjectile : public TESBoundObject
{
public:
    unsigned char unknown008[0xB8];
    BGSProjectileData data;
};

struct OBJ_REFR
{
    unsigned char unknown00[0x20];
    TESBoundObject* objectReference;
};

// src: RTTI (Projectile)
class Projectile
{
public:
    void Projectile_Kill();   // ends the projectile (Skyrim SE counterpart: Projectile::Kill, skyrim_decomp)

    unsigned char unknown000[0xC0];
    OBJ_REFR data;
    unsigned char unknown0E8[0x13C];
    float age;
};

// src: RTTI (BarrierProjectile)
class BarrierProjectile : public Projectile
{
public:
    void BarrierProjectile_UpdateImpl(float delta);
};

void BarrierProjectile::BarrierProjectile_UpdateImpl(float delta)
{
    BGSProjectile* base = static_cast<BGSProjectile*>(data.objectReference);
    if (!(base->data.lifetime > age))
        Projectile_Kill();
}
}   // namespace f4m_140fa3400

// @f4 0x140fa3420
// BarrierProjectile::SaveGame   barrierprojectile.cpp:104
namespace f4m_140fa3430 {
// Growable byte buffer used when saving.
struct SaveBuffer
{
    void* unk00;
    uint8_t* data;      // 0x08
    uint32_t capacity;  // 0x10
    uint32_t size;      // 0x14
};

void BGSSaveGameBuffer_ExpandBuffer(SaveBuffer* buffer, uint32_t newCapacity);

struct BarrierProjectile
{
    uint8_t unk000[0x270];
    float barrierValue;  // 0x270

    void BarrierProjectile_SaveGame(SaveBuffer* buffer);
};

void Projectile_SaveGame(BarrierProjectile* projectile, SaveBuffer* buffer);

// Saves the base projectile data, then appends the barrier value.
void BarrierProjectile::BarrierProjectile_SaveGame(SaveBuffer* buffer)
{
    Projectile_SaveGame(this, buffer);
    float value = barrierValue;
    uint32_t newSize = buffer->size + sizeof(float);
    if (newSize > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    *reinterpret_cast<float*>(buffer->data + buffer->size) = value;
    buffer->size = newSize;
}
}   // namespace f4m_140fa3430

// @f4 0x140fa3480
// BarrierProjectile::LoadGame   barrierprojectile.cpp:113
namespace f4m_140fa3490 {
// Loads a barrier projectile from a save: the projectile's own state, then its width.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSLoadFormBuffer
{
public:
    void BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
};

// src: RTTI (Projectile)
class Projectile
{
public:
    void Projectile_LoadGame(BGSLoadFormBuffer* buffer);   // Projectile::LoadGame, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (BarrierProjectile); width after CommonLibF4 Projectiles.h.
class BarrierProjectile : public Projectile
{
public:
    void BarrierProjectile_LoadGame(BGSLoadFormBuffer* buffer);

    float width;
};

void BarrierProjectile::BarrierProjectile_LoadGame(BGSLoadFormBuffer* buffer)
{
    Projectile::Projectile_LoadGame(buffer);
    buffer->BGSLoadGameBuffer_LoadDataEndian(&width, sizeof(width), sizeof(width));
}
}   // namespace f4m_140fa3490

// @f4 0x140fa34c0
// BarrierProjectile::InitLoadGame   barrierprojectile.cpp:122
namespace f4m_140fa34d0 {
void Projectile_InitLoadGame();

void BarrierProjectile_InitLoadGame(void)
{
    Projectile_InitLoadGame();
    return;
}
}   // namespace f4m_140fa34d0

// @f4 0x140fa34d0
// BarrierProjectile::FinishLoadGame   barrierprojectile.cpp:129
namespace f4m_140fa34e0 {
void Projectile_FinishLoadGame();

void BarrierProjectile_FinishLoadGame(void)
{
    Projectile_FinishLoadGame();
    return;
}
}   // namespace f4m_140fa34e0

// @f4 0x140fa34e0
// BarrierProjectile::Revert   barrierprojectile.cpp:136
namespace f4m_140fa34f0 {
// Reverts a barrier projectile: the projectile's own revert, then its width goes back to zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class BGSLoadFormBuffer;

// Private stand-ins until include/ has the types.
// src: RTTI (Projectile)
class Projectile
{
public:
    void Projectile_Revert(BGSLoadFormBuffer* buffer);   // Projectile::Revert, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (BarrierProjectile); width after CommonLibF4 Projectiles.h.
class BarrierProjectile : public Projectile
{
public:
    void BarrierProjectile_Revert(BGSLoadFormBuffer* buffer);

    float width;
};

void BarrierProjectile::BarrierProjectile_Revert(BGSLoadFormBuffer* buffer)
{
    Projectile::Projectile_Revert(buffer);
    width = 0.0f;
}
}   // namespace f4m_140fa34f0

// @f4 0x140fa3690
// BarrierProjectile::GetKillOnCollision   barrierprojectile.cpp:88
namespace f4m_140fa36a0 {
class BarrierProjectile;

bool BarrierProjectile_GetKillOnCollision(const BarrierProjectile*)
{
    return false;
}
}   // namespace f4m_140fa36a0

// @f4 0x140fa3730
// <lambda_2d5b3189d2bd4de79efe450e51cbd405>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fa3740 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2d5b3189_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa3740

// @f4 0x140fa3910
// <lambda_5fdb248f6a147f0bf25f534e65244b47>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fa3920 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5fdb248f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fa3920

// @f4 0x140fa3930
// <lambda_5fdb248f6a147f0bf25f534e65244b47>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fa3940 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_5fdb248f(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fa3940

// @f4 0x140fa3a50
// <lambda_5aabf553b789304a273083c7bfa01275>::operator()   niobjectnet.h:127
namespace f4m_140fa3a60 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_5aabf553_op_call()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140fa3a60

// @f4 0x140fa3ab0
// <lambda_5aabf553b789304a273083c7bfa01275>::<helper_func_cdecl>   niobjectnet.h:127
namespace f4m_140fa3ac0 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_5aabf553()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140fa3ac0

// @f4 0x140fa3be0
// NiObjectNET::GetOrCreateExtraData<<lambda_5aabf553b789304a273083c7bfa01275> >   niobjectnet.h:107
namespace f4m_140fa3bf0 {
struct SubMap_140fa3bf0 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap_140fa3bf0* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_dtor(SubMap_140fa3bf0* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate(SubMap_140fa3bf0* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr_140fa3bf0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_140fa3bf0 {
    void* lock;
    AutoWriteLock_140fa3bf0(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock_140fa3bf0() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag_140fa3bf0 {
    uint32_t prev;
    AutoTag_140fa3bf0(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag_140fa3bf0() { etMemContextS = prev; }
};

struct Handler_140fa3bf0 {
    uint64_t unk00[4];
    SubMap_140fa3bf0* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler_140fa3bf0::Dispatch(void* a2, void* a3) {
    AutoTag_140fa3bf0 tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr_140fa3bf0(), sizeof(SubMap_140fa3bf0), 0, false);
        SubMap_140fa3bf0* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock_140fa3bf0 guard(&created->lock);
            }
            BSTArray_dtor(created);
            MemoryManager_Deallocate(GetMemMgr_140fa3bf0(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate(subMap, a2, a3);
}
}   // namespace f4m_140fa3bf0

// @f4 0x140fa3de0
// BarrierProjectile::`scalar deleting destructor'
namespace f4m_140fa3df0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BarrierProjectile;

void BarrierProjectile_dtor(BarrierProjectile* object);  // BarrierProjectile's destructor

// src: RTTI (slot 0 of BarrierProjectile's vtable, .?AVBarrierProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BarrierProjectile* object, unsigned int flags)
{
    BarrierProjectile_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fa3df0

// @f4 0x140fa3fa0
// BarrierProjectile::IsBarrierProjectile   barrierprojectile.cpp:82
namespace f4m_140fa3fb0 {
class BarrierProjectile;

bool BarrierProjectile_IsBarrierProjectile(const BarrierProjectile*)
{
    return true;
}
}   // namespace f4m_140fa3fb0

// @f4 0x140fa4050
// Projectile::RemoveImpacts   projectile.h:640
namespace f4m_140fa4060 {
void Projectile_ImpactData_dtor(uint64_t);

void Projectile_RemoveImpacts(int64_t argument1)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = *(int64_t *)(argument1 + 0x110);

  if (value1 != 0) {

    if (*(uint32_t *)(argument1 + 0x120) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x120);

      do {

        Projectile_ImpactData_dtor((uint64_t)(value1));

        value1 = value1 + 0x60;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    *(uint32_t *)(argument1 + 0x120) = 0;

  }

  *(uint64_t *)(argument1 + 0x260) = *(uint64_t *)(argument1 + 0x260) & 0xffffff7fffbfffff;

  return;

}
}   // namespace f4m_140fa4060

// @f4 0x142ab4740
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab4750 {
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
}   // namespace f4m_142ab4750

// @f4 0x142ab4770
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab4780 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab4780

// @f4 0x142ab47a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab47b0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab47b0

// @f4 0x142ab47b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ab47c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab47c0

// @f4 0x142ab47c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab47d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ab47d0

// @f4 0x142ab47e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab47f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab47f0

// @f4 0x142ab4800
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab4810 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6bf4;
extern float DAT_145ad6bf8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6bf4 = fBS2HkScaleSC_f;
    DAT_145ad6bf8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab4810

// @f4 0x142ab4830
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab4840 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad6be4;
extern float DAT_145ad6be8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad6be4 = fHk2BSScaleSC;
    DAT_145ad6be8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab4840

// @f4 0x142be82f0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be8300 {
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
}   // namespace f4m_142be8300

// @f4 0x142be8370
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be8380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be8380

// @f4 0x142be8380
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be8390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be8390

// @f4 0x142be8390
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be83a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be83a0
