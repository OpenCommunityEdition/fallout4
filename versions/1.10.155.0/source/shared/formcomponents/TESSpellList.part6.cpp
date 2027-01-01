#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stddef.h>
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1401667e0
// TESSpellList::~TESSpellList   tesspelllist.cpp:44
namespace f4m_1401667f0 {
struct SpellListData;

struct TESSpellList
{
    const void* dispatch;
    SpellListData* data;
};

struct MemoryManager;

extern const char DAT_142c4bf38;
extern const char DAT_142c5a3d8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void TESSpellList_SpellData_dtor(SpellListData* data);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void TESSpellList_dtor(TESSpellList* list)
{
    list->dispatch = &DAT_142c5a3d8;
    SpellListData* data = list->data;
    if (data)
    {
        TESSpellList_SpellData_dtor(data);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, data, false);
        list->data = 0;
    }
    list->dispatch = &DAT_142c4bf38;
}
}   // namespace f4m_1401667f0

// @f4 0x1401674a0
// TESSpellList::AddSpell   tesspelllist.cpp:128
namespace f4m_1401674b0 {
class SpellItem;
class TESLevSpell;
class TESShout;
struct SpellMemory {
    void MemoryManager_Deallocate(void* block, bool aligned);
    void MemoryManager_UpdateInitState(unsigned* state);
};
extern SpellMemory DAT_1438cc980;
extern unsigned DAT_1438cce00;
static SpellMemory& spellMemory() {
    if (DAT_1438cce00 != 2)
        DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
    return DAT_1438cc980;
}
void* AllocateDefaultAlignedBytes(size_t auiBytes);
void* operator new[](size_t auiBytes);
struct SpellListData {
    SpellItem** spells;
    TESLevSpell** leveled;
    TESShout** shouts;
    unsigned count, leveledCount, shoutCount;
    SpellListData() : spells(0), leveled(0), shouts(0), count(0), leveledCount(0), shoutCount(0) {}
    static void* operator new(size_t size) {
        return AllocateDefaultAlignedBytes(size);
    }
};
class TESSpellList {
public:
    void* vtable;
    SpellListData* pSpellData;
    bool AddSpell(TESLevSpell* apSpellIn);
};
class TESActorBase {
public:
    char pad[0xe8];
    TESSpellList spellList;
};
class Actor {
public:
    TESActorBase* GetActorBase() const;
};
extern Actor* pPlayer;
static inline TESSpellList* GetPlayerSpellList() {
    TESActorBase* base = pPlayer->GetActorBase();
    return base ? &base->spellList : 0;
}

// src: PC_PDB_2019 0x1401674b0
bool TESSpellList::AddSpell(TESLevSpell* apSpellIn) {
    if (apSpellIn) {
        bool found = false;
        if (pSpellData) {
            for (unsigned i = 0; i < pSpellData->leveledCount; ++i) {
                if (pSpellData->leveled[i] == apSpellIn) {
                    found = true;
                    i = pSpellData->leveledCount;
                }
            }
        }
        if (found || this == GetPlayerSpellList())
            return false;
        if (!pSpellData)
            pSpellData = new SpellListData();
        TESLevSpell** slots = new TESLevSpell*[pSpellData->leveledCount + 1];
        for (unsigned i = 0; i < pSpellData->leveledCount; ++i)
            slots[i] = pSpellData->leveled[i];
        slots[pSpellData->leveledCount] = apSpellIn;
        TESLevSpell** old = pSpellData->leveled;
        spellMemory().MemoryManager_Deallocate(old, false);
        pSpellData->leveled = slots;
        ++pSpellData->leveledCount;
        return true;
    }
    return false;
}
}   // namespace f4m_1401674b0

// @f4 0x140167820
// TESSpellList::AddSpell   tesspelllist.cpp:183
namespace f4m_140167830 {
// src: PC_PDB_2019 (form component hierarchy)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
};

class SpellItem : public TESForm
{
};

class TESLevSpell : public TESForm
{
};

class TESShout : public TESForm
{
};

class TESSpellList : public BaseFormComponent
{
public:
    bool AddSpell(TESForm* apSpellIn);
    bool AddSpell(SpellItem* apSpell);
    bool AddSpell(TESLevSpell* apLevSpell);
    bool AddSpell(TESShout* apShout);

private:
    struct SpellData;
    SpellData* pSpellData;
};

extern __declspec(thread) bool TESDataHandler_bSaveLoad;

// src: PC_PDB_2019 0x140167830
bool TESSpellList::AddSpell(TESForm* apSpellIn)
{
    bool added = true;
    if (TESDataHandler_bSaveLoad)
    {
        AddSpell(static_cast<SpellItem*>(apSpellIn));
    }
    else if (SpellItem* spell = dynamic_cast<SpellItem*>(apSpellIn))
    {
        added = AddSpell(spell);
    }
    else if (TESLevSpell* leveledSpell = dynamic_cast<TESLevSpell*>(apSpellIn))
    {
        added = AddSpell(leveledSpell);
    }
    else if (TESShout* shout = dynamic_cast<TESShout*>(apSpellIn))
    {
        added = AddSpell(shout);
    }
    return added;
}
}   // namespace f4m_140167830

// @f4 0x140167b20
// TESSpellList::RemoveSpell   tesspelllist.cpp:632
namespace f4m_140167b30 {
struct TESForm;

struct TESForm
{
    uint8_t pad0[0x1a];
    uint8_t m1a;
};

extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cec50[];
extern unsigned char DAT_1436d7ed8[];
extern unsigned char DAT_1436d7f00[];
void TESSpellList_RemoveSpell_3(void*, void*, unsigned char);
void TESSpellList_RemoveSpell(void*, void*, unsigned char);
void TESSpellList_RemoveSpell_2(void*, void*, unsigned char);
void* RTDynamicCast(void*, int, void*, void*, int);

void TESSpellList_RemoveSpell_4(void* apThis, TESForm* apSpell, unsigned char abMaintainOrder)
{
    uint32_t type = apSpell->m1a;
    unsigned char maintain = abMaintainOrder;
    TESForm* form = apSpell;
    void* self = apThis;
    if (type != 0x19)
    {
        if (type != 0x55)
        {
            if (type != 0x7b)
            {
                return;
            }
            void* spell = RTDynamicCast(form, 0, DAT_1436cb140, DAT_1436d7f00, 0);
            TESSpellList_RemoveSpell_2(self, spell, maintain);
            return;
        }
        void* spell = RTDynamicCast(form, 0, DAT_1436cb140, DAT_1436d7ed8, 0);
        TESSpellList_RemoveSpell(self, spell, maintain);
        return;
    }
    void* spell = RTDynamicCast(form, 0, DAT_1436cb140, DAT_1436cec50, 0);
    TESSpellList_RemoveSpell_3(self, spell, maintain);
}
}   // namespace f4m_140167b30

// @f4 0x1401682a0
// <lambda_4359255a9987a780ff983bce15457ba7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401682b0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4359255a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401682b0

// @f4 0x140168400
// <lambda_8ee254ca0da952f5a8a6752f5f051688>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140168410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8ee254ca_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140168410

// @f4 0x1401689f0
// BSScrapArray<SpellItem *>::~BSScrapArray<SpellItem *>
namespace f4m_140168a00 {
struct SpellItem;  // SpellItem
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<SpellItem*, BSScrapArrayAllocator>
struct SpellItemPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void SpellItemPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140168a00

// @f4 0x140168a20
// BSScrapArray<TESLevSpell *>::~BSScrapArray<TESLevSpell *>
namespace f4m_140168a30 {
struct TESLevSpell;  // TESLevSpell
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESLevSpell*, BSScrapArrayAllocator>
struct TESLevSpellPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESLevSpellPtrArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140168a30

// @f4 0x140168a50
// BSScrapArray<TESShout *>::~BSScrapArray<TESShout *>
namespace f4m_140168a60 {
struct TESShout;  // TESShout
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESShout*, BSScrapArrayAllocator>
struct TESShoutPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_3();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESShoutPtrArrayScrap::BSScrapArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140168a60

// @f4 0x1429accf0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429acd00 {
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
}   // namespace f4m_1429acd00

// @f4 0x1429acd20
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429acd30 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429acd30

// @f4 0x142b58410
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b58420 {
struct Resource
{
    virtual void Detach() = 0;
    virtual void DeleteThis() = 0;

    long referenceFlags;
};

struct ResourceSlot
{
    Resource* resource;
    uint64_t key;
};

extern ResourceSlot DAT_1438cd038[0x200000];

void destroy_HandleEntries()
{
    int32_t remaining = 0x1fffff;
    ResourceSlot* slot = DAT_1438cd038 + 0x200000;
    do
    {
        Resource* resource = (--slot)->resource;
        if (resource && ((_InterlockedExchangeAdd(&resource->referenceFlags, -1) - 1) & 0x3ff) == 0)
            resource->DeleteThis();
    } while (--remaining >= 0);
}
}   // namespace f4m_142b58420
