#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x141105f40
// CombatBehaviorEquipContext::CombatBehaviorEquipContext   combatbehaviorequip.cpp:27
namespace f4m_141105f50 {
class CombatFormObject {
public:
    virtual ~CombatFormObject();
    virtual void DeleteThis();
    volatile long m_refCount;
    void IncRefCount(){_InterlockedIncrement(&m_refCount);}
    void DecRefCount(){if(_InterlockedDecrement(&m_refCount)==0)DeleteThis();}
};
class CombatInventoryItem:public CombatFormObject {};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer():ptr(0) {}
    NiPointer& operator=(T* value) {
        T* old=ptr;
        if(old!=value){if(value)value->IncRefCount();ptr=value;if(old)old->DecRefCount();}
        return *this;
    }
};
class CombatEquipment {public:CombatInventoryItem* GetItem(unsigned short slots) const;};
class CombatInventory {
public:
    unsigned char reserved[352];
    CombatEquipment CurrentEquipment;
};
class CombatController {
public:
    unsigned char reserved[80];
    CombatInventory* pCombatInventory;
};
class CombatBehaviorThread;
template<class T> class BSTArray:public BSTArrayHeapAllocator,public BSTArrayBase {};
class CombatBehaviorController {
public:
    unsigned char reserved[48];
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};
class CombatBehaviorThread {
public:
    unsigned char reserved[344];
    CombatBehaviorController* pController;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
class CombatBehaviorContextBase;
template<class T,class B> class CombatBehaviorStaticBlackboardBase;
template<class B> class CombatStaticBlackboard {public:CombatStaticBlackboard();};
template<class T,class B> class CombatBehaviorStaticBlackboard:public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T,B> > {};
template<class T> class CombatBehaviorContext:public CombatBehaviorStaticBlackboard<T,CombatBehaviorContextBase> {};
class CombatBehaviorEquipContext:public CombatBehaviorContext<CombatBehaviorEquipContext> {
public:
    unsigned int uiSlot;
    NiPointer<CombatInventoryItem> spItem;
    bool bEquipped;
    CombatBehaviorEquipContext(unsigned int slot);
};
// src: PC_PDB_2019 0x141105f50
CombatBehaviorEquipContext::CombatBehaviorEquipContext(unsigned int slot):uiSlot(slot),bEquipped(false) {
    CombatInventory* inventory=CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatInventory;
    unsigned short mask=1;
    mask=static_cast<unsigned short>(mask<<uiSlot);
    spItem=inventory->CurrentEquipment.GetItem(mask);
}



}   // namespace f4m_141105f50

// @f4 0x141105fe0
// CombatBehaviorEquipContext::CheckEquipmentChanged   combatbehaviorequip.cpp:36
namespace f4m_141105ff0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class CombatInventoryItem {
public:
    virtual ~CombatInventoryItem();
    virtual void DeleteThis();
    volatile long refCount;
};

class CombatInventoryItemPtr {
public:
    CombatInventoryItemPtr& operator=(CombatInventoryItem* p) throw()
    {
        CombatInventoryItem* old = object;
        if (old != p) {
            if (p)
                _InterlockedIncrement(&p->refCount);
            object = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
    CombatInventoryItem* object;
};

class CombatEquipment {
public:
    CombatInventoryItem* GetItem(uint16_t slotMask) const;
};

class CombatInventory {
public:
    bool CanEquip(uint32_t slot, CombatInventoryItem* item);
    bool IsItemEquipped(CombatInventoryItem* item) const;

    char pad000[0x160];
    CombatEquipment equipment;      // 0x160
};

struct CombatController_141105ff0 {
    char pad000[0x50];
    CombatInventory* inventory;     // 0x50
};

struct CombatObj68_141105ff0 {
    char pad000[0x68];
    CombatController_141105ff0* controller; // 0x68
};

struct CombatActor_141105ff0 {
    char pad000[0x158];
    CombatObj68_141105ff0* obj;     // 0x158
};

struct ThreadData_141105ff0 {
    char pad000[0x8f0];
    CombatActor_141105ff0* actor;   // 0x8f0
};

extern __declspec(thread) CombatActor_141105ff0* CombatBehaviorController_pCurrentThread;

class CombatBehaviorEquipContext {
public:
    bool CheckEquipmentChanged();

    uint32_t uiSlot;                // 0x00
    CombatInventoryItemPtr spItem;  // 0x08
    bool bEquipped;                 // 0x10
};

// src: PC_PDB_2019 0x141105ff0
bool CombatBehaviorEquipContext::CheckEquipmentChanged()
{
    CombatInventory* inventory = CombatBehaviorController_pCurrentThread->obj->controller->inventory;
    CombatInventoryItem* item = inventory->equipment.GetItem((uint16_t)(1 << uiSlot));
    if (item == spItem.object || !inventory->CanEquip(uiSlot, item)) {
        if (!bEquipped || !spItem.object || inventory->IsItemEquipped(spItem.object))
            return false;
    }
    spItem = item;
    bEquipped = false;
    return true;
}
}   // namespace f4m_141105ff0

// @f4 0x141106170
// CombatBehaviorEquipContext::GetEquipmentType   combatbehaviorequip.cpp:77
namespace f4m_141106180 {
uint64_t CombatInventory_GetEquipSlot(uint64_t, uint32_t);
uint64_t CombatInventoryItemSlot_GetSlotIndex(uint64_t, uint64_t);

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

uint32_t CombatBehaviorEquipContext_GetEquipmentType(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value61 == 0)) {
        const uint64_t value401 = CombatBehaviorController_pCurrentThread;
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value401 + 0x158);
        const uint64_t value511 = *reinterpret_cast<const uint64_t*>(value441 + 0x68);
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value511 + 0x50);
        const uint32_t value591 = *reinterpret_cast<const uint32_t*>(arg1);
        const uint64_t callResult611 = CombatInventory_GetEquipSlot(value551, value591);
        if (!(callResult611 == 0)) {
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t callResult821 = CombatInventoryItemSlot_GetSlotIndex(value711 + 0x28, callResult611);
            if (!(static_cast<uint32_t>(callResult821) != 0)) {
                const uint32_t value911 = *reinterpret_cast<const uint32_t*>(value711 + 0x24);
                return (static_cast<uint32_t>((static_cast<int32_t>(value911) >> 8)) & 15);
            } else {
                if (!(static_cast<uint32_t>(callResult821) != 1)) {
                    const uint32_t value1111 = *reinterpret_cast<const uint32_t*>(value711 + 0x24);
                    return (static_cast<uint32_t>((static_cast<int32_t>(value1111) >> 12)) & 15);
                } else {
                    return 0;
                }
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace f4m_141106180

// @f4 0x141106200
// CombatBehaviorEquipContext::SaveGame   combatbehaviorequip.cpp:92
namespace f4m_141106210 {
// A growable byte buffer that values are appended to.
struct OutputStream;

void BGSSaveGameBuffer_ExpandBuffer(OutputStream* stream, uint32_t size) throw();

struct OutputStream {
    uint64_t unk00;
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t position;
};

static void Append(OutputStream* stream, uint32_t value) throw()
{
    uint32_t end = stream->position + 4;
    if (end > stream->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(stream, end);
    }
    *reinterpret_cast<uint32_t*>(stream->buffer + stream->position) = value;
    stream->position = end;
}

static void Append(OutputStream* stream, uint8_t value) throw()
{
    uint32_t end = stream->position + 1;
    if (end > stream->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(stream, end);
    }
    stream->buffer[stream->position] = value;
    stream->position = end;
}

struct Record {
    void CombatBehaviorEquipContext_SaveGame(OutputStream* stream) throw();

    uint32_t id;
    uint32_t unk04;
    void* target;
    uint8_t flag;
};

void CombatStaticBlackboard_SaveGame(Record* record) throw();
void CombatObjectT_Save(OutputStream* stream, void* target) throw();

// Writes the record: its target, then its id and its flag.
void Record::CombatBehaviorEquipContext_SaveGame(OutputStream* stream) throw()
{
    CombatStaticBlackboard_SaveGame(this);
    CombatObjectT_Save(stream, target);
    Append(stream, id);
    Append(stream, flag);
}
}   // namespace f4m_141106210

// @f4 0x141106990
// CombatBehaviorEquipSpell::Update   combatbehaviorequip.cpp:195
namespace f4m_1411069a0 {
struct Actor;

// A pointer handle whose 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// Combat handle with its cached smart pointer, raw pointer and original target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern "C" unsigned char BSUntypedPointerHandle_hNull[];  // hNull handle bits  // src: PDB 1.10.155
extern "C" unsigned tls_index;  // module TLS index

extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle* handle, CombatHandlePtr* result);  // GetSmartPointer

// Refcounted subobject embedded in Actor; slot 1 deletes the object.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

// src: PDB 1.10.155
struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;
    char pad30[0x134 - 0x30];
    unsigned weaponStateBits;  // ActorState bits: nWeaponState at bit 1
};

struct ActorSmartPtr  // src: PDB 1.10.155
{
    Actor* m_pObject;
};

// src: PDB 1.10.155
struct CombatController
{
    char pad0[0x68];
    ActorHandle hAttacker;
    char pad6C[0x178 - 0x6C];
    ActorSmartPtr spCachedAttacker;
};

// src: PDB 1.10.155
struct CombatBehaviorController
{
    char pad0[0x68];
    CombatController* pCombatController;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    char pad0[0x158];
    CombatBehaviorController* pController;
};

// Per-thread combat behavior thread slot.  // src: PDB 1.10.155
extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern "C" void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // Ascend

// src: PDB 1.10.155
class CombatBehaviorEquipSpell
{
public:
    void Update();  // src: PC_PDB_2019 0x1411069a0
};

// src: PC_PDB_2019 0x1411069a0
void CombatBehaviorEquipSpell::Update()
{
    CombatController* controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;

    unsigned iBitsLocal = controller->hAttacker.iBits;
    Actor* attacker = controller->spCachedAttacker.m_pObject;

    unsigned* selected = (unsigned*)BSUntypedPointerHandle_hNull;
    if (attacker == nullptr)
        selected = &iBitsLocal;
    unsigned iBits = *selected;

    CombatHandlePtr attackerPtr;
    attackerPtr.savedAttacker = attacker;
    attackerPtr.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&attackerPtr.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer(handle, &attackerPtr);
        heldActor = attackerPtr.spObject;
        current = heldActor;
        attackerPtr.pObject = heldActor;
    }
    else
    {
        attackerPtr.pObject = current;
    }

    int weaponState = (int)((current->weaponStateBits >> 1) & 7);
    if (weaponState >= 3)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);

    if (heldActor != nullptr)
    {
        RefCountedObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_1411069a0

// @f4 0x141106c10
// <lambda_26478e74e5d712bb6cb4322e6ac4b132>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141106c20 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_26478e74_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141106c20

// @f4 0x141106de0
// <lambda_9c64fc206e98907095c006079550e326>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141106df0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141106df0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141106df0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141106df0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry141106df0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_9c64fc20_op_call(void* context, Entry141106df0** item)
{
    EntryManager141106df0* manager = DAT_1458cd0a0;
    Entry141106df0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141106df0

// @f4 0x141107080
// BGSEquipSlot::ForEachBaseSlot<<lambda_6e943b1b88ea9046ecb3268f71d1ebd3>,<lambda_0f0c0ac1bd5eb4de0a604d81c8e4627c> >   bgsequipslot.h:126
namespace f4m_141107090 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_141107090

// @f4 0x141107280
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_141107290 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor(void*);
void BGSLoadGameBuffer_LoadStringA(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void CombatStaticBlackboard_LoadGame(void* arg2);
};

void Context140886780::CombatStaticBlackboard_LoadGame(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)BSTSingletonImplicit_QInstance(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor(&local);
        BGSLoadGameBuffer_LoadStringA(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace f4m_141107290

// @f4 0x142abd130
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abd140 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abd140
