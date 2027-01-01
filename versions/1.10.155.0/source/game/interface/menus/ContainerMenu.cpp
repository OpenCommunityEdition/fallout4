#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x141263590
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412635a0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412635a0

// @f4 0x1412635e0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412635f0 {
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
}   // namespace f4m_1412635f0

// @f4 0x141263630
// OpenContainerMenuEventData::OpenContainerMenuEventData   containermenu.cpp:98
namespace f4m_141263640 {
struct PluginFileList;
struct ExtraDataList;
struct Keyword;

struct ObjectReference
{
    void** dispatch;
    PluginFileList* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;

    const ObjectReference* AsActor() const
    {
        return formType == 0x41 ? this : 0;
    }

    ExtraDataList* GetExtraData() const
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + extraDataOffset);
    }
};

struct ReferenceHandle
{
    uint32_t id;
};

extern Keyword* pPlayer;
ReferenceHandle* TESObjectREFR_GetHandle(ObjectReference* reference, ReferenceHandle* handle);
bool TESObjectREFR_IsAnOwner(ObjectReference* reference, const Keyword* keyword, bool checkBase, bool checkInstance);
bool ExtraDataList_GetOwnedNoCrime(ExtraDataList* extras);

struct ReferenceRequest
{
    ReferenceHandle handle;
    uint32_t mode;
    bool useFallback;

    ReferenceRequest* OpenContainerMenuEventData_ctor(ObjectReference* reference, uint32_t requestedMode, bool fallback);
};

ReferenceRequest* ReferenceRequest::OpenContainerMenuEventData_ctor(ObjectReference* reference, uint32_t requestedMode, bool fallback)
{
    TESObjectREFR_GetHandle(reference, &handle);
    mode = requestedMode;
    useFallback = fallback;
    if (requestedMode == 0 && !reference->AsActor()
        && !TESObjectREFR_IsAnOwner(reference, pPlayer, true, false)
        && !ExtraDataList_GetOwnedNoCrime(reference->GetExtraData()))
    {
        mode = 1;
    }
    return this;
}
}   // namespace f4m_141263640

// @f4 0x1412636d0
// OpenContainerMenuMessage::OpenContainerMenuMessage   containermenu.cpp:77
namespace f4m_1412636e0 {
void UIMessage_ctor(char*);
extern char DAT_142d863f8[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* OpenContainerMenuMessage_ctor(char* p0, char* p1)
{
    UIMessage_ctor(p0);
    *reinterpret_cast<char**>(p0) = DAT_142d863f8;
    uint32_t v2 = *reinterpret_cast<uint32_t*>(p1);
    *reinterpret_cast<uint32_t*>((p0 + 0x18)) = v2;
    uint32_t v3 = *reinterpret_cast<uint32_t*>((p1 + 0x4));
    *reinterpret_cast<uint32_t*>((p0 + 0x1C)) = v3;
    uint8_t v4 = *reinterpret_cast<uint8_t*>((p1 + 0x8));
    *reinterpret_cast<uint8_t*>((p0 + 0x20)) = v4;
    return p0;
}
}   // namespace f4m_1412636e0

// @f4 0x141263720
// OpenContainerMenuMessage::GetContainerMenuEventData   containermenu.cpp:85
namespace f4m_141263730 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* OpenContainerMenuMessage_GetContainerMenuEventData(char* p0)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    char* r2 = (*reinterpret_cast<char* (***)(char*)>(p0))[2](p0);
    return (r2 + 0x18);
}
}   // namespace f4m_141263730

// @f4 0x141263840
// ContainerMenu::~ContainerMenu   containermenu.cpp:357
namespace f4m_141263850 {
struct Counter_141263850
{
    uint8_t  unk000[0x1B0];
    int32_t  openMenus; // 0x1B0
};

extern Counter_141263850* ImageSpaceManager_pInstance;

struct Owned_141263850
{
    virtual void DeleteThis(uint32_t flags); // slot 0, deleting destructor
};

extern void* DAT_142d86418[]; // ContainerMenu's vtable
extern void* DAT_142d86528[]; // its vtable for the base at 0x10
extern void* DAT_142d86578[]; // its vtable for the base at 0xE0
extern void* DAT_142d86590[]; // its vtable for the base at 0xE8

struct ContainerMenu_141263850;

void ContainerMenuBase_dtor(ContainerMenu_141263850* menu); // base class destructor

// src: RTTI (ContainerMenu)
struct ContainerMenu_141263850
{
    void ContainerMenu_dtor();

    void**           vtable;      // 0x000
    uint64_t         unk008;
    void**           vtable10;    // 0x010
    uint8_t          unk018[0xC8];
    void**           vtableE0;    // 0x0E0
    void**           vtableE8;    // 0x0E8
    uint8_t          unk0F0[0x340];
    Owned_141263850* owned;       // 0x430
};

// Destructor: reinstalls the vtables, updates the open-menu count, deletes the owned object and runs the base destructor.
void ContainerMenu_141263850::ContainerMenu_dtor()
{
    vtable = DAT_142d86418;
    vtable10 = DAT_142d86528;
    vtableE0 = DAT_142d86578;
    vtableE8 = DAT_142d86590;
    --ImageSpaceManager_pInstance->openMenus;
    if (owned)
    {
        owned->DeleteThis(1);
    }
    ContainerMenuBase_dtor(this);
}
}   // namespace f4m_141263850

// @f4 0x141265a70
// ContainerMenu::AddTempDroppedItems   containermenu.cpp:639
namespace f4m_141265a80 {
struct HandleRefObject_141265a80
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Owner_141265a80;
struct Closure_141265a80;
struct Target_141265a80
{
    void ExtraDataList_ForEachDroppedItem(const Closure_141265a80& closure) throw();
};

struct Reference_141265a80
{
    char pad000[0x20];
    HandleRefObject_141265a80 handleRef;   // 0x20
    char pad30[0x100 - 0x30];
    struct Target_141265a80* target;        // 0x100
};

struct RefPtr_141265a80
{
    Reference_141265a80* ptr;
    RefPtr_141265a80() : ptr(0) {}
    Reference_141265a80* operator->() const { return ptr; }
    operator Reference_141265a80*() const { return ptr; }
    ~RefPtr_141265a80() throw()
    {
        if (ptr)
            ptr->handleRef.DecRef();
    }
};

struct Owner_141265a80;

struct Closure_141265a80
{
    RefPtr_141265a80* ref;
    Owner_141265a80* self;
    Closure_141265a80(RefPtr_141265a80* r, Owner_141265a80* s) : ref(r), self(s) {}
};

struct Owner_141265a80
{
    char pad[0x428];
    uint32_t handle;            // 0x428

    void ContainerMenu_AddTempDroppedItems();
};

void BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* handle, RefPtr_141265a80* reference) throw();

void Owner_141265a80::ContainerMenu_AddTempDroppedItems()
{
    RefPtr_141265a80 reference;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &reference);
    if (reference)
    {
        Target_141265a80* target = reference->target;
        target->ExtraDataList_ForEachDroppedItem(Closure_141265a80(&reference, this));
    }
}
}   // namespace f4m_141265a80

// @f4 0x141265af0
// ContainerMenu::AddTempFusionCore   containermenu.cpp:668
namespace f4m_141265b00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x428];
    unsigned char m428; // +0x428
    uint8_t pad429[0x14];
    unsigned char m43d; // +0x43d
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* ExtraDataList_ctor(void*);
void* BGSInventoryItem_ctor(void*, void*, void*, int);
void* BGSInventoryItem_dtor(void*);
void* PowerArmor_GetDefaultBatteryObject();
void* TESObjectREFR_AddTemporaryInventoryItem(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);

void ContainerMenu_AddTempFusionCore(Object* apArg1)
{
    void* tmp;
    unsigned char tmp2[16];
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&apArg1->m428, &tmp);
    void* value15 = 0;
    void* value16 = tmp;
    if (tmp != 0)
    {
        Object2* value2 = (Object2*)tmp;
        void* result2 = PowerArmor_GetDefaultBatteryObject();
        void* value11 = 0;
        if (result2 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            void* result4 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x28, 0, 0);
            void* value7 = 0;
            if (result4 != 0)
            {
                void* result5 = ExtraDataList_ctor(result4);
                value7 = result5;
            }
            BGSInventoryItem_ctor(tmp2, result2, value7, 1);
            TESObjectREFR_AddTemporaryInventoryItem(value2, tmp2);
            apArg1->m43d = 1;
            BGSInventoryItem_dtor(tmp2);
            value11 = value7;
        }
        Object3* sub = (Object3*)&value2->m20;
        long result9 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result9 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value15 = value11;
        value16 = value2;
    }
}
}   // namespace f4m_141265b00

// @f4 0x141265bf0
// ContainerMenu::RemoveTempItems   containermenu.cpp:690
namespace f4m_141265c00 {
class BSHandleRefObject
{
public:
	virtual void Unk00();
	virtual void DeleteThis();  // 08

	void DecRefCount()
	{
		if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3FF) == 0)
			DeleteThis();
	}

	long refCount;  // 08 (low 10 bits)
};

class TESObjectREFR
{
public:
	void TESObjectREFR_RemoveTemporaryInventoryItems();

	uint64_t          unk00;      // 00
	uint64_t          unk08;      // 08
	uint64_t          unk10;      // 10
	uint64_t          unk18;      // 18
	BSHandleRefObject handleRef;  // 20
};

struct ObjectRefHandle
{
	void BSPointerHandleManagerInterface_GetSmartPointer(TESObjectREFR** a_out);  // resolve (adds a reference)

	uint32_t handle;
};

// src: reasoned - runs the pending action on the stored reference once and clears the pending flag.
struct PendingRefAction
{
	void ContainerMenu_RemoveTempItems();

	uint8_t         unk000[0x428];
	ObjectRefHandle target;   // 428
	uint8_t         unk42C[0x11];
	bool            pending;  // 43D
};

void PendingRefAction::ContainerMenu_RemoveTempItems()
{
	if (pending) {
		TESObjectREFR* looked = 0;
		target.BSPointerHandleManagerInterface_GetSmartPointer(&looked);
		TESObjectREFR* ref = looked;
		if (ref)
			ref->TESObjectREFR_RemoveTemporaryInventoryItems();
		pending = false;
		if (ref)
			ref->handleRef.DecRefCount();
	}
}
}   // namespace f4m_141265c00

// @f4 0x141265e60
// ContainerMenu::GetIsItemEquipped   containermenu.cpp:1429
namespace f4m_141265e70 {
struct ItemSlot_141265e70;
extern ItemSlot_141265e70 InventoryUserUIInterface_INVALID_ENTRY;
extern void* pPlayer;
void* TESObjectREFR_GetHandle(void* source, void* scratch);
int InventoryUserUIInterfaceEntry_GetEquipState(ItemSlot_141265e70* item, void* owner, uint8_t flag);

struct ItemSlot_141265e70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: RTTI
struct ContainerMenu
{
    uint8_t pad008[0x1f8];
    ItemSlot_141265e70* playerItems;
    uint32_t unk208;
    uint32_t unk20c;
    uint32_t playerItemCount;
    uint32_t unk214;
    uint8_t playerLocked;
    uint8_t pad219[0x67];
    ItemSlot_141265e70* containerItems;
    uint32_t unk288;
    uint32_t unk28c;
    uint32_t containerItemCount;
    uint32_t unk294;
    uint8_t containerLocked;
    uint8_t pad299[0x187];
    uint32_t unk420;
    uint32_t unk424;
    uint32_t unk428;

    virtual bool ContainerMenu_GetIsItemEquipped(int index, bool fromContainer);
};

bool ContainerMenu::ContainerMenu_GetIsItemEquipped(int index, bool fromContainer)
{
    if (index > -1)
    {
        ItemSlot_141265e70* item;
        void* owner;
        uint32_t handle;
        uint64_t scratch;

        if (fromContainer)
        {
            if (!containerLocked && index >= 0 && (uint32_t)index < containerItemCount)
            {
                item = &containerItems[(uint32_t)index];
            }
            else
            {
                item = &InventoryUserUIInterface_INVALID_ENTRY;
            }
            handle = unk428;
            owner = &handle;
        }
        else
        {
            if (!playerLocked && index >= 0 && (uint32_t)index < playerItemCount)
            {
                item = &playerItems[(uint32_t)index];
            }
            else
            {
                item = &InventoryUserUIInterface_INVALID_ENTRY;
            }
            owner = TESObjectREFR_GetHandle(pPlayer, &scratch);
        }

        int result = InventoryUserUIInterfaceEntry_GetEquipState(item, owner, 1);
        if (result != 0 && result != 5)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141265e70

// @f4 0x141266810
// ContainerMenu::IsPlantedExplosiveWeapon   containermenu.cpp:1283
namespace f4m_141266820 {
struct Form_141266820
{
    char pad00[0x1a];
    uint8_t type;           // 0x1a
    char pad1b[0x24 - 0x1b];
    uint16_t flags;          // 0x24
    bool IsBit5() const { return (flags >> 5) & 1; }

};

struct Ref_141266820
{
    char pad00[0x1a];
    uint8_t type;           // 0x1a
    char pad1b[0x200 - 0x1b];
    void* f200;
    char pad208[0x2cf - 0x208];
    uint8_t f2cf;
};

struct Handle_141266820
{
    Ref_141266820* object;
};

struct Result_141266820
{
    char pad00[0xe8];
    void* fe8;
};

Form_141266820* BGSInventoryItem_GetStackAt(Handle_141266820* handle, uint32_t arg);
Result_141266820* TESObjectWEAP_GetProjectile(Ref_141266820* ref, void* arg, uint32_t flag);

struct Owner_141266820
{
    char pad00[0x410];
    int state;      // 0x410

    bool ContainerMenu_IsPlantedExplosiveWeapon(Handle_141266820* handle, uint32_t arg);
};

bool Owner_141266820::ContainerMenu_IsPlantedExplosiveWeapon(Handle_141266820* handle, uint32_t arg)
{
    bool result = false;
    Form_141266820* form = BGSInventoryItem_GetStackAt(handle, arg);
    if (state == 2 && form && form->IsBit5())
    {
        Ref_141266820* obj = handle->object;
        Ref_141266820* ref = obj->type == 0x2b ? obj : 0;
        if (ref && (uint8_t)(ref->f2cf - 10) <= 1)
        {
            Result_141266820* r = TESObjectWEAP_GetProjectile(ref, ref->f200, 0);
            if (r && r->fe8)
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_141266820

// @f4 0x141266d40
// <lambda_198a3b3facf3c5fb819cdbad7565da8e>::operator()   aiprocess.h:1380
namespace f4m_141266d50 {
void BSTArray_Add(void* target);

int32_t lambda_198a3b3f_op_call(void** owner)
{
    BSTArray_Add(*owner);
    return true;
}
}   // namespace f4m_141266d50

// @f4 0x141266d70
// <lambda_70d75085393f28cfb550e1fd75681e2d>::operator()   aiprocess.h:1395
namespace f4m_141266d80 {
void BSTArray_Add_2(void* target);

int32_t lambda_70d75085_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_141266d80

// @f4 0x141266d90
// <lambda_5d929b74ffda3c5f7383cedf6fe1d73d>::operator()   bgsbasealias.h:166
namespace f4m_141266da0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_5d929b74_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_141266da0

// @f4 0x141266dc0
// <lambda_5d929b74ffda3c5f7383cedf6fe1d73d>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_141266dd0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_5d929b74(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_141266dd0

// @f4 0x141266e10
// <lambda_6085cf3ec6c5e37589c68431c2573278>::operator()   containermenu.cpp:644
namespace f4m_141266e20 {
struct Arg1;
struct Localm18;
struct Object;
struct Type3_0;
struct Type4_8;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xcc];
	unsigned __int64 ue0;
	char pade8[0x18];
	unsigned __int64 u100;
};

struct Localm18
{
	char pad00[0x10];
};

struct Object
{
	Type3_0* p0;
	Type4_8* p8;
};

struct Type3_0
{
	unsigned __int64 u0;
};

struct Type4_8
{
	char pad00[0x43d];
	unsigned char u43d;
};

unsigned char ExtraDataList_GetIsPlayableDroppedWeapon(Arg1*);
void BGSInventoryItem_ctor(void*, unsigned __int64, unsigned __int64, unsigned int);
void TESObjectREFR_AddTemporaryInventoryItem(unsigned __int64, void*);
void BGSInventoryItem_dtor(void*);

unsigned int lambda_6085cf3e_op_call(Object* apThis, Arg1* apArg1)
{
	Localm18 kLocalm18;
	unsigned char r0 = ExtraDataList_GetIsPlayableDroppedWeapon(apArg1);
	if ((unsigned char)r0)
	{
	unsigned int v0 = apArg1->u10;
	if (!((unsigned char)(v0 >> 0xb) & 1))
	{
	if (!((unsigned char)(v0 >> 5) & 1))
	{
	BGSInventoryItem_ctor(&kLocalm18, apArg1->ue0, apArg1->u100, 1);
	TESObjectREFR_AddTemporaryInventoryItem(apThis->p0->u0, &kLocalm18);
	apThis->p8->u43d = 1;
	BGSInventoryItem_dtor(&kLocalm18);
	}
	}
	}
	return 1;
}
}   // namespace f4m_141266e20

// @f4 0x141266eb0
// <lambda_7c9e9eadacbf389f7d71a481e8312eb9>::operator()   containermenu.cpp:770
namespace f4m_141266ec0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSScrapArrayAllocator
{
public:
    void* pHeap;
    uint8_t* pBuffer;
    uint32_t uiCapacity;
};

// An array of 16-bit stack ids that keeps up to four ids inside the object.
struct StackIDArray
{
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union
    {
        uint16_t aLocal[4];
        uint16_t* pData;
    };
    uint32_t uiSize;

    class const_iterator
    {
    public:
        const_iterator(const uint16_t* apEntry) : pEntry(apEntry) {}
        const uint16_t& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const uint16_t* pEntry;
    };

    const uint16_t* GetData() const { return bLocal ? aLocal : pData; }
    const_iterator begin() const { return uiSize == 0 ? 0 : GetData(); }
    const_iterator end() const { return uiSize == 0 ? 0 : GetData() + uiSize; }
};

class InventoryUserUIInterfaceEntry
{
public:
    void AddStackID(uint32_t auiStackID);

    uint32_t uiObjectID;
    uint32_t uiPad04;
    StackIDArray StackIDs;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem);

    T& operator[](uint32_t auiIndex) { return reinterpret_cast<T*>(this->pBuffer)[auiIndex]; }
};

typedef BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator> EntryArray;

// Merges the stack ids of one entry into the matching entry of the array, or appends the entry.
struct MergeEntryFunctor
{
    EntryArray* pEntries;

    BSContainer::ForEachResult lambda_7c9e9ead_op_call(const InventoryUserUIInterfaceEntry& arEntry) const;
};

// src: reasoned name 0x141266ec0
BSContainer::ForEachResult MergeEntryFunctor::lambda_7c9e9ead_op_call(const InventoryUserUIInterfaceEntry& arEntry) const
{
    bool bFound = false;
    for (uint32_t i = 0; !bFound && i < pEntries->size; ++i)
    {
        InventoryUserUIInterfaceEntry& kExisting = (*pEntries)[i];
        if (arEntry.uiObjectID == kExisting.uiObjectID)
        {
            for (uint16_t usStackID : arEntry.StackIDs)
                kExisting.AddStackID(usStackID);
            bFound = true;
        }
    }
    if (!bFound)
        pEntries->Add(arEntry);
    return BSContainer::kContinue;
}
}   // namespace f4m_141266ec0

// @f4 0x141267100
// <lambda_3954a104cde6c04db37c15544bbcb589>::operator()   containermenu.cpp:778
namespace f4m_141267110 {
void InventoryUserUIInterfaceEntry_AddStackID(void* target);

int32_t lambda_3954a104_op_call(void** owner)
{
    InventoryUserUIInterfaceEntry_AddStackID(*owner);
    return true;
}
}   // namespace f4m_141267110

// @f4 0x141267130
// <lambda_418c70d6dfe09f7cdcdb3bd6ce4cfe7f>::operator()   containermenu.cpp:826
namespace f4m_141267140 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSScrapArrayAllocator
{
public:
    void* pHeap;
    uint8_t* pBuffer;
    uint32_t uiCapacity;
};

// An array of 16-bit stack ids that keeps up to four ids inside the object.
struct StackIDArray
{
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union
    {
        uint16_t aLocal[4];
        uint16_t* pData;
    };
    uint32_t uiSize;

    class const_iterator
    {
    public:
        const_iterator(const uint16_t* apEntry) : pEntry(apEntry) {}
        const uint16_t& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const uint16_t* pEntry;
    };

    const uint16_t* GetData() const { return bLocal ? aLocal : pData; }
    const_iterator begin() const { return uiSize == 0 ? 0 : GetData(); }
    const_iterator end() const { return uiSize == 0 ? 0 : GetData() + uiSize; }
};

class InventoryUserUIInterfaceEntry
{
public:
    void AddStackID(uint32_t auiStackID);

    uint32_t uiObjectID;
    uint32_t uiPad04;
    StackIDArray StackIDs;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem);

    T& operator[](uint32_t auiIndex) { return reinterpret_cast<T*>(this->pBuffer)[auiIndex]; }
};

typedef BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator> EntryArray;

// Merges the stack ids of one entry into the matching entry of the array, or appends the entry.
struct MergeEntryFunctor
{
    EntryArray* pEntries;

    BSContainer::ForEachResult lambda_418c70d6_op_call(const InventoryUserUIInterfaceEntry& arEntry) const;
};

// src: reasoned name 0x141266ec0
BSContainer::ForEachResult MergeEntryFunctor::lambda_418c70d6_op_call(const InventoryUserUIInterfaceEntry& arEntry) const
{
    bool bFound = false;
    for (uint32_t i = 0; !bFound && i < pEntries->size; ++i)
    {
        InventoryUserUIInterfaceEntry& kExisting = (*pEntries)[i];
        if (arEntry.uiObjectID == kExisting.uiObjectID)
        {
            for (uint16_t usStackID : arEntry.StackIDs)
                kExisting.AddStackID(usStackID);
            bFound = true;
        }
    }
    if (!bFound)
        pEntries->Add(arEntry);
    return BSContainer::kContinue;
}
}   // namespace f4m_141267140

// @f4 0x141267220
// <lambda_93da2d36e23b39daac013e5d6cc4ebb1>::operator()   containermenu.cpp:847
namespace f4m_141267230 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
public:
    template <class T>
    T* As()
    {
        if (cFormType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }
};

template <class T, class Allocator> class BSTArray;
class BSTArrayHeapAllocator;
template <class T1, class T2> struct BSTTuple;
namespace BGSTypedFormValuePair
{
union SharedVal;
}

class TESObjectMISC : public TESBoundObject
{
public:
    enum
    {
        kFormType = 0x23
    };

    unsigned char pad_0020[0x158 - sizeof(TESBoundObject)];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentDataA;
    unsigned char* pDisplayIndexA;
};

struct ComponentArrayHeader
{
    void* pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;
};

class ExtraDataList
{
public:
    bool HasQuestObjectAlias() const;
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        void* pVTable;
        unsigned int uiRefCount;
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    const Stack* GetStackAt(unsigned int auiIndex) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& ahHandle) const;
};

extern BGSInventoryInterface* DAT_1458d4980;

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    const T& operator[](unsigned int auiIndex) const
    {
        return ((uiCapacityAndFlags & 0x80000000) ? reinterpret_cast<const T*>(LocalBuffer) : pHeapBuffer)[auiIndex];
    }

    unsigned int uiCapacityAndFlags;
    union
    {
        T* pHeapBuffer;
        unsigned char LocalBuffer[sizeof(T) * N];
    };
    unsigned int uiSize;
};

class InventoryUserUIInterfaceEntry
{
public:
    unsigned int hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

class ContainerMenu
{
public:
    enum TRANSFER_RESULT
    {
        TR_FAILED
    };

    TRANSFER_RESULT TransferItem(const InventoryUserUIInterfaceEntry& arEntry, unsigned int auiCount, bool abTakeAll);

protected:
    bool IsPlantedExplosiveWeapon(const BGSInventoryItem& arItem, unsigned int auiStackIndex) const;

    friend struct lambda_93da2d36_op_call;
};

struct lambda_93da2d36_op_call
{
    BSContainer::ForEachResult operator()(const InventoryUserUIInterfaceEntry& arEntry) const;

    ContainerMenu* pThis;
};

// <lambda_93da2d36e23b39daac013e5d6cc4ebb1>::operator() in ContainerMenu.cpp
BSContainer::ForEachResult lambda_93da2d36_op_call::operator()(const InventoryUserUIInterfaceEntry& arEntry) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(arEntry.hInvHandle);
    if (pItem)
    {
        const BGSInventoryItem::Stack* pStack = pItem->GetStackAt(arEntry.usStackIndexA[0]);
        if (pStack && !pStack->spExtra->HasQuestObjectAlias())
        {
            TESBoundObject* pObject = pItem->pObject;
            TESObjectMISC* pMisc = (pObject && pObject->cFormType == TESObjectMISC::kFormType) ? pObject->As<TESObjectMISC>() : 0;
            if (pMisc && !pThis->IsPlantedExplosiveWeapon(*pItem, arEntry.usStackIndexA[0]) && pMisc->pComponentDataA &&
                reinterpret_cast<const ComponentArrayHeader*>(pMisc->pComponentDataA)->uiSize != 0)
            {
                if (pThis->TransferItem(arEntry, 0xFFFFFFFF, false) == ContainerMenu::TR_FAILED)
                    eResult = BSContainer::kStop;
            }
        }
    }
    return eResult;
}
}   // namespace f4m_141267230

// @f4 0x141267350
// <lambda_688e2d4c5b1da98572450c38ea6541d9>::operator()   containermenu.cpp:834
namespace f4m_141267360 {
void InventoryUserUIInterfaceEntry_AddStackID(void* target);

int32_t lambda_688e2d4c_op_call(void** owner)
{
    InventoryUserUIInterfaceEntry_AddStackID(*owner);
    return true;
}
}   // namespace f4m_141267360

// @f4 0x141267390
// <lambda_d94bfea70e93c126f990a9aa31017893>::operator()   containermenu.cpp:907
namespace f4m_1412673a0 {
struct Visitor_1412673a0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t field08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t type;   
};

struct Handler_1412673a0
{
    virtual bool unk00();
    virtual bool unk08(Visitor_1412673a0* visitor, void* arg);
};

struct Context_1412673a0
{
    void** objectSlot;          
    uint8_t* resultFlag;        
    void** argSlot;             
};

void* BGSKeywordForm_GetFormAsKeywordForm(void* object);

bool lambda_d94bfea7_op_call(Context_1412673a0* context, Visitor_1412673a0* visitor)
{
    if (visitor->type != 4)
    {
        *context->resultFlag = (*context->objectSlot == visitor);
    }
    else
    {
        void* object = BGSKeywordForm_GetFormAsKeywordForm(*context->objectSlot);
        if (object != 0)
        {
            void* resolved = BGSKeywordForm_GetFormAsKeywordForm(*context->objectSlot);
            Handler_1412673a0* handler = (Handler_1412673a0*)((uint8_t*)resolved + 8);
            *context->resultFlag = handler->unk08(visitor, *context->argSlot);
        }
    }

    return *context->resultFlag == 0;
}
}   // namespace f4m_1412673a0

// @f4 0x141267450
// <lambda_ddaa98aa32d5d4bf21938e7fed09bc7a>::operator()   containermenu.cpp:972
namespace f4m_141267460 {
// src: PC_PDB_2019 0x141267460

class TESObjectREFR
{
public:
    uint8_t pad00[0x43d];
    bool bFlag43d;
};

class ExtraDataList
{
public:
    uint8_t pad00[0x18];
    void* pData;
};

class BSExtraData;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace InventoryUserUIUtils
{
    bool FindDroppedItemReference(TESObjectREFR& arOwner, const ExtraDataList& arExtraData, NiPointer<TESObjectREFR>& arDroppedRef);
}

BSExtraData* ExtraDataList_GetExtraAliasInstanceArray(const ExtraDataList* apExtraData);

struct StackIDArray
{
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

bool BSTArray_Insert(StackIDArray* apArray, uint32_t auiIndex, const uint32_t& auiStackID);

struct InventoryStack
{
    uint8_t pad00[0x18];
    ExtraDataList* pExtraData;
    uint32_t uiCount;
    uint8_t cFlags;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct lambda_ddaa98aa32d5d4bf21938e7fed09bc7a
{
    int32_t* piTotalCount;
    TESObjectREFR* pOwner;
    NiPointer<TESObjectREFR>* pDroppedRef;
    NiPointer<TESObjectREFR>* pContainerRef;
    BSExtraData** ppAliasExtraData;
    uint8_t* pbFlag;
    StackIDArray* pStackIDs;

    BSContainer::ForEachResult operator()(const InventoryStack& arStack, uint32_t auiStackID) const;
};

// src: PC_PDB_2019 0x141267460
BSContainer::ForEachResult lambda_ddaa98aa32d5d4bf21938e7fed09bc7a::operator()(const InventoryStack& arStack, uint32_t auiStackID) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    *piTotalCount += static_cast<int32_t>(arStack.uiCount);

    if (pOwner->bFlag43d && !pDroppedRef->m_pObject)
    {
        InventoryUserUIUtils::FindDroppedItemReference(*pContainerRef->m_pObject, *arStack.pExtraData, *pDroppedRef);
    }

    if (!*ppAliasExtraData)
    {
        *ppAliasExtraData = ExtraDataList_GetExtraAliasInstanceArray(arStack.pExtraData);
    }

    *pbFlag |= (arStack.cFlags >> 5) & 1;

    uint32_t uiIndex = 0xffffffffu;
    StackIDArray* pArray = pStackIDs;
    if (pArray->uiSize == 0)
    {
        uiIndex = 0;
    }
    else
    {
        int32_t iLow = 0;
        int32_t iHigh = static_cast<int32_t>(pArray->uiSize) - 1;
        while (iLow <= iHigh && uiIndex == 0xffffffffu)
        {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            int32_t iCmp = (arStack.cFlags & 7) ? 1 : -1;
            if (iCmp > 0)
                iLow = iMid + 1;
            else if (iCmp < 0)
                iHigh = iMid - 1;
            else
                uiIndex = static_cast<uint32_t>(iMid);
        }
        if (uiIndex == 0xffffffffu)
            uiIndex = static_cast<uint32_t>(iLow);
    }

    if (uiIndex != 0xffffffffu)
    {
        BSTArray_Insert(pArray, uiIndex, auiStackID);
    }

    return eResult;
}
}   // namespace f4m_141267460

// @f4 0x1412677c0
// <lambda_3f6df571976c416d67ef3adb3ae42bb5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412677d0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3f6df571_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412677d0

// @f4 0x141267840
// <lambda_5ae1f4fbc62e5974c6c54882eafef5c3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141267850 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5ae1f4fb_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141267850

// @f4 0x1412678c0
// <lambda_11950f8e92119ee4bc7e7a77195c7054>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412678d0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_11950f8e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412678d0

// @f4 0x141267940
// <lambda_36d161e34635de5e0bf31436df904fc2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141267950 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_36d161e3_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141267950

// @f4 0x1412679c0
// <lambda_fd9c4bb224ffdd7ec5c43312561c8435>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412679d0 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fd9c4bb2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412679d0

// @f4 0x141267a50
// <lambda_23212c897ae60119a43cd196e8b183fd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141267a60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_23212c89_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141267a60

// @f4 0x141267a70
// <lambda_23212c897ae60119a43cd196e8b183fd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141267a80 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_23212c89(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_141267a80

// @f4 0x141267ac0
// <lambda_c662124becb2e72d2cfbafaf32731260>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141267ad0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c662124b_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141267ad0

// @f4 0x141267b10
// <lambda_c662124becb2e72d2cfbafaf32731260>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141267b20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c662124b(ManagedObject* const& object)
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
}   // namespace f4m_141267b20

// @f4 0x141267b70
// <lambda_d4573e15d450851423f6121451f9aa94>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141267b80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141267b80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141267b80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141267b80* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry141267b80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_d4573e15_op_call(void* context, Entry141267b80** item)
{
    EntryManager141267b80* manager = DAT_1458cd0a0;
    Entry141267b80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141267b80

// @f4 0x141267bc0
// <lambda_d4573e15d450851423f6121451f9aa94>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141267bd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d4573e15(ManagedObject* const& object)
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
}   // namespace f4m_141267bd0

// @f4 0x141267c20
// <lambda_b8cbc0de6b2c7c0e86a5503b2850e4a3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141267c30 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_b8cbc0de_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141267c30

// @f4 0x141267c40
// <lambda_b8cbc0de6b2c7c0e86a5503b2850e4a3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141267c50 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458d0800;

void BSResource_EntryDB_Force_2(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_b8cbc0de(void* item)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_141267c50

// @f4 0x141267c70
// <lambda_6fd10f7197d090601af0c3bf212e53e2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141267c80 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_6fd10f71_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_141267c80

// @f4 0x141267c90
// <lambda_6fd10f7197d090601af0c3bf212e53e2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141267ca0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void BSResource_EntryDB_Force_3(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_6fd10f71(void* item)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_141267ca0

// @f4 0x141267d00
// <lambda_bb6dd900581594e7be014974cdabc0b9>::operator()   aiprocess.h:1441
namespace f4m_141267d10 {
// src: modding community (TESForm_141267d10, formType at 0x1A)
struct TESForm_141267d10
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_Add(void* array, TESForm_141267d10* const& form);

struct FormTypeFilter_141267d10
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_bb6dd900_op_call(const FormTypeFilter_141267d10* filter, TESForm_141267d10* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_141267d10

// @f4 0x141267d40
// <lambda_47e3945eb2419efcbf8382e3caaee389>::operator()   aiprocess.h:1453
namespace f4m_141267d50 {
void BSTArray_Add_2(void* apArg1);

int lambda_47e3945e_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_141267d50

// @f4 0x141267d80
// <lambda_e684aac89406b89ccd660fb89311638e>::operator()   inventoryuseruiinterface.h:105
namespace f4m_141267d90 {
// A small array of 16-bit indices that keeps up to four of them inline.  src: reasoned name
struct SmallIndexArray_141267d90 {
    const uint16_t* Data() const {
        return (capacity & 0x80000000) ? inlineData : heapData;
    }

    uint32_t capacity;
    union {
        uint16_t* heapData;
        uint16_t inlineData[4];
    };
    uint32_t size;
};

// The owner of the index list.  src: reasoned name
struct IndexListOwner_141267d90 {
    void* vtable;
    SmallIndexArray_141267d90 indices;
};

int lambda_ddaa98aa_op_call(void* context, void* item, uint32_t position);

// Visits every item, forwarding only those whose position is in the owner's index list.  src: reasoned name
struct IndexedItemVisitor_141267d90 {
    int operator()(void* item);

    IndexListOwner_141267d90* owner;
    uint32_t* nextIndex;
    uint32_t* position;
    void* context;
};

int IndexedItemVisitor_141267d90::operator()(void* item)
{
    int result = 1;
    if (owner->indices.Data()[*nextIndex] == *position) {
        result = lambda_ddaa98aa_op_call(context, item, *position);
        ++*nextIndex;
        if (result == 1 && *nextIndex == owner->indices.size) {
            result = 0;
        }
    }
    ++*position;
    return result;
}
}   // namespace f4m_141267d90

// @f4 0x141267e90
// <lambda_eefc8ee0c2860432a376b6c07f3ce6a2>::operator()   aiprocess.h:1441
namespace f4m_141267ea0 {
struct Form_141267ea0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141267ea0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_141267ea0** form);

struct Functor_141267ea0
{
    const uint8_t* formType;
    Collector_141267ea0** collector;

    uint32_t operator()(Form_141267ea0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_eefc8ee0_op_call(Functor_141267ea0* self, Form_141267ea0** form)
{
    return (*self)(form);
}
}   // namespace f4m_141267ea0

// @f4 0x141267ec0
// BSTArray<nsContainerMenu::BatteryCollector::Data,BSTArrayHeapAllocator>::Add<unsigned int,TESBoundObject *,unsigned int>   bstarray.inl:653
namespace f4m_141267ed0 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
};



unsigned int BSTArray_Add_3(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	v1->u8 = auiArg2;
	v1->u10 = (unsigned int)auiArg3;
	}
	}
	return r0;
}
}   // namespace f4m_141267ed0

// @f4 0x141268080
// FindFirstGreaterEqualSorted<unsigned int,<lambda_77cf27659ab6a38da20939f53163831b>,BSTSmallArrayHeapAllocator<16>,unsigned int>   bstarrayalg.inl:210
namespace f4m_141268090 {
struct SortItem { char pad[0x24]; uint8_t flags; };

struct SmallArrayU32 {
    uint32_t capacity;
    uint32_t pad;
    union { uint32_t* data; uint32_t local[4]; };
    uint32_t size;
    uint32_t GetSize() const { return size; }
    const uint32_t& operator[](uint32_t i) const { return (capacity & 0x80000000) ? local[i] : data[i]; }
};

struct SortFunctor {
    SortItem* pItem;
    int operator()(const uint32_t& a, const uint32_t& b) const { return (pItem->flags & 7) ? 1 : -1; }
};

__forceinline uint32_t SearchImpl(const SmallArrayU32& arArray, const uint32_t& arValue, const SortFunctor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    uint32_t uiFound = 0xFFFFFFFF;
    int iLow = 0;
    uint32_t uiSize = arArray.GetSize();
    if (uiSize == 0) return iLow;
    int iHigh = uiSize - 1;
    while (iLow <= iHigh && uiFound == 0xFFFFFFFF) {
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iCmp = arFunctor(arArray[iMid], arValue);
        if (iCmp > 0) {
            iLow = iMid + 1;
        } else if (iCmp < 0) {
            iHigh = iMid - 1;
        } else {
            uiFound = iMid;
            arbFoundExact = true;
        }
    }
    if (uiFound != 0xFFFFFFFF) return uiFound;
    return iLow;
}

// src: PC_PDB_2019 0x141268090
uint32_t FindFirstGreaterEqualSorted_f(const SmallArrayU32& arArray, const uint32_t& arValue, const SortFunctor& arFunctor, bool& arbFoundExact)
{
    return SearchImpl(arArray, arValue, arFunctor, arbFoundExact);
}
}   // namespace f4m_141268090

// @f4 0x141268110
// BSTArray<InventoryUserUIInterfaceEntry,BSScrapArrayAllocator>::ForEach<<lambda_22f1914c3f3dfb16fe491be57ef60eec> >   bstarray.h:700
namespace f4m_141268120 {
// Visits every 32-byte entry of the array at +0x08 in order; stops and returns the visitor's result as soon as it is
// not 1 (continue), otherwise returns 1.

struct Entry20
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
};

struct EntryVisitor
{
	uint32_t lambda_22f1914c_op_call(Entry20* a_entry);
};

struct EntryOwner
{
	uint32_t BSTArray_ForEach(EntryVisitor* a_visitor);

	uint64_t unk00;                   // 00
	BSTArrayHeapAllocator allocator;  // 08
	BSTArrayBase base;                // 18
};

uint32_t EntryOwner::BSTArray_ForEach(EntryVisitor* a_visitor)
{
	Entry20* end = 0;
	Entry20* it = end;
	if (base.size) {
		it = static_cast<Entry20*>(allocator.data);
		end = it + base.size;
	}
	uint32_t result = 1;
	for (; it != end; ++it) {
		result = a_visitor->lambda_22f1914c_op_call(it);
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_141268120

// @f4 0x141268180
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::ForEach<<lambda_3954a104cde6c04db37c15544bbcb589> >   bstarray.h:712
namespace f4m_141268190 {
class Handler;

void InventoryUserUIInterfaceEntry_AddStackID(Handler* handler, uint16_t character);

struct Utf16String
{
    uint32_t flags;
    uint8_t unknown004[4];
    union
    {
        const uint16_t* data;
        uint16_t inlineData[4];
    };
    uint32_t length;

    const uint16_t* begin() const
    {
        if (length == 0)
            return nullptr;
        return (flags & 0x80000000u) ? inlineData : data;
    }

    const uint16_t* end() const
    {
        if (length == 0)
            return nullptr;
        return begin() + length;
    }
};

int BSTArray_ForEach_2(const Utf16String* source, Handler* const& handler)
{
    for (uint16_t character : *source)
        InventoryUserUIInterfaceEntry_AddStackID(handler, character);
    return 1;
}
}   // namespace f4m_141268190

// @f4 0x141268200
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::ForEach<<lambda_688e2d4c5b1da98572450c38ea6541d9> >   bstarray.h:712
namespace f4m_141268210 {
class Handler;

void InventoryUserUIInterfaceEntry_AddStackID(Handler* handler, uint16_t character);

struct Utf16String
{
    uint32_t flags;
    uint8_t unknown004[4];
    union
    {
        const uint16_t* data;
        uint16_t inlineData[4];
    };
    uint32_t length;

    const uint16_t* begin() const
    {
        if (length == 0)
            return nullptr;
        return (flags & 0x80000000u) ? inlineData : data;
    }

    const uint16_t* end() const
    {
        if (length == 0)
            return nullptr;
        return begin() + length;
    }
};

int BSTArray_ForEach_3(const Utf16String* source, Handler* const& handler)
{
    for (uint16_t character : *source)
        InventoryUserUIInterfaceEntry_AddStackID(handler, character);
    return 1;
}
}   // namespace f4m_141268210

// @f4 0x141268280
// BSTArray<InventoryUserUIInterfaceEntry,BSScrapArrayAllocator>::ForEach<<lambda_93da2d36e23b39daac013e5d6cc4ebb1> >   bstarray.h:700
namespace f4m_141268290 {
// src: reasoned name. One 0x20-byte entry of the walked array.
struct WalkedEntry20 {
    char bytes[0x20];
};

// src: reasoned name. The visitor each entry is handed to; it returns 1 to go on.
class EntryWalker20 {
public:
    uint32_t lambda_93da2d36_op_call(WalkedEntry20* entry);
};

// src: reasoned name. A scrap-allocator array of 0x20-byte entries (block at +8, count at +0x18).
struct WalkedEntryArray20 {
    void* heap;              // 00
    WalkedEntry20* entries;  // 08
    uint32_t capacity;       // 10
    uint32_t pad14;          // 14
    uint32_t count;          // 18
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each entry to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_ForEach_4(WalkedEntryArray20* array, EntryWalker20* walker)
{
    WalkedEntry20* end = 0;
    WalkedEntry20* it = 0;
    if (array->count) {
        it = array->entries;
        end = it + array->count;
    }
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = walker->lambda_93da2d36_op_call(it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_141268290

// @f4 0x141268420
// BGSInventoryList::ForEach<nsContainerMenu::BatteryCollector>   bgsinventorylist.h:147
namespace f4m_141268430 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock141268430 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock141268430* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock141268430* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard141268430 {
    explicit ReadLockGuard141268430(ReadWriteLock141268430* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard141268430() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock141268430* lock;
};

struct Collection141268430 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock141268430 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_5(void* items, void* argument) throw();

// Run BSTArray_ForEach_5 on the items under the read lock.
void Collection141268430::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard141268430 guard(&lock);
    BSTArray_ForEach_5(items, argument);
}
}   // namespace f4m_141268430

// @f4 0x1412685e0
// ExtraDataList::ForEachDroppedItem<<lambda_6085cf3ec6c5e37589c68431c2573278> >   extradatalist.h:1110
namespace f4m_1412685f0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);

typedef struct Node_1412685f0 {
    uint32_t handle;
    uint32_t unk04;
    Node_1412685f0* next;
} Node_1412685f0;

typedef struct HandleRef_1412685f0 {
    virtual void unk00();
    virtual void releaseRef();
    long refCount;
} HandleRef_1412685f0;

typedef struct Reference_1412685f0 {
    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[0x0c];
    HandleRef_1412685f0 handleRef;
    uint8_t unk30[0xb0];
    void* boundObject;
    uint8_t unke8[0x18];
    void* extraDataList;
} Reference_1412685f0;

typedef struct InventoryItem_1412685f0 {
    uint8_t unk00[0x10];
} InventoryItem_1412685f0;

typedef struct OwnerSlot_1412685f0 {
    void* owner;
} OwnerSlot_1412685f0;

typedef struct Target_1412685f0 {
    OwnerSlot_1412685f0* slot;
    uint8_t* updateFlag;
} Target_1412685f0;

void* ExtraDataList_GetDroppedItemList(void* extraDataList);
bool BSPointerHandleManagerInterface_GetSmartPointer_2(uint32_t* handle, void** output);
bool ExtraDataList_GetIsPlayableDroppedWeapon(Reference_1412685f0* reference);
void BGSInventoryItem_ctor(InventoryItem_1412685f0* item, void* boundObject, void* extraDataList, uint32_t count);
void TESObjectREFR_AddTemporaryInventoryItem(void* owner, InventoryItem_1412685f0* item);
void BGSInventoryItem_dtor(InventoryItem_1412685f0* item);
void BSSimpleList_RemoveAll(void* list, void* callback, void* arg);

// src: PC_PDB_2019 0x1412685f0 (ExtraDataList::ForEachDroppedItem<lambda> from ContainerMenu.cpp; the lambda type cannot be named, so a free function with the list as first argument)
void ExtraDataList_ForEachDroppedItem_ContainerMenu(void* extraDataList, Target_1412685f0* target)
{
    struct RefHolder { Reference_1412685f0* p; } reference = { 0 };
    Node_1412685f0* node = (Node_1412685f0*)ExtraDataList_GetDroppedItemList(extraDataList);
    InventoryItem_1412685f0 item;

    while (node)
    {
        uint32_t handleValue = node->handle;
        if (!handleValue)
            break;

        uint32_t handleArg = handleValue;
        void* smartPtr = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_2(&handleArg, &smartPtr);
        reference.p = (Reference_1412685f0*)smartPtr;

        if (reference.p)
        {
            if (ExtraDataList_GetIsPlayableDroppedWeapon(reference.p))
            {
                uint32_t flags = reference.p->flags;
                if (((uint8_t)(flags >> 11) & 1) == 0 && ((uint8_t)(flags >> 5) & 1) == 0)
                {
                    BGSInventoryItem_ctor(&item, reference.p->boundObject, reference.p->extraDataList, 1);
                    TESObjectREFR_AddTemporaryInventoryItem(target->slot->owner, &item);
                    target->updateFlag[0x43d] = 1;
                    BGSInventoryItem_dtor(&item);
                }
            }

            node = node->next;
            HandleRef_1412685f0* handleRef = &reference.p->handleRef;
            long remaining = _InterlockedDecrement(&handleRef->refCount);
            if ((remaining & 0x3ff) == 0)
                handleRef->releaseRef();
        }
        else
        {
            Node_1412685f0* next = node->next;
            if (next)
            {
                (&node->next)[0] = (&next->next)[0];
                (&node->handle)[0] = (&next->handle)[0];
                (&next->next)[0] = 0;
                BSSimpleList_RemoveAll(next, 0, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, next, 0);
            }
            else
            {
                (&node->handle)[0] = 0;
            }
        }
    }
}
}   // namespace f4m_1412685f0

// @f4 0x141268740
// InventoryUserUIInterface::ForEachEntry<<lambda_418c70d6dfe09f7cdcdb3bd6ce4cfe7f> >   inventoryuseruiinterface.h:199
namespace f4m_141268750 {
struct VisitContext;

struct Entry
{
    uint64_t payload[4];
};

struct EntryArray
{
    Entry* entries;
    uint64_t allocationState;
    uint32_t count;

    Entry* GetIterator(uint32_t index, uint32_t available) const
    {
        Entry* iterator = 0;
        if (available)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

struct EntryOwner
{
    uint8_t ownerState[0x60];
    EntryArray array;
    bool stop;
};

uint32_t lambda_418c70d6_op_call(VisitContext* visitor, Entry* entry);

void InventoryUserUIInterface_ForEachEntry(EntryOwner* owner, VisitContext* visitor)
{
    const uint32_t count = owner->array.count;
    Entry* entry = owner->array.GetIterator(0, count);
    Entry* end = owner->array.GetIterator(count, count);
    for (; entry != end; ++entry)
    {
        if (owner->stop || !lambda_418c70d6_op_call(visitor, entry))
        {
            break;
        }
    }
}
}   // namespace f4m_141268750

// @f4 0x1412687b0
// InventoryUserUIInterface::ForEachEntry<<lambda_7c9e9eadacbf389f7d71a481e8312eb9> >   inventoryuseruiinterface.h:199
namespace f4m_1412687c0 {
struct Entry32 {
    uint8_t data[0x20];
};

struct Container {
    uint8_t field_0[0x60];
    Entry32* entries;
    uint8_t field_68[0x8];
    uint32_t count;
    uint8_t pad_74[0x4];
    bool flag;
};

int lambda_7c9e9ead_op_call(void* context, Entry32* entry);

void InventoryUserUIInterface_ForEachEntry_2(Container* container, void* context)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (container->count != 0) {
        begin = container->entries;
        end = begin + container->count;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (container->flag)
            break;
        if (lambda_7c9e9ead_op_call(context, it) == 0)
            break;
    }
}
}   // namespace f4m_1412687c0

// @f4 0x141268820
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_ddaa98aa32d5d4bf21938e7fed09bc7a> >   inventoryuseruiinterface.h:95
namespace f4m_141268830 {
struct Owner;
struct Source;

struct CountVisitor
{
    Owner* owner;
    uint32_t* first;
    uint32_t* second;
    Source* source;
};

struct Collection
{
    void BGSInventoryItem_ForEachStack(CountVisitor& visitor);
};

struct Registry
{
    Collection* BGSInventoryInterface_RequestInventoryItem(Owner* owner);
};

extern Registry* DAT_1458d4980;

void InventoryUserUIInterfaceEntry_ForEachEntryStack(Owner* owner, Source* source)
{
    Owner* self = owner;
    Collection* collection = DAT_1458d4980->BGSInventoryInterface_RequestInventoryItem(owner);
    if (collection)
    {
        uint32_t first = 0;
        uint32_t second = 0;
        CountVisitor visitor = { self, &first, &second, source };
        collection->BGSInventoryItem_ForEachStack(visitor);
    }
}
}   // namespace f4m_141268830

// @f4 0x141268890
// BGSListForm::ForEachInList<<lambda_d94bfea70e93c126f990a9aa31017893> >   bgslistform.h:75
namespace f4m_1412688a0 {
struct BGSKeyword; // src: PDB 1.10.155
struct TBO_InstanceData; // src: PDB 1.10.155

struct BaseFormComponent // src: PDB 1.10.155
{
  virtual ~BaseFormComponent();
};

struct IKeywordFormBase // src: PDB 1.10.155
{
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *keyword, const TBO_InstanceData *instance);
};

struct BGSKeywordForm : BaseFormComponent, IKeywordFormBase // src: PDB 1.10.155
{
  BGSKeyword **pKeywordsA; // 0x10
  unsigned int uiNumKeywords; // 0x18
};

struct TESForm : BaseFormComponent // src: PDB 1.10.155
{
  void *sourceFiles; // 0x08
  unsigned int iFormFlags; // 0x10
  unsigned int iFormID; // 0x14
  unsigned short sInGameFormFlags; // 0x18
  unsigned char cFormType; // 0x1a
};

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *begin() const
  {
    T *p = nullptr;
    if (size != 0) {
      p = (T *)data;
    }
    return p;
  }

  T *end() const
  {
    T *p = nullptr;
    if (size != 0) {
      p = (T *)data + size;
    }
    return p;
  }
};

struct BGSListForm : TESForm // src: PDB 1.10.155
{
  BSTArray<TESForm *, BSTArrayHeapAllocator> ArrayOfForms; // 0x20
  BSTArray<unsigned int, BSTArrayHeapAllocator> *pScriptAddedTempFormA; // 0x38
  unsigned int iScriptAddedFormCount; // 0x40
};

// The ContainerMenu::TransferItem filter lambda's captures.  src: PDB 1.10.155
struct TransferItemCheck {
  TESForm **pobj; // 0x00
  bool *canContain; // 0x08
  const TBO_InstanceData **pinst; // 0x10
};

BGSKeywordForm *BGSKeywordForm_GetFormAsKeywordForm(TESForm *form); // BGSKeywordForm::GetFormAsKeywordForm // src: PDB 1.10.155

// src: PDB 1.10.155 (BGSListForm::ForEachInList<<lambda_d94bfea70e93c126f990a9aa31017893>>)
void BGSListForm_ForEachInList(BGSListForm *pListForm, TransferItemCheck *arFunc)
{
  for (auto it = pListForm->ArrayOfForms.begin(),
           itEnd = pListForm->ArrayOfForms.end();
       it != itEnd; ++it) {
    TESForm *pForm = *it;
    if (pForm->cFormType != 4) {
      *arFunc->canContain = (*arFunc->pobj == pForm);
    } else {
      if (BGSKeywordForm_GetFormAsKeywordForm(*arFunc->pobj) != nullptr) {
        BGSKeywordForm *pKeywordForm = BGSKeywordForm_GetFormAsKeywordForm(*arFunc->pobj);
        *arFunc->canContain = pKeywordForm->HasKeyword((const BGSKeyword *)pForm, *arFunc->pinst);
      }
    }
    if (*arFunc->canContain) {
      break;
    }
  }
}
}   // namespace f4m_1412688a0

// @f4 0x1412689d0
// BGSInventoryItem::ForEachStack<<lambda_e684aac89406b89ccd660fb89311638e> >   bgsinventoryitem.h:265
namespace f4m_1412689e0 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult_140b01300 { kStop_140b01300 = 0, kContinue_140b01300 = 1 };

struct Stack_140b01300 {
	char pad00[0x10];
	Stack_140b01300* spNextStack; // +0x10
};

struct SmallArrayUInt16_140b01300 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry_140b01300 {
	char pad00[8];
	SmallArrayUInt16_140b01300 usStackIndexA;
};

struct ItemFunctor_140b01300;
extern "C" ForEachResult_140b01300 lambda_ddaa98aa_op_call(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

struct ItemFunctor_140b01300 {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda_140b01300 {
	const Entry_140b01300& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor_140b01300& functor;
};

struct BGSInventoryItem_140b01300 {
	void* pObject;
	Stack_140b01300* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult_140b01300 BGSInventoryItem_ForEachStack(const BGSInventoryItem_140b01300* apItem, const Lambda_140b01300& arFunctor)
{
	ForEachResult_140b01300 result = kContinue_140b01300;
	Stack_140b01300* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult_140b01300 res = kContinue_140b01300;
		const SmallArrayUInt16_140b01300& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = lambda_ddaa98aa_op_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue_140b01300 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop_140b01300;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue_140b01300);
	return result;
}
}   // namespace f4m_1412689e0

// @f4 0x141268a80
// BGSInventoryItem::ForEachStack<nsContainerMenu::BatteryCollector>   bgsinventoryitem.h:256
namespace f4m_141268a90 {
struct Node_141268a90
{
    char pad00[0x10];
    Node_141268a90* next;       // 0x10
    char pad18[0x20 - 0x18];
    uint32_t value;             // 0x20
};

struct Source_141268a90 { void* first; };

struct Target_141268a90
{
    char pad00[0x18];
    Source_141268a90** source;  // 0x18
    uint32_t index;             // 0x20

    Source_141268a90* GetSource() const { return *source; }
};

bool PowerArmor_IsPowerArmorBattery(void* p);
void BSTArray_Add_3(Target_141268a90* t, uint32_t a, void* b, uint32_t c);

class List_141268a90
{
public:
    char pad00[8];
    Node_141268a90* head;       // 0x08

    int BGSInventoryItem_ForEachStack_2(Target_141268a90* t);
};

int List_141268a90::BGSInventoryItem_ForEachStack_2(Target_141268a90* t)
{
    bool done = false;
    Node_141268a90* n = head;
    while (!done)
    {
        if (!n)
        {
            done = true;
        }
        else
        {
            if (PowerArmor_IsPowerArmorBattery(t->GetSource()))
                BSTArray_Add_3(t, n->value, t->GetSource(), t->index);
            ++t->index;
            n = n->next;
        }
    }
    return 1;
}
}   // namespace f4m_141268a90

// @f4 0x141268ae0
// IsInArray<TESQuest *,ArrayEqualFunctor<TESQuest *,TESQuest *>,BSScrapArrayAllocator,TESQuest *>   bstarrayalg.h:305
namespace f4m_141268af0 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder_141268af0 {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_f(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder_141268af0::IsInArray_f(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_141268af0

// @f4 0x141268b40
// IsInArray<TESQuest *,BSScrapArrayAllocator,TESQuest *>   bstarrayalg.h:310
namespace f4m_141268b50 {
struct Listener;

struct ListenerArray
{
    void* policy;
    BSTArrayHeapAllocator storage;
    BSTArrayBase elements;

    bool IsInArray_2(Listener* const& listener) const;
};

bool ListenerArray::IsInArray_2(Listener* const& listener) const
{
    const uint32_t count = elements.size;
    uint32_t found = UINT32_MAX;
    uint32_t index = 0;
    if (count)
    {
        do
        {
            if (found != UINT32_MAX)
                break;
            if (static_cast<Listener* const*>(storage.data)[index] == listener)
                found = index;
            ++index;
        } while (index < count);
    }
    return found != UINT32_MAX;
}
}   // namespace f4m_141268b50

// @f4 0x141268ba0
// BSTGlobalEvent::Notify<OpenContainerMenuEventData>   bstglobalevent.h:86
namespace f4m_141268bb0 {
struct Manager141268bb0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source141268bb0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager141268bb0* DAT_145a65b08;
extern Source141268bb0* DAT_1458cec18;
extern char DAT_145a65b50[];
Manager141268bb0* BSTGlobalEvent_EventSource_ctor(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager141268bb0* manager = DAT_145a65b08;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor(DAT_145a65b50, DAT_1458cec18->data);
        DAT_145a65b08 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_141268bb0

// @f4 0x141268bf0
// SortedInsert<unsigned int,<lambda_77cf27659ab6a38da20939f53163831b>,BSTSmallArrayHeapAllocator<16> >   bstarrayalg.inl:336
namespace f4m_141268c00 {
struct SortKey_141268c00
{
    uint8_t pad[0x24];
    uint8_t flags;
};

struct SortedArray_141268c00
{
    void* unk00;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    int32_t size;
};

void BSTArray_Insert(SortedArray_141268c00* self, int index, void* value);

int SortedInsert_f(SortedArray_141268c00* self, void* value, SortKey_141268c00** key)
{
    uint32_t found = 0xffffffff;
    if (self->size == 0)
        found = 0;
    else
    {
        int lo = 0;
        int hi = self->size - 1;
        while (lo <= hi)
        {
            if (found != 0xffffffff)
                break;
            int mid = ((hi - lo) >> 1) + lo;
            int cmp = ((*key)->flags & 7) ? 1 : -1;
            if (cmp > 0)
                lo = mid + 1;
            else if (cmp < 0)
                hi = mid - 1;
            else
                found = mid;
        }
        if (found == 0xffffffff)
            found = lo;
    }
    if (found != 0xffffffff)
        BSTArray_Insert(self, found, value);
    return (int)found;
}
}   // namespace f4m_141268c00

// @f4 0x141268c80
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Movie,char const [48]>   bsgfxobject.h:91
namespace f4m_141268c90 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_141268c90

// @f4 0x141268d40
// BSScrapArray<InventoryUserUIInterfaceEntry>::BSScrapArray<InventoryUserUIInterfaceEntry>   bsscraparray.inl:23
namespace f4m_141268d50 {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_141268d50

// @f4 0x141268d70
// BSTArray<nsContainerMenu::BatteryCollector::Data,BSTArrayHeapAllocator>::BSTArray<nsContainerMenu::BatteryCollector::Data,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141268d80 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141268d80

// @f4 0x141268d90
// BSTArray<InventoryUserUIInterfaceEntry,BSScrapArrayAllocator>::BSTArray<InventoryUserUIInterfaceEntry,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_141268da0 {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_ctor_2(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_141268da0

// @f4 0x141268e10
// TMenuFactory<ContainerMenu,&g_pContainerMenuNameA>::TMenuFactory<ContainerMenu,&g_pContainerMenuNameA>   tmenufactory.h:39
namespace f4m_141268e20 {
extern unsigned char g_pContainerMenuNameA_f[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void TMenuFactory_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_ctor(void* object, void* object2)
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = UI_ctor(DAT_145a66dd0);
    }
    UI_RegisterMenu(DAT_1458d0898, g_pContainerMenuNameA_f, TMenuFactory_CreateMenu, object2);
    return object;
}
}   // namespace f4m_141268e20

// @f4 0x141268e70
// nsContainerMenu::BatteryCollector::BatteryCollector   containermenu.cpp:136
namespace f4m_141268e80 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned __int64 u18;
	unsigned int u20;
};
void BSTArrayHeapAllocator_ctor(Object* apThis);
void BSTArrayBase_ctor(void* apThis);

Object* nsContainerMenu_BatteryCollector_ctor(Object* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_141268e80

// @f4 0x141268fc0
// BSScrapArray<InventoryUserUIInterfaceEntry>::~BSScrapArray<InventoryUserUIInterfaceEntry>
namespace f4m_141268fd0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_141268fd0

// @f4 0x141268fe0
// BSTArray<nsContainerMenu::BatteryCollector::Data,BSTArrayHeapAllocator>::~BSTArray<nsContainerMenu::BatteryCollector::Data,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141268ff0 {
struct NsContainerMenu_BatteryCollector_Data;  // nsContainerMenu::BatteryCollector::Data
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator>
struct NsContainerMenu_BatteryCollector_DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NsContainerMenu_BatteryCollector_DataArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141268ff0

// @f4 0x141269020
// BSTArray<InventoryUserUIInterfaceEntry,BSScrapArrayAllocator>::~BSTArray<InventoryUserUIInterfaceEntry,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141269030 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_2(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_141269030

// @f4 0x141269080
// nsContainerMenu::BatteryCollector::~BatteryCollector
namespace f4m_141269090 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void nsContainerMenu_BatteryCollector_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::nsContainerMenu_BatteryCollector_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141269090

// @f4 0x141269180
// nsContainerMenu::BatteryCollector::operator()   containermenu.cpp:139
namespace f4m_141269190 {
unsigned char PowerArmor_IsPowerArmorBattery(__int64);
void BSTArray_Add_3(__int64, int, __int64, int);

static bool IsValid(const void* cur, const void* end)
{
    return cur != end && cur != nullptr;
}

int nsContainerMenu_BatteryCollector_op_call(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned char v1012;
    __int64 v1021;
    unsigned int v1022;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1025;

    *(__int64*)((char*)a0 + 24) = a1;
    *(int*)((char*)a0 + 32) = 0;
    v1004 = *(__int64*)((char*)a1 + 8);
    v1005 = a0;
    while (IsValid((const void*)v1004, 0))
    {
        v1006 = *(__int64*)((char*)v1005 + 24);
        v1007 = *(__int64*)((char*)v1006);
        v1012 = PowerArmor_IsPowerArmorBattery(v1007);
        if (v1012 != 0)
        {
            v1021 = *(__int64*)((char*)v1005 + 24);
            v1022 = *(unsigned int*)((char*)v1005 + 32);
            v1023 = *(unsigned int*)((char*)v1004 + 32);
            v1024 = *(__int64*)((char*)v1021);
            v1025 = v1005;
            BSTArray_Add_3(v1025, (int)v1023, v1024, (int)v1022);
        }
        *(int*)((char*)v1005 + 32) += 1;
        v1004 = *(__int64*)((char*)v1004 + 16);
    }
    return 1;
}
}   // namespace f4m_141269190

// @f4 0x1412691f0
// nsContainerMenu::BatteryCollector::operator()   containermenu.cpp:147
namespace f4m_141269200 {
uint8_t PowerArmor_IsPowerArmorBattery(char*);
void BSTArray_Add_3(char*, uint32_t, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t nsContainerMenu_BatteryCollector_op_call_2(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    char* value2 = *reinterpret_cast<char**>(value1);
    uint8_t result3 = PowerArmor_IsPowerArmorBattery(value2);
    if (result3 != 0) {
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x18));
        uint32_t value5 = *reinterpret_cast<uint32_t*>((arg0 + 0x20));
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x20));
        char* value7 = *reinterpret_cast<char**>(value4);
        BSTArray_Add_3(arg0, value6, value7, value5);
    }
    *reinterpret_cast<uint32_t*>((arg0 + 0x20)) += 1;
    return 1;
}
}   // namespace f4m_141269200

// @f4 0x141269240
// nsContainerMenu::CanPickPocketAliasChecker::operator()   containermenu.cpp:182
namespace f4m_141269250 {
struct FUN_141269250_Data
{
    uint8_t  unk00[0x1c];
    uint32_t unkLow : 21; // 0x1c
    uint32_t bit21 : 1;
    uint32_t unkHigh : 10;
    bool IsBit21() const { return bit21 ? true : false; }
};

// Reasoned: records whether bit 21 of the data's flags is clear; returns it as 0 or 1.
struct FUN_141269250_Object
{
    uint32_t nsContainerMenu_CanPickPocketAliasChecker_op_call(const FUN_141269250_Data* data);

    uint64_t unk00;
    bool     clear; // 0x08
};

uint32_t FUN_141269250_Object::nsContainerMenu_CanPickPocketAliasChecker_op_call(const FUN_141269250_Data* data)
{
    clear = data->IsBit21() ? false : true;
    return clear ? 1 : 0;
}
}   // namespace f4m_141269250

// @f4 0x141269260
// nsContainerMenu::ConfirmTakeAllTheThingsCallback::operator()   containermenu.cpp:122
namespace f4m_141269270 {
char* InterfaceStrings_QContainerMenu();
void BSUIMessageData_SendUIStringMessage(char*, uint32_t, char*);
void ContainerMenuBase_SetMessageBoxMode(char*, uint32_t);
extern char strTakeAllTheThings_f[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void nsContainerMenu_ConfirmTakeAllTheThingsCallback_op_call(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        char* result1 = InterfaceStrings_QContainerMenu();
        BSUIMessageData_SendUIStringMessage(result1, 6, strTakeAllTheThings_f);
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
    ContainerMenuBase_SetMessageBoxMode(value3, 0);
}
}   // namespace f4m_141269270

// @f4 0x141269780
// nsContainerMenu::CanPickPocketAliasChecker::`scalar deleting destructor'
namespace f4m_141269790 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIAliasFunctor@TESObjectREFRDef@@)
namespace TESObjectREFRDef {
    class IAliasFunctor {
    public:
        virtual ~IAliasFunctor() {}
    };
}

// src: RTTI (.?AVCanPickPocketAliasChecker@nsContainerMenu@@)
namespace nsContainerMenu {
    class CanPickPocketAliasChecker : public TESObjectREFRDef::IAliasFunctor {
    public:
        virtual ~CanPickPocketAliasChecker() {}
    };
}

// src: RTTI (slot 0 of nsContainerMenu::CanPickPocketAliasChecker's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsContainerMenu::CanPickPocketAliasChecker* object, unsigned int flags)
{
    object->nsContainerMenu::CanPickPocketAliasChecker::~CanPickPocketAliasChecker();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141269790

// @f4 0x1412697d0
// nsContainerMenu::ConfirmTakeAllTheThingsCallback::`scalar deleting destructor'
namespace f4m_1412697e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* nsContainerMenu_ConfirmTakeAllTheThingsCallback_scalar_deleting_destructor(unsigned int flags);
};

void* IMessageBoxCallback::nsContainerMenu_ConfirmTakeAllTheThingsCallback_scalar_deleting_destructor(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412697e0

// @f4 0x141269820
// ContainerMenu::`scalar deleting destructor'
namespace f4m_141269830 {
extern "C" void ContainerMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *ContainerMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::ContainerMenu_scalar_deleting_destructor(unsigned int flag)
{
    ContainerMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_141269830

// @f4 0x141269860
// OpenContainerMenuMessage::`scalar deleting destructor'
namespace f4m_141269870 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void UIMessage_dtor(void* object);

// src: RTTI (IUIMessageData, vtable slot 0 is its scalar deleting destructor)
class IUIMessageData
{
public:
	virtual ~IUIMessageData() { UIMessage_dtor(this); }

	void* OpenContainerMenuMessage_scalar_deleting_destructor(unsigned int flags);
};

void* IUIMessageData::OpenContainerMenuMessage_scalar_deleting_destructor(unsigned int flags)
{
	this->IUIMessageData::~IUIMessageData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141269870

// @f4 0x141269980
// BSTArray<nsContainerMenu::BatteryCollector::Data,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141269990 {
struct NsContainerMenu_BatteryCollector_Data;  // nsContainerMenu::BatteryCollector::Data

// BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator>
struct NsContainerMenu_BatteryCollector_DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NsContainerMenu_BatteryCollector_DataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(nsContainerMenu::BatteryCollector::Data) */);
}
}   // namespace f4m_141269990

// @f4 0x1412699c0
// BSTArray<InventoryUserUIInterfaceEntry,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1412699d0 {
struct InventoryUserUIInterfaceEntry;  // InventoryUserUIInterfaceEntry
class ScrapHeap;

// BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>
struct InventoryUserUIInterfaceEntryArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t InventoryUserUIInterfaceEntryArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(InventoryUserUIInterfaceEntry) */);
}
}   // namespace f4m_1412699d0

// @f4 0x141269a00
// ContainerMenu::CanTransferItem   containermenu.h:105
namespace f4m_141269a10 {
unsigned char ContainerMenu_IsPlantedExplosiveWeapon();

bool ContainerMenu_CanTransferItem()
{
    unsigned char result = ContainerMenu_IsPlantedExplosiveWeapon();
    return result == 0;
}
}   // namespace f4m_141269a10

// @f4 0x141269a20
// BSTArray<nsContainerMenu::BatteryCollector::Data,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141269a30 {
struct NsContainerMenu_BatteryCollector_Data;  // nsContainerMenu::BatteryCollector::Data

// BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator>
struct NsContainerMenu_BatteryCollector_DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NsContainerMenu_BatteryCollector_DataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141269a30

// @f4 0x141269c20
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<16> >::Insert   bstarray.inl:745
namespace f4m_141269c30 {
// The allocator of a small array.  src: RTTI (class key of the allocator functor)
// The sign bit of the capacity selects the block stored in the object itself.
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData()
    {
        return (static_cast<uint32_t>(capacity) & 0x80000000u) != 0 ? static_cast<void*>(local) : data;
    }

    uint32_t GetCapacity() const
    {
        return static_cast<uint32_t>(capacity) & 0x7FFFFFFFu;
    }

    int32_t capacity;
    union
    {
        void* data;
        char local[N];
    };
};

typedef uint32_t Element;

// Shared insert helper: makes room for one element at index and moves the tail.
bool BSTArrayBase_InsertUninitialized(void* base,
                   const BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >& functor,
                   void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct SmallArray
{
    BSTSmallArrayHeapAllocator<16> allocator;
    BSTArrayBase base;
};

// BSTArray_Insert: inserts one element at the given index and reports success.
bool BSTArray_Insert(SmallArray* self, uint32_t index, const Element& value)
{
    bool result = BSTArrayBase_InsertUninitialized(&self->base,
                                BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(&self->allocator),
                                self->allocator.GetData(), self->allocator.GetCapacity(), index,
                                static_cast<uint32_t>(sizeof(Element)));
    if (result)
    {
        Element* slot = static_cast<Element*>(self->allocator.GetData()) + index;
        if (slot)
            *slot = value;
    }
    return result;
}
}   // namespace f4m_141269c30

// @f4 0x141269cc0
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<16> >::InsertUninitialized   bstarray.inl:1024
namespace f4m_141269cd0 {
// Inline-capacity allocator: the count's high bit says the block is the inline buffer.
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    int32_t count;      // 0x00
    int32_t unused;     // 0x04
    union
    {
        void* block;    // 0x08
        char  inlineData[N];
    };
};

struct Element
{
    uint8_t data[4];
};

// The allocator followed by the element count it backs.
struct InlineArray
{
    BSTSmallArrayHeapAllocator<16> allocator;
    BSTArrayBase                   base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   const void* items, uint32_t count, uint32_t index, uint32_t itemSize);

void BSTArray_InsertUninitialized(InlineArray* array, uint32_t index)
{
    uint32_t count = (uint32_t)array->allocator.count & 0x7fffffffu;

    const void* items;
    if (array->allocator.count < 0)
    {
        items = array->allocator.inlineData;
    }
    else
    {
        items = array->allocator.block;
    }

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > allocator(&array->allocator);

    BSTArrayBase_InsertUninitialized(&array->base, allocator, items, count, index, sizeof(Element));
}
}   // namespace f4m_141269cd0

// @f4 0x141269d10
// BSTEventSource<OpenContainerMenuEventData>::Notify   bstevent.h:207
namespace f4m_141269d20 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141269d20Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141269d20Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141269d20;
class Unknown141269d20;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141269d20 {
public:
    virtual ~UnknownSink141269d20();
    virtual int ProcessEvent(const UnknownEvent141269d20* event, Unknown141269d20* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141269d20 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141269d20*> sinks;
    BSTArray<UnknownSink141269d20*> pendingRegisters;
    BSTArray<UnknownSink141269d20*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent141269d20* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141269d20::BSTEventSource_Notify(const UnknownEvent141269d20* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141269d20

// @f4 0x142ac78d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac78e0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac78e0

// @f4 0x142ac78f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac7900 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac7900

// @f4 0x142ac7910
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac7920 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac7920

// @f4 0x142ac7920
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac7930 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac7930

// @f4 0x142ac7940
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac7950 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac7950

// @f4 0x142ac7960
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ac7970 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ac7970

// @f4 0x142ac79f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac7a00 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac7a00

// @f4 0x142ac7a10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac7a20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac7a20

// @f4 0x142ac7a30
// `dynamic initializer for 'g_ContainerMenuFactory''   containermenu.cpp:54
namespace f4m_142ac7a40 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_ContainerMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "ContainerMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142ac7a40

// @f4 0x142ac7a70
// nsContainerMenu::`dynamic initializer for 'strSwitchLeft''   containermenu.cpp:108
namespace f4m_142ac7a80 {
class BSFixedString;

extern BSFixedString nsContainerMenu_strSwitchLeft;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void nsContainerMenu_destroy_strSwitchLeft();
extern int atexit_f(void (*cleanup)());

void nsContainerMenu_init_strSwitchLeft()
{
    BSFixedString_ctor(&nsContainerMenu_strSwitchLeft, "Switch Left");
    atexit_f(nsContainerMenu_destroy_strSwitchLeft);
}
}   // namespace f4m_142ac7a80

// @f4 0x142ac7aa0
// nsContainerMenu::`dynamic initializer for 'strSwitchRight''   containermenu.cpp:109
namespace f4m_142ac7ab0 {
class BSFixedString;

extern BSFixedString nsContainerMenu_strSwitchRight;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void nsContainerMenu_destroy_strSwitchRight();
extern int atexit_f(void (*cleanup)());

void nsContainerMenu_init_strSwitchRight()
{
    BSFixedString_ctor(&nsContainerMenu_strSwitchRight, "Switch Right");
    atexit_f(nsContainerMenu_destroy_strSwitchRight);
}
}   // namespace f4m_142ac7ab0

// @f4 0x142ac7ad0
// nsContainerMenu::`dynamic initializer for 'strTakeAllTheThings''   containermenu.cpp:110
namespace f4m_142ac7ae0 {
class BSFixedString;

extern BSFixedString strTakeAllTheThings_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void nsContainerMenu_destroy_strTakeAllTheThings();
extern int atexit_f(void (*cleanup)());

void nsContainerMenu_init_strTakeAllTheThings()
{
    BSFixedString_ctor(&strTakeAllTheThings_f, "Take All");
    atexit_f(nsContainerMenu_destroy_strTakeAllTheThings);
}
}   // namespace f4m_142ac7ae0

// @f4 0x142ac7b60
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac7b70 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adb5a4;
extern float DAT_145adb5a8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adb5a4 = fBS2HkScaleSC_f;
	DAT_145adb5a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac7b70

// @f4 0x142ac7b90
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac7ba0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adb594;
extern float DAT_145adb598;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adb594 = fHk2BSScaleSC;
	DAT_145adb598 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac7ba0

// @f4 0x142bf0f00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf0f10 {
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
void DestroyNiPtrArray_142bf0f10() {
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
}   // namespace f4m_142bf0f10

// @f4 0x142bf0fc0
// `dynamic atexit destructor for 'fPackratRatio''
namespace f4m_142bf0fd0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* fPackratRatio_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPackratRatio:Interface" (the key of the setting at fPackratRatio_f)
void DestroyINISetting_fPackratRatio_Interface()
{
	fPackratRatio_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&fPackratRatio_f));
	Setting_dtor(&fPackratRatio_f);
}
}   // namespace f4m_142bf0fd0

// @f4 0x142bf1000
// nsContainerMenu::`dynamic atexit destructor for 'strSwitchLeft''
namespace f4m_142bf1010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nsContainerMenu_strSwitchLeft;
void BSFixedString_dtor(void *object);

void nsContainerMenu_destroy_strSwitchLeft() { BSFixedString_dtor(&nsContainerMenu_strSwitchLeft); }
}   // namespace f4m_142bf1010

// @f4 0x142bf1010
// nsContainerMenu::`dynamic atexit destructor for 'strSwitchRight''
namespace f4m_142bf1020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nsContainerMenu_strSwitchRight;
void BSFixedString_dtor(void *object);

void nsContainerMenu_destroy_strSwitchRight() { BSFixedString_dtor(&nsContainerMenu_strSwitchRight); }
}   // namespace f4m_142bf1020

// @f4 0x142bf1020
// nsContainerMenu::`dynamic atexit destructor for 'strTakeAllTheThings''
namespace f4m_142bf1030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strTakeAllTheThings_f;
void BSFixedString_dtor(void *object);

void nsContainerMenu_destroy_strTakeAllTheThings() { BSFixedString_dtor(&strTakeAllTheThings_f); }
}   // namespace f4m_142bf1030
