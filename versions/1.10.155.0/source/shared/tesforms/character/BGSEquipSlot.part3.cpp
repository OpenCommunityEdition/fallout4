#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include <stddef.h>
#include <cstring>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140563990
// BGSEquipSlot::BGSEquipSlot   bgsequipslot.cpp:28
namespace f4m_1405639a0 {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);

template <class T, class Allocator>
class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;

    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&count);
    }
};

class TESForm {
public:
    TESForm();
    virtual ~TESForm();
    unsigned char formData[0x12];
    unsigned char formType;
    unsigned char padding[5];
};

class ActorValueInfo;
class BGSEquipSlot : public TESForm {
public:
    BGSEquipSlot();
    virtual ~BGSEquipSlot();
    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> ParentSlotA;
    unsigned int uiFlags;
    ActorValueInfo* pConditionActorValue;
};
static_assert(sizeof(BGSEquipSlot) == 72, "equip slot size");

// src: PC_PDB_2019 0x1405639a0
BGSEquipSlot::BGSEquipSlot() : uiFlags(0), pConditionActorValue(nullptr)
{
    formType = 0x7c;
}
}   // namespace f4m_1405639a0

// @f4 0x1405639e0
// BGSEquipSlot::~BGSEquipSlot   bgsequipslot.cpp:36
namespace f4m_1405639f0 {
// The thread's memory context id.
extern __declspec(thread) uint32_t etMemContextS;

extern const void* DAT_142cb44d8[];

struct SavedContext {
    uint32_t value;
};

// BSTArray<T, BSTArrayHeapAllocator> with its two parts.
struct EquipSlotArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct BGSEquipSlot;
void TESForm_dtor(BGSEquipSlot* form);

// src: RTTI
struct BGSEquipSlot {
    const void* const* vtable;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    EquipSlotArray parentSlots;

    void BGSEquipSlot_dtor();
};

// Destructor body: frees the parent slot array under the form memory context, then tears down the array and the
// TESForm base.
void BGSEquipSlot::BGSEquipSlot_dtor()
{
    vtable = DAT_142cb44d8;
    EquipSlotArray& slots = parentSlots;
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x62;
    slots.Clear();
    etMemContextS = saved.value;
    slots.Clear();
    BSTArrayBase_dtor(&slots.base);
    BSTArrayHeapAllocator_dtor(&slots.allocator);
    TESForm_dtor(this);
}
}   // namespace f4m_1405639f0

// @f4 0x1405640e0
// BGSEquipSlot::CheckForSlotConflict   bgsequipslot.cpp:182
namespace f4m_1405640f0 {
// The parent slots of an equip slot.
template <class T>
class SlotArray
{
public:
    unsigned int GetSize() const { return uiSize; }
    T operator[](unsigned int auiIndex) const { return pData[auiIndex]; }
    T* GetData() const { return pData; }

    T* pData;                  // 0x00
    unsigned int uiCapacity;   // 0x08
    unsigned int uiPad0C;
    unsigned int uiSize;       // 0x10
};

// src: PC_PDB_2019 (BGSEquipSlot: parent slots at 0x20, flags at 0x38)
class BGSEquipSlot
{
public:
    enum
    {
        FLAG_USE_ALL_PARENTS = 1 << 1,
    };

    bool CheckForSlotConflict(const BGSEquipSlot* apSlot) const;

    // Whether this slot is the given slot or descends from it.
    bool UsesSlot(const BGSEquipSlot* apSlot, bool abCheckFlags) const
    {
        bool bUses = false;
        if (apSlot && !(abCheckFlags && (iFlags & FLAG_USE_ALL_PARENTS)))
        {
            if (this == apSlot)
                return true;
            for (unsigned int i = 0; !bUses && i < kParentSlots.GetSize(); ++i)
                bUses = kParentSlots[i]->UsesSlot(apSlot, abCheckFlags);
        }
        return bUses;
    }

    char cData00[0x20];
    SlotArray<BGSEquipSlot*> kParentSlots;   // 0x20
    unsigned int iFlags;                     // 0x38
};

// Whether the two slots overlap: one uses the other, or one of this slot's parents conflicts with it.
// src: PC_PDB_2019 0x1405640f0
bool BGSEquipSlot::CheckForSlotConflict(const BGSEquipSlot* apCheckSlot) const
{
    bool bConflict = false;
    if (apCheckSlot)
    {
        if (apCheckSlot->UsesSlot(this, false))
            bConflict = true;
        else
        {
            const unsigned int uiCount = kParentSlots.GetSize();
            for (unsigned int i = 0; !bConflict && i < uiCount; ++i)
            {
                const unsigned __int64 uiSlot = i;   // Q14: the index goes through a 64-bit copy, which gives the game's register choice
                bConflict = kParentSlots.GetData()[uiSlot]->CheckForSlotConflict(apCheckSlot);
            }
        }
    }
    return bConflict;
}
}   // namespace f4m_1405640f0

// @f4 0x1405641a0
// BGSEquipSlot::UsesSlot   bgsequipslot.cpp:209
namespace f4m_1405641b0 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESFileArray;
struct TESFileContainer { const TESFileArray* files; };
class TESForm : public BaseFormComponent {
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

class BGSEquipSlot : public TESForm {
    enum { kParentsOptional = 1 << 1 };
    BSTArray<BGSEquipSlot*> parentSlots;
    uint32_t flags;
    bool ParentsOptional() const { return (flags & kParentsOptional) != 0; }
public:
    bool UsesSlot(const BGSEquipSlot* slot, bool skipOptional) const;
};

// src: PC_PDB_2019 0x1405641b0
bool BGSEquipSlot::UsesSlot(const BGSEquipSlot* slot, bool skipOptional) const
{
    bool found = false;
    if (slot && !(skipOptional && ParentsOptional())) {
        if (this == slot) {
            found = true;
        } else {
            const uint32_t count = parentSlots.size;
            for (uint32_t i = 0; !found && i < count; ++i)
                found = parentSlots[i]->UsesSlot(slot, skipOptional);
        }
    }
    return found;
}
}   // namespace f4m_1405641b0

// @f4 0x140565100
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_cc6c94c6ebc38caea59cd55d7aebeb88> >   bstarray.h:712
namespace f4m_140565110 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_5(void* element, void* first, void* second);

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
int BSTArray_ForEach_7(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_5(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140565110

// @f4 0x140565d00
// BGSEquipSlot::`scalar deleting destructor'
namespace f4m_140565d10 {
class BGSEquipSlot;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BGSEquipSlot_dtor(BGSEquipSlot* slot);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BGSEquipSlot* BGSEquipSlot_scalar_deleting_destructor(BGSEquipSlot* slot, uint32_t deletionFlags)
{
    BGSEquipSlot_dtor(slot);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, slot, false);
    }
    return slot;
}
}   // namespace f4m_140565d10

// @f4 0x1429d3aa0
// `anonymous namespace'::`dynamic initializer for 'sEquipSlotFactory''   bgsequipslot.cpp:22
namespace f4m_1429d3ab0 {
extern void* sEquipSlotFactory_f;
extern void* DAT_142cb4788[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sEquipSlotFactory();
int atexit_f(void (*apFunc)());

void init_sEquipSlotFactory()
{
	IFormFactory_RegisterFormFactory(0x7c, &sEquipSlotFactory_f);
	sEquipSlotFactory_f = DAT_142cb4788;
	atexit_f(destroy_sEquipSlotFactory);
}
}   // namespace f4m_1429d3ab0
