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

// @f4 0x140166720
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140166730 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140166730

// @f4 0x140166770
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140166780 {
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
}   // namespace f4m_140166780

// @f4 0x1401667c0
// TESSpellList::TESSpellList   tesspelllist.cpp:36
namespace f4m_1401667d0 {
extern void* DAT_142c5a3d8[];

void** TESSpellList_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142c5a3d8;
	return apThis;
}
}   // namespace f4m_1401667d0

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

// @f4 0x140166870
// TESSpellList::InitializeDataComponent   tesspelllist.cpp:52
namespace f4m_140166880 {
// Does nothing (an empty override or callback).
void TESSpellList_InitializeDataComponent()
{
}
}   // namespace f4m_140166880

// @f4 0x140166880
// TESSpellList::ClearDataComponent   tesspelllist.cpp:59
namespace f4m_140166890 {
extern "C" void TESSpellList_SpellData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140166890 {
    uint64_t unk00;
    void* ptr08;
};

extern "C" void TESSpellList_ClearDataComponent(Cls_140166890* self)
{
    void* p = self->ptr08;
    if (p != nullptr) {
        TESSpellList_SpellData_dtor(p);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        self->ptr08 = nullptr;
    }
}
}   // namespace f4m_140166890

// @f4 0x140167210
// TESSpellList::FreeSpellList   tesspelllist.cpp:67
namespace f4m_140167220 {
extern "C" void TESSpellList_SpellData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140166890 {
    uint64_t unk00;
    void* ptr08;
};

extern "C" void TESSpellList_FreeSpellList(Cls_140166890* self)
{
    void* p = self->ptr08;
    if (p != nullptr) {
        TESSpellList_SpellData_dtor(p);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        self->ptr08 = nullptr;
    }
}
}   // namespace f4m_140167220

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

// @f4 0x140167650
// TESSpellList::AddSpell   tesspelllist.cpp:157
namespace f4m_140167660 {
inline void* operator new[](size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

inline void operator delete[](void* memory)
{
    MemoryManager::Instance().Deallocate(memory, false);
}

class SpellItem;
class TESLevSpell;
class TESShout;


class TESSpellList : public BaseFormComponent
{
public:
    struct SpellData
    {
        SpellData() : pSpellsA(0), pLevSpellsA(0), pShoutsA(0), uiNumSpells(0), uiNumLevSpells(0), uiNumShouts(0) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }
        static void operator delete(void* memory)
        {
            MemoryManager::Instance().Deallocate(memory, false);
        }

        SpellItem** pSpellsA;
        TESLevSpell** pLevSpellsA;
        TESShout** pShoutsA;
        unsigned int uiNumSpells;
        unsigned int uiNumLevSpells;
        unsigned int uiNumShouts;
    };

    bool AddSpell(TESShout* apShoutIn);

    SpellData* pSpellData;
};

// src: PC_PDB_2019 0x140167660
bool TESSpellList::AddSpell(TESShout* apShoutIn)
{
    bool bAdded = false;
    if (apShoutIn)
    {
        bool found = false;
        if (pSpellData)
        {
            for (unsigned int i = 0; i < pSpellData->uiNumShouts; ++i)
            {
                if (apShoutIn == pSpellData->pShoutsA[i])
                {
                    found = true;
                    i = pSpellData->uiNumShouts;
                }
            }
        }
        if (!found)
        {
            if (!pSpellData)
                pSpellData = new SpellData;

            TESShout** pNewShouts = new TESShout*[pSpellData->uiNumShouts + 1];
            for (unsigned int i = 0; i < pSpellData->uiNumShouts; ++i)
                pNewShouts[i] = pSpellData->pShoutsA[i];
            pNewShouts[pSpellData->uiNumShouts] = apShoutIn;
            delete[] pSpellData->pShoutsA;
            pSpellData->pShoutsA = pNewShouts;
            ++pSpellData->uiNumShouts;
            bAdded = true;
        }
    }
    return bAdded;
}
}   // namespace f4m_140167660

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

// @f4 0x140167920
// TESSpellList::RemoveSpell   tesspelllist.cpp:569
namespace f4m_140167930 {
class SpellItem;
class TESLevSpell;
class TESShout;

class BaseFormComponent
{
public:
	const void* const* vtable;
};

class TESSpellList : public BaseFormComponent
{
public:
	struct SpellData
	{
		SpellItem** pSpells;
		TESLevSpell** pLevSpells;
		TESShout** pShouts;
		uint32_t iNumSpells;
		uint32_t iNumLevSpells;
		uint32_t iNumShouts;
	};

	void RemoveSpell(SpellItem* apSpell, bool abMaintainOrder);

	SpellData* pSpellData;
};

// src: PC_PDB_2019 0x140167930
void TESSpellList::RemoveSpell(SpellItem* apSpell, bool abMaintainOrder)
{
	if (pSpellData)
	{
		for (uint32_t i = 0; i < pSpellData->iNumSpells; ++i)
		{
			if (pSpellData->pSpells[i] == apSpell)
			{
				if (abMaintainOrder)
				{
					for (uint32_t j = i; j < pSpellData->iNumSpells - 1; ++j)
					{
						pSpellData->pSpells[j] = pSpellData->pSpells[j + 1];
					}
				}
				else
				{
					pSpellData->pSpells[i] = pSpellData->pSpells[pSpellData->iNumSpells - 1];
				}
				i = pSpellData->iNumSpells--;
			}
		}
	}
}
}   // namespace f4m_140167930

// @f4 0x1401679c0
// TESSpellList::RemoveSpell   tesspelllist.cpp:590
namespace f4m_1401679d0 {
// addr: 0x1401679d0
// src: reasoned from disassembly shape

class TESLevSpell_1401679d0;

struct SpellData_1401679d0
{
    void** pSpellItems;
    TESLevSpell_1401679d0** pLevSpells;
    void** pShouts;
    uint32_t uiSpellItemCount;
    uint32_t uiLevSpellCount;
    uint32_t uiShoutCount;
    uint32_t unk24;
};

class TESSpellList_1401679d0
{
public:
    void* vtbl;
    SpellData_1401679d0* pSpellData;
};

void TESSpellList_RemoveSpell(TESSpellList_1401679d0* self, TESLevSpell_1401679d0* apSpell, bool abMaintainOrder)
{
    if (!self->pSpellData)
        return;

    for (uint32_t i = 0; i < self->pSpellData->uiLevSpellCount; ++i)
    {
        if (self->pSpellData->pLevSpells[i] == apSpell)
        {
            TESLevSpell_1401679d0** pSlot = &self->pSpellData->pLevSpells[i];
            if (abMaintainOrder)
            {
                for (uint32_t j = i; j < self->pSpellData->uiLevSpellCount - 1; ++j)
                {
                    i = j + 1;
                    self->pSpellData->pLevSpells[j] = self->pSpellData->pLevSpells[i];
                }
            }
            else
            {
                *pSlot = self->pSpellData->pLevSpells[self->pSpellData->uiLevSpellCount - 1];
            }
            i = self->pSpellData->uiLevSpellCount--;
        }
    }
}
}   // namespace f4m_1401679d0

// @f4 0x140167a70
// TESSpellList::RemoveSpell   tesspelllist.cpp:611
namespace f4m_140167a80 {
// addr: 0x140167a80
// src: PC_PDB_2019 0x140167a80
// src: public symbol name, PC_PDB_2019 0x140167a80
// TESSpellList::RemoveSpell(TESShout*, bool)

class TESShout_140167a80;

// TESSpellList::SpellData
struct SpellData_140167a80
{
    void** pSpellItems;                  // 0x00
    void** pLevSpells;                   // 0x08
    TESShout_140167a80** pShouts;        // 0x10
    uint32_t uiSpellItemCount;           // 0x18
    uint32_t uiLevSpellCount;            // 0x1C
    uint32_t uiShoutCount;               // 0x20
    uint32_t unk24;                      // 0x24
};

// TESSpellList
struct TESSpellList_140167a80
{
    void* pVtable;                       // 0x00
    SpellData_140167a80* pSpellData;     // 0x08

    void TESSpellList_RemoveSpell_2(TESShout_140167a80* apSpell, bool abMaintainOrder);
};

void TESSpellList_140167a80::TESSpellList_RemoveSpell_2(TESShout_140167a80* apSpell, bool abMaintainOrder)
{
    if (!pSpellData)
        return;

    for (uint32_t i = 0; i < pSpellData->uiShoutCount; ++i)
    {
        if (pSpellData->pShouts[i] == apSpell)
        {
            if (abMaintainOrder)
            {
                for (uint32_t j = i; j < pSpellData->uiShoutCount - 1; ++j)
                    pSpellData->pShouts[j] = pSpellData->pShouts[j + 1];
            }
            else
            {
                pSpellData->pShouts[i] = pSpellData->pShouts[pSpellData->uiShoutCount - 1];
            }

            i = pSpellData->uiShoutCount--;
        }
    }
}
}   // namespace f4m_140167a80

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

// @f4 0x140167cd0
// TESSpellList::SaveGame   tesspelllist.cpp:1320
namespace f4m_140167ce0 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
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

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


#pragma pack(push, 1)
// src: PC_PDB_2019 (BGSSaveLoadFormHeader)
struct BGSSaveLoadFormHeader
{
    uint8_t cFormID[3];         // 00
    uint32_t uiChangeFlags;     // 03
    uint8_t pad07[0x10 - 0x07];
};
#pragma pack(pop)

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    // src: reasoned name (bit of the change flags saved with the form)
    bool GetChangeFlag(uint32_t bit) const { return (Header.uiChangeFlags >> bit) & 1; }

    BGSSaveLoadFormHeader Header;   // 18
    TESForm* pForm;                 // 28
};

// src: RTTI (BaseFormComponent)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 (TESSpellList)
class TESSpellList : public BaseFormComponent
{
public:
    // src: PC_PDB_2019 (TESSpellList::SpellData)
    struct SpellData
    {
        // src: reasoned name
        SpellItem** pSpells;        // 00
        // src: reasoned name
        TESLevSpell** pLevSpells;   // 08
        // src: reasoned name
        TESShout** pShouts;         // 10
        // src: reasoned name
        uint32_t iNumSpells;        // 18
        // src: reasoned name
        uint32_t iNumLevSpells;     // 1c
        // src: reasoned name
        uint32_t iNumShouts;        // 20
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    SpellData* pSpellData;          // 08
};

// src: PC_PDB_2019 0x140167ce0
void TESSpellList::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    if (!apSaveGameBuffer->GetChangeFlag(4))
        return;
    uint32_t count = pSpellData ? pSpellData->iNumSpells : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        apSaveGameBuffer->SaveFormID(pSpellData->pSpells[i], 0);
    count = pSpellData ? pSpellData->iNumLevSpells : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        apSaveGameBuffer->SaveFormID(pSpellData->pLevSpells[i], 0);
    count = pSpellData ? pSpellData->iNumShouts : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        apSaveGameBuffer->SaveFormID(pSpellData->pShouts[i], 0);
}
}   // namespace f4m_140167ce0

// @f4 0x140168220
// <lambda_86f5d01f6579ade3d450c08230b63ef3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140168230 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_86f5d01f_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140168230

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

// @f4 0x140168320
// <lambda_337497275fd9a4f5653c04ae92f5b1c2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140168330 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_33749727_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140168330

// @f4 0x1401683b0
// <lambda_9899621b38a8f9bd3837c3b991217b0b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401683c0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_9899621b_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401683c0

// @f4 0x1401683d0
// <lambda_9899621b38a8f9bd3837c3b991217b0b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401683e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9899621b(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401683e0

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

// @f4 0x140168450
// <lambda_8ee254ca0da952f5a8a6752f5f051688>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140168460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8ee254ca(ManagedObject* const& object)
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
}   // namespace f4m_140168460

// @f4 0x1401684d0
// <lambda_9b9f2dcd8be01c2fdcc61bf96bb8f1bd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401684e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9b9f2dcd_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401684e0

// @f4 0x140168520
// <lambda_9b9f2dcd8be01c2fdcc61bf96bb8f1bd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140168530 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9b9f2dcd(ManagedObject* const& object)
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
}   // namespace f4m_140168530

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

// @f4 0x140168b10
// TESSpellList::SpellData::~SpellData   tesspelllist.h:181
namespace f4m_140168b20 {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* flag);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_140168b20 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void TESSpellList_SpellData_dtor(Cls_140168b20* self)
{
    void* p0 = self->unk00;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, p0, false);

    void* p1 = self->unk08;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, p1, false);

    void* p2 = self->unk10;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, p2, false);
}
}   // namespace f4m_140168b20

// @f4 0x140168bf0
// TESSpellList::SpellData::`scalar deleting destructor'
namespace f4m_140168c00 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESSpellList_SpellData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESSpellList_SpellData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESSpellList_SpellData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140168c00

// @f4 0x140168c50
// TESSpellList::`scalar deleting destructor'
namespace f4m_140168c60 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESSpellList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESSpellList_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESSpellList_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140168c60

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

// @f4 0x1429acd30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429acd40 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429acd40

// @f4 0x1429acd40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429acd50 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429acd50

// @f4 0x1429acd50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429acd60 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429acd60

// @f4 0x1429acda0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429acdb0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429acdb0

// @f4 0x1429acdb0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429acdc0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429acdc0

// @f4 0x1429acdd0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429acde0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429acde0

// @f4 0x1429acdf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429ace00 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429ace00

// @f4 0x1429ace10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429ace20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429ace20

// @f4 0x1429ace30
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429ace40 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d4394;
extern "C" float DAT_1458d4398;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d4394 = v;
    DAT_1458d4398 = v;
}
}   // namespace f4m_1429ace40

// @f4 0x1429ace60
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429ace70 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d4384;
extern "C" float DAT_1458d4388;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d4384 = v;
    DAT_1458d4388 = v;
}
}   // namespace f4m_1429ace70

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

// @f4 0x142b58470
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b58480 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b58480

// @f4 0x142b58480
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b58490 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b58490

// @f4 0x142b58490
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b584a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b584a0
