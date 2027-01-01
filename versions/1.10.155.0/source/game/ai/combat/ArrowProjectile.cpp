#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <cstdlib>
#include <cstring>
#include <new>

// @f4 0x140fa1f80
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fa1f90 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa1f90

// @f4 0x140fa1fd0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fa1fe0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140fa1fe0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140fa1fe0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140fa1fe0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140fa1fe0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140fa1fe0** item)
{
    EntryManager140fa1fe0* manager = DAT_1458cd0a0;
    Entry140fa1fe0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140fa1fe0

// @f4 0x140fa2020
// ArrowProjectile::ArrowProjectile   arrowprojectile.cpp:54
namespace f4m_140fa2030 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	void** pVtable20;
	char pad28[0x8];
	void** pVtable30;
	void** pVtable38;
	void** pVtable40;
	void** pVtable48;
	void** pVtable50;
	void** pVtable58;
	char pad60[0x260];
	unsigned __int64 u2c0;
};
extern void* DAT_142d51fb8[];
void MissileProjectile_ctor(Object* apThis);
extern void* DAT_142d52718[];
extern void* DAT_142d52730[];
extern void* DAT_142d52748[];
extern void* DAT_142d52760[];
extern void* DAT_142d52778[];
extern void* DAT_142d52850[];
extern void* DAT_142d52878[];

Object* ArrowProjectile_ctor(Object* apThis)
{
	MissileProjectile_ctor(apThis);
	apThis->pVtable = DAT_142d51fb8;
	apThis->u2c0 = 0;
	apThis->pVtable20 = DAT_142d52718;
	apThis->u1a = 0x43;
	apThis->pVtable30 = DAT_142d52730;
	apThis->pVtable38 = DAT_142d52748;
	apThis->pVtable40 = DAT_142d52760;
	apThis->pVtable48 = DAT_142d52778;
	apThis->pVtable50 = DAT_142d52850;
	apThis->pVtable58 = DAT_142d52878;
	return apThis;
}
}   // namespace f4m_140fa2030

// @f4 0x140fa20b0
// ArrowProjectile::ArrowProjectile   arrowprojectile.cpp:61
namespace f4m_140fa20c0 {
class ProjectileLaunchData {
public:
    char pad0[0x20];        // 0x00
    void* pShooter;         // 0x20
    char pad1[0x18];        // 0x28
    void* pFromAmmo;        // 0x40
    char pad2[0x30];        // 0x48
    void* pPoison;          // 0x78
};

class TESBoundObject {
public:
    char pad0[0x1a];        // 0x00
    unsigned char formType; // 0x1a
};

class AlchemyItem;
class MissileProjectile;
struct GlobalSettings {
    char pad0[0x360];       // 0x000
    uint32_t flags;         // 0x360
};

extern "C" {
    TESBoundObject* Projectile_HandleAmmoRefLaunch(void* self, const ProjectileLaunchData& data);
    bool TESForm_IsCreated(const void* form);
    void BGSCreatedObjectManager_IncrementRef(void* mgr, AlchemyItem* item);

    extern void* TESObjectREFR_pPlayerRefr;
    extern void* DAT_1458e32c8;
    extern GlobalSettings* pSaveLoadGame;
    extern void* DAT_1458d0788;

    extern char DAT_142d51fb8[1];
    extern char DAT_142d52718[1];
    extern char DAT_142d52730[1];
    extern char DAT_142d52748[1];
    extern char DAT_142d52760[1];
    extern char DAT_142d52778[1];
    extern char DAT_142d52850[1];
    extern char DAT_142d52878[1];
}

class MissileProjectile {
public:
    MissileProjectile(const ProjectileLaunchData& data);
};

class ArrowProjectile : public MissileProjectile {
public:
    ArrowProjectile(const ProjectileLaunchData& arLaunchData); // src: PC_PDB_2019 0x140fa20c0
private:
    void* vtable0;          // 0x000
    char pad0[0x12];        // 0x008
    unsigned char formType; // 0x01a
    char pad1[0x5];         // 0x01b
    void* vtable1;          // 0x020
    char pad2[0x8];         // 0x028
    void* vtable2;          // 0x030
    void* vtable3;          // 0x038
    void* vtable4;          // 0x040
    void* vtable5;          // 0x048
    void* vtable6;          // 0x050
    void* vtable7;          // 0x058
    char pad3[0x260];       // 0x060
    AlchemyItem* pPoison;   // 0x2c0
};

ArrowProjectile::ArrowProjectile(const ProjectileLaunchData& arLaunchData)
    : MissileProjectile(arLaunchData)
{
    vtable0 = DAT_142d51fb8;
    formType = 0x43;
    vtable1 = DAT_142d52718;
    vtable2 = DAT_142d52730;
    vtable3 = DAT_142d52748;
    vtable4 = DAT_142d52760;
    vtable5 = DAT_142d52778;
    vtable6 = DAT_142d52850;
    vtable7 = DAT_142d52878;

    void* shooter = arLaunchData.pShooter;
    if (shooter && shooter == TESObjectREFR_pPlayerRefr) {
        void* ammo = arLaunchData.pFromAmmo;
        if (ammo && ammo == DAT_1458e32c8) {
            TESBoundObject* obj = Projectile_HandleAmmoRefLaunch(this, arLaunchData);
            pPoison = (obj && obj->formType == 0x30) ? (AlchemyItem*)obj : nullptr;
        } else {
            pPoison = (AlchemyItem*)arLaunchData.pPoison;
        }
    } else {
        pPoison = (AlchemyItem*)arLaunchData.pPoison;
    }

    if (pPoison && TESForm_IsCreated(pPoison)) {
        GlobalSettings* gs = pSaveLoadGame;
        if (!gs || (((uint8_t)(gs->flags >> 1)) & 1) == 0)
            BGSCreatedObjectManager_IncrementRef(DAT_1458d0788, pPoison);
    }
}
}   // namespace f4m_140fa20c0

// @f4 0x140fa21c0
// ArrowProjectile::~ArrowProjectile   arrowprojectile.cpp:82
namespace f4m_140fa21d0 {
uint64_t MissileProjectile_dtor(uint64_t);
uint64_t TESForm_IsCreated(uint64_t);
uint64_t BGSCreatedObjectManager_DecrementRef(uint64_t, uint64_t);

extern unsigned char DAT_142d51fb8[];
extern unsigned char DAT_142d52718[];
extern unsigned char DAT_142d52730[];
extern unsigned char DAT_142d52748[];
extern unsigned char DAT_142d52760[];
extern unsigned char DAT_142d52778[];
extern unsigned char DAT_142d52850[];
extern unsigned char DAT_142d52878[];
extern uint64_t pSaveLoadGame;
extern uint64_t DAT_1458d0788;

uint64_t ArrowProjectile_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d51fb8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142d52718);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142d52730);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = reinterpret_cast<uintptr_t>(DAT_142d52748);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = reinterpret_cast<uintptr_t>(DAT_142d52760);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = reinterpret_cast<uintptr_t>(DAT_142d52778);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_142d52850);
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = reinterpret_cast<uintptr_t>(DAT_142d52878);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2c0);
    if (value9 == 0) {
        return MissileProjectile_dtor(arg1);
    }
    const uint64_t callResult1 = TESForm_IsCreated(value9);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return MissileProjectile_dtor(arg1);
    }
    const uint64_t value11 = pSaveLoadGame;
    if (value11 == 0) {
        const uint64_t value12 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2c0);
        const uint64_t value13 = DAT_1458d0788;
        const uint64_t callResult2 = BGSCreatedObjectManager_DecrementRef(value13, value12);
        return MissileProjectile_dtor(arg1);
    }
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(value11 + 0x360);
    if ((static_cast<uint8_t>((value12 >> 1)) & 1) != 0) {
        return MissileProjectile_dtor(arg1);
    }
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2c0);
    const uint64_t value14 = DAT_1458d0788;
    const uint64_t callResult2 = BGSCreatedObjectManager_DecrementRef(value14, value13);
    return MissileProjectile_dtor(arg1);
}
}   // namespace f4m_140fa21d0

// @f4 0x140fa2280
// ArrowProjectile::ProcessImpacts   arrowprojectile.cpp:181
namespace f4m_140fa2290 {
// src: RTTI (.?AVArrowProjectile@@, a Projectile); fields from this function
struct ArrowProjectileImpactView {
    uint8_t unk000[0x120];
    uint32_t unk120;     // 120
    uint8_t unk124[0x13c];
    uint64_t flags;      // 260 (bit 22 skips the impact work, bit 25 skips the notification)
    uint8_t unk268[0x50];
    uint32_t unk2B8;     // 2B8 (4 notifies)

    bool TestFlag(uint32_t bit) const throw() { return (flags >> bit) & 1; }
};

class ProjectileManager;
class ProjectileImpactManager;
extern ProjectileManager* DAT_1458d32f0;         // notified for state 4
extern ProjectileImpactManager* DAT_1458d3478;   // told about every handled impact
void Projectile_TurnOffParticles(ArrowProjectileImpactView* arrow, bool flag);                       // the projectile's impact step
void Projectile_Manager_AddWobbleControl(ProjectileManager* manager, ArrowProjectileImpactView* arrow);       // the state-4 notification
void CombatThreatMap_RemoveThreat(ProjectileImpactManager* manager, ArrowProjectileImpactView* arrow);  // the impact notification
void MissileProjectile_ProcessImpacts(ArrowProjectileImpactView* arrow);                                  // the base projectile's step

// src: RTTI (slot 208 of ArrowProjectile's vtable); the function's name is not known. Unless flag bit 22 is set or
// +0x120 is clear, runs the impact step and the notifications, then the base step.
void ArrowProjectile_ProcessImpacts(ArrowProjectileImpactView* arrow)
{
    if (!arrow->TestFlag(22) && arrow->unk120) {
        Projectile_TurnOffParticles(arrow, true);
        if (arrow->unk2B8 == 4 && !arrow->TestFlag(25)) {
            Projectile_Manager_AddWobbleControl(DAT_1458d32f0, arrow);
        }
        CombatThreatMap_RemoveThreat(DAT_1458d3478, arrow);
    }
    MissileProjectile_ProcessImpacts(arrow);
}
}   // namespace f4m_140fa2290

// @f4 0x140fa22f0
// ArrowProjectile::GetGravity   arrowprojectile.cpp:202
namespace f4m_140fa2300 {
// The gravity to fly under: the base gravity, scaled towards the unit gravity by the power (full power keeps
// the base gravity, none gives the unit value).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

extern float DAT_143728958;   // the unit gravity the arrow's power scales from

// Private stand-ins until include/ has the types; power after CommonLibF4 Projectiles.h.
// src: RTTI (Projectile)
class Projectile
{
public:
    virtual ~Projectile();
    float Projectile_GetGravity();   // the projectile's own gravity

    unsigned char unknown008[0x210];
    float power;
};

// src: RTTI (ArrowProjectile)
class ArrowProjectile : public Projectile
{
public:
    float ArrowProjectile_GetGravity();
};

float ArrowProjectile::ArrowProjectile_GetGravity()
{
    float gravity = Projectile_GetGravity();
    float unit = DAT_143728958;
    return unit - (unit - gravity) * power;
}
}   // namespace f4m_140fa2300

// @f4 0x140fa2330
// ArrowProjectile::GetPowerSpeedMult   arrowprojectile.cpp:218
namespace f4m_140fa2340 {
// src: reasoned name

void Projectile_GetPowerSpeedMult();
void* CombatFormulas_GetArrowPowerSpeedMult();

void* ArrowProjectile_GetPowerSpeedMult()
{
    Projectile_GetPowerSpeedMult();
    return CombatFormulas_GetArrowPowerSpeedMult();
}
}   // namespace f4m_140fa2340

// @f4 0x140fa2350
// ArrowProjectile::GetWeaponSpeedMult   arrowprojectile.cpp:226
namespace f4m_140fa2360 {
struct Source_140fa2360
{
    char pad[0xc8];
    float ratio;          // 0xc8
};

struct Weapon_140fa2360
{
    char pad[0x260];
    float value;          // 0x260
};

float CombatFormulas_GetArrowWeaponSpeedMult(float value, void* arg);

class ArrowProjectile
{
public:
    float ArrowProjectile_GetWeaponSpeedMult();

    char pad[0x238];
    Weapon_140fa2360* weapon;   // 0x238
    Source_140fa2360* source;   // 0x240
};

float ArrowProjectile::ArrowProjectile_GetWeaponSpeedMult()
{
    Weapon_140fa2360* w = weapon;
    if (w) {
        float value = source ? source->ratio : w->value;
        return CombatFormulas_GetArrowWeaponSpeedMult(value, w);
    }
    return 1.0f;
}
}   // namespace f4m_140fa2360

// @f4 0x140fa23a0
// ArrowProjectile::ShouldReorient   arrowprojectile.cpp:89
namespace f4m_140fa23b0 {
class ArrowProjectile;

bool ArrowProjectile_ShouldReorient(const ArrowProjectile*)
{
    return true;
}
}   // namespace f4m_140fa23b0

// @f4 0x140fa23b0
// ArrowProjectile::ShouldBeLimited   arrowprojectile.cpp:94
namespace f4m_140fa23c0 {
// Whether the projectile counts against the limit: bit 22 of its flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (Projectile); flags after CommonLibF4 Projectiles.h, with a bit test of our own
class Projectile
{
public:
    virtual ~Projectile();

    bool IsFlagSet(uint32_t bit) const { return static_cast<bool>((flags >> bit) & 1); }

    unsigned char unknown008[0x258];
    uint64_t flags;   // 260
};

// src: RTTI (ArrowProjectile)
class ArrowProjectile : public Projectile
{
public:
    bool ArrowProjectile_ShouldBeLimited() const;   // ArrowProjectile's ShouldBeLimited (src: CommonLibF4 Projectiles.h, slot DD)
};

bool ArrowProjectile::ArrowProjectile_ShouldBeLimited() const
{
    return IsFlagSet(22);
}
}   // namespace f4m_140fa23c0

// @f4 0x140fa23d0
// ArrowProjectile::PostLoad3D   arrowprojectile.cpp:241
namespace f4m_140fa23e0 {
// src: RTTI (.?AVArrowProjectile@@, a Projectile); fields from this function
struct ArrowProjectileHitView {
    uint8_t unk000[0x260];
    uint64_t flags;      // 260 (bit 22 skips the check, bit 18 is set by it)

    bool TestFlag(uint32_t bit) const throw() { return (flags >> bit) & 1; }
};

// src: reasoned layout from this function: the object hit (slot 4 gives the value passed on)
class ArrowHitObject {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void* v04();
};

extern float DAT_143728970;  // the threshold
void Projectile_PostLoad3D(ArrowProjectileHitView* arrow, ArrowHitObject* object);  // the base projectile's step
void TESObjectREFR_CullAddonNodes(void* value, bool flag);                                 // applied to the hit object's value
float Projectile_GetSpeed(ArrowProjectileHitView* arrow);                          // the value compared with the threshold

// src: RTTI (slot 206 of ArrowProjectile's vtable); the function's name is not known. Runs the base step; for a hit
// object, applies TESObjectREFR_CullAddonNodes to its slot-4 value and, unless flag bit 22 is set, sets bit 18 when Projectile_GetSpeed
// reaches the threshold.
void ArrowProjectile_PostLoad3D(ArrowProjectileHitView* arrow, ArrowHitObject* object)
{
    Projectile_PostLoad3D(arrow, object);
    if (object) {
        TESObjectREFR_CullAddonNodes(object->v04(), true);
        if (!arrow->TestFlag(22)) {
            float threshold = DAT_143728970;
            if (Projectile_GetSpeed(arrow) >= threshold) {
                arrow->flags |= 0x40000;
            }
        }
    }
}
}   // namespace f4m_140fa23e0

// @f4 0x140fa2450
// ArrowProjectile::UpdateImpl   arrowprojectile.cpp:255
#pragma push_macro("V8")
namespace f4m_140fa2460 {
extern float DAT_143728988;

struct Handle_140fa2460
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Handle_140fa2460* v4();   // 0x20
};

void TESObjectREFR_CullAddonNodes(Handle_140fa2460* h, int arg) throw();

class ArrowProjectile
{
public:
    virtual void d0();
#define V8(n) virtual void n##_a(); virtual void n##_b(); virtual void n##_c(); virtual void n##_d(); virtual void n##_e(); virtual void n##_f(); virtual void n##_g(); virtual void n##_h();
    V8(za) V8(zb) V8(zc) V8(zd) V8(ze) V8(zf) V8(zg) V8(zh) V8(zi) V8(zj) V8(zk) V8(zl) V8(zm) V8(zn) V8(zo) V8(zp) V8(zq)
    // 1 + 17*8 = 137 so far
    virtual void x0(); virtual void x1(); virtual void x2();
    virtual Handle_140fa2460* GetHandle();  // slot 140 (0x460)
    void ArrowProjectile_UpdateImpl();
    void MissileProjectile_UpdateImpl() throw();

    char pad[0x254 - 8];
    float timer;      // 0x254
    char pad2[8];
    uint64_t flags;   // 0x260
};

void ArrowProjectile::ArrowProjectile_UpdateImpl()
{
    MissileProjectile_UpdateImpl();
    bool set = (flags >> 18) & 1;
    if (set && !(DAT_143728988 > timer)) {
        Handle_140fa2460* h = GetHandle();
        if (h) {
            Handle_140fa2460* r = h->v4();
            TESObjectREFR_CullAddonNodes(r, 0);
        }
        flags &= ~0x40000ull;
    }
}
}   // namespace f4m_140fa2460
#pragma pop_macro("V8")

// @f4 0x140fa24c0
// ArrowProjectile::GetStopMainSoundAfterImpact   arrowprojectile.cpp:269
namespace f4m_140fa24d0 {
class ArrowProjectile;

bool ArrowProjectile_GetStopMainSoundAfterImpact(const ArrowProjectile*)
{
    return true;
}
}   // namespace f4m_140fa24d0

// @f4 0x140fa24d0
// ArrowProjectile::SaveGame   arrowprojectile.cpp:274
namespace f4m_140fa24e0 {
extern "C" void MissileProjectile_SaveGame(void* self);
extern "C" bool TESForm_IsCreated(void* self);
extern "C" void BGSSaveGameBuffer_SaveFormID(void* self, void* a, uint32_t b);

extern "C" void ArrowProjectile_SaveGame(void* self, void* arg)
{
    MissileProjectile_SaveGame(self);
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x2C0);
    if (p != nullptr) {
        if (TESForm_IsCreated(p)) {
            p = nullptr;
        }
    }
    BGSSaveGameBuffer_SaveFormID(arg, p, 0);
}
}   // namespace f4m_140fa24e0

// @f4 0x140fa2520
// ArrowProjectile::LoadGame   arrowprojectile.cpp:289
namespace f4m_140fa2530 {
class AlchemyItem : public TESForm
{
};

struct RecordReader;
struct AlchemyRecord;

struct AlchemyReference
{
    AlchemyItem* item;
};

void MissileProjectile_LoadGame(AlchemyRecord* record, RecordReader* reader);
void BGSLoadGameBuffer_LoadFormID(RecordReader* reader, uint32_t* formId);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);
bool TESForm_IsCreated(AlchemyItem* item);

void ArrowProjectile_LoadGame(AlchemyRecord* record, RecordReader* reader)
{
    MissileProjectile_LoadGame(record, reader);
    uint32_t formId = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formId);

    AlchemyReference& reference = *reinterpret_cast<AlchemyReference*>(
        reinterpret_cast<unsigned char*>(record) + 0x2c0);
    AlchemyItem* resolved = dynamic_cast<AlchemyItem*>(TESForm_GetFormByNumericID(formId));
    reference.item = resolved;
    if (resolved && TESForm_IsCreated(resolved))
        reference.item = 0;
}
}   // namespace f4m_140fa2530

// @f4 0x140fa25b0
// ArrowProjectile::Handle3DLoaded   arrowprojectile.cpp:98
namespace f4m_140fa25c0 {
class BSFixedString;

class NiAVObject
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void SetAppCulled(bool abCulled);
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryShortcut, bool abSearchCollision);
};

extern BSFixedString FixedStrings_strArrowQuiver;

class MissileProjectile
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* Get3D();
protected:
    virtual void Handle3DLoaded();
public:
    char pad8[0x260 - 8];
    uint64_t uiFlags;
};

class ArrowProjectile : public MissileProjectile
{
protected:
    virtual void Handle3DLoaded();
};

// src: PC_PDB_2019 0x140fa25c0
void ArrowProjectile::Handle3DLoaded()
{
    MissileProjectile::Handle3DLoaded();
    NiAVObject* p3D = Get3D();
    if (p3D)
    {
        NiAVObject* pObj = BSUtilities::GetObjectByName(p3D, FixedStrings_strArrowQuiver, true, true);
        if (pObj)
            pObj->SetAppCulled(true);
    }
    uiFlags |= 0x4000000;
}
}   // namespace f4m_140fa25c0

// @f4 0x140fa28e0
// <lambda_a12294b98e315337c30f19b33556221a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fa28f0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a12294b9_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa28f0

// @f4 0x140fa2960
// <lambda_999347d02e4293fac938bab88c1d8755>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fa2970 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_999347d0_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa2970

// @f4 0x140fa29e0
// <lambda_7c7036442a19f041b651f6cca3b7d870>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fa29f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7c703644_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa29f0

// @f4 0x140fa2a70
// <lambda_1b961a4cfa8d58b6498fa739df634f5f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fa2a80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1b961a4c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fa2a80

// @f4 0x140fa2ac0
// <lambda_1b961a4cfa8d58b6498fa739df634f5f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fa2ad0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1b961a4c(ManagedObject* const& object)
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
}   // namespace f4m_140fa2ad0

// @f4 0x140fa2b40
// <lambda_57e6d097a4ee8dee3787d01792a68354>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fa2b50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_57e6d097_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fa2b50

// @f4 0x140fa2b60
// <lambda_57e6d097a4ee8dee3787d01792a68354>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fa2b70 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_57e6d097(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fa2b70

// @f4 0x140fa2b90
// <lambda_787385b6a4a0d9a4e04c51e98c53b3b8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fa2ba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_787385b6_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fa2ba0

// @f4 0x140fa2be0
// <lambda_787385b6a4a0d9a4e04c51e98c53b3b8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fa2bf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_787385b6(ManagedObject* const& object)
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
}   // namespace f4m_140fa2bf0

// @f4 0x140fa2cb0
// ArrowProjectile::`scalar deleting destructor'
namespace f4m_140fa2cc0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ArrowProjectile;

void ArrowProjectile_dtor(ArrowProjectile* object);  // ArrowProjectile's destructor

// src: RTTI (slot 0 of ArrowProjectile's vtable, .?AVArrowProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ArrowProjectile* object, unsigned int flags)
{
    ArrowProjectile_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fa2cc0

// @f4 0x142ab45a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab45b0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void destroy_HandleEntries();
void atexit_f(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void init_HandleEntries()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ab45b0

// @f4 0x142ab45d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab45e0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab45e0

// @f4 0x142ab45e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab45f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab45f0

// @f4 0x142ab45f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab4600 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab4600

// @f4 0x142ab4600
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab4610 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab4610

// @f4 0x142ab4610
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab4620 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab4620

// @f4 0x142ab4630
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab4640 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab4640

// @f4 0x142ab4650
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab4660 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab4660

// @f4 0x142ab4660
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab4670 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab4670

// @f4 0x142ab4680
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab4690 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab4690

// @f4 0x142ab46a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab46b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab46b0

// @f4 0x142ab46c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab46d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab46d0

// @f4 0x142ab46e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab46f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6bc4;
extern float DAT_145ad6bc8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6bc4 = fBS2HkScaleSC_f;
    DAT_145ad6bc8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab46f0

// @f4 0x142ab4710
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab4720 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad6bb4;
extern float DAT_145ad6bb8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad6bb4 = fHk2BSScaleSC;
    DAT_145ad6bb8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab4720

// @f4 0x142be8260
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be8270 {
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
void DestroyNiPtrArray_142be8270() {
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
}   // namespace f4m_142be8270

// @f4 0x142be82c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be82d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be82d0

// @f4 0x142be82d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be82e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be82e0

// @f4 0x142be82e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be82f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be82f0
