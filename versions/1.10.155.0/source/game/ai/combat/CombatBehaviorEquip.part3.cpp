#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x141105e30
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_141105e40 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141105e40

// @f4 0x141105e50
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_141105e60 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_141105e60

// @f4 0x141105e90
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_141105ea0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141105ea0

// @f4 0x141105ea0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141105eb0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141105eb0

// @f4 0x141105ef0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141105f00 {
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
}   // namespace f4m_141105f00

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

// @f4 0x1411060d0
// CombatBehaviorEquipContext::CanEquipItem   combatbehaviorequip.cpp:61
namespace f4m_1411060e0 {
class CombatInventoryItem;
class CombatInventory
{
public:
    bool CanEquip(unsigned int slot, CombatInventoryItem* item);
};
class CombatController
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    CombatInventory* inventory;         // 0x50
};
struct CombatBehaviorOwner
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
    CombatController* controller;       // 0x68
};
class CombatBehaviorThread
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150;
    CombatBehaviorOwner* behavior;      // 0x158
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;      // the combat behavior thread that runs now

class CombatBehaviorEquipContext
{
public:
    bool CombatBehaviorEquipContext_CanEquipItem() const;

    unsigned int slot;                  // 0x00
    CombatInventoryItem* item;          // 0x08
};

// Condition of the "Check Equip" node: the item can still be equipped in the slot.
bool CombatBehaviorEquipContext::CombatBehaviorEquipContext_CanEquipItem() const
{
    CombatInventory* inventory = CombatBehaviorController_pCurrentThread->behavior->controller->inventory;
    return inventory->CanEquip(slot, item);
}
}   // namespace f4m_1411060e0

// @f4 0x141106110
// CombatBehaviorEquipContext::EquipItem   combatbehaviorequip.cpp:68
namespace f4m_141106120 {
uint64_t CombatInventory_Equip(uint64_t, uint32_t, uint64_t);

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

uint8_t CombatBehaviorEquipContext_EquipItem(uint64_t arg1)
{
    const uint64_t value281 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value371 = CombatBehaviorController_pCurrentThread;
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value371 + 0x158);
    const uint32_t value481 = *reinterpret_cast<const uint32_t*>(arg1);
    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value411 + 0x68);
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(value501 + 0x50);
    CombatInventory_Equip(value541, value481, value281);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = 1;
    return 1;
}
}   // namespace f4m_141106120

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

// @f4 0x141106290
// CombatBehaviorEquipContext::LoadGame   combatbehaviorequip.cpp:103
namespace f4m_1411062a0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct LoadSource;

struct ValueRecord;

void CombatStaticBlackboard_LoadGame(ValueRecord* a_record, LoadSource* a_source);
NiRefObject* CombatObjectT_Load(LoadSource* a_source);
void BGSLoadGameBuffer_LoadDataEndian(LoadSource* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);

// A value, a reference-counted object and a flag, loaded in that order after the record's first part.
struct ValueRecord
{
	unsigned int           m_value;   // 00
	NiPointer<NiRefObject> m_object;  // 08
	bool                   m_flag;    // 10

	void CombatBehaviorEquipContext_LoadGame(LoadSource* a_source);
};

void ValueRecord::CombatBehaviorEquipContext_LoadGame(LoadSource* a_source)
{
	CombatStaticBlackboard_LoadGame(this, a_source);
	m_object = CombatObjectT_Load(a_source);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_flag, 1, 1);
}
}   // namespace f4m_1411062a0

// @f4 0x1411067b0
// CombatBehaviorEquipRangedWeapon::Enter   combatbehaviorequip.cpp:166
namespace f4m_1411067c0 {
void CombatBehaviorEquipObject_Enter();

void CombatBehaviorEquipRangedWeapon_Enter(void)
{
    CombatBehaviorEquipObject_Enter();
    return;
}
}   // namespace f4m_1411067c0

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

// @f4 0x141106a80
// <lambda_ae7b9ce8f6d05b4a057cfb5b6c77bc7f>::operator()   aiprocess.h:1380
namespace f4m_141106a90 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_ae7b9ce8_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_141106a90

// @f4 0x141106ab0
// <lambda_924e7a7563a3184504eac397239a1e28>::operator()   aiprocess.h:1395
namespace f4m_141106ac0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_924e7a75_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_141106ac0

// @f4 0x141106b10
// <lambda_06d12051d48894db59e1b27e71acdd8f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141106b20 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_06d12051_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141106b20

// @f4 0x141106b90
// <lambda_052cc04c01f9304afaa581b8258c02e4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141106ba0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_052cc04c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141106ba0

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

// @f4 0x141106ca0
// <lambda_f0e344a3e6ea9e729c58734c23b9412f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141106cb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f0e344a3_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141106cb0

// @f4 0x141106cc0
// <lambda_f0e344a3e6ea9e729c58734c23b9412f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141106cd0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_f0e344a3(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141106cd0

// @f4 0x141106d10
// <lambda_0e826e2d0a2c42230e9f30bcdaaa07e3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141106d20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0e826e2d_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141106d20

// @f4 0x141106d60
// <lambda_0e826e2d0a2c42230e9f30bcdaaa07e3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141106d70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0e826e2d(ManagedObject* const& object)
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
}   // namespace f4m_141106d70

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

// @f4 0x141106e30
// <lambda_9c64fc206e98907095c006079550e326>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141106e40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9c64fc20(ManagedObject* const& object)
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
}   // namespace f4m_141106e40

// @f4 0x141106eb0
// <lambda_dc8e353c72c622f06105970a6cc8b531>::operator()   aiprocess.h:1441
namespace f4m_141106ec0 {
struct EntryFilter141106ec0 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_dc8e353c_op_call(const EntryFilter141106ec0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_141106ec0

// @f4 0x141106ef0
// <lambda_0a0e66697a614b5b10891bd101b3c3cc>::operator()   aiprocess.h:1453
namespace f4m_141106f00 {
void BSTArray_Add_2(void* apArg1);

int lambda_0a0e6669_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_141106f00

// @f4 0x141106f80
// <lambda_5c2196ff8703c9886a915d0a1de12b81>::operator()   aiprocess.h:1441
namespace f4m_141106f90 {
struct Form_141106f90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141106f90
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_141106f90** form);

struct Functor_141106f90
{
    const uint8_t* formType;
    Collector_141106f90** collector;

    uint32_t operator()(Form_141106f90** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_5c2196ff_op_call(Functor_141106f90* self, Form_141106f90** form)
{
    return (*self)(form);
}
}   // namespace f4m_141106f90

// @f4 0x141107000
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_abac9ed51f53be610fa17d6e578bce10> >   bstarray.h:712
namespace f4m_141107010 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141107010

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

// @f4 0x141107150
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext,CombatBehaviorContextBase> >::FindMember   combatblackboard.inl:568
namespace f4m_141107160 {
struct Item_141107160;
struct Key_141107160;

bool FindCombatBlackboardMember(Item_141107160* item, const Key_141107160* key);

struct Array_141107160 : BSTArrayHeapAllocator, BSTArrayBase
{
    Item_141107160* CombatStaticBlackboardMemberArray_FindMember(const Key_141107160* key);
};

// Returns the first item that matches the key; null when none does.
Item_141107160* Array_141107160::CombatStaticBlackboardMemberArray_FindMember(const Key_141107160* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i)
    {
        if (FindCombatBlackboardMember(static_cast<Item_141107160**>(data)[i], key))
        {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Item_141107160**>(data)[found] : NULL;
}
}   // namespace f4m_141107160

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

// @f4 0x1411073e0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext,CombatBehaviorContextBase> >::SaveGame   combatblackboard.inl:623
namespace f4m_1411073f0 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_1411073f0

// @f4 0x142abd100
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abd110 {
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
}   // namespace f4m_142abd110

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

// @f4 0x142abd140
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abd150 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abd150

// @f4 0x142abd150
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abd160 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abd160

// @f4 0x142abd160
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142abd170 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abd170

// @f4 0x142abd170
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abd180 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142abd180

// @f4 0x142abd180
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abd190 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abd190

// @f4 0x142abd1a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abd1b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abd1b0

// @f4 0x142abd1c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abd1d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abd1d0

// @f4 0x142abd1d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abd1e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abd1e0

// @f4 0x142abd1f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abd200 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abd200

// @f4 0x142abd210
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142abd220 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142abd220

// @f4 0x142abd230
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abd240 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abd240

// @f4 0x142abd250
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abd260 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abd260

// @f4 0x142abd270
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abd280 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad90f4;
extern float DAT_145ad90f8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad90f4 = fBS2HkScaleSC_f;
	DAT_145ad90f8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abd280

// @f4 0x142abd2a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abd2b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad90e4;
extern float DAT_145ad90e8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad90e4 = fHk2BSScaleSC;
	DAT_145ad90e8 = fHk2BSScaleSC;
}
}   // namespace f4m_142abd2b0

// @f4 0x142bebf50
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bebf60 {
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
}   // namespace f4m_142bebf60

// @f4 0x142bebfb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bebfc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bebfc0

// @f4 0x142bebfc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bebfd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bebfd0

// @f4 0x142bebfd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bebfe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bebfe0

// @f4 0x142bebfe0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bebff0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bebff0
