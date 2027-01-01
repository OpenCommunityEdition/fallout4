#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <atomic>

// @f4 0x140a19b40
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a19b50 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a19b50

// @f4 0x140a19b90
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a19ba0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a19ba0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a19ba0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a19ba0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140a19ba0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140a19ba0** item)
{
    EntryManager140a19ba0* manager = DAT_1458cd0a0;
    Entry140a19ba0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a19ba0

// @f4 0x140a19be0
// HUDAmmoCountModel::UpdateHUDModel   hudammocountmodel.cpp:29
namespace f4m_140a19bf0 {
void HUDAmmoCountModel_UpdateAmmoCount();

void HUDAmmoCountModel_UpdateHUDModel(void)
{
    HUDAmmoCountModel_UpdateAmmoCount();
    return;
}
}   // namespace f4m_140a19bf0

// @f4 0x140a19ed0
// <lambda_8b77dad9c99424cd88eada898c566afd>::operator()   aiprocess.h:1380
namespace f4m_140a19ee0 {
class VisitedItem;

void BSTArray_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_8b77dad9_op_call(VisitedItem* const& item)
{
    BSTArray_Add(item);
    return 1;
}
}   // namespace f4m_140a19ee0

// @f4 0x140a19f00
// <lambda_ad5103b6dfaf8fb351d42e7c59494353>::operator()   aiprocess.h:1395
namespace f4m_140a19f10 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_ad5103b6_op_call(VisitedItem* const& item)
{
    BSTArray_Add_2(item);
    return 1;
}
}   // namespace f4m_140a19f10

// @f4 0x140a19fd0
// <lambda_5630a0e003a115f3593b5e2c05ec8a33>::operator()   hudammocountmodel.cpp:105
namespace f4m_140a19fe0 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectWEAP {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint32_t unk2c8;
    uint16_t unk2cc;
    uint8_t unk2ce;
    union {
        volatile uint8_t weaponType;
        uint8_t rawWeaponType;
    };
};

struct EquippedItem {
    TESObjectWEAP* pObject;
};

struct EquippedAmmoCountFunctor {
    const EquippedItem& rWeapon;
    int& riKind;

    EquippedAmmoCountFunctor(const EquippedItem& arWeapon, int& ariKind)
        : rWeapon(arWeapon), riKind(ariKind) {}
};

class TESObjectREFR {
public:
    void TESObjectREFR_ForEachEquippedItem(const EquippedAmmoCountFunctor& arFunctor) const;
};

extern TESObjectREFR* pPlayer;

struct EquippedAmmoCountLambda {
    int& riKind;

    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedWeapon) const;
};

// src: PC_PDB_2019 0x140a19fe0
BSContainer::ForEachResult EquippedAmmoCountLambda::operator()(const EquippedItem& arEquippedWeapon) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    TESObjectWEAP* pWeapon = arEquippedWeapon.pObject;
    if ((uint8_t)(pWeapon->weaponType - 10) <= 1) {
        riKind = (pWeapon->rawWeaponType != 10) + 1;
        pPlayer->TESObjectREFR_ForEachEquippedItem(EquippedAmmoCountFunctor(arEquippedWeapon, riKind));
        eResult = BSContainer::kStop;
    }
    return eResult;
}
}   // namespace f4m_140a19fe0

// @f4 0x140a1a0d0
// <lambda_261d0ee4d0c555bd67f1793c71046782>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a1a0e0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_261d0ee4_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a1a0e0

// @f4 0x140a1a150
// <lambda_3256bca79cc8f415a13f4565d468d5c8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a1a160 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3256bca7_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a1a160

// @f4 0x140a1a1e0
// <lambda_0e1b2de953f7323e08fd33cc71203346>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a1a1f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0e1b2de9_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a1a1f0

// @f4 0x140a1a230
// <lambda_0e1b2de953f7323e08fd33cc71203346>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a1a240 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0e1b2de9(ManagedObject* const& object)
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
}   // namespace f4m_140a1a240

// @f4 0x140a1a2b0
// <lambda_c2ccc60a177dd36dff61c6e54d3eba03>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a1a2c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c2ccc60a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a1a2c0

// @f4 0x140a1a2d0
// <lambda_c2ccc60a177dd36dff61c6e54d3eba03>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a1a2e0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_c2ccc60a(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a1a2e0

// @f4 0x140a1a340
// <lambda_9a39de8e66b4e854eec151cc5a35d8f6>::operator()   aiprocess.h:1441
namespace f4m_140a1a350 {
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
int lambda_9a39de8e_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140a1a350

// @f4 0x140a1a380
// <lambda_3ea96881f1ec7977c2a1a1a8856937aa>::operator()   aiprocess.h:1453
namespace f4m_140a1a390 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_3ea96881_op_call(VisitedItem* const* const& holder)
{
    BSTArray_Add_2(*holder);
    return 1;
}
}   // namespace f4m_140a1a390

// @f4 0x140a1a3b0
// <lambda_b44a3bb17fd51019e1c77fa998c60040>::operator()   aiprocess.h:1453
namespace f4m_140a1a3c0 {
struct Frame
{
    __int64 q[2];
};

extern unsigned char pPlayer[];
void TESObjectREFR_ForEachEquippedItem(__int64, __int64, __int64, __int64);

int lambda_b44a3bb1_op_call(__int64 a0, __int64 a1)
{
    __int64 ammo = (__int64)(*(__int64*)((char*)((__int64)(a1))));
    __int64 inner = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    uint32_t type = (uint32_t)(*(unsigned char*)((char*)((__int64)(ammo)) + 719));
    uint8_t delta = (uint8_t)((uint8_t)(type) - (uint8_t)10);
    if (delta <= (uint8_t)1)
    {
        Frame frame;
        uint32_t flagValue = (uint32_t)0;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        flagValue = (uint32_t)(*(unsigned char*)((char*)((__int64)(ammo)) + 719) != (uint32_t)10);
        *(__int64*)((char*)((__int64)&frame)) = (__int64)((__int64)(a1));
        __int64 addr = (__int64)((__int64)&frame);
        *(int*)(*(__int64*)((char*)((__int64)(inner)))) = (int)(flagValue + (uint32_t)1);
        __int64 target2 = (__int64)(*(__int64*)((char*)((__int64)(inner))));
        __int64 global = (__int64)((__int64)(*(__int64*)pPlayer));
        *(__int64*)((char*)((__int64)&frame) + 8) = (__int64)((__int64)(target2));
        TESObjectREFR_ForEachEquippedItem((__int64)(global), (__int64)(addr), (__int64)(ammo), (__int64)(inner));
        return 0;
    }
    return 1;
}
}   // namespace f4m_140a1a3c0

// @f4 0x140a1a430
// <lambda_a69386e269afbc3f7e6d92f89a32be26>::operator()   tesobjectrefr.h:1072
namespace f4m_140a1a440 {
namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class TESBoundObject;

class BGSInventoryItem {
public:
    class Stack {
    public:
        uint64_t m_ullVtable;
        uint64_t m_ullExtraData;
        Stack* m_pNext;
        uint64_t m_ullUnk18;
        uint32_t m_uiCount;
    };

    TESBoundObject* m_pObject;
    Stack* m_pStack;

    bool IsEquipped(unsigned int auiStackID) const;

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(Functor arFunctor) const {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        const Stack* pStack = m_pStack;
        do {
            if (!pStack) {
                break;
            }
            eResult = arFunctor(*pStack);
            pStack = pStack->m_pNext;
        } while (eResult == BSContainer::kContinue);
        return eResult;
    }
};

struct AmmoTotal {
    uint32_t m_uiUnk00;
    uint32_t m_uiTotal;
};

struct HUDAmmoCountData {
    BGSInventoryItem* m_pEquippedItem;
    AmmoTotal* m_pTotal;
};

struct lambda_a69386e269afbc3f7e6d92f89a32be26 {
    HUDAmmoCountData* m_pData;

    // src: PC_PDB_2019 0x140a1a440
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;
};

// src: PC_PDB_2019 0x140a1a440
BSContainer::ForEachResult lambda_a69386e269afbc3f7e6d92f89a32be26::operator()(const BGSInventoryItem& arItem) const {
    if (arItem.IsEquipped(0)) {
        HUDAmmoCountData* pData = m_pData;
        if (arItem.m_pObject == pData->m_pEquippedItem->m_pObject) {
            AmmoTotal* pTotal = pData->m_pTotal;
            arItem.ForEachStack([pTotal](const BGSInventoryItem::Stack& arStack) -> BSContainer::ForEachResult {
                pTotal->m_uiTotal += arStack.m_uiCount;
                return BSContainer::kContinue;
            });
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140a1a440

// @f4 0x140a1a4b0
// <lambda_e7c9e8fe6e1c9b740b261d51f5195bb7>::operator()   aiprocess.h:1441
namespace f4m_140a1a4c0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_e7c9e8fe_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140a1a4c0

// @f4 0x140a1a510
// <lambda_2c0bdafe68678cb3d8bdd5788888d4ce>::operator()   aiprocess.h:1441
namespace f4m_140a1a520 {
extern "C" unsigned __int64 pPlayer;
extern "C" void TESObjectREFR_ForEachEquippedItem(void* player, void* functor);

struct TESForm {
    void* vftable;
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct EquippedWeapon {
    TESForm* pObject;
};

struct HUDExplosiveAmmoCounterData {
    int Type;
    unsigned int Count;
};

struct InnerFunctor {
    HUDExplosiveAmmoCounterData* data;
};

struct MidFunctor {
    InnerFunctor* inner;
};

struct CallFunctor {
    const EquippedWeapon* weapon;
    HUDExplosiveAmmoCounterData* data;
};

struct EquippedItemVisitor {
    unsigned char* formType;
    MidFunctor* functor;
};

// <lambda_2c0bdafe68678cb3d8bdd5788888d4ce>::operator()  // src: PC_PDB_2019 0x140a1a520
int lambda_2c0bdafe_op_call(EquippedItemVisitor* self, const EquippedWeapon* weapon)
{
    TESForm* object = weapon->pObject;
    if (object->formType == *self->formType)
    {
        InnerFunctor* inner = self->functor->inner;
        int result = 1;
        unsigned char ammoType = *(unsigned char*)((char*)weapon->pObject + 0x2cf);
        HUDExplosiveAmmoCounterData* data = inner->data;
        if ((unsigned char)(ammoType - 10) <= 1)
        {
            result = 0;
            bool isExplosive = (*(unsigned char*)((char*)object + 0x2cf) != 10);
            CallFunctor callFunctor;
            data->Type = isExplosive + 1;
            callFunctor.weapon = weapon;
            callFunctor.data = inner->data;
            TESObjectREFR_ForEachEquippedItem((void*)pPlayer, &callFunctor);
        }
        return result;
    }
    return 1;
}
}   // namespace f4m_140a1a520

// @f4 0x140a1a590
// ConditionalClearValue<BSTValueEventSource<PlayerAmmoCountEvent> >   bstoptional.h:106
namespace f4m_140a1a5a0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a ready flag at +0x10 under its spin lock at +0x14.
struct LockedReadyOwner_14_10 {
    char unk000[0x10];
    bool ready;  // 10
    char unk011[0x3];
    BSSpinLock lock;  // 14
};

void BSTValueEventSource_ClearValue(LockedReadyOwner_14_10* owner) throw();  // does the work

// src: reasoned name (one instance of a template). Unless checking is asked for and the ready flag (read under the
// lock) is clear, does the work and returns true; otherwise returns false.
bool ConditionalClearValue_f(LockedReadyOwner_14_10* owner, int32_t check)
{
    if (check) {
        bool ready;
        {
            BSAutoSpinLock locker(&owner->lock);
            ready = owner->ready;
        }
        if (!ready) {
            return false;
        }
    }
    BSTValueEventSource_ClearValue(owner);
    return true;
}
}   // namespace f4m_140a1a5a0

// @f4 0x140a1a620
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_2c0bdafe68678cb3d8bdd5788888d4ce> >   bstarray.h:712
namespace f4m_140a1a630 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectREFR;

class TESForm {
public:
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint16_t f18;
    uint8_t formType;
};

struct WeapPad64 {
    uint64_t a, b, c, d, e, f, g, h;
};

class TESObjectWEAP : public TESForm {
public:
    WeapPad64 p020;
    WeapPad64 p060;
    WeapPad64 p0a0;
    WeapPad64 p0e0;
    WeapPad64 p120;
    WeapPad64 p160;
    WeapPad64 p1a0;
    WeapPad64 p1e0;
    WeapPad64 p220;
    WeapPad64 p260;
    uint64_t p2a0;
    uint64_t p2a8;
    uint64_t p2b0;
    uint64_t p2b8;
    uint64_t p2c0;
    uint32_t p2c8;
    uint16_t p2cc;
    uint8_t p2ce;
    uint8_t weaponType;
};

struct EquippedItem {
    TESForm* pObject;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct HUDAmmoCountModel {
    int* pThrownType;
};

struct HUDThrownAmmoCountFunctor {
    HUDThrownAmmoCountFunctor(const EquippedItem& rItem, int* apThrownType)
        : pItem(&rItem), pThrownType(apThrownType) {}
    const EquippedItem* pItem;
    int* pThrownType;
};

extern TESObjectREFR* pPlayer;
void TESObjectREFR_ForEachEquippedItem(TESObjectREFR* apRef, const HUDThrownAmmoCountFunctor& arFunctor);

struct HUDFindThrownWeaponFunctor {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->formType != rFormType)
            return BSContainer::kContinue;
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        HUDAmmoCountModel* pModel = rpModel;
        const TESObjectWEAP* pWeap = static_cast<const TESObjectWEAP*>(arItem.pObject);
        if (pWeap->weaponType >= 10 && pWeap->weaponType <= 11) {
            eResult = BSContainer::kStop;
            *pModel->pThrownType = (static_cast<const TESObjectWEAP*>(arItem.pObject)->weaponType == 10) ? 1 : 2;
            TESObjectREFR_ForEachEquippedItem(pPlayer, HUDThrownAmmoCountFunctor(arItem, pModel->pThrownType));
        }
        return eResult;
    }
    const uint8_t& rFormType;
    HUDAmmoCountModel*& rpModel;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* apElement) : pElement(apElement) {}
        const T& operator*() const { return *pElement; }
        const_iterator& operator++() { ++pElement; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const T* pElement;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140a1a630
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<HUDFindThrownWeaponFunctor>(const HUDFindThrownWeaponFunctor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140a1a630

// @f4 0x140a1a710
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_a69386e269afbc3f7e6d92f89a32be26> >   bstarray.h:712
namespace f4m_140a1a720 {
// addr: 0x140a1a720
// src: public symbol name, PC_PDB_2019 0x140a1a720
// BSTArray<BGSInventoryItem>::ForEach with the ammo count lambda from HUDAmmoCountModel

enum ForEachResult_140a1a720
{
    kStop_140a1a720 = 0,
    kContinue_140a1a720 = 1
};

// BGSInventoryItem::Stack, only the fields used here.
class Stack_140a1a720
{
public:
    char m_pad00[0x10];
    Stack_140a1a720* m_pNextStack;  // 0x10
    void* m_pExtra;                 // 0x18
    uint32_t m_uiCount;             // 0x20
};

class BGSInventoryItem_140a1a720
{
public:
    void* m_pObject;                 // 0x00
    Stack_140a1a720* m_pStackData;   // 0x08
};

struct AmmoCount_140a1a720
{
    uint32_t m_uiUnk00;
    uint32_t m_uiCount;   // 0x04
};

// Captures of the lambda, all by reference.
struct Captures_140a1a720
{
    void** m_ppAmmo;
    AmmoCount_140a1a720* m_pCount;
};

struct Lambda_140a1a720
{
    Captures_140a1a720* m_pCaptures;
};

struct StackCounter_140a1a720
{
    AmmoCount_140a1a720* m_pCount;
};

struct ItemArray_140a1a720
{
    BGSInventoryItem_140a1a720* m_pData;  // 0x00
    uint32_t m_uiCapacity;                // 0x08
    uint32_t m_uiPad0C;
    uint32_t m_uiSize;                    // 0x10
};

bool HasIndexedStackActivity(const void* apItem, unsigned int aiIndex);

ForEachResult_140a1a720 BSTArray_ForEach(const ItemArray_140a1a720* apArray, Lambda_140a1a720& arFunctor)
{
    ForEachResult_140a1a720 eResult = kContinue_140a1a720;
    BGSInventoryItem_140a1a720* pIter = apArray->m_uiSize == 0 ? 0 : apArray->m_pData;
    BGSInventoryItem_140a1a720* pEnd = apArray->m_uiSize == 0 ? 0 : apArray->m_pData + apArray->m_uiSize;
    for (; pIter != pEnd; ++pIter)
    {
        eResult = kContinue_140a1a720;
        if (HasIndexedStackActivity(pIter, 0))
        {
            Captures_140a1a720& rCap = *arFunctor.m_pCaptures;
            if (pIter->m_pObject == *rCap.m_ppAmmo)
            {
                StackCounter_140a1a720 kCounter = { rCap.m_pCount };
                bool bContinue = true;
                for (Stack_140a1a720* pStack = pIter->m_pStackData; bContinue && pStack; pStack = pStack->m_pNextStack)
                {
                    kCounter.m_pCount->m_uiCount += pStack->m_uiCount;
                    bContinue = true;
                }
            }
        }
        if (eResult != kContinue_140a1a720)
            break;
    }
    return eResult;
}
}   // namespace f4m_140a1a720

// @f4 0x140a1a7a0
// BGSInventoryList::ForEach<<lambda_a69386e269afbc3f7e6d92f89a32be26> >   bgsinventorylist.h:151
namespace f4m_140a1a7b0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_ForEach(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_ForEach(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_140a1a7b0

// @f4 0x140a1a8b0
// AIProcess::ForEachEquippedItem<<lambda_b44a3bb17fd51019e1c77fa998c60040> >   aiprocess.h:1438
namespace f4m_140a1a8c0 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach_2(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach_2(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140a1a8c0

// @f4 0x140a1a960
// AIProcess::ForEachEquippedWeapon<<lambda_5630a0e003a115f3593b5e2c05ec8a33> >   aiprocess.h:1452
namespace f4m_140a1a970 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140a1a970 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_ForEach_2(void*, void**);

int AIProcess_ForEachEquippedWeapon(Rel140a1a970* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140a1a970* obj = (Rel140a1a970*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_ForEach_2(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140a1a970

// @f4 0x142a786c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a786d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a786d0

// @f4 0x142a786d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a786e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a786e0

// @f4 0x142a786f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a78700 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a78700

// @f4 0x142a78710
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a78720 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a78720

// @f4 0x142a78730
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a78740 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a78740

// @f4 0x142a78750
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a78760 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a78760

// @f4 0x142a78770
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a78780 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a609d4;
extern float DAT_145a609d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a609d4 = fBS2HkScaleSC_f;
	DAT_145a609d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a78780

// @f4 0x142a787a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a787b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a609c4;
extern float DAT_145a609c8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a609c4 = fHk2BSScaleSC;
	DAT_145a609c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a787b0

// @f4 0x142bc80e0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc80f0 {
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
void DestroyNiPtrArray_142bc80f0() {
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
}   // namespace f4m_142bc80f0
