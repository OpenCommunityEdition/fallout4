#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSSimpleList.h"
#include <ctype.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <emmintrin.h>
#include <cstdint>
#include "TESForm.h"
#include "BSScrapArray.h"
#include <functional>
#include <memory>
#include <stdio.h>
#include <stdarg.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14010dfd0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14010dfe0 {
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
}   // namespace f4m_14010dfe0

// @f4 0x14010e020
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14010e030 {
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
}   // namespace f4m_14010e030

// @f4 0x14010e670
// TESDataHandler::LoadForm   tesdatahandler.cpp:1201
namespace f4m_14010e680 {
// Tests bit 0 of a flags word (named MaskDwordAt334By1 elsewhere); the caller uses its result as a bool.
bool TESFile_GetMaster(const uint32_t* value);
void SetDwordBitAt10Mask1(uint32_t* flags, bool set);
bool TESFile_GetActive(void* source);

struct Obj_FUN_14010e680 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void SetFlag(bool value);

    uint64_t unk08;
    uint32_t flags;  // +0x10
};

bool TESDataHandler_LoadForm(Obj_FUN_14010e680* obj, uint32_t* source)
{
    bool wasSet = (obj->flags & 1) != 0;
    bool result = obj->Unk48();
    if (!wasSet) {
        SetDwordBitAt10Mask1((uint32_t*)obj, TESFile_GetMaster(source));
    } else {
        SetDwordBitAt10Mask1((uint32_t*)obj, true);
    }
    if (TESFile_GetActive(source)) {
        obj->SetFlag(true);
    }
    return result;
}
}   // namespace f4m_14010e680

// @f4 0x14010e6f0
// TESDataHandler::GetFormName   tesdatahandler.cpp:1257
namespace f4m_14010e700 {
class IFormFactory {
public:
    virtual ~IFormFactory();
    virtual void* CreateForm();
    virtual const char* GetName();
    static IFormFactory* GetFormFactory(unsigned char formType);
};

struct TESDataHandler {
    const char* TESDataHandler_GetFormName(unsigned char formType);
};

const char* TESDataHandler::TESDataHandler_GetFormName(unsigned char formType)
{
    const char* name = 0;
    if (IFormFactory* factory = IFormFactory::GetFormFactory(formType)) {
        name = factory->GetName();
    }
    return name;
}
}   // namespace f4m_14010e700

// @f4 0x14010e720
// TESDataHandler::CleanUpBadForms   tesdatahandler.cpp:6005
namespace f4m_14010e730 {
extern unsigned char TESForm_bFormIDsBashed;

struct HandleStub
{
    unsigned int value;
    HandleStub() {}
};

void BSCoreMessage_Command(const char* a1, unsigned __int64 a2, unsigned __int64 a3, unsigned __int64 a4);
extern "C" void BSPointerHandleManagerInterface_Destroy(const HandleStub& handle);
extern "C" void NiTPointerListBase_RemoveAll(void* list);

struct TLSValueScope
{
    __forceinline TLSValueScope(unsigned int value) : previous(etMemContextS) { etMemContextS = value; }
    unsigned int previous;
};

struct TESObjectREFRStub
{
    HandleStub TESObjectREFR_GetHandle();
};

struct TESFormStub
{
    virtual void FUN_v00(unsigned int) {}
    virtual void FUN_v01() {}
    virtual void FUN_v02() {}
    virtual void FUN_v03() {}
    virtual void FUN_v04() {}
    virtual void FUN_v05() {}
    virtual void FUN_v06() {}
    virtual void FUN_v07() {}
    virtual void FUN_v08() {}
    virtual void FUN_v09() {}
    virtual void FUN_v10() {}
    virtual void FUN_v11() {}
    virtual void FUN_v12() {}
    virtual void FUN_v13() {}
    virtual void FUN_v14() {}
    virtual void FUN_v15() {}
    virtual void FUN_v16() {}
    virtual void FUN_v17() {}
    virtual void FUN_v18() {}
    virtual void FUN_v19() {}
    virtual void FUN_v20() {}
    virtual void FUN_v21() {}
    virtual void FUN_v22() {}
    virtual void FUN_v23() {}
    virtual void FUN_v24() {}
    virtual void FUN_v25() {}
    virtual void FUN_v26() {}
    virtual void FUN_v27() {}
    virtual void FUN_v28() {}
    virtual void FUN_v29() {}
    virtual void FUN_v30() {}
    virtual void FUN_v31() {}
    virtual void FUN_v32() {}
    virtual void FUN_v33() {}
    virtual void FUN_v34() {}
    virtual void FUN_v35() {}
    virtual void FUN_v36() {}
    virtual void FUN_v37() {}
    virtual void FUN_v38() {}
    virtual void FUN_v39() {}
    virtual void FUN_v40() {}
    virtual void FUN_v41() {}
    virtual void FUN_v42() {}
    virtual void FUN_v43() {}
    virtual void FUN_v44() {}
    virtual void FUN_v45() {}
    virtual void FUN_v46() {}
    virtual void FUN_v47() {}
    virtual void FUN_v48() {}
    virtual void FUN_v49() {}
    virtual void FUN_v50() {}
    virtual TESObjectREFRStub* FUN_v51() {}

    unsigned __int64 field08;
    unsigned int flags;
};

struct Node
{
    Node* next;
    unsigned __int64 field08;
    TESFormStub* item;
};

struct FormList
{
    Node* head;
    Node* tail;
};

struct TESDataHandler
{
    char pad00[0xf88];
    FormList badForms;
    unsigned int badFormCount;
    char padf9c[0x100d - 0xf9c];
    unsigned char flag100d;

    void CleanUpBadForms();
};

// src: PC_PDB_2019 0x14010e730
void TESDataHandler::CleanUpBadForms()
{
    if (badFormCount != 0 && TESForm_bFormIDsBashed != 0) {
        BSCoreMessage_Command("ShowNext", 0, 0, 0);
        return;
    }

    TLSValueScope scope(0x62);

    Node* node = badForms.head;
    const unsigned char previousFlag = flag100d;
    flag100d = 1;
    if (node) {
        do {
            TESFormStub* form = node->item;
            TESFormStub** pp = &node->item;
            if (pp) form = *pp;
            node = node->next;
            form->flags &= 0xffdfffff;
            if (TESObjectREFRStub* ref = form->FUN_v51()) {
                BSPointerHandleManagerInterface_Destroy(ref->TESObjectREFR_GetHandle());
            } else {
                form->FUN_v00(1);
            }
        } while (node);
    }
    NiTPointerListBase_RemoveAll(&badForms);
    flag100d = previousFlag;
    etMemContextS = scope.previous;
}
}   // namespace f4m_14010e730

// @f4 0x14010eea0
// TESDataHandler::NotUniqueID   tesdatahandler.cpp:1671
namespace f4m_14010eeb0 {
struct Form_14010eeb0 { char pad[0x1a]; uint8_t type; };

void MemoryManager_AutoScrapBuffer_ctor(char**, size_t, unsigned int);
void MemoryManager_AutoScrapBuffer_dtor(char**);
Form_14010eeb0* TESForm_GetFormByEditorID(const char*);

uint8_t TESDataHandler_NotUniqueID(void* unused, const char* name)
{
    size_t size = strlen(name) + 1;
    char* buffer;
    MemoryManager_AutoScrapBuffer_ctor(&buffer, size, 8);
    char* text = buffer;
    strcpy_s(text, size, name);
    Form_14010eeb0* form = TESForm_GetFormByEditorID(text);
    uint8_t result = form ? form->type : 0;
    MemoryManager_AutoScrapBuffer_dtor(&buffer);
    return result;
}
}   // namespace f4m_14010eeb0

// @f4 0x14010ef30
// TESDataHandler::GetObjectCounts   tesdatahandler.cpp:1717
namespace f4m_14010ef40 {
class TESForm;

// src: PC_PDB_2019 (IFormFactory: one per form type; the factories are looked up by type)
class IFormFactory
{
public:
    virtual ~IFormFactory();                         // slot 0
    virtual TESForm* DoCreate() = 0;                 // slot 1
    virtual const char* GetFormName() const = 0;     // slot 2
    virtual unsigned int GetFormID() const = 0;      // slot 3
    virtual const char* GetObjectName() const;       // slot 4
    virtual unsigned int GetObjectCategory() const;  // slot 5; reasoned name: the base returns the category count (0x7e)

    static IFormFactory* GetFormFactory(unsigned char eType);
};

// One form array per form type: BSTArray<TESForm*, BSTArrayHeapAllocator> in the PDB, built here from the shared bases.
struct TESFormArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (TESDataHandler; only the form arrays are needed here)
class TESDataHandler
{
public:
    void GetObjectCounts();

    unsigned char pad_0000[0x68];
    TESFormArray pFormArrayA[0x9f];   // +0x68
};

// TESDataHandler::GetObjectCounts: tallies the loaded forms per object category. Nothing reads the tally in this
// build, so only the walk over the factories and their category calls remain in the code.
// src: PC_PDB_2019 0x14010ef40
void TESDataHandler::GetObjectCounts()
{
    unsigned int count[128];
    for (unsigned char eType = 0; eType < 0x9f; eType++)
    {
        TESFormArray* pArray = &pFormArrayA[eType];
        if (pArray && pArray->size > 0)
        {
            IFormFactory* pFactory = IFormFactory::GetFormFactory(eType);
            if (pFactory)
                count[pFactory->GetObjectCategory()] = pArray->size;
        }
    }
}
}   // namespace f4m_14010ef40

// @f4 0x14010ef90
// TESDataHandler::UpdateAutoCalcNPCs   tesdatahandler.cpp:1758
namespace f4m_14010efa0 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// The flags of an actor base.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ACTOR_BASE_DATA_FLAGS {
    ACTOR_BASE_DATA_FLAG_AUTO_CALC = 0x80
};

// An actor base.  src: RTTI
class TESNPC {
public:
    // TESNPC::InitValues  // src: modding community (Buffout 4 PDB)
    void TESNPC_InitValues(bool reset);

    bool IsAutoCalc() const { return (flags & ACTOR_BASE_DATA_FLAG_AUTO_CALC) != 0; }

    uint8_t pad000[0x70];
    uint32_t flags;  // src: reasoned (+0x70; bit 7: values are calculated)
};

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB)
class TESDataHandler {
public:
    // TESDataHandler::UpdateAutoCalcNPCs  // src: modding community (Buffout 4 PDB)
    void UpdateAutoCalcNPCs();

    uint8_t pad000[0x4a0];  // src: reasoned (the actor bases start at +0x4a0)
    PointerArray<TESNPC> npcs;
};

// Recalculates the values of every actor base whose values are calculated.
void TESDataHandler::UpdateAutoCalcNPCs()
{
    for (TESNPC* npc : npcs) {
        if (npc && npc->IsAutoCalc()) {
            npc->TESNPC_InitValues(false);
        }
    }
}
}   // namespace f4m_14010efa0

// @f4 0x140112520
// TESDataHandler::EnumReferencesCloseToPoint   tesdatahandler.cpp:1628
namespace f4m_140112530 {
class EventTarget;
class EventSource;
struct EventManager {
    uint8_t unk00[0x58];
    EventTarget* override;
};

extern EventManager* tes_f;
void TESObjectCELL_EnumReferencesCloseToPointFromInterior(EventTarget* target, void* sender, float value, void* data, float weight, void* extra, void* context);
EventSource* TES_GetWorldSpace(EventManager* manager);
void TESWorldSpace_EnumReferencesCloseToPoint(EventSource* source, void* sender, float value, void* data, float weight, void* extra, void* context);

// Forwards the event to the manager's override target when one is set, otherwise to its current source.
void TESDataHandler_EnumReferencesCloseToPoint(void* unused, void* sender, float value, void* data, float weight, void* extra, void* context) {
    EventManager* manager = tes_f;
    if (manager->override) {
        TESObjectCELL_EnumReferencesCloseToPointFromInterior(manager->override, sender, value, data, weight, extra, context);
    } else if (TES_GetWorldSpace(manager)) {
        TESWorldSpace_EnumReferencesCloseToPoint(TES_GetWorldSpace(tes_f), sender, value, data, weight, extra, context);
    }
}
}   // namespace f4m_140112530

// @f4 0x1401125d0
// TESDataHandler::EnumReferencesCloseToPoint   tesdatahandler.cpp:11043
namespace f4m_1401125e0 {
struct Obj {
    uint8_t pad0[0x40];
    uint8_t flags;
    uint8_t pad41[0x87];
    void* handler;
};

void TESWorldSpace_EnumReferencesCloseToPoint(void* h, void* c, float d, void* e, float f, void* g, void* hh);
void TESObjectCELL_EnumReferencesCloseToPoint(void* o, void* c, float d, void* e, float f, void* g, void* hh);

void TESDataHandler_EnumReferencesCloseToPoint_2(void* a, Obj* b, void* c, float d, void* e, float f, void* g, void* h)
{
    if (b) {
        if (g) {
            if (!(b->flags & 1)) {
                if (b->handler) {
                    TESWorldSpace_EnumReferencesCloseToPoint(b->handler, c, d, e, f, g, h);
                }
            } else {
                TESObjectCELL_EnumReferencesCloseToPoint(b, c, d, e, f, g, h);
            }
        }
    }
}
}   // namespace f4m_1401125e0

// @f4 0x140112660
// TESDataHandler::EnumReferencesCloseToRef   tesdatahandler.cpp:1648
namespace f4m_140112670 {
struct ImpactEffectTarget
{
    char pad00[0x40];
    uint8_t flags;
};

struct ImpactEffectOwner
{
    char pad00[0xb8];
    ImpactEffectTarget* effectTarget;
    char padC0[0x10];
    char position[0x10];
};

void* TESObjectREFR_GetWorldSpace(ImpactEffectOwner* owner);
void TESObjectCELL_EnumReferencesCloseToPointFromInterior(ImpactEffectTarget* target, void* position, float scale, void* data, float time, void* extraA, void* extraB);
void TESWorldSpace_EnumReferencesCloseToPoint(void* handler, void* position, float scale, void* data, float time, void* extraA, void* extraB);

// src: reasoned name (forwards an effect to the owner's enabled target, or to its fallback handler)
void ForwardImpactEffect(void* self, ImpactEffectOwner* owner, float scale, void* data, float time, void* extraA, void* extraB)
{
    if (!owner)
        return;
    ImpactEffectTarget* target = owner->effectTarget;
    if (target && !(target->flags & 1))
        target = 0;
    void* handler = TESObjectREFR_GetWorldSpace(owner);
    if (target)
        TESObjectCELL_EnumReferencesCloseToPointFromInterior(target, owner->position, scale, data, time, extraA, extraB);
    else if (handler)
        TESWorldSpace_EnumReferencesCloseToPoint(handler, owner->position, scale, data, time, extraA, extraB);
}
}   // namespace f4m_140112670

// @f4 0x140112750
// TESDataHandler::GetFormOfTypeAtIndex   tesdatahandler.cpp:2088
namespace f4m_140112760 {
// One array of pointers per category (24 bytes: items, capacity, size).
struct ItemArray140112760 {
    void** items;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
    uint32_t unk14;
};

struct Owner140112760 {
    uint8_t unk00[0x68];
    ItemArray140112760 arrays[1];
};

// The item at the index in the category's array, or nothing past its end.
void* TESDataHandler_GetFormOfTypeAtIndex(Owner140112760* owner, uint8_t category, uint32_t index)
{
    if (index < owner->arrays[category].size)
        return owner->arrays[category].items[index];
    return nullptr;
}
}   // namespace f4m_140112760

// @f4 0x140112780
// TESDataHandler::GetIndexOfTypeForm   tesdatahandler.cpp:2096
namespace f4m_140112790 {
struct GroupedReferenceArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
};

// src: reasoned first-match lookup within an indexed group of reference arrays.
uint32_t FindGroupedReferenceIndex(const void *owner, uint8_t group,
                                  const void *value) {
  const GroupedReferenceArray *array =
      reinterpret_cast<const GroupedReferenceArray *>(
          static_cast<const uint8_t *>(owner) + 0x68) +
      group;
  uint32_t found = static_cast<uint32_t>(-1);
  uint32_t count = array->elements.size;
  for (uint32_t index = 0; index < count; ++index) {
    if (found != static_cast<uint32_t>(-1))
      break;
    void *const *entries = static_cast<void *const *>(array->allocator.data);
    if (entries[index] == value)
      found = index;
  }
  return found;
}
}   // namespace f4m_140112790

// @f4 0x1401127d0
// TESDataHandler::RemoveFastFromFormList   tesdatahandler.cpp:2101
namespace f4m_1401127e0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct GroupSet {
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
    PointerArray groups[2];

    void TESDataHandler_RemoveFastFromFormList(uint8_t index, void* item);
};

void GroupSet::TESDataHandler_RemoveFastFromFormList(uint8_t index, void* item)
{
    PointerArray* arr = &groups[index];
    uint32_t found = 0xffffffff;
    uint32_t i = 0;
    if (arr->size) {
        size_t off = i;
        for (; i < arr->size && found == 0xffffffff; ++i, off += 8) {
            if (*(void**)((uint8_t*)arr->data + off) == item)
                found = i;
        }
    }
    if (found != 0xffffffff) {
        uint32_t count = 1;
        uint32_t remaining = arr->size - found - 1;
        if (remaining < count)
            count = remaining;
        arr->MoveItems(arr->data, found, arr->size - count, count, 8);
        --arr->size;
    }
}
}   // namespace f4m_1401127e0

// @f4 0x140112880
// TESDataHandler::GetSizeOfFormList   tesdatahandler.cpp:2113
namespace f4m_140112890 {
struct FUN_140112890_Entry
{
    uint32_t value;
    uint8_t  unk04[0x14];
};

// Reasoned: the value of entry i (24-byte entries at 0x78).
struct FUN_140112890_Table
{
    uint32_t TESDataHandler_GetSizeOfFormList(uint8_t index) const;

    uint8_t             unk00[0x78];
    FUN_140112890_Entry entries[1]; // 0x78
};

uint32_t FUN_140112890_Table::TESDataHandler_GetSizeOfFormList(uint8_t index) const
{
    return entries[index].value;
}
}   // namespace f4m_140112890

// @f4 0x1401128a0
// TESDataHandler::SortScriptList   tesdatahandler.cpp:2127
namespace f4m_1401128b0 {
// Does nothing (an empty override or callback).
void TESDataHandler_SortScriptList()
{
}
}   // namespace f4m_1401128b0

// @f4 0x1401128b0
// TESDataHandler::GetAddonNode   tesdatahandler.cpp:2035
namespace f4m_1401128c0 {
struct Owner_1401128c0
{
    char pad00[0xf78];
    void** items;           // 0xf78
    uint8_t padf80[2];
    uint16_t count;         // 0xf82

    void* TESDataHandler_GetAddonNode(uint32_t index);
};

void* Owner_1401128c0::TESDataHandler_GetAddonNode(uint32_t index)
{
    if (index >= count)
        return 0;
    return items[index];
}
}   // namespace f4m_1401128c0

// @f4 0x1401129e0
// TESDataHandler::RemoveAddonNode   tesdatahandler.cpp:2078
namespace f4m_1401129f0 {
extern unsigned tls_index;                 // _tls_index
extern __declspec(thread) int etMemContextS;   // current node tag

// src: PDB 1.10.155
struct BGSAddonNode
{
    uint8_t pad0[0xa8];
    uint32_t iIndex; // 0xa8
};

// src: PDB 1.10.155
struct AddonNodeArray
{
    void* vftable;          // 0x00
    BGSAddonNode** m_pBase; // 0x08
    uint16_t m_usMaxSize;   // 0x10
    uint16_t m_usSize;      // 0x12
    uint16_t m_usESize;     // 0x14
    uint16_t m_usGrowBy;    // 0x16
};

// src: PDB 1.10.155
struct TESDataHandler
{
    uint8_t pad0[0xf70];
    AddonNodeArray arrayAddonNodes; // 0xf70
};

// Saves the current node tag for the scope and marks a removal.  // src: PDB 1.10.155
struct NodeTagScope
{
    int saved;
    NodeTagScope() : saved(etMemContextS) { etMemContextS = 0x62; }
    ~NodeTagScope() { etMemContextS = saved; }
};

// TESDataHandler::RemoveAddonNode  // src: PDB 1.10.155
void TESDataHandler_RemoveAddonNode(TESDataHandler* self, BGSAddonNode* apAddonNode)
{
    if (apAddonNode == nullptr)
        return;

    NodeTagScope scope;

    AddonNodeArray& nodes = self->arrayAddonNodes;
    uint32_t iIndex = apAddonNode->iIndex;
    if (iIndex < nodes.m_usSize)
    {
        BGSAddonNode** base = nodes.m_pBase;
        BGSAddonNode** slot = base + iIndex;
        BGSAddonNode* removed = *slot;
        *slot = nullptr;
        if (removed != nullptr)
            --nodes.m_usESize;
        unsigned int last = (uint16_t)(nodes.m_usSize - 1);
        if (iIndex == last)
            nodes.m_usSize = (uint16_t)last;
    }

    etMemContextS = scope.saved;
}
}   // namespace f4m_1401129f0

// @f4 0x140112a70
// TESDataHandler::NewCell   tesdatahandler.cpp:1572
namespace f4m_140112a80 {
extern "C" {
extern unsigned tls_index;                 // _tls_index  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];           // MemoryManager cbuffer  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;                  // MemoryManager uiinitFence  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;    // per-thread cell tag  // src: PDB 1.10.155
}

// TESObjectCELL vtable order  // src: PDB 1.10.155
struct TESObjectCELL
{
    virtual void* dtr_BaseFormComponent(int flags) = 0; // +0x000 slot 0
    virtual void v01() = 0;                             // +0x008
    virtual void v02() = 0;                             // +0x010
    virtual void v03() = 0;                             // +0x018
    virtual void v04() = 0;                             // +0x020
    virtual void v05() = 0;                             // +0x028
    virtual void v06() = 0;                             // +0x030
    virtual void v07() = 0;                             // +0x038
    virtual void v08() = 0;                             // +0x040
    virtual void v09() = 0;                             // +0x048
    virtual void v10() = 0;                             // +0x050
    virtual void v11() = 0;                             // +0x058
    virtual void v12() = 0;                             // +0x060
    virtual void v13() = 0;                             // +0x068
    virtual void v14() = 0;                             // +0x070
    virtual void v15() = 0;                             // +0x078
    virtual void v16() = 0;                             // +0x080
    virtual void v17() = 0;                             // +0x088
    virtual void v18() = 0;                             // +0x090
    virtual void v19() = 0;                             // +0x098
    virtual void v20() = 0;                             // +0x0a0
    virtual void v21() = 0;                             // +0x0a8
    virtual void v22() = 0;                             // +0x0b0
    virtual void v23() = 0;                             // +0x0b8
    virtual void v24() = 0;                             // +0x0c0
    virtual void v25() = 0;                             // +0x0c8
    virtual void v26() = 0;                             // +0x0d0
    virtual void v27() = 0;                             // +0x0d8
    virtual void v28() = 0;                             // +0x0e0
    virtual void v29() = 0;                             // +0x0e8
    virtual void v30() = 0;                             // +0x0f0
    virtual void v31() = 0;                             // +0x0f8
    virtual void v32() = 0;                             // +0x100
    virtual void v33() = 0;                             // +0x108
    virtual void v34() = 0;                             // +0x110
    virtual void v35() = 0;                             // +0x118
    virtual void v36() = 0;                             // +0x120
    virtual void v37() = 0;                             // +0x128
    virtual void v38() = 0;                             // +0x130
    virtual void v39() = 0;                             // +0x138
    virtual void v40() = 0;                             // +0x140
    virtual void v41() = 0;                             // +0x148
    virtual void v42() = 0;                             // +0x150
    virtual void v43() = 0;                             // +0x158
    virtual void v44() = 0;                             // +0x160
    virtual void v45() = 0;                             // +0x168
    virtual void v46() = 0;                             // +0x170
    virtual void v47() = 0;                             // +0x178
    virtual void v48() = 0;                             // +0x180
    virtual void v49() = 0;                             // +0x188
    virtual void v50() = 0;                             // +0x190
    virtual void v51() = 0;                             // +0x198
    virtual void v52() = 0;                             // +0x1a0
    virtual void v53() = 0;                             // +0x1a8
    virtual void v54() = 0;                             // +0x1b0
    virtual void v55() = 0;                             // +0x1b8
    virtual void v56() = 0;                             // +0x1c0
    virtual void v57() = 0;                             // +0x1c8
    virtual void v58() = 0;                             // +0x1d0
    virtual void SetFormEditorID(const char* editorID) = 0; // +0x1d8 slot 59

    char pad08[0x38];
    unsigned short sCellFlags; // +0x40
};

struct TESWorldSpace; // src: PDB 1.10.155

// src: PDB 1.10.155
struct TESDataHandler
{
    TESObjectCELL* NewCell(const char* apName, int aiX, int aiY, TESWorldSpace* apWorldSpace);
};

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);                          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate        // src: PDB 1.10.155
TESObjectCELL* TESObjectCELL_ctor(TESObjectCELL* cell);                                // TESObjectCELL::TESObjectCELL    // src: PDB 1.10.155
void TESObjectCELL_SetInterior(TESObjectCELL* cell, bool interior);                           // TESObjectCELL::SetInterior      // src: PDB 1.10.155
void TESObjectCELL_CreateCellData(TESObjectCELL* cell);                                          // TESObjectCELL::CreateCellData   // src: PDB 1.10.155
void TESObjectCELL_SetDataCoord(TESObjectCELL* cell, int x, int y);                            // TESObjectCELL::SetDataCoord     // src: PDB 1.10.155
bool TESWorldSpace_AddCell(TESWorldSpace* worldSpace, TESObjectCELL* cell);               // TESWorldSpace::AddCell          // src: PDB 1.10.155
void TESForm_InitItem(TESObjectCELL* cell);                                          // TESForm::InitItem               // src: PDB 1.10.155
void TESObjectCELL_SetHasTempData(TESObjectCELL* cell, bool hasTempData);                        // TESObjectCELL::SetHasTempData   // src: PDB 1.10.155

// Saves the thread-local cell tag on construction; the caller restores it when done.  // src: PDB 1.10.155
struct CellTagScope
{
    int saved;
    CellTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

// TESDataHandler::NewCell  // src: PC_PDB_2019 0x140112a80
TESObjectCELL* TESDataHandler::NewCell(const char* apName, int aiX, int aiY, TESWorldSpace* apWorldSpace)
{
    if (apWorldSpace == nullptr)
        return nullptr;

    CellTagScope scope(0x67);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    TESObjectCELL* allocated = (TESObjectCELL*)MemoryManager_Allocate(DAT_1438cc980, 0xF0, 0, false);
    TESObjectCELL* cell;
    if (allocated != nullptr)
        cell = TESObjectCELL_ctor(allocated);
    else
        cell = nullptr;

    if (apName != nullptr)
        cell->SetFormEditorID(apName);
    TESObjectCELL_SetInterior(cell, false);
    cell->sCellFlags |= 2;
    TESObjectCELL_CreateCellData(cell);
    TESObjectCELL_SetDataCoord(cell, aiX, aiY);

    if (!TESWorldSpace_AddCell(apWorldSpace, cell))
    {
        cell->dtr_BaseFormComponent(1);
        cell = nullptr;
    }
    else
    {
        TESForm_InitItem(cell);
        TESObjectCELL_SetHasTempData(cell, true);
    }

    etMemContextS = scope.saved;
    return cell;
}
}   // namespace f4m_140112a80

// @f4 0x140112ce0
// TESDataHandler::GetInteriorCellCount   tesdatahandler.cpp:2137
namespace f4m_140112cf0 {
struct Object_140112cf0
{
    uint16_t TESDataHandler_GetInteriorCellCount() const;

    uint8_t unk00[0xF6C];
    uint16_t value; // 0xF6C
};

// Returns the field at 0xF6C.
uint16_t Object_140112cf0::TESDataHandler_GetInteriorCellCount() const
{
    return value;
}
}   // namespace f4m_140112cf0

// @f4 0x140112cf0
// TESDataHandler::GetInteriorCellByIndex   tesdatahandler.cpp:2146
namespace f4m_140112d00 {
extern "C" void NiTArray_Compact(void* self);

extern "C" void* TESDataHandler_GetInteriorCellByIndex(void* self, uint32_t index)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    NiTArray_Compact(p + 0xF58);
    void** table = *reinterpret_cast<void***>(p + 0xF60);
    return table[index];
}
}   // namespace f4m_140112d00

// @f4 0x140112d30
// TESDataHandler::SortInteriorCells   tesdatahandler.cpp:2155
namespace f4m_140112d40 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T> class NiTMallocInterface;

template <class T, class Allocator> class NiTArray
{
public:
    virtual ~NiTArray();
    void Compact();

    unsigned int GetEffectiveSize() const { return m_usESize; }
    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void SetAt(unsigned int uiIndex, const T& arElement)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (arElement)
                ++m_usESize;
        }
        else if (arElement)
        {
            if (!m_pBase[uiIndex])
                ++m_usESize;
        }
        else if (m_pBase[uiIndex])
        {
            --m_usESize;
        }
        m_pBase[uiIndex] = arElement;
    }

    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {};

class TESObjectCELL
{
public:
    // Editor ID of the cell (the name is a guess); this build keeps no editor IDs, so it is empty.
    const char* GetEditorID() const { return ""; }
};

class TESForm;
class TESObjectList;
class TESRegionList;
struct BGSHotloadCompletedEvent;
template <class Event> class BSTEventSink;

template <class Event>
class BSTEventSource
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    void SortInteriorCells();

    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
    TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
};

// src: PC_PDB_2019 0x140112d40
// Selection sort of the interior cells by editor ID.
void TESDataHandler::SortInteriorCells()
{
    arrayInteriorCells.Compact();
    int iCount = arrayInteriorCells.GetEffectiveSize();
    for (int i = 0; i < iCount - 1; ++i)
    {
        TESObjectCELL* pFirst = arrayInteriorCells.GetAt(i);
        TESObjectCELL* pLowest = pFirst;
        int iLowest = i;
        for (int j = i + 1; j < iCount; ++j)
        {
            TESObjectCELL* pCell = arrayInteriorCells.GetAt(j);
            if (pLowest)
            {
                if (pCell && _stricmp(pCell->GetEditorID(), pLowest->GetEditorID()) < 0)
                {
                    pLowest = pCell;
                    iLowest = j;
                }
            }
            else
            {
                pLowest = pCell;
                iLowest = j;
            }
        }
        if (pLowest && pLowest != pFirst)
        {
            arrayInteriorCells.SetAt(i, pLowest);
            arrayInteriorCells.SetAt(iLowest, pFirst);
        }
    }
}
}   // namespace f4m_140112d40

// @f4 0x140112f30
// TESDataHandler::GetCellCount   tesdatahandler.cpp:2199
namespace f4m_140112f40 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A worldspace.  src: RTTI
class TESWorldSpace {
public:
    // TESWorldSpace::GetCellCount  // src: modding community (Buffout 4 PDB)
    uint32_t TESWorldSpace_GetCellCount();
};

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB)
class TESDataHandler {
public:
    // TESDataHandler::GetCellCount  // src: modding community (Buffout 4 PDB)
    uint32_t GetCellCount();

    uint8_t pad000[0x758];  // src: reasoned (the worldspaces start at +0x758)
    PointerArray<TESWorldSpace> worldSpaces;
    uint8_t pad770[0x7fc];  // src: reasoned (the interior cell count is at +0xf6c)
    uint16_t interiorCellCount;
};

// The interior cells plus the cells of every worldspace.
uint32_t TESDataHandler::GetCellCount()
{
    uint32_t count = interiorCellCount;
    for (TESWorldSpace* worldSpace : worldSpaces) {
        if (worldSpace) {
            count += worldSpace->TESWorldSpace_GetCellCount();
        }
    }
    return count;
}
}   // namespace f4m_140112f40

// @f4 0x140113410
// TESDataHandler::GetCellFromWorldCoord   tesdatahandler.cpp:2269
namespace f4m_140113420 {
struct Obj_140113420;

extern float DAT_142c48d60;

void TESDataHandler_GetCellFromCellCoord(Obj_140113420* self, int a, int b, uint64_t c, uint8_t flag);

static inline int Cell(float v)
{
    int i = (int)v;
    float f = (float)i;
    if (!(v - f >= 0.0f))
        f -= DAT_142c48d60;
    return (int)f >> 12;
}

void TESDataHandler_GetCellFromWorldCoord(Obj_140113420* self, float x, float y, uint64_t c, uint8_t flag)
{
    int cx = Cell(x);
    int cy = Cell(y);
    TESDataHandler_GetCellFromCellCoord(self, cx, cy, c, flag);
}
}   // namespace f4m_140113420

// @f4 0x140113470
// TESDataHandler::GetCellFromCellCoord   tesdatahandler.cpp:2282
namespace f4m_140113480 {
extern uint8_t DAT_142c4bb83[];
extern __declspec(thread) char TESDataHandler_bSaveLoad;
uint64_t TESWorldSpace_GetCellFromKey(uint64_t, uint32_t);
uint64_t TESDataHandler_NewCell(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t);

int64_t TESDataHandler_GetCellFromCellCoord(uint64_t argument1,int argument2,uint32_t argument3,int64_t argument4,char argument5)

{
  int64_t value1;
  if (argument4 != 0) {
    value1 = TESWorldSpace_GetCellFromKey((uint64_t)(argument4),(uint32_t)(argument2 << 0x10 | argument3 & 0xffff));
    if (value1 != 0) {
      return value1;
    }
    if ((TESDataHandler_bSaveLoad == '\0') && (argument5 != '\0')) {
      value1 = TESDataHandler_NewCell((uint64_t)(argument1),(uint64_t)(DAT_142c4bb83),(uint32_t)(argument2),(uint32_t)(argument3),(uint64_t)(argument4));
      return value1;
    }
  }
  return 0;
}
}   // namespace f4m_140113480

// @f4 0x140113920
// TESDataHandler::GetWorldSpaceForCell   tesdatahandler.cpp:2306
namespace f4m_140113930 {
class TESWorldSpace;

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    bool GetPersistentCell() const;
    void GetDataXandY(int& arX, int& arY) const;
};

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    TESObjectCELL* GetPersistentCell() const;
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const { return !size ? 0 : static_cast<T*>(Allocator::data); }
    T* end() const { return !size ? 0 : static_cast<T*>(Allocator::data) + size; }
};

extern TESWorldSpace* pLastFoundWorld;

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    TESWorldSpace* GetWorldSpaceForCell(const TESObjectCELL* apCell);

    char pad000[0x758];
    BSTArray<TESWorldSpace*, BSTArrayHeapAllocator> kWorldSpaces;
};

// src: PC_PDB_2019 0x140113930
TESWorldSpace* TESDataHandler::GetWorldSpaceForCell(const TESObjectCELL* apCell)
{
    TESWorldSpace* pWorld = 0;
    if (pLastFoundWorld)
    {
        TESObjectCELL* pCell;
        if (apCell->GetPersistentCell())
        {
            pCell = pLastFoundWorld->GetPersistentCell();
        }
        else
        {
            int icellX;
            int icellY;
            apCell->GetDataXandY(icellX, icellY);
            pCell = pLastFoundWorld->GetCellFromKey((static_cast<short>(icellX) << 16) | static_cast<unsigned short>(icellY));
        }
        if (pCell == apCell)
            pWorld = pLastFoundWorld;
    }
    if (!pWorld)
    {
        for (TESWorldSpace** ppWorld = kWorldSpaces.begin(), **ppEnd = kWorldSpaces.end(); ppWorld != ppEnd; ++ppWorld)
        {
            TESWorldSpace* pCurrent = *ppWorld;
            if (pCurrent)
            {
                bool bPersistent = apCell->GetPersistentCell();
                pLastFoundWorld = pCurrent;
                TESObjectCELL* pCell;
                if (bPersistent)
                {
                    pCell = pCurrent->GetPersistentCell();
                }
                else
                {
                    int icellX;
                    int icellY;
                    apCell->GetDataXandY(icellX, icellY);
                    pCell = pCurrent->GetCellFromKey((static_cast<short>(icellX) << 16) | static_cast<unsigned short>(icellY));
                }
                if (pCell == apCell)
                {
                    pWorld = pCurrent;
                    break;
                }
            }
        }
    }
    return pWorld;
}
}   // namespace f4m_140113930

// @f4 0x140113a50
// TESDataHandler::UnloadCell   tesdatahandler.cpp:2888
namespace f4m_140113a60 {
// The thread heap flag (TLS offset 0x9c0) and the cache-state byte (0x6f9).  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;
extern "C" __declspec(thread) uint8_t TESDataHandler_bSaveLoad;

extern "C" void* TESWorldSpace_GetCellFromKey(void* object, uint32_t packed);
extern "C" void* TESDataHandler_NewCell(void* self, const char* empty, int32_t first, int32_t second,
                              void* object);
extern "C" void TESDataHandler_UnloadCell(void* self, void* result);

// The owner passed to the lookup and the final call.  src: reasoned name
struct LookupOwner
{
    uint8_t m_auGap00[0x10];
    void* m_pField10;  // 0x10
};

// Saves and restores the thread heap flag.  src: reasoned name
struct ThreadFlagGuard
{
    int32_t m_uSaved;

    explicit ThreadFlagGuard(int32_t value) throw() : m_uSaved(etMemContextS)
    {
        etMemContextS = value;
    }
    ~ThreadFlagGuard() throw() { etMemContextS = m_uSaved; }
};

// src: reasoned name — resolves or builds the entry for the packed key pair.
void TESDataHandler_UnloadCell_2(LookupOwner* self, int16_t first, int16_t second, void* object)
{
    ThreadFlagGuard flag(0x67);

    int32_t secondValue = second;
    int32_t firstValue = first;

    void* result;
    if (object)
    {
        result = TESWorldSpace_GetCellFromKey(object, ((uint32_t)firstValue << 16) | (uint16_t)secondValue);
        if (!result)
        {
            if (TESDataHandler_bSaveLoad != 0)
                result = NULL;
            else
                result = TESDataHandler_NewCell(self, "", firstValue, secondValue, object);
        }
    }
    else
    {
        result = NULL;
    }

    TESDataHandler_UnloadCell(self, result);
}
}   // namespace f4m_140113a60

// @f4 0x140114ac0
// TESDataHandler::SelectCell   tesdatahandler.cpp:9140
namespace f4m_140114ad0 {
class TESWorldSpace;
class TESObjectCELL;

class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

extern "C" TES* tes_f;
extern "C" __declspec(thread) bool TESDataHandler_bSaveLoad;

class TESDataHandler
{
public:
    TESObjectCELL* NewCell(const char* apName, int aiX, int aiY, TESWorldSpace* apWorldSpace);
    TESObjectCELL* SelectCell(NiPoint3& arLoc, bool* apbCreated, TESWorldSpace* apWorldSpace);
};

static inline int FastFloorInt(float afVal)
{
    float fVal = static_cast<float>(static_cast<int>(afVal));
    return static_cast<int>((afVal - fVal >= 0.0f) ? fVal : (fVal - 1.0f));
}

// src: PC_PDB_2019 0x140114ad0
TESObjectCELL* TESDataHandler::SelectCell(NiPoint3& arLoc, bool* apbCreated, TESWorldSpace* apWorldSpace)
{
    TESWorldSpace* pWS = apWorldSpace ? apWorldSpace : tes_f->GetWorldSpace();

    if (apbCreated)
        *apbCreated = false;

    short sX = static_cast<short>(FastFloorInt(arLoc.x) >> 12);
    short sY = static_cast<short>(FastFloorInt(arLoc.y) >> 12);
    int iY = sY;
    int iX = sX;

    if (pWS)
    {
        unsigned int uiKey = (static_cast<unsigned int>(iX) << 16) | static_cast<unsigned short>(iY);
        TESObjectCELL* pCell = pWS->GetCellFromKey(uiKey);
        if (pCell)
            return pCell;

        if (!TESDataHandler_bSaveLoad)
        {
            pCell = NewCell("", iX, iY, pWS);
            if (pCell)
                return pCell;
        }
    }

    arLoc.z = 0.0f;
    arLoc.x = static_cast<float>(iX << 12);
    arLoc.y = static_cast<float>(iY << 12);
    TESObjectCELL* pCell = NewCell("", iX, iY, pWS);
    if (apbCreated)
        *apbCreated = true;
    return pCell;
}
}   // namespace f4m_140114ad0

// @f4 0x140114c30
// TESDataHandler::AssignToCell   tesdatahandler.cpp:9185
namespace f4m_140114c40 {
class TESWorldSpace;
class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class TESObjectLAND;
class NavMeshArray;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
namespace BGSWaterCollisionManager { class AutoWater; class BGSWaterUpdateI; }

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer { public: T* pPtr; };
template <class T>
class NiPointer { public: T* m_pObject; };

template <class T> struct BSTScatterTableTraits {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class T> struct BSTHashMapTraits {};
template <class T> struct BSTScatterTableEntry;

template <class T>
struct BSTScatterTableKernel : BSTScatterTableTraits<T>, BSTScatterTableDefaultHashPolicy<T> {
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry<T>* pTerminator;
};

template <class T>
struct BSTScatterTableBase : BSTScatterTableKernel<T> {
    BSTScatterTableHeapAllocator<T> allocator;
    BSTScatterTableEntry<T>* pTable;
};

template <class T>
struct BSTSet : BSTHashMapTraits<T>, BSTScatterTableBase<T> {};

class TESForm
{
public:
    // Unknown virtuals keep their offsets in the primary table.
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void SetAltered(bool abAltered);

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
};

class BGSLocalizedString { public: const char* pData; };

class TESFullName
{
public:
    virtual ~TESFullName();
    BGSLocalizedString cFullName;
};

class TESObjectREFR;

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    TESWorldSpace* GetWorldSpace() const { return (sCellFlags & 1) ? 0 : pWorldSpace; }
    void AddReference(TESObjectREFR* apRef, bool abFlag);

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList> spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater> spAutoWater;
    BSTSet<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI> > WaterSet;
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

class BSHandleRefObject : public NiRefObject {};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

template <class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };
template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    bool bNotifying;
};
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};


extern const char DAT_142c4bb83[];                 // empty string
extern TESBoundObject* pDoorMarker;              // a base object (meaning unknown)
extern TESBoundObject* pTravelMarker;              // a base object (meaning unknown)
extern __declspec(thread) bool TESDataHandler_bSaveLoad;      // thread flag at TLS offset 0x6f9 (meaning unknown)

class TESDataHandler
{
public:
    TESObjectCELL* NewCell(const char* apName, int aiX, int aiY, TESWorldSpace* apWorldSpace);

    // Same unit as the target; the game copy is 0x140113480.
    TESObjectCELL* GetCellFromCellCoord(int aiX, int aiY, TESWorldSpace* apWorldSpace, bool abCreate)
    {
        TESObjectCELL* pCell = 0;
        if (apWorldSpace) {
            TESObjectCELL* pFound = apWorldSpace->GetCellFromKey((aiX << 16) | (aiY & 0xFFFF));
            if (pFound)
                pCell = pFound;
            else if (!TESDataHandler_bSaveLoad && abCreate)
                pCell = NewCell(DAT_142c4bb83, aiX, aiY, apWorldSpace);
        }
        return pCell;
    }

    // Same unit as the target; the game copy is 0x140113420.
    TESObjectCELL* GetCellFromWorldCoord(float afX, float afY, TESWorldSpace* apWorldSpace, bool abCreate)
    {
        float fFloorX = (float)(int)afX;
        int iCellX = (int)(afX - fFloorX >= 0.0f ? fFloorX : fFloorX - 1.0f) >> 12;
        float fFloorY = (float)(int)afY;
        int iCellY = (int)(afY - fFloorY >= 0.0f ? fFloorY : fFloorY - 1.0f) >> 12;
        return GetCellFromCellCoord(iCellX, iCellY, apWorldSpace, abCreate);
    }

    bool AssignToCell(TESObjectCELL* apCell, TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x140114c40
bool TESDataHandler::AssignToCell(TESObjectCELL* apCell, TESObjectREFR* apRef)
{
    if (!apCell || !apRef)
        return false;

    float fX = apRef->data.Location.x;
    float fY = apRef->data.Location.y;
    if (apCell != GetCellFromWorldCoord(fX, fY, apCell->GetWorldSpace(), true))
        return false;

    bool bAltered = (apCell->iFormFlags >> 1) & 1;
    apCell->AddReference(apRef, false);
    if (apRef->data.pObjectReference == pDoorMarker || apRef->data.pObjectReference == pTravelMarker)
        apCell->SetAltered(bAltered);
    return true;
}
}   // namespace f4m_140114c40

// @f4 0x140114dc0
// TESDataHandler::PlaceInExterior   tesdatahandler.cpp:9212
namespace f4m_140114dd0 {
// addr: 0x140114dd0
// src: public PC_PDB_2019 0x140114dd0 TESDataHandler::PlaceInExterior

class NiPoint3_140114dd0
{
public:
    NiPoint3_140114dd0() {}
    NiPoint3_140114dd0(const NiPoint3_140114dd0& other) { x = other.x; y = other.y; z = other.z; }
    float x, y, z;
};

class TESObjectCELL_140114dd0;
class TESWorldSpace_140114dd0;

class TESObjectREFR_140114dd0
{
public:
    char pad00[0xd0];
    NiPoint3_140114dd0 location;      // 0xd0
};

class TESDataHandler_140114dd0;

extern __declspec(noalias) TESObjectCELL_140114dd0* TESDataHandler_SelectCell(TESDataHandler_140114dd0* handler, NiPoint3_140114dd0 akPosition, bool* abCellCreated, TESWorldSpace_140114dd0* apWorldSpace);
extern bool TESDataHandler_AssignToCell(TESDataHandler_140114dd0* handler, TESObjectCELL_140114dd0* apCell, TESObjectREFR_140114dd0* apRef);

class TESDataHandler_140114dd0
{
public:
    bool TESDataHandler_PlaceInExterior(TESObjectREFR_140114dd0* apRef, TESWorldSpace_140114dd0* apWorldSpace);
};

bool TESDataHandler_140114dd0::TESDataHandler_PlaceInExterior(TESObjectREFR_140114dd0* apRef, TESWorldSpace_140114dd0* apWorldSpace)
{
    if (!apRef)
        return false;
    bool bcellCreated;
    TESObjectCELL_140114dd0* cell = TESDataHandler_SelectCell(this, apRef->location, &bcellCreated, apWorldSpace);
    return TESDataHandler_AssignToCell(this, cell, apRef);
}
}   // namespace f4m_140114dd0

// @f4 0x1401151d0
// TESDataHandler::CreateHazardAtLocation   tesdatahandler.cpp:9098
namespace f4m_1401151e0 {
class TESBoundObject {
public:
    char formData[0x1a];
    unsigned char formType;
};
class BGSHazard;
class TESWorldSpace;
class ActorCause;
class PlayerCharacter;
extern TESObjectREFR *pPlayer;
extern unsigned BSUntypedPointerHandle_hNull;
extern NiPoint3 NiPoint3_ZERO;
template<int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned value;
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_hNull) {}
};
template<class T, class H = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public H {};
class HandleManager;
template<class T, class M> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T *apPtr);
};
struct SpawnData {
    BGSHazard *pHazard;
    TESObjectCELL *pCell;
    NiPoint3 Location, ImpactNormal, ForwardVector;
    ActorCause *pActorCause;
    float fDuration, fRadius, fMagnitude;
    bool bMustSpawn, bPersistent, bIgnoreRadiusCheck;
    SpawnData()
        : pHazard(0), pCell(0), ImpactNormal(NiPoint3_ZERO), ForwardVector(NiPoint3_ZERO), pActorCause(0),
          fDuration(0.0f), fRadius(0.0f), fMagnitude(0.0f), bMustSpawn(false), bPersistent(false),
          bIgnoreRadiusCheck(false) {}
};
class Hazard : public TESObjectREFR {
public:
    static Hazard *Spawn(const SpawnData &arSpawnData);
};
extern TESObjectCELL *TESWorldSpace_GetCellFromKey(TESWorldSpace const *self, unsigned int auiKey);
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR *self);
static inline float FloorToFloat(float value) {
    float t = static_cast<float>(static_cast<int>(value));
    return value - t >= 0.0f ? t : t - 1.0f;
}
static __forceinline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR *apRef) {
    if (apRef && (apRef->m_uiRefCount & 0x3ff) == 0)
        return BSPointerHandle<TESObjectREFR>();
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}
class TESDataHandler {
public:
    BSPointerHandle<TESObjectREFR> CreateHazardAtLocation(TESBoundObject *apObject, const NiPoint3 &aLocation,
                                                          TESObjectCELL *apInterior, TESWorldSpace *apWorld,
                                                          bool abForcePersist);
};

// src: PC_PDB_2019 0x1401151e0
BSPointerHandle<TESObjectREFR> TESDataHandler::CreateHazardAtLocation(TESBoundObject *apObject,
                                                                      const NiPoint3 &aLocation,
                                                                      TESObjectCELL *apInterior,
                                                                      TESWorldSpace *apWorld, bool abForcePersist) {
    Hazard *pHazard = 0;
    if (apObject && apObject->formType == 0x34) {
        TESObjectCELL *pCell;
        if (apWorld) {
            short x = static_cast<short>(static_cast<int>(FloorToFloat(aLocation.x)) >> 12);
            short y = static_cast<short>(static_cast<int>(FloorToFloat(aLocation.y)) >> 12);
            pCell = TESWorldSpace_GetCellFromKey(apWorld, (static_cast<unsigned>(x) << 16) | static_cast<unsigned short>(y));
            if (!pCell)
                TESObjectREFR_GetWorldSpace(pPlayer);
        } else {
            pCell = apInterior;
        }
        if (pCell) {
            SpawnData spawnData;
            spawnData.pHazard = reinterpret_cast<BGSHazard *>(apObject);
            spawnData.pCell = pCell;
            spawnData.Location = aLocation;
            spawnData.bMustSpawn = true;
            spawnData.bPersistent = abForcePersist;
            pHazard = Hazard::Spawn(spawnData);
        }
    }
    return GetHandle(pHazard);
}
}   // namespace f4m_1401151e0

// @f4 0x140115380
// TESDataHandler::GetListFile   tesdatahandler.cpp:3533
namespace f4m_140115390 {
int64_t TESDataHandler_GetListFile(int64_t argument1,int64_t argument2)



{

  int64_t *value1;

  int64_t value2;

  int value3;

  

  value1 = (int64_t *)(argument1 + 0xfb0);

  if (argument2 != 0) {

    for (; (value1 != (int64_t *)0x0 && (value2 = *value1, value2 != 0));

        value1 = (int64_t *)value1[1]) {

      value3 = _stricmp((const char*)(argument2), (const char*)(value2 + 0x70));

      if (value3 == 0) {

        return value2;

      }

    }

  }

  return 0;

}
}   // namespace f4m_140115390

// @f4 0x140115690
// TESDataHandler::RemoveIDFromDataHandler   tesdatahandler.cpp:8351
namespace f4m_1401156a0 {
extern BSSpinLock NextIDLock_f;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_1401156a0
{
    explicit BSAutoLock_1401156a0(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_1401156a0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Registry_1401156a0
{
    char pad00[0xfa0];
    uint32_t count;                   // 0xfa0
    char pad_fa4[0xff0 - 0xfa4];
    char table[0x21];                 // 0xff0
    uint8_t locked;                   // 0x1011

    void TESDataHandler_RemoveIDFromDataHandler(uint32_t id);
};

void BSTArray_Add(void* table, uint32_t* id) throw();

void Registry_1401156a0::TESDataHandler_RemoveIDFromDataHandler(uint32_t id)
{
    if (id != 0 && (id & 0xff000000) == 0xff000000 && locked == 0 && id < count && (id & 0xffffff) > 0x7ff)
    {
        BSAutoLock_1401156a0 guard(&NextIDLock_f);
        BSTArray_Add(table, &id);
    }
}
}   // namespace f4m_1401156a0

// @f4 0x140115730
// TESDataHandler::GetNextID   tesdatahandler.cpp:8401
namespace f4m_140115740 {
// TESDataHandler::GetNextID  // src: PC_PDB_2019 0x140115740

extern "C" BSSpinLock NextIDLock_f;
extern "C" void* pSaveLoadGame;

void* TESForm_GetFormByNumericID(unsigned int aId);
bool BGSSaveLoadGame_IsFormIDInUse(void* apGame, unsigned int aId);
bool TESForm_IsUnloadedFormID(unsigned int aId);

struct ReleasedIdArray {
    unsigned int* data;
    unsigned char pad[8];
    union {
        unsigned int count;
        volatile unsigned int vcount;
    };
};

class TESDataHandler {
public:
    unsigned int GetNextID();
private:
    unsigned char pad0[0xfa0];
    unsigned int iNextID;
    unsigned char pad1[0x4c];
    ReleasedIdArray releasedIds;
};

unsigned int TESDataHandler::GetNextID()
{
    unsigned int id = 0;
    NextIDLock_f.Lock();

    while (releasedIds.count != 0)
    {
        id = releasedIds.data[releasedIds.vcount - 1];
        if (TESForm_GetFormByNumericID(id) || BGSSaveLoadGame_IsFormIDInUse(pSaveLoadGame, id) || TESForm_IsUnloadedFormID(id))
            id = 0;
        else
            id = releasedIds.data[releasedIds.vcount - 1];
        --releasedIds.count;
        if (id == 0)
            continue;
        break;
    }

    if (id == 0)
    {
        for (;;)
        {
            id = iNextID;
            if (!TESForm_GetFormByNumericID(id) && !BGSSaveLoadGame_IsFormIDInUse(pSaveLoadGame, id) && !TESForm_IsUnloadedFormID(id))
            {
                id = iNextID;
                iNextID = id + 1;
                if ((iNextID & 0xffffff) >= 0x3fffff)
                    iNextID = (iNextID & 0xff000000) + 0x800;
                break;
            }
            ++iNextID;
            if ((iNextID & 0xffffff) >= 0x3fffff)
                iNextID = (iNextID & 0xff000000) + 0x800;
        }
    }

    NextIDLock_f.Unlock();
    return id;
}
}   // namespace f4m_140115740

// @f4 0x1401158b0
// TESDataHandler::AddCompiledFile   tesdatahandler.cpp:8441
namespace f4m_1401158c0 {
extern "C" bool TESFileCollection_IsInCollection(void* self);
extern "C" bool TESFile_GetSmallFile(void* self);
extern "C" uint32_t TESFileCollection_AddSmallFile(void* self, void* other);
extern "C" uint8_t TESFileCollection_AddNormalFile(void* self, void* other);
extern "C" void TESFile_SetCompileIndex(void* self, uint8_t value);

struct Cls_1401158c0 {
    uint8_t unk00[0xfc0];
    uint8_t unk_fc0[0x10];
};

struct Obj_1401158c0 {
    uint8_t unk00[0x372];
    uint16_t unk_372;
};

extern "C" void TESDataHandler_AddCompiledFile(Cls_1401158c0* self, Obj_1401158c0* obj)
{
    uint8_t* rbx = self->unk_fc0;
    if (TESFileCollection_IsInCollection(rbx)) {
        return;
    }
    if (TESFile_GetSmallFile(obj)) {
        uint32_t v = TESFileCollection_AddSmallFile(rbx, obj);
        TESFile_SetCompileIndex(obj, 0xfe);
        obj->unk_372 = static_cast<uint16_t>(v);
        return;
    }
    uint8_t v = TESFileCollection_AddNormalFile(rbx, obj);
    TESFile_SetCompileIndex(obj, v);
    obj->unk_372 = 0;
}
}   // namespace f4m_1401158c0

// @f4 0x140115930
// TESDataHandler::ClearFileList   tesdatahandler.cpp:786
namespace f4m_140115940 {
// The thread-local value at .tls offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) int etMemContextS;

// Updates the object's state.  src: reasoned name
extern "C" void TESFile_DeleteFileList(void* self);

// The object.  src: reasoned name
struct Self
{
    char pad000[0xfb0];
};

// Runs the update under a temporary thread-local value.
// src: reasoned name
void TESDataHandler_ClearFileList(Self* self)
{
    int old = etMemContextS;
    etMemContextS = 0x56;

    TESFile_DeleteFileList((char*)self + 0xfb0);

    etMemContextS = old;
}
}   // namespace f4m_140115940

// @f4 0x140116010
// TESDataHandler::FindAndInsertFiles   tesdatahandler.cpp:3324
namespace f4m_140116020 {
typedef void *HANDLE;
static const unsigned MAX_PATH = 260;
struct FILETIME {
  unsigned long low, high;
};
struct WIN32_FIND_DATAA {
  unsigned long dwFileAttributes;
  FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
  unsigned long nFileSizeHigh, nFileSizeLow, dwReserved0, dwReserved1;
  char cFileName[260], cAlternateFileName[14];
};
extern "C" __declspec(dllimport) long __stdcall
CompareFileTime(const FILETIME *, const FILETIME *);
enum {
  FILE_ATTRIBUTE_ARCHIVE = 0x20,
  FILE_ATTRIBUTE_NORMAL = 0x80,
  FILE_ATTRIBUTE_SPARSE_FILE = 0x200
};

class NiFile {
public:
  enum OpenMode { ReadOnly };
};
extern void *op_new(size_t);
class TESFile {
public:
  char fileData[0x310];
  FILETIME lastWriteTime;
  char headerData[0x3c0 - 0x318];
  TESFile(const char *, const char *, unsigned, NiFile::OpenMode,
          TESFile *) throw();
  bool CloseTES(bool) throw();
  bool GetMaster() const throw();
  static void *operator new(size_t size) throw() { return op_new(size); }
  static void operator delete(void *);
};
class BSSystemFile {
public:
  enum ErrorCode { Success };
};
class BSSystemDir;
extern void BSSystemDir_ctor(BSSystemDir *, const char *) throw();
class BSSystemDir {
public:
  char directory[MAX_PATH];
  HANDLE handle;
  WIN32_FIND_DATAA entry;
  bool firstEntry;
  int error;
  explicit BSSystemDir(const char *path) { BSSystemDir_ctor(this, path); }
  ~BSSystemDir() throw();
  BSSystemFile::ErrorCode NextEntry(bool &) throw();
};
struct FileInfo {
  FILETIME accessTime, writeTime, creationTime;
  unsigned __int64 size;
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *) throw();
typedef BSSimpleList<TESFile *> FileListNode;
static inline void *AllocateNode() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  return DAT_1438cc980.Allocate(sizeof(FileListNode), 0, false);
}
struct FileNode : FileListNode {
  FileNode(TESFile *file) {
    m_item = file;
    m_pkNext = 0;
  }
  static void *operator new(size_t) throw() { return AllocateNode(); }
  static void operator delete(void *);
};
__forceinline void AppendFile(FileListNode *node, TESFile *file) {
  if (!file)
    return;
  while (node->m_pkNext)
    node = node->m_pkNext;
  if (node->m_item)
    node->m_pkNext = new FileNode(file);
  else
    node->m_item = file;
}
__forceinline void PrependFile(FileListNode *node, TESFile *file) {
  if (!file)
    return;
  if (node->m_item) {
    FileListNode *copy = new FileNode(node->m_item);
    copy->m_pkNext = node->m_pkNext;
    node->m_pkNext = copy;
  }
  node->m_item = file;
}
class TESDataHandler {
public:
  char formState[0xfb0];
  FileListNode listFiles;
  TESFile *GetListFile(const char *) throw();
  __forceinline void InsertFile(TESFile *file, const FileInfo &info) {
    FileListNode *prev = 0;
    FileListNode *node = &listFiles;
    for (; node && node->m_item; prev = node, node = node->m_pkNext) {
      TESFile *other = node->m_item;
      if ((other->GetMaster() && file->GetMaster()) ||
          (!other->GetMaster() && !file->GetMaster())) {
        if (CompareFileTime(&other->lastWriteTime, &info.writeTime) >= 0) {
          PrependFile(node, file);
          return;
        }
      } else if (file->GetMaster()) {
        PrependFile(node, file);
        return;
      }
    }
    if (prev)
      AppendFile(prev, file);
    else
      AppendFile(&listFiles, file);
  }
  void FindAndInsertFiles(const char *) throw();
};
// src: PC_PDB_2019 0x140116020
void TESDataHandler::FindAndInsertFiles(const char *apDirectory) throw() {
  BSSystemDir dir(apDirectory);
  if (dir.error)
    return;
  bool bcomplete = false;
  while (!dir.NextEntry(bcomplete) && !bcomplete) {
    if (!(dir.entry.dwFileAttributes &
          (FILE_ATTRIBUTE_ARCHIVE | FILE_ATTRIBUTE_NORMAL |
           FILE_ATTRIBUTE_SPARSE_FILE)))
      continue;
    const char *extension = 0;
    const char *p = dir.entry.cFileName + 1;
    for (int ch = dir.entry.cFileName[0]; ch; ch = *p++)
      if (ch == '.')
        extension = p;
    if (!extension || tolower(extension[0]) != 'e' ||
        tolower(extension[1]) != 's')
      continue;
    int type = tolower(extension[2]);
    if ((type != 'm' && type != 'p' && type != 'l') || extension[3])
      continue;
    FileInfo info;
    info.creationTime = dir.entry.ftCreationTime;
    info.accessTime = dir.entry.ftLastAccessTime;
    info.writeTime = dir.entry.ftLastWriteTime;
    info.size = (static_cast<unsigned __int64>(dir.entry.nFileSizeHigh) << 32) |
                dir.entry.nFileSizeLow;
    if (!info.size || GetListFile(dir.entry.cFileName))
      continue;
    TESFile *file = new TESFile(apDirectory, dir.entry.cFileName, 0x800,
                                NiFile::ReadOnly, 0);
    file->CloseTES(false);
    InsertFile(file, info);
  }
}
}   // namespace f4m_140116020

// @f4 0x140116450
// TESDataHandler::SortFileListByParentage   tesdatahandler.cpp:3412
namespace f4m_140116460 {
class TESFile;typedef BSSimpleList<TESFile*> List;
class TESFile{public:bool TESFile_GetMaster();void TESFile_GenIndexTable(List*,unsigned);unsigned TESFile_GetIndexCount();TESFile* TESFile_GetIndexFile(unsigned);};
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);void MemoryManager_Deallocate(void*,bool);};extern Allocator DAT_1438cc980;
inline void* Allocate(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(n,0,false);}inline void Free(void* p){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(p,false);}
void BSSimpleList_RemoveAll(List*,bool,bool);
struct Node:List{Node(TESFile* p){m_item=p;m_pkNext=0;}static void* operator new(size_t n){return Allocate(n);}};
struct Array:BSTArrayHeapAllocator,BSTArrayBase{};
class TESDataHandler{public:unsigned long long unk00,unk08,unk10,unk18,unk20,unk28,unk30,unk38,unk40,unk48,unk50,unk58;void* objects;Array forms[159];void* regions;unsigned long long cells0,cells8,cells10,addons0,addons8,addons10,bad0,bad8,bad10;unsigned nextID;void* active;List files;void SortFileListByParentage();};
// src: PC_PDB_2019 0x140116460
void TESDataHandler::SortFileListByParentage(){List* head=&files;List* current=head;while(current){if(!current->m_pkNext&&!current->m_item)break;TESFile* file=current->m_item;bool moved=false;if(file->TESFile_GetMaster()){file->TESFile_GenIndexTable(head,0);unsigned i=0;if(file->TESFile_GetIndexCount()){do{TESFile* parent=file->TESFile_GetIndexFile(++i);if(parent){List* found=current;while(found&&found->m_item!=parent)found=found->m_pkNext;if(found){List* next=current->m_pkNext;if(next||current->m_item){List* node=current;List* prev=current;while(node&&node->m_item!=parent){prev=node;node=node->m_pkNext;}if(node){if(node==current){if(next){current->m_pkNext=next->m_pkNext;current->m_item=next->m_item;next->m_pkNext=0;BSSimpleList_RemoveAll(next,false,false);Free(next);}else current->m_item=0;}else{prev->m_pkNext=node->m_pkNext;node->m_pkNext=0;BSSimpleList_RemoveAll(node,false,false);Free(node);}}if(current->m_item){List* added=new Node(current->m_item);added->m_pkNext=current->m_pkNext;current->m_pkNext=added;}}current->m_item=parent;moved=true;}}}while(i<file->TESFile_GetIndexCount());}}if(!moved)current=current->m_pkNext;}}
}   // namespace f4m_140116460

// @f4 0x1401166a0
// TESDataHandler::RegenFileListIndexTables   tesdatahandler.cpp:3444
namespace f4m_1401166b0 {
class TESDataHandler;
class TESFile;

struct LoadedFileListEntry {
    TESFile* file;
    LoadedFileListEntry* next;
};

bool TESFile_GenIndexTable(TESFile* file, LoadedFileListEntry* loadedFiles, bool);

// src: reasoned name from resolving each file's master names against the loaded file list.
void ResolveLoadedFileMasters(TESDataHandler* dataHandler)
{
    LoadedFileListEntry* loadedFiles = reinterpret_cast<LoadedFileListEntry*>(
        reinterpret_cast<unsigned char*>(dataHandler) + 0xfb0);
    for (LoadedFileListEntry* entry = loadedFiles; entry; entry = entry->next) {
        if (!entry->next && !entry->file) {
            break;
        }
        TESFile_GenIndexTable(entry->file, loadedFiles, false);
    }
}
}   // namespace f4m_1401166b0

// @f4 0x140116700
// TESDataHandler::MoveFileAfterFileInFileList   tesdatahandler.cpp:3460
namespace f4m_140116710 {
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);

struct Entry;
struct EntryNode;
typedef void (*NodeCallback)(EntryNode *, void *);
extern void BSSimpleList_RemoveAll(EntryNode *, NodeCallback, void *);
extern void BSSimpleList_Remove(EntryNode *, Entry *const &, NodeCallback, void *);

struct EntryNode {
  Entry *item;
  EntryNode *next;

  EntryNode(Entry *entry) : item(entry), next(0) {}

  void dispose() {
    next = 0;
    BSSimpleList_RemoveAll(this, 0, 0);
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, this, false);
  }
};

struct EntryOwner {
  unsigned char state[0xfb0];
  EntryNode entries;
};

void TESDataHandler_MoveFileAfterFileInFileList(EntryOwner *owner, Entry *argument, Entry *after) {
  Entry *const entry = argument;
  EntryNode *previous = 0;
  bool removed = false;
  EntryNode *node = &owner->entries;
  while (node) {
    if (node->item == entry) {
      if (previous) {
        if (entry && (previous->next || previous->item)) {
          EntryNode *scan = previous;
          EntryNode *predecessor = previous;
          for (; scan; scan = scan->next) {
            if (scan->item == entry) {
              if (scan == previous) {
                if (EntryNode *following = previous->next) {
                  previous->next = following->next;
                  previous->item = following->item;
                  following->dispose();
                } else {
                  previous->item = 0;
                }
              } else {
                predecessor->next = scan->next;
                scan->dispose();
              }
              break;
            }
            predecessor = scan;
          }
        }
        node = previous->next;
      } else {
        if (entry && (node->next || node->item)) {
          EntryNode *scan = node;
          EntryNode *predecessor = node;
          for (; scan; scan = scan->next) {
            if (scan->item == entry) {
              if (scan == node) {
                if (EntryNode *following = node->next) {
                  node->next = following->next;
                  node->item = following->item;
                  following->dispose();
                } else {
                  node->item = 0;
                }
              } else {
                predecessor->next = scan->next;
                scan->dispose();
              }
              break;
            }
            predecessor = scan;
          }
        }
      }
      removed = true;
    } else if (node->item == after) {
      EntryNode *following = node->next;
      if (!following) {
        if (entry) {
          EntryNode *tail = node;
          while (tail->next)
            tail = tail->next;
          if (tail->item) {
            if (DAT_1438cce00 != 2)
              MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            tail->next =
                new (MemoryManager_Allocate(&DAT_1438cc980, sizeof(EntryNode), 0, false))
                    EntryNode(entry);
          } else
            tail->item = entry;
        }
      } else if (following->item != entry) {
        if (!removed)
          BSSimpleList_Remove(following, argument, 0, 0);
        if (entry) {
          if (following->item) {
            if (DAT_1438cce00 != 2)
              MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            EntryNode *old =
                new (MemoryManager_Allocate(&DAT_1438cc980, sizeof(EntryNode), 0, false))
                    EntryNode(following->item);
            old->next = following->next;
            following->next = old;
          }
          following->item = entry;
        }
      }
      break;
    } else {
      previous = node;
      node = node->next;
    }
  }
}
}   // namespace f4m_140116710

// @f4 0x140116a60
// TESDataHandler::CreateThreadSafeFiles   tesdatahandler.cpp:3516
namespace f4m_140116a70 {
// src: PC_PDB_2019 0x140116a70
// Shared/FileIO/TESDataHandler.cpp
// Creates the thread-safe copy of every loaded file in the handler's file list.

class TESFile
{
public:
    bool GetChecked() const;                            // 0x140132040
    TESFile* GetThreadSafeFile(unsigned int auiFlags);  // 0x1401322b0
};

class TESDataHandler
{
public:
    void CreateThreadSafeFiles();

private:
    unsigned char aucUnknown0000[0xFB0]; // +0x0000
    BSSimpleList<TESFile*> listFiles;    // +0x0FB0
};

// The file reader's per-thread current chunk marker.
extern __declspec(thread) unsigned int etMemContextS;

void TESDataHandler::CreateThreadSafeFiles()
{
    unsigned int savedChunk[1];
    savedChunk[0] = etMemContextS;
    etMemContextS = 0x61;

    for (BSSimpleList<TESFile*>* pNode = &listFiles;
         pNode && (pNode->m_pkNext || pNode->m_item);
         pNode = pNode->m_pkNext)
    {
        TESFile* pFile = pNode->m_item;
        if (pFile->GetChecked())
            pFile->GetThreadSafeFile(0x4000);
    }

    etMemContextS = savedChunk[0];
}
}   // namespace f4m_140116a70

// @f4 0x140116b20
// TESDataHandler::CountCheckedFiles   tesdatahandler.cpp:3657
namespace f4m_140116b30 {
struct Item_140116b30 {};

bool TESFile_GetMaster(Item_140116b30* item);
bool TESFile_GetChecked(Item_140116b30* item);
bool TESFile_GetActive(Item_140116b30* item);

struct Node_140116b30
{
    Item_140116b30* item;   // 0x00
    Node_140116b30* next;   // 0x08
};

struct Owner_140116b30
{
    char pad[0xfb0];
    Node_140116b30 head;    // 0xfb0
    int TESDataHandler_CountCheckedFiles(int mode);
};

int Owner_140116b30::TESDataHandler_CountCheckedFiles(int mode)
{
    int count = 0;
    for (Node_140116b30* n = &head; n; n = n->next) {
        Item_140116b30* item = n->item;
        if (!item)
            break;
        switch (mode) {
        case 0:
            if (TESFile_GetChecked(item))
                ++count;
            break;
        case 1:
            if (TESFile_GetMaster(item) && TESFile_GetChecked(item))
                ++count;
            break;
        case 2:
            if (!TESFile_GetMaster(item) && TESFile_GetChecked(item))
                ++count;
            break;
        case 3:
            if (!TESFile_GetMaster(item) && TESFile_GetActive(item))
                ++count;
            break;
        }
    }
    return count;
}
}   // namespace f4m_140116b30

// @f4 0x140117cf0
// TESDataHandler::CheckModsLoaded   tesdatahandler.cpp:3695
namespace f4m_140117d00 {
extern "C" void* pPlayer;
extern "C" int BSTArray_ForEach(void* self, void** out);

struct Cls_140117d00 {
    uint8_t unk00[0xfc0];
    uint8_t unk_fc0[0x18];
    uint8_t unk_ff8[0x18];
};

extern "C" uint8_t TESDataHandler_CheckModsLoaded(Cls_140117d00* self, uint8_t flag)
{
    uint8_t result = 0;
    if (flag) {
        void* rax = pPlayer;
        if (rax != nullptr && (*(reinterpret_cast<uint8_t*>(rax) + 0xe02) & 0x40) != 0) {
            return 1;
        }
        result = 0;
    }
    uint8_t* out = &result;
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0xfc0;
    void* slot = out;
    if (BSTArray_ForEach(base, &slot) == 1) {
        BSTArray_ForEach(base + 0x18, &slot);
    }
    return result;
}
}   // namespace f4m_140117d00

// @f4 0x140117d70
// TESDataHandler::SortAndLoadPluginsFromPluginsFile   tesdatahandler.cpp:3721
namespace f4m_140117d80 {
class BSFixedString { public: const char* data; };
class TESFile;
class BSScrapArrayAllocator { public: void Deallocate(); void* heap; void* data; uint32_t capacity; };

extern const void* DAT_142c4a948[];   // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vtable
extern const void* DAT_142c49db8[];   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern const void* DAT_142c496c8[];   // BSTArrayBase::IAllocatorFunctor vtable

struct PluginsFunctor { const void* const* vtable; void* allocator; };

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
extern void BSFixedString_dtor(BSFixedString*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, PluginsFunctor&, unsigned, unsigned);
extern void PluginsFile_CollectFiles(void*, bool);
extern const char* BSFixedString_QString(const BSFixedString*);
extern const char* BSGameDataSystemUtility_GetDLCMasterFile(unsigned);
extern unsigned BSGameDataSystemUtility_GetCCFileCount();
extern const char* BSGameDataSystemUtility_GetCCFile(unsigned);
extern bool TESFile_GetMaster(const TESFile*);
extern void TESFile_SetChecked(TESFile*, bool);
extern bool TESFile_GenIndexTable(TESFile*, void*, bool);
extern void BSSimpleList_RemoveAll(void*, void*, void*);
extern bool TESFile_CheckMastersPresent(TESFile*);
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void MemoryManager_Deallocate(void*, void*, bool);
extern void* MemoryManager_Allocate(void*, unsigned __int64, unsigned, bool);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void TESDataHandler_SortFileListByParentage(void*);
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase*, PluginsFunctor&, unsigned, unsigned);

struct HeapPtrArray { BSTArrayHeapAllocator a; BSTArrayBase b; };
struct ScrapPtrArray { BSScrapArrayAllocator a; BSTArrayBase b; };

class TESDataHandler {
public:
    char pad[0xfb0];
    BSSimpleList<TESFile*> listFiles;
    bool SortAndLoadPluginsFromPluginsFile(bool abSortOnly);
};
extern TESDataHandler* DAT_1458cf080;

static __forceinline void InitHeap(HeapPtrArray& h) {
    BSTArrayHeapAllocator_ctor(&h.a);
    BSTArrayBase_ctor(&h.b);
    PluginsFunctor f; f.vtable = DAT_142c4a948; f.allocator = &h.a;
    BSTArrayBase_InitialReserve(&h.b, f, 32, 8);
}
static __forceinline void InitScrap(ScrapPtrArray& s) {
    s.a.heap = 0; s.a.data = 0; s.a.capacity = 0;
    BSTArrayBase_ctor(&s.b);
    PluginsFunctor f; f.vtable = DAT_142c49db8; f.allocator = &s.a;
    BSTArrayBase_InitialReserve(&s.b, f, 32, 8);
}
static __forceinline void ScrapPush(ScrapPtrArray& s, TESFile* v) {
    PluginsFunctor f; f.vtable = DAT_142c49db8; f.allocator = &s.a;
    unsigned idx = BSTArrayBase_AddUninitialized(&s.b, f, s.a.capacity, 8);
    f.vtable = DAT_142c496c8;
    if (idx != 0xffffffff) {
        TESFile** p = &((TESFile**)s.a.data)[idx];
        if (p) *p = v;
    }
}
static __forceinline bool ScrapHas(ScrapPtrArray& s, TESFile* v) {
    unsigned idx = 0xffffffff;
    for (unsigned i = 0; i < s.b.size; ++i) {
        if (idx != 0xffffffff) break;
        if (((TESFile**)s.a.data)[i] == v) idx = i;
    }
    return idx != 0xffffffff;
}


// Array iterators are one-member classes, as in the engine's containers.
template <class T> struct Iter { T* p; };

static __forceinline BSFixedString* Begin(HeapPtrArray& h) {
    BSFixedString* p = (BSFixedString*)h.a.data;
    if (!h.b.size) p = 0;
    return p;
}
static __forceinline BSFixedString* End(HeapPtrArray& h) {
    BSFixedString* p;
    if (!h.b.size) p = 0; else p = (BSFixedString*)h.a.data + h.b.size;
    return p;
}
static __forceinline TESFile** Begin(ScrapPtrArray& h) {
    TESFile** p = (TESFile**)h.a.data;
    if (!h.b.size) p = 0;
    return p;
}
static __forceinline TESFile** End(ScrapPtrArray& h) {
    TESFile** p;
    if (!h.b.size) p = 0; else p = (TESFile**)h.a.data + h.b.size;
    return p;
}
static __forceinline void DestroyRange(BSFixedString* p, unsigned n) {
    for (unsigned i = 0; i < n; ++i) BSFixedString_dtor(&p[i]);
}
static __forceinline BSSimpleList<TESFile*>* InitNode(BSSimpleList<TESFile*>* n, TESFile* const& item) {
    n->m_item = item;
    n->m_pkNext = 0;
    return n;
}
static __forceinline void AddHead(BSSimpleList<TESFile*>& list, TESFile* const& item) {
    if (list.m_item) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        BSSimpleList<TESFile*>* node = (BSSimpleList<TESFile*>*)MemoryManager_Allocate(DAT_1438cc980, 16, 0, false);
        node = node ? InitNode(node, list.m_item) : 0;
        node->m_pkNext = list.m_pkNext;
        list.m_pkNext = node;
        list.m_item = item;
    } else {
        list.m_item = item;
    }
}
static __forceinline TESFile* FindFile(BSSimpleList<TESFile*>* list, const char* name) {
    TESFile* file = 0;
    BSSimpleList<TESFile*>* node = list;
    if (!name) return 0;
    for (; node && node->m_item; node = node->m_pkNext) {
        TESFile* cur = node->m_item;
        if (!_stricmp(name, (const char*)cur + 0x70)) { file = cur; break; }
    }
    return file;
}

// src: PC_PDB_2019 0x140117d80
bool TESDataHandler::SortAndLoadPluginsFromPluginsFile(bool abSortOnly) {
    bool result = false;
    ScrapPtrArray loadOrder, sorted;
    HeapPtrArray allFiles, plugins;
    InitHeap(allFiles);
    PluginsFile_CollectFiles(&allFiles, false);
    InitHeap(plugins);
    if (!abSortOnly) PluginsFile_CollectFiles(&plugins, true);

    InitScrap(sorted);
    {
        Iter<BSFixedString> it; it.p = Begin(allFiles);
        Iter<BSFixedString> end; end.p = End(allFiles);
        for (; it.p != end.p; ++it.p) {
            const char* name = BSFixedString_QString(it.p);
            TESFile* file = FindFile(&DAT_1458cf080->listFiles, name);
            if (file && TESFile_CheckMastersPresent(file)) {
                ScrapPush(sorted, file);
                if (!abSortOnly) {
                    HeapPtrArray& p = plugins;
                    unsigned idx = 0xffffffff;
                    for (unsigned i = 0; i < p.b.size; ++i) {
                        if (idx != 0xffffffff) break;
                        if (((const void**)p.a.data)[i] == *(const void**)it.p) idx = i;
                    }
                    if (idx != 0xffffffff) { TESFile_SetChecked(file, true); result = true; }
                }
            }
        }
    }
    InitScrap(loadOrder);
    for (unsigned i = 0; i < 7; ++i) {
        const char* name = BSGameDataSystemUtility_GetDLCMasterFile(i);
        TESFile* file = FindFile(&listFiles, name);
        if (file) {
            if (!abSortOnly) TESFile_SetChecked(file, true);
            ScrapPush(loadOrder, file);
        }
    }
    for (unsigned i = 0; i < BSGameDataSystemUtility_GetCCFileCount(); ++i) {
        const char* name = BSGameDataSystemUtility_GetCCFile(i);
        TESFile* file = FindFile(&listFiles, name);
        if (file) {
            if (!abSortOnly) TESFile_SetChecked(file, true);
            ScrapPush(loadOrder, file);
        }
    }
    {
        Iter<TESFile*> it; it.p = Begin(sorted);
        Iter<TESFile*> end; end.p = End(sorted);
        for (; it.p != end.p; ++it.p) {
            TESFile* f = *it.p;
            if (f && TESFile_GetMaster(f) && !ScrapHas(loadOrder, f)) ScrapPush(loadOrder, f);
        }
    }
    for (BSSimpleList<TESFile*>* n = &DAT_1458cf080->listFiles; n; n = n->m_pkNext) {
        TESFile* f = n->m_item;
        if (!f) break;
        if (TESFile_GetMaster(f) && !ScrapHas(loadOrder, f)) ScrapPush(loadOrder, f);
    }
    {
        Iter<TESFile*> it; it.p = Begin(sorted);
        Iter<TESFile*> end; end.p = End(sorted);
        for (; it.p != end.p; ++it.p) {
            TESFile* f = *it.p;
            if (f && !TESFile_GetMaster(f) && !ScrapHas(loadOrder, f)) ScrapPush(loadOrder, f);
        }
    }
    for (BSSimpleList<TESFile*>* n = &DAT_1458cf080->listFiles; n; n = n->m_pkNext) {
        TESFile* f = n->m_item;
        if (!f) break;
        if (!TESFile_GetMaster(f) && !ScrapHas(loadOrder, f)) ScrapPush(loadOrder, f);
    }
    TESDataHandler* dh = DAT_1458cf080;
    while (dh->listFiles.m_pkNext) {
        BSSimpleList<TESFile*>* head = dh->listFiles.m_pkNext;
        BSSimpleList<TESFile*>* next = head->m_pkNext;
        head->m_pkNext = 0;
        BSSimpleList<TESFile*>* tail = dh->listFiles.m_pkNext;
        if (tail) {
            BSSimpleList_RemoveAll(tail, 0, 0);
            if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, tail, false);
        }
        dh->listFiles.m_pkNext = next;
    }
    dh->listFiles.m_item = 0;
    for (int i = (int)loadOrder.b.size - 1; i >= 0; --i) {
        TESFile*& file = ((TESFile**)loadOrder.a.data)[i];
        if (file) AddHead(dh->listFiles, file);
    }
    TESDataHandler_SortFileListByParentage(DAT_1458cf080);
    {
        BSSimpleList<TESFile*>* list = &DAT_1458cf080->listFiles;
        BSSimpleList<TESFile*>* n = list;
        if (n) {
            while (n->m_pkNext || n->m_item) {
                TESFile_GenIndexTable(n->m_item, list, false);
                n = n->m_pkNext;
                if (!n) break;
            }
        }
    }
    if (loadOrder.a.data) { loadOrder.a.Deallocate(); loadOrder.b.size = 0; }
    BSTArrayBase_dtor(&loadOrder.b);
    if (sorted.a.data) { sorted.a.Deallocate(); sorted.b.size = 0; }
    BSTArrayBase_dtor(&sorted.b);
    if (BSFixedString* p = (BSFixedString*)plugins.a.data) {
        DestroyRange(p, plugins.b.size);
        plugins.a.Deallocate(); plugins.b.size = 0;
    }
    BSTArrayBase_dtor(&plugins.b);
    BSTArrayHeapAllocator_dtor(&plugins.a);
    if (BSFixedString* p = (BSFixedString*)allFiles.a.data) {
        DestroyRange(p, allFiles.b.size);
        allFiles.a.Deallocate(); allFiles.b.size = 0;
    }
    BSTArrayBase_dtor(&allFiles.b);
    BSTArrayHeapAllocator_dtor(&allFiles.a);
    return result;
}
}   // namespace f4m_140117d80

// @f4 0x1401186e0
// TESDataHandler::CloseAllTES   tesdatahandler.cpp:1272
namespace f4m_1401186f0 {
extern "C" void TESFile_CloseTES(void* self, uint8_t flag);
extern "C" void TESFile_ClearThreadSafeFiles(void* self);

struct Node_1401186f0 {
    Node_1401186f0* unk00;
    Node_1401186f0* unk08;
};

extern "C" void TESDataHandler_CloseAllTES(void* self, uint8_t flag)
{
    Node_1401186f0* node = reinterpret_cast<Node_1401186f0*>(reinterpret_cast<uint8_t*>(self) + 0xFB0);
    if (node != nullptr) {
        do {
            Node_1401186f0* cur = node->unk00;
            if (cur == nullptr) {
                break;
            }
            TESFile_CloseTES(cur, flag);
            if (flag != 0) {
                TESFile_ClearThreadSafeFiles(cur);
            }
            node = node->unk08;
        } while (node != nullptr);
    }
}
}   // namespace f4m_1401186f0

// @f4 0x140118740
// TESDataHandler::ConstructObjectList   tesdatahandler.cpp:6904
namespace f4m_140118750 {
// Record header of a file being read.  src: CommonLibF4
struct FORM {
    unsigned int form;              // 00
    unsigned int length;            // 04
    unsigned int flags;             // 08
    unsigned int iFormID;           // 0C
    unsigned int versionControl;    // 10
    unsigned short formVersion;     // 14
    unsigned short vcVersion;       // 16
};

struct TESFile {
    char pad_0000[0x29C];
    FORM m_currentform;             // 29C  src: CommonLibF4
    char pad_02B4[0x0C];
    unsigned int m_fileoffset;      // 2C0  src: CommonLibF4
};

struct TESWorldSpace;

struct TESObjectCELL {
    char pad_00[0x40];
    unsigned short sCellFlags;      // 40  src: PDB 1.10.155
};

struct TESForm;

struct TESDataHandler {
    char pad_0000[0x1012];
    unsigned __int8 ucGameSettingsLoadState;  // 1012  src: PDB 1.10.155

    unsigned __int8 ConstructObjectList(TESFile* pFile, bool abNoExistingForms);  // src: PDB 1.10.155
};

struct BSReadWriteLock {
    unsigned int uiWriterThread;
};

// The base-form-component vtable, modelled up to the slot that returns the editor ID.
class TESFormVtbl60 {
public:
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void slot10() {}
    virtual void slot11() {}
    virtual void slot12() {}
    virtual void slot13() {}
    virtual void slot14() {}
    virtual void slot15() {}
    virtual void slot16() {}
    virtual void slot17() {}
    virtual void slot18() {}
    virtual void slot19() {}
    virtual void slot20() {}
    virtual void slot21() {}
    virtual void slot22() {}
    virtual void slot23() {}
    virtual void slot24() {}
    virtual void slot25() {}
    virtual void slot26() {}
    virtual void slot27() {}
    virtual void slot28() {}
    virtual void slot29() {}
    virtual void slot30() {}
    virtual void slot31() {}
    virtual void slot32() {}
    virtual void slot33() {}
    virtual void slot34() {}
    virtual void slot35() {}
    virtual void slot36() {}
    virtual void slot37() {}
    virtual void slot38() {}
    virtual void slot39() {}
    virtual void slot40() {}
    virtual void slot41() {}
    virtual void slot42() {}
    virtual void slot43() {}
    virtual void slot44() {}
    virtual void slot45() {}
    virtual void slot46() {}
    virtual void slot47() {}
    virtual void slot48() {}
    virtual void slot49() {}
    virtual void slot50() {}
    virtual void slot51() {}
    virtual void slot52() {}
    virtual void slot53() {}
    virtual void slot54() {}
    virtual void slot55() {}
    virtual void slot56() {}
    virtual void slot57() {}
    virtual const char* GetFormEditorID() { return ""; }  // 1D0, slot 3A  src: CommonLibF4
};

struct TESForm : TESFormVtbl60 {
    char pad_08[0x12];
    unsigned __int8 cFormType;      // 1A  src: PDB 1.10.155
};

// Globals.  src: PDB 1.10.155
extern TESObjectCELL* pLastLoadedCell_f;             // pLastLoadedCell
extern TESWorldSpace* pLastLoadedWorld_f;             // pLastLoadedWorld
extern unsigned int DAT_1436d6f60;               // formEnumString[80].iFormString
extern unsigned int iFormsLoaded_f;               // iFormsLoaded
extern void* TESForm_pAllFormsByEditorID;                      // TESForm::pAllFormsByEditorID
extern BSReadWriteLock TESForm_AllFormsEditorIDMapLock;            // TESForm::AllFormsEditorIDMapLock

// Callees.  src: PDB 1.10.155
extern bool TESFile_OpenTES(TESFile* pFile, int aeAccessMode, bool abLock);
extern void LoadInStartsEnabledQuestsForFile(TESFile* pFile);
extern bool TESFile_QDelocalized(TESFile* pFile);
extern void BGSLocalizedStrings_Precache(TESFile* pFile);
extern int TESFile_GetTESForm(TESFile* pFile);
extern bool TESDataHandler_FormGroupLoadsInGame(TESDataHandler* pHandler, TESFile* pFile, FORM* pCurrentForm);
extern bool TESFile_NextGroup(TESFile* pFile);
extern void TESFile_AddAuxBuffer(TESFile* pFile, unsigned int auiOffset, unsigned int auiLength);
extern void TESWorldSpace_AdjustCellOffsets(TESWorldSpace* pWorld, TESFile* pFile, unsigned int auiOffset);
extern void TESObjectCELL_SetTempDataOffset(TESObjectCELL* pCell, TESFile* pFile, unsigned int auiOffset);
extern bool TESDataHandler_ConstructObject(TESDataHandler* pHandler, TESFile* pFile, bool abNoExistingForms, TESObjectCELL* apOldForm, bool abIgnoreMissingLastLoadedCell);
extern TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);
extern void TESForm_AllFormsByEditorID_SetAt(void* pMap, const char* apEditorID, TESForm* pForm);
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock* pLock);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock* pLock);
extern bool TESFile_NextForm(TESFile* pFile, bool abSkipIgnored);
extern void TESFile_CloseTES(TESFile* pFile, bool abForceClose);

// TESDataHandler::ConstructObjectList  src: PDB 1.10.155
unsigned __int8 TESDataHandler::ConstructObjectList(TESFile* pFile, bool abNoExistingForms)
{
    unsigned __int8 ucOk;        // 1 when every record was handled  src: PDB 1.10.155
    bool abAdvanceForm;          // skip this record's payload and step on  src: PDB 1.10.155
    bool abReadForm;             // false ends the loop  src: PDB 1.10.155
    unsigned int iFormID;        // current record's form ID  src: PDB 1.10.155
    TESForm* pForm;              // created form, looked up by ID  src: PDB 1.10.155
    TESForm* pCreated;           // same pointer, kept for the map insert  src: reasoned
    int cFormType;               // the created form's type  src: PDB 1.10.155
    const char* pEditorID;       // the created form's editor ID  src: PDB 1.10.155
    const char* pKey;            // editor ID used as the map key  src: reasoned

    TESFile_OpenTES(pFile, 0, false);
    LoadInStartsEnabledQuestsForFile(pFile);
    ucOk = 1;
    pLastLoadedCell_f = nullptr;
    pLastLoadedWorld_f = nullptr;
    if ( TESFile_QDelocalized(pFile) )
        BGSLocalizedStrings_Precache(pFile);
    this->ucGameSettingsLoadState = 0;
    do
    {
        abAdvanceForm = 1;
        abReadForm = true;
        if ( TESFile_GetTESForm(pFile) == 2 )
        {
            FORM* pCurrentForm = &pFile->m_currentform;
            if ( pCurrentForm->iFormID == 0 && pCurrentForm->flags == DAT_1436d6f60 )
            {
                pLastLoadedCell_f = nullptr;
                pLastLoadedWorld_f = nullptr;
            }
            if ( !TESDataHandler_FormGroupLoadsInGame(this, pFile, pCurrentForm) )
            {
                abAdvanceForm = 0;
                if ( !TESFile_NextGroup(pFile) )
                    abReadForm = false;
            }
        }
        else if ( TESFile_GetTESForm(pFile) == 0x59 )
        {
            iFormID = pFile->m_currentform.iFormID;
            if ( iFormID == -1 )
            {
                abAdvanceForm = 0;
                abReadForm = false;
            }
            else if ( iFormID == -2 )
            {
                TESFile_AddAuxBuffer(pFile, pFile->m_fileoffset + 24, pFile->m_currentform.length);
                abAdvanceForm = 0;
                abReadForm = false;
            }
            else if ( pLastLoadedWorld_f != nullptr )
            {
                TESWorldSpace_AdjustCellOffsets(pLastLoadedWorld_f, pFile, iFormID - pFile->m_fileoffset + 24);
            }
            else if ( pLastLoadedCell_f != nullptr && (pLastLoadedCell_f->sCellFlags & 1) != 0 )
            {
                TESObjectCELL_SetTempDataOffset(pLastLoadedCell_f, pFile, iFormID);
            }
        }
        else if ( !TESDataHandler_ConstructObject(this, pFile, abNoExistingForms, nullptr, false) )
        {
            ucOk = 0;
        }
        else
        {
            pForm = TESForm_GetFormByNumericID(pFile->m_currentform.iFormID);
            pCreated = pForm;
            if ( pForm != nullptr )
            {
                cFormType = pForm->cFormType;
                if ( cFormType != 45 && (unsigned int)(cFormType - 64) > 9 )
                {
                    pEditorID = pForm->GetFormEditorID();
                    pKey = pEditorID;
                    if ( pEditorID != nullptr && *pEditorID != 0 )
                    {
                        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
                        TESForm_AllFormsByEditorID_SetAt(TESForm_pAllFormsByEditorID, pKey, pCreated);
                        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
                    }
                }
            }
        }
        ++iFormsLoaded_f;
        if ( abAdvanceForm != 0 )
            abReadForm = TESFile_NextForm(pFile, true);
    }
    while ( abReadForm );
    TESFile_CloseTES(pFile, false);
    return ucOk;
}
}   // namespace f4m_140118750

// @f4 0x140119d60
// TESDataHandler::FormGroupLoadsInGame   tesdatahandler.cpp:8293
namespace f4m_140119d70 {
struct FORM_140119d70 {
    uint8_t unk00[8];
    uint32_t formID;
    uint32_t groupType;
};

struct TESForm_140119d70 {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0xbd];
    uint64_t unkD8;
    uint8_t unkE0[0x14];
    uint16_t flags;
};

extern "C" TESForm_140119d70* TESForm_GetFormByNumericID(uint32_t formID);
extern "C" bool TESFile_GetMaster(void* target);

class TESDataHandler {
public:
    bool FormGroupLoadsInGame(void* apFile, FORM_140119d70* apFormGroup);
};

// src: PC_PDB_2019 0x140119d70
bool TESDataHandler::FormGroupLoadsInGame(void* apFile, FORM_140119d70* apFormGroup)
{
    bool result = true;
    if (apFormGroup != 0) {
        uint32_t groupType = apFormGroup->groupType;
        if (groupType >= 4) {
            if (groupType <= 5 || groupType == 9) {
                if (apFile != 0 && !TESFile_GetMaster(apFile))
                    result = true;
                else
                    result = false;
            } else if (groupType == 10) {
                TESForm_140119d70* form = TESForm_GetFormByNumericID(apFormGroup->formID);
                if (form != 0 && form->formType == 0x50) {
                    uint16_t flags = form->flags;
                    uint8_t bit = static_cast<uint8_t>(flags >> 4);
                    if (result && (bit & 1) && form->unkD8 == 0)
                        form->flags = static_cast<uint16_t>(flags | 0x8000);
                    else
                        result = false;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140119d70

// @f4 0x140119e70
// TESDataHandler::SetMasterFileLargeBuffer   tesdatahandler.cpp:6863
namespace f4m_140119e80 {
class TESFile {
public:
    bool GetMaster() const;
    bool GetChecked() const;
    void ChangeBufferSize(int aiSize);
};

// Thread's memory-context id.
extern __declspec(thread) uint32_t etMemContextS;

struct SavedContext {
    uint32_t value;
};

class TESDataHandler {
public:
    uint8_t unk000[0xfb0];
    BSSimpleList<TESFile*> listFiles;

    void SetMasterFileLargeBuffer(int aiLargeBuffer);
};

// Applies the large read buffer size to every checked master file.
// src: PC_PDB_2019 0x140119e80
void TESDataHandler::SetMasterFileLargeBuffer(int aiLargeBuffer)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x61;
    for (BSSimpleList<TESFile*>* node = &listFiles; node && node->m_item; node = node->m_pkNext) {
        TESFile* file = node->m_item;
        if (file->GetMaster() && file->GetChecked())
            file->ChangeBufferSize(aiLargeBuffer);
    }
    etMemContextS = saved.value;
}
}   // namespace f4m_140119e80

// @f4 0x140119f40
// TESDataHandler::SortAllList   tesdatahandler.cpp:11372
namespace f4m_140119f50 {
struct NamedEntry;
struct NamedEntryArray
{
    NamedEntry** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    void Sort(uint32_t first, uint32_t last);
};

typedef int (*EntryCompare)(const NamedEntry* left, const NamedEntry* right);
int SortRaceArray_f(const NamedEntry* left, const NamedEntry* right);
uint32_t ArrayPartitionRecursive_f(NamedEntryArray* array, EntryCompare compare, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(NamedEntryArray* array, EntryCompare compare, uint32_t first, uint32_t last);

__forceinline void NamedEntryArray::Sort(uint32_t first, uint32_t last)
{
    if (first < last)
    {
        uint32_t pivot = ArrayPartitionRecursive_f(this, SortRaceArray_f, first, last);
        if (pivot > first)
            ArrayQuickSortRecursive_f(this, SortRaceArray_f, first, pivot - 1);
        if (pivot < count - 1)
            ArrayQuickSortRecursive_f(this, SortRaceArray_f, pivot + 1, last);
    }
}

struct NamedEntryCatalog
{
    NamedEntryArray& Entries()
    {
        return *reinterpret_cast<NamedEntryArray*>(reinterpret_cast<uint8_t*>(this) + 0x200);
    }

    void TESDataHandler_SortAllList();
};

void NamedEntryCatalog::TESDataHandler_SortAllList()
{
    NamedEntryArray& array = Entries();
    if (array.count > 1)
        array.Sort(0, array.count - 1);
}
}   // namespace f4m_140119f50

// @f4 0x14011ab10
// TESDataHandler::RegisterSingleArchive   tesdatahandler.cpp:11464
namespace f4m_14011ab20 {
struct FixedString;
struct ResourceLocation;
extern const void* const DAT_142c56440[];

struct ArchiveRegistrationListener
{
    const void* const* dispatch;
};

void BSResource_RegisterArchive2RegisteredEvent(ArchiveRegistrationListener* listener);
void BSResource_UnregisterArchive2RegisteredEvent(ArchiveRegistrationListener* listener);
const char* BSFixedString_QString(const FixedString& archiveName);
void BSResource_RegisterArchive(const char* name, ResourceLocation* location, bool optional);

struct TESDataHandler
{
    void TESDataHandler_RegisterSingleArchive(const FixedString& archiveName);
};

void TESDataHandler::TESDataHandler_RegisterSingleArchive(const FixedString& archiveName)
{
    ArchiveRegistrationListener listener = { DAT_142c56440 };
    BSResource_RegisterArchive2RegisteredEvent(&listener);
    BSResource_RegisterArchive(BSFixedString_QString(archiveName), 0, false);
    BSResource_UnregisterArchive2RegisteredEvent(&listener);
}
}   // namespace f4m_14011ab20

// @f4 0x14011ab60
// TESDataHandler::GetModFileSize   tesdatahandler.cpp:11473
namespace f4m_14011ab70 {
extern const char DAT_142c4bb83[];
class FixedStringBuffer260 {
public:
    char storage[260];
    char *text;
    unsigned length;
    FixedStringBuffer260() : text(0), length(0) {}
    const char *c_str() const { return text ? text : DAT_142c4bb83; }
};
extern int FormatFixedString260(FixedStringBuffer260 *, const char *, ...);
extern void FilePathUtilities_SplitExt(const char *, FixedStringBuffer260 *, FixedStringBuffer260 *);
struct ApplicationPaths {
    char settings[0x44c];
    char root[260];
    const char *rootPath() const { return root; }
};
extern ApplicationPaths *BSGameDataSystemUtility_QInstance();
extern const char *TESDataHandler_pMainArchiveSuffixC, *TESDataHandler_pTexturesArchivesSuffixC;
struct ResourceFile {
    unsigned status;
    void *file;
    void getSize(unsigned __int64 &size);
};
extern void BSSystemFile_ctor(ResourceFile *, const char *, unsigned, unsigned, bool, void *, bool);
extern unsigned BSSystemFile_DoGetSize(ResourceFile *, unsigned __int64 *);
extern void BSSystemFile_dtor(ResourceFile *);

inline void ResourceFile::getSize(unsigned __int64 &size) {
    if (!(status & 0x3fffffff)) {
        unsigned error = BSSystemFile_DoGetSize(this, &size);
        status = (status & 0x80000000) | error;
    } else {
        size = 0;
    }
}

struct PluginFile {
    char header[0x2bc];
    unsigned size;
};
struct PluginList;
extern PluginFile *TESDataHandler_GetListFile(PluginList *, const char *);
unsigned __int64 TESDataHandler_GetModFileSize(PluginList *plugins, const char *name) {
    FixedStringBuffer260 base, extension;
    FilePathUtilities_SplitExt(name, &base, &extension);
    FixedStringBuffer260 path;
    unsigned __int64 size = 0;
    FormatFixedString260(&path, "%sdata/%s%s", BSGameDataSystemUtility_QInstance()->rootPath(), base.c_str(), TESDataHandler_pMainArchiveSuffixC);
    {
        ResourceFile file;
        BSSystemFile_ctor(&file, path.c_str(), 0, 0, false, 0, false);
        file.getSize(size);
        BSSystemFile_dtor(&file);
    }
    unsigned __int64 total = size;
    size = 0;
    FormatFixedString260(&path, "%sdata/%s%s", BSGameDataSystemUtility_QInstance()->rootPath(), base.c_str(), TESDataHandler_pTexturesArchivesSuffixC);
    {
        ResourceFile file;
        BSSystemFile_ctor(&file, path.c_str(), 0, 0, false, 0, false);
        file.getSize(size);
        BSSystemFile_dtor(&file);
    }
    total += size;
    size = 0;
    FormatFixedString260(&path, "%sdata/%s.ini", BSGameDataSystemUtility_QInstance()->rootPath(), base.c_str());
    {
        ResourceFile file;
        BSSystemFile_ctor(&file, path.c_str(), 0, 0, false, 0, false);
        file.getSize(size);
        BSSystemFile_dtor(&file);
    }
    total += size;
    PluginFile *plugin = TESDataHandler_GetListFile(plugins, name);
    return plugin ? total + plugin->size : total;
}
}   // namespace f4m_14011ab70

// @f4 0x14011ae20
// TESDataHandler::GetCompiledFileForFormID   tesdatahandler.cpp:6814
namespace f4m_14011ae30 {
struct TESFile;

struct FileArray_14011ae30
{
    TESFile** data;         // 0x00
    uint64_t capacity;      // 0x08
    uint32_t count;         // 0x10
    uint32_t pad14;
};

struct TESFileCollection_14011ae30
{
    FileArray_14011ae30 files;          // 0xfc0
    FileArray_14011ae30 smallFiles;     // 0xfd8

    TESFile* GetFile(uint32_t formID) const
    {
        uint32_t index = formID >> 24;
        if (index == 0xfe)
        {
            uint32_t small = (formID >> 12) & 0xfff;
            if (small < smallFiles.count)
                return smallFiles.data[small];
        }
        else if (index < files.count)
            return files.data[index];
        return 0;
    }
};

// src: PC_PDB_2019 0x14011ae30
class TESDataHandler
{
public:
    TESFile* GetCompiledFileForFormID(uint32_t auiFormID);

    char pad[0xfc0];
    TESFileCollection_14011ae30 CompiledFileCollection;
};

TESFile* TESDataHandler::GetCompiledFileForFormID(uint32_t auiFormID)
{
    return CompiledFileCollection.GetFile(auiFormID);
}
}   // namespace f4m_14011ae30

// @f4 0x14011ae70
// TESDataHandler::GetCompiledFile   tesdatahandler.cpp:6822
namespace f4m_14011ae80 {
// TESDataHandler_GetCompiledFile: entry a_index of the pointer array at +0xFC0, or null when a_index is not below the count at +0xFD0.
// src: reasoned (name unknown)
struct Object_14011ae80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint64_t unkCE8;  // CE8
    uint64_t unkCF0;  // CF0
    uint64_t unkCF8;  // CF8
    uint64_t unkD00;  // D00
    uint64_t unkD08;  // D08
    uint64_t unkD10;  // D10
    uint64_t unkD18;  // D18
    uint64_t unkD20;  // D20
    uint64_t unkD28;  // D28
    uint64_t unkD30;  // D30
    uint64_t unkD38;  // D38
    uint64_t unkD40;  // D40
    uint64_t unkD48;  // D48
    uint64_t unkD50;  // D50
    uint64_t unkD58;  // D58
    uint64_t unkD60;  // D60
    uint64_t unkD68;  // D68
    uint64_t unkD70;  // D70
    uint64_t unkD78;  // D78
    uint64_t unkD80;  // D80
    uint64_t unkD88;  // D88
    uint64_t unkD90;  // D90
    uint64_t unkD98;  // D98
    uint64_t unkDA0;  // DA0
    uint64_t unkDA8;  // DA8
    uint64_t unkDB0;  // DB0
    uint64_t unkDB8;  // DB8
    uint64_t unkDC0;  // DC0
    uint64_t unkDC8;  // DC8
    uint64_t unkDD0;  // DD0
    uint64_t unkDD8;  // DD8
    uint64_t unkDE0;  // DE0
    uint64_t unkDE8;  // DE8
    uint64_t unkDF0;  // DF0
    uint64_t unkDF8;  // DF8
    uint64_t unkE00;  // E00
    uint64_t unkE08;  // E08
    uint64_t unkE10;  // E10
    uint64_t unkE18;  // E18
    uint64_t unkE20;  // E20
    uint64_t unkE28;  // E28
    uint64_t unkE30;  // E30
    uint64_t unkE38;  // E38
    uint64_t unkE40;  // E40
    uint64_t unkE48;  // E48
    uint64_t unkE50;  // E50
    uint64_t unkE58;  // E58
    uint64_t unkE60;  // E60
    uint64_t unkE68;  // E68
    uint64_t unkE70;  // E70
    uint64_t unkE78;  // E78
    uint64_t unkE80;  // E80
    uint64_t unkE88;  // E88
    uint64_t unkE90;  // E90
    uint64_t unkE98;  // E98
    uint64_t unkEA0;  // EA0
    uint64_t unkEA8;  // EA8
    uint64_t unkEB0;  // EB0
    uint64_t unkEB8;  // EB8
    uint64_t unkEC0;  // EC0
    uint64_t unkEC8;  // EC8
    uint64_t unkED0;  // ED0
    uint64_t unkED8;  // ED8
    uint64_t unkEE0;  // EE0
    uint64_t unkEE8;  // EE8
    uint64_t unkEF0;  // EF0
    uint64_t unkEF8;  // EF8
    uint64_t unkF00;  // F00
    uint64_t unkF08;  // F08
    uint64_t unkF10;  // F10
    uint64_t unkF18;  // F18
    uint64_t unkF20;  // F20
    uint64_t unkF28;  // F28
    uint64_t unkF30;  // F30
    uint64_t unkF38;  // F38
    uint64_t unkF40;  // F40
    uint64_t unkF48;  // F48
    uint64_t unkF50;  // F50
    uint64_t unkF58;  // F58
    uint64_t unkF60;  // F60
    uint64_t unkF68;  // F68
    uint64_t unkF70;  // F70
    uint64_t unkF78;  // F78
    uint64_t unkF80;  // F80
    uint64_t unkF88;  // F88
    uint64_t unkF90;  // F90
    uint64_t unkF98;  // F98
    uint64_t unkFA0;  // FA0
    uint64_t unkFA8;  // FA8
    uint64_t unkFB0;  // FB0
    uint64_t unkFB8;  // FB8
    void**   data;  // FC0
    uint32_t capacity;  // FC8
    uint32_t unkFCC;  // FCC
    uint32_t count;  // FD0

    void* TESDataHandler_GetCompiledFile(uint32_t a_index);
};

void* Object_14011ae80::TESDataHandler_GetCompiledFile(uint32_t a_index)
{
    return a_index < count ? data[a_index] : 0;
}
}   // namespace f4m_14011ae80

// @f4 0x14011ae90
// TESDataHandler::GetHighestMasterFile   tesdatahandler.cpp:6829
namespace f4m_14011aea0 {
class TESFile;

uint32_t MaskDwordAt334By1(const uint32_t* file) throw();

struct FileArray_14011aea0
{
    TESFile** data;             // 0x00
    uint32_t capacity;          // 0x08
    uint32_t size;              // 0x0c
};

// src: PC_PDB_2019 0x14011aea0
class TESDataHandler
{
public:
    TESFile* GetHighestMasterFile() const;

    char pad000[0xfc0];
    TESFile** fileData;         // 0xfc0
    uint32_t fileCapacity;      // 0xfc8
    char padfcc[4];
    uint32_t fileCount;         // 0xfd0
};

TESFile* TESDataHandler::GetHighestMasterFile() const
{
    TESFile* result = 0;
    uint32_t index = fileCount;
    for (int64_t i = index; i >= 0; --index, --i)
    {
        if (result)
            break;
        if (index < fileCount)
        {
            TESFile* file = fileData[i];
            if (file && (uint8_t)MaskDwordAt334By1((const uint32_t*)file))
                result = file;
        }
    }
    return result;
}
}   // namespace f4m_14011aea0

// @f4 0x14011b050
// TESDataHandler::IsFormIDCreated   tesdatahandler.cpp:8472
namespace f4m_14011b060 {
// True when the second argument is 0xFF000000 or above; the first argument is not read.
bool TESDataHandler_IsFormIDCreated(void* a_unused, unsigned int a_value)
{
	return a_value >= 0xFF000000u;
}
}   // namespace f4m_14011b060

// @f4 0x14011b060
// TESDataHandler::InitAllForms   tesdatahandler.cpp:4418
namespace f4m_14011b070 {
// TESDataHandler_InitAllForms: runs after all files are loaded: finishes every form, runs the init jobs per form type,
// sorts one form list and clears the load-time state.

struct Form {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t formType;
};

struct FormArray : BSTArrayHeapAllocator, BSTArrayBase {
    Form** begin() { return size == 0 ? 0 : (Form**)data; }
    Form** end() { return size == 0 ? 0 : (Form**)data + size; }
};

struct FormRange {
    FormRange(FormArray& forms) : first(forms.begin()), last(forms.end()) {}
    Form** first;
    Form** last;
};

struct DataHandler {
    uint8_t unk00[0x68];
    FormArray formArrays[0x9f];
};

struct Player {
    virtual void Unk000();
    uint8_t unk08[0xc8];
    void* unkD0;
    void* unkD8;
    void* unkE0;
};

struct Holder {
    uint8_t unk00[0x30];
    void* unk30;
};

struct Tag {
    uint8_t value;
};

typedef void JobFunction(void*);
typedef int FormCompare(Form**, Form**);

void Main_OnInitAllFormsStart();
void BGSAnimationSubGraphDataSingleton_InitializeSubGraphData(void* a);
void TESForm_InitItem(Form* form);
Form* BSTSingletonImplicit_QInstance();
void* Calendar_ctor(void* a);
Holder* TESObjectLAND_GetDefaultTexture();
void IOManager_LoadQueuedPriority(void* a, int b);
void TESQuest_InitSearchTables(Form* form);
void InitJL_Init(DataHandler* handler);
void BSJobs_JobList_AddJob(void* jobs, JobFunction* function, int64_t arg, const char* name);
void BSJobs_JobList_InsertSyncPoint(void* jobs, int mode);
void BSJobs_JobList_Submit(void* jobs, int a, int b);
void BSJobs_JobList_Wait(void* jobs);
void BSJobs_JobList_dtor(void* jobs);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* TES_GetNavMeshInfoMap(void* a);
void TESIdleManager_InitLoadedIdles(void* a);
void BGSCameraPathManager_InitLoadedPaths(void* a);
void ProcessRegisteredObjects();
void TESFaction_CheckFactionReactions();
void BGSEquipSlot_InitEquipSlots();
Form* BSTSingletonImplicit_QInstance_2();
Form* BSTSingletonImplicit_QInstance_3();
uint32_t ArrayPartitionRecursive_f(FormArray* forms, FormCompare* compare, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(FormArray* forms, FormCompare* compare, uint32_t low, uint32_t high);
void* TESForm_GetFormByNumericID(int type);
void AnimationSystemUtils_ClearPreloadedAnimationData();
void AnimationSystemUtils_PreloadAnimationData();
void* BSTGlobalEvent_EventSource_ctor(void* a, void* b);
void* BSTGlobalEvent_EventSource_ctor_2(void* a, void* b);
void BSTEventSource_Notify(void* a, Tag* b);
void BSTEventSource_Notify_2(void* a, Tag* b);
void BSResource_REntryCache_Clear(void* a);
void BSResource_EntryBucketQueue_Process(void* a, void** b);
void TESRace_InitializeRootBehaviorGraphNames(Form* form);

void InitJL_DoInits(void*);
void InitJL_DoInitStoryNodes(void*);
void InitJL_DoGetNVInfoMap(void*);
void InitJL_DoCopyPhasesAndActions(void*);
void InitJL_DoExtInit(void*);
void InitJL_DoIntInit(void*);
int SortRaceArray_f(Form**, Form**);
extern "C" void InitJL_DoInitAV(void*);
extern "C" void InitJL_DoTemplateActorBaseCopy(void*);

extern void* DAT_1458ced70;
extern void* DAT_1458d0ac0;
extern uint8_t DAT_1458d3310;
extern void* pIOManager;
extern void* DAT_1458d31b0;
extern void* tes_f;
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_1458d0aa0;
extern void* pCameraPathManager;
extern void* pLastLoadedCell_f;
extern void* DAT_1458cec80;
extern void* DAT_1458cec78;
extern uint8_t* DAT_1458cec18;
extern uint8_t DAT_1458ced00;
extern uint8_t DAT_1458cec90;
extern uint8_t* DAT_1438ccfd0;
extern __declspec(thread) uint8_t TESDataHandler_bHotLoading;

static inline void HeapFree(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(block, false);
}

void TESDataHandler_InitAllForms(DataHandler* handler)
{
    Main_OnInitAllFormsStart();
    BGSAnimationSubGraphDataSingleton_InitializeSubGraphData(DAT_1458ced70);

    {
        FormRange range(handler->formArrays[0x6f]);
        for (Form** it = range.first; it != range.last; ++it) {
            if (*it)
                TESForm_InitItem(*it);
        }
    }
    TESForm_InitItem(BSTSingletonImplicit_QInstance());
    {
        FormRange range(handler->formArrays[0x5e]);
        for (Form** it = range.first; it != range.last; ++it) {
            if (*it)
                TESForm_InitItem(*it);
        }
    }
    {
        FormRange range(handler->formArrays[0x80]);
        for (Form** it = range.first; it != range.last; ++it) {
            if (*it)
                TESForm_InitItem(*it);
        }
    }
    {
        FormRange range(handler->formArrays[0x90]);
        for (Form** it = range.first; it != range.last; ++it) {
            if (*it)
                TESForm_InitItem(*it);
        }
    }

    if (!DAT_1458d0ac0)
        DAT_1458d0ac0 = Calendar_ctor(&DAT_1458d3310);
    if (TESObjectLAND_GetDefaultTexture()) {
        void* value = ((Player*)BSTSingletonImplicit_QInstance())->unkD0;
        TESObjectLAND_GetDefaultTexture()->unk30 = value;
    }
    IOManager_LoadQueuedPriority(pIOManager, 5);

    {
        FormRange range(handler->formArrays[0x50]);
        for (Form** it = range.first; it != range.last; ++it) {
            if (*it)
                TESQuest_InitSearchTables(*it);
        }
    }
    InitJL_Init(handler);

    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoInits, 0x38, "InitsJob");
    BSJobs_JobList_InsertSyncPoint(DAT_1458d31b0, 1);
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoInits, 9, "InitsJob");
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoInits, 0x11, "InitsJob");
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoInits, 0x4e, "InitsJob");
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoInitStoryNodes, 0, "InitStoryNodes");
    BSJobs_JobList_InsertSyncPoint(DAT_1458d31b0, 2);
    BSJobs_JobList_InsertSyncPoint(DAT_1458d31b0, 1);
    for (uint32_t type = 1; type < 0x9f; ++type) {
        switch (type) {
        case 0x09:
        case 0x11:
        case 0x16:
        case 0x17:
        case 0x1d:
        case 0x2d:
        case 0x38:
        case 0x4a:
        case 0x4e:
        case 0x50:
        case 0x5a:
        case 0x5e:
        case 0x68:
        case 0x69:
        case 0x6f:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x7e:
        case 0x80:
        case 0x90:
            break;
        default:
            BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoInits, (int)type, "InitsJob");
            break;
        }
    }
    BSJobs_JobList_InsertSyncPoint(DAT_1458d31b0, 2);
    BSJobs_JobList_InsertSyncPoint(DAT_1458d31b0, 1);
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoInits, 0x17, "InitsJob");
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoInits, 0x1d, "InitsJob");
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoInits, 0x69, "InitsJob");
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoInits, 0x7e, "InitsJob");
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoInits, 0x5a, "InitsJob");
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoInits, 0x2d, "InitsJob");
    BSJobs_JobList_InsertSyncPoint(DAT_1458d31b0, 2);
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoInits, 0x68, "InitsJob");
    BSJobs_JobList_InsertSyncPoint(DAT_1458d31b0, 1);
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoInitAV, 0, "InitAV");
    if (TES_GetNavMeshInfoMap(tes_f))
        BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoGetNVInfoMap, 0, "GetNVInfoMap");
    BSJobs_JobList_InsertSyncPoint(DAT_1458d31b0, 2);
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoTemplateActorBaseCopy, 0, "TemplateActorBC");
    BSJobs_JobList_InsertSyncPoint(DAT_1458d31b0, 1);
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoInits, 0x50, "InitsJob");
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoCopyPhasesAndActions, 0, "CopyPhasesAndActions");
    BSJobs_JobList_InsertSyncPoint(DAT_1458d31b0, 2);
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoExtInit, 0, "ExtInit");
    BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoIntInit, 0, "IntInit");
    BSJobs_JobList_Submit(DAT_1458d31b0, 0, 0);
    BSJobs_JobList_Wait(DAT_1458d31b0);

    void* jobs = DAT_1458d31b0;
    if (jobs) {
        BSJobs_JobList_dtor(jobs);
        HeapFree(jobs);
        DAT_1458d31b0 = 0;
    }

    TESIdleManager_InitLoadedIdles(DAT_1458d0aa0);
    BGSCameraPathManager_InitLoadedPaths(pCameraPathManager);
    ProcessRegisteredObjects();
    TESFaction_CheckFactionReactions();
    BGSEquipSlot_InitEquipSlots();
    TESForm_InitItem(BSTSingletonImplicit_QInstance_2());
    TESForm_InitItem(BSTSingletonImplicit_QInstance_3());

    FormArray* sorted = &handler->formArrays[0x11];
    if (sorted->size > 1) {
        uint32_t high = sorted->size - 1;
        if (0 < high) {
            uint32_t middle = ArrayPartitionRecursive_f(sorted, SortRaceArray_f, 0, high);
            if (0 < middle)
                ArrayQuickSortRecursive_f(sorted, SortRaceArray_f, 0, middle - 1);
            if (middle < sorted->size - 1)
                ArrayQuickSortRecursive_f(sorted, SortRaceArray_f, middle + 1, high);
        }
    }

    pLastLoadedCell_f = 0;
    Player* object = (Player*)TESForm_GetFormByNumericID(0x14);
    (*(void (**)(Player*, void*))(*(uint8_t**)object + 0x550))(object, object->unkE0);

    if (!TESDataHandler_bHotLoading) {
        AnimationSystemUtils_ClearPreloadedAnimationData();
        {
            Tag unused = Tag();
            void* table = DAT_1458cec80;
            if (!table) {
                table = BSTGlobalEvent_EventSource_ctor(&DAT_1458ced00, DAT_1458cec18 + 0x10);
                DAT_1458cec80 = table;
            }
            BSTEventSource_Notify((uint8_t*)table + 0x10, &unused);
        }
        BSResource_REntryCache_Clear(DAT_1438ccfd0 + 0x180);
        {
            void* source = DAT_1438ccfd0 + 0x100;
            void* target = (uint8_t*)source + 0x22600;
            for (size_t count = 0x20; count; --count)
                BSResource_EntryBucketQueue_Process(target, &source);
        }
        if (!TESDataHandler_bHotLoading) {
            Tag unused = Tag();
            void* table = DAT_1458cec78;
            if (!table) {
                table = BSTGlobalEvent_EventSource_ctor_2(&DAT_1458cec90, DAT_1458cec18 + 0x10);
                DAT_1458cec78 = table;
            }
            BSTEventSource_Notify_2((uint8_t*)table + 0x10, &unused);
        }
    }

    {
        FormRange range(*sorted);
        for (Form** it = range.first; it != range.last; ++it) {
            Form* form = *it;
            if (form && form->formType == 0x11)
                TESRace_InitializeRootBehaviorGraphNames(form);
        }
    }
    AnimationSystemUtils_PreloadAnimationData();
}
}   // namespace f4m_14011b070

// @f4 0x14011cf20
// TESDataHandler::TemplateActorBaseCopy   tesdatahandler.cpp:4276
namespace f4m_14011cf30 {
struct ObjectModification {
  struct Methods {
    void *formMethods[7];
    unsigned (*hasName)(ObjectModification *);
    const char *(*name)(ObjectModification *);
  } *methods;
  char formData[8];
  char *data;
  unsigned descriptorOffset;
  struct Descriptor {
    unsigned bytes : 24;
    unsigned kind : 8;
  };
  struct Property {
    unsigned fields[4];
  };
  void properties(char *base, const Property *&first, unsigned &count) const {
    if (base) {
      const Descriptor *descriptor =
          reinterpret_cast<const Descriptor *>(base + descriptorOffset);
      if (descriptor) {
        unsigned offset = 0;
        for (unsigned i = 0; i < 2; ++i) {
          unsigned char kind = static_cast<unsigned char>(descriptor->kind);
          if (!kind) {
            first = reinterpret_cast<const Property *>(base + offset);
            count = descriptor->bytes / sizeof(Property);
            return;
          }
          if (kind == 255)
            break;
          offset += descriptor++->bytes;
        }
      }
    }
    first = 0;
    count = 0;
  }
};
struct ObjectTemplate {
  char header[8];
  ObjectModification **items;
  unsigned long long allocator;
  unsigned count;
};
struct ItemModel {
  struct Methods {
    void *slots[7];
    void (*reset)(ItemModel *, bool);
  } *methods;
};
struct Form {
  char formState[0x68];
  ItemModel model;
  char objectState[0x138 - 0x70];
  char modelData;
  ObjectTemplate *TESForm_GetFormComponent(unsigned tag);
  void TESNPC_FreeTintingData(bool);
};
extern void BGSDestructibleObjectForm_InitHealthFromOwner(void *modelData, Form *);
extern void BSsprintf(char *, unsigned, const char *, ...);
struct FormManager;
struct Visitor {
  Form **form;
  FormManager *manager;
  int lambda_f8d35099_op_call(const ObjectModification::Property &);
};
struct FormManager {
  struct Iterator {
    Form **p;
    Iterator(Form **f) : p(f) {}
    Iterator &operator++() {
      ++p;
      return *this;
    }
    Form *operator*() const { return *p; }
    bool operator!=(const Iterator &it) const { return p != it.p; }
  };
  bool empty() const { return count == 0; }
  Iterator begin() const { return empty() ? 0 : forms; }
  Iterator end() const { return empty() ? 0 : forms + count; }
  char registry[0x4a0];
  Form **forms;
  unsigned long long allocator;
  unsigned count;
};
void TESDataHandler_TemplateActorBaseCopy(FormManager *manager) {
  for (Form *form : *manager) {
    form->model.methods->reset(&form->model, false);
    BGSDestructibleObjectForm_InitHealthFromOwner(&form->modelData, form);
    ObjectTemplate *object = form->TESForm_GetFormComponent('TJBO');
    if (object) {
      unsigned n = object->count;
      unsigned i = 0;
      if (n)
        do {
          ObjectModification *mod = object->items[i];
          if (mod) {
            char label[260];
            if (mod->methods->hasName(mod))
              BSsprintf(label, sizeof(label), "'%s' (%u)",
                            mod->methods->name(mod), i);
            else
              BSsprintf(label, sizeof(label), "(%u)", i);
            char *payload = mod->data;
            Visitor visit = {&form, manager};
            unsigned count;
            const ObjectModification::Property *props;
            mod->properties(payload, props, count);
            unsigned j = 0;
            while (j < count && visit.lambda_f8d35099_op_call(props[j++]) == 1) {
            }
          }
        } while (++i < n);
    }
    form->TESNPC_FreeTintingData(true);
  }
}
}   // namespace f4m_14011cf30

// @f4 0x14011d400
// TESDataHandler::RegisterAdditionalArchivesForFile   tesdatahandler.cpp:11557
namespace f4m_14011d410 {
// src: PC_PDB_2019 (class name)
template <unsigned int N>
class BSStaticStringT {
public:
    BSStaticStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

    const char* c_str() const { return pString ? pString : ""; }

    char buffer[(N + 7) & ~7u];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

namespace FilePathUtilities {
    bool SplitExt(const char* path, BSStaticStringT<260>& baseName, BSStaticStringT<260>& extension);
}

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

namespace BSResource {
    class Location;
    class ArchiveFoundStreamCB;

    void RegisterArchive(const char* name, Location* location, ArchiveFoundStreamCB* callback);
    bool Exists(const char* name, Location* location);
}

namespace BSStaticTriShapeDB {
    void RegisterList(const char* list);
}

namespace BGSCombinedCellGeometryDB {
    void RegisterResourceIndexList(const char* list, size_t compileIndex);
}

// src: PC_PDB_2019 (class name)
class BGSGrassManager {
public:
    static void CreateCellGrassDirectory();
};

template <class T>
class BSTArray {
public:
    T* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
    uint32_t pad14;
};

class BSFixedString;

// src: PC_PDB_2019 (class name)
class BSGameDataSystemUtility {
public:
    static BSGameDataSystemUtility& QInstance();
    static bool IsDLCMasterFile(const char* fileName);

    uint8_t unk000[0x6b0];
    BSTArray<BSFixedString*> kArchives;
};

// src: PC_PDB_2019 (class name)
class TESDataHandler {
public:
    // src: RTTI
    class ArchiveRegistrationListener {
    public:
        virtual void ProcessEvent(const void* event, void* source);
    };

    // src: RTTI
    class PSGRegistrationListener {
    public:
        virtual void ProcessEvent(const void* event, void* source);
    };

    static void RegisterBaseArchivesForFile(const char* fileName);
    static void RegisterAdditionalArchivesForFile(const char* apPluginName, unsigned int aCompileIndex);
};

// BSResource::RegisterArchive2RegisteredEvent / UnregisterArchive2RegisteredEvent (bound in the shared symbol map)
void BSResource_RegisterArchive2RegisteredEvent(TESDataHandler::ArchiveRegistrationListener* listener);
void BSResource_UnregisterArchive2RegisteredEvent(TESDataHandler::ArchiveRegistrationListener* listener);
// BSStaticTriShapeDB::RegisterPSGRegisteredEvent / UnregisterPSGRegisteredEvent (bound in the shared symbol map)
void BSStaticTriShapeDB_RegisterPSGRegisteredEvent(TESDataHandler::PSGRegistrationListener* listener);
void BSStaticTriShapeDB_UnregisterPSGRegisteredEvent(TESDataHandler::PSGRegistrationListener* listener);

extern bool DAT_14378e4b0;
extern const char* TESDataHandler_pGeometryPSGSuffixC;
extern const char* TESDataHandler_pGeometryCSGSuffixC;
extern const char* TESDataHandler_pCDXSuffixC;
extern const char* TESDataHandler_pVoiceArchivePreLangSuffixC;
extern const char* TESDataHandler_pVoiceArchivePostLangSuffixC;
extern const char* DAT_1436d4b40;
extern const char* DAT_1436d51d8;

// src: PC_PDB_2019 0x14011d410
void TESDataHandler::RegisterAdditionalArchivesForFile(const char* apPluginName, unsigned int aCompileIndex)
{
    if (!aCompileIndex) {
        return;
    }
    BSStaticStringT<260> pluginBaseName;
    BSStaticStringT<260> pluginExt;
    FilePathUtilities::SplitExt(apPluginName, pluginBaseName, pluginExt);
    if (_stricmp(pluginExt.c_str(), ".ESP") && _stricmp(pluginExt.c_str(), ".ESM") &&
        _stricmp(pluginExt.c_str(), ".ESL")) {
        return;
    }
    ArchiveRegistrationListener archiveRegistrationListener;
    PSGRegistrationListener psgRegistrationListener;
    BSResource_RegisterArchive2RegisteredEvent(&archiveRegistrationListener);
    BSStaticTriShapeDB_RegisterPSGRegisteredEvent(&psgRegistrationListener);
    char ppattern[260] = {};
    if (!DAT_14378e4b0 || !BSGameDataSystemUtility::IsDLCMasterFile(apPluginName) ||
        !BSGameDataSystemUtility::QInstance().kArchives.size) {
        RegisterBaseArchivesForFile(apPluginName);
    }
    FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s", pluginBaseName.c_str(), TESDataHandler_pGeometryPSGSuffixC);
    BSStaticTriShapeDB::RegisterList(ppattern);
    FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s", pluginBaseName.c_str(), TESDataHandler_pGeometryCSGSuffixC);
    BSStaticTriShapeDB::RegisterList(ppattern);
    FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s", pluginBaseName.c_str(), TESDataHandler_pCDXSuffixC);
    BGSCombinedCellGeometryDB::RegisterResourceIndexList(ppattern, aCompileIndex);
    const char* language = DAT_1436d4b40;
    const char* defaultLanguage = DAT_1436d51d8;
    FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s%s%s", pluginBaseName.c_str(), TESDataHandler_pVoiceArchivePreLangSuffixC, language,
                     TESDataHandler_pVoiceArchivePostLangSuffixC);
    bool registerArchive = true;
    if (!BSResource::Exists(ppattern, nullptr)) {
        if (_stricmp(language, defaultLanguage)) {
            FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s%s%s", pluginBaseName.c_str(), TESDataHandler_pVoiceArchivePreLangSuffixC,
                             defaultLanguage, TESDataHandler_pVoiceArchivePostLangSuffixC);
        } else {
            registerArchive = false;
        }
    }
    if (registerArchive) {
        BSResource::RegisterArchive(ppattern, nullptr, nullptr);
    }
    BGSGrassManager::CreateCellGrassDirectory();
    BSResource_UnregisterArchive2RegisteredEvent(&archiveRegistrationListener);
    BSStaticTriShapeDB_UnregisterPSGRegisteredEvent(&psgRegistrationListener);
}
}   // namespace f4m_14011d410

// @f4 0x14011d6f0
// TESDataHandler::ArchiveRegistrationListener::ProcessEvent   tesdatahandler.cpp:694
namespace f4m_14011d700 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

struct RegisteredEvent
{
    uint8_t pad0[0x30];
    const char* name;
};

struct BSFixedString
{
    uint64_t data;
    uint64_t pad;
};

struct NoOpFunctor
{
    uint8_t dummy;
};

void BSFixedString_ctor(BSFixedString* self, const char* str);
void BSFixedString_dtor(BSFixedString* self);
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(void* table, void* entries, uint32_t hash, BSFixedString* key, RegisteredEvent* value, NoOpFunctor* functor);
void BSTScatterTableBase_Rehash(void* table);

extern long DAT_1458d30a4;
extern uint8_t DAT_1436d5358[];
extern void* DAT_1436d5378;

struct ArchiveRegistrationListener
{
    int TESDataHandler_ArchiveRegistrationListener_ProcessEvent(RegisteredEvent* aEvent, void* formal);
};

int ArchiveRegistrationListener::TESDataHandler_ArchiveRegistrationListener_ProcessEvent(RegisteredEvent* aEvent, void* formal)
{
    long releaseValue = 0;
    uint32_t spinCount = (uint32_t)releaseValue;

    while (_InterlockedCompareExchange(&DAT_1458d30a4, 1, 0) != 0)
    {
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    uint32_t hash;
    BSFixedString name;
    NoOpFunctor functor;

    BSFixedString_ctor(&name, aEvent->name);
    BSCRC32_GenerateCRC(&hash, name.data, 0);

    uint32_t selected = hash;

    if (!BSTScatterTableKernel_SetAt(DAT_1436d5358, DAT_1436d5378, selected, &name, aEvent, &functor))
    {
        do
        {
            BSTScatterTableBase_Rehash(DAT_1436d5358);
        } while (!BSTScatterTableKernel_SetAt(DAT_1436d5358, DAT_1436d5378, selected, &name, aEvent, &functor));
    }

    BSFixedString_dtor(&name);
    _mm_mfence();
    _InterlockedExchange(&DAT_1458d30a4, releaseValue);
    return 0;
}
}   // namespace f4m_14011d700

// @f4 0x14011d800
// TESDataHandler::PSGRegistrationListener::ProcessEvent   tesdatahandler.cpp:705
namespace f4m_14011d810 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct FixedString
{
    const char* text;
};

struct NoOpPreviousValueFunctor
{
    char unused;
};

struct Resource;
struct ResourceEntry
{
    void* owner;
    const char* name;
};

extern unsigned char DAT_1436d5358[];
extern unsigned __int64 DAT_1436d5378;
extern volatile long DAT_1458d30a4;

FixedString* BSFixedString_ctor(FixedString* string, const char* text);
void BSFixedString_dtor(FixedString* string);
void BSCRC32_GenerateCRC(uint32_t* hash, const char* text, uint32_t seed);
bool BSTScatterTableKernel_SetAt(void* table, unsigned __int64 buckets, uint32_t hash,
    const FixedString* key, const ResourceEntry* entry, NoOpPreviousValueFunctor* previousValue);
void BSTScatterTableBase_Rehash(void* table);

uint64_t TESDataHandler_PSGRegistrationListener_ProcessEvent(void* visitor, const ResourceEntry* entry, void* source)  // src: PDB 1.10.155 TESDataHandler::PSGRegistrationListener::ProcessEvent
{
    uint32_t retries = 0;
    while (_InterlockedCompareExchange(&DAT_1458d30a4, 1, 0) != 0)
    {
        if (retries < 10000)
        {
            ++retries;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    FixedString name;
    BSFixedString_ctor(&name, entry->name);
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, name.text, 0);
    const uint32_t nameHash = hash;
    NoOpPreviousValueFunctor previousValue;
    while (!BSTScatterTableKernel_SetAt(&DAT_1436d5358, DAT_1436d5378, nameHash, &name, entry, &previousValue))
        BSTScatterTableBase_Rehash(&DAT_1436d5358);

    BSFixedString_dtor(&name);
    _mm_mfence();
    _InterlockedExchange(&DAT_1458d30a4, 0);
    return 0;
}
}   // namespace f4m_14011d810

// @f4 0x14011d920
// TESDataHandler::IsFormIDInUse   tesdatahandler.cpp:8373
namespace f4m_14011d930 {
extern unsigned __int64 pSaveLoadGame;
unsigned __int64 TESForm_GetFormByNumericID(unsigned int);
unsigned char BGSSaveLoadGame_IsFormIDInUse(unsigned __int64, unsigned int);
unsigned char TESForm_IsUnloadedFormID(unsigned int);

unsigned char TESDataHandler_IsFormIDInUse(void*, unsigned int auiArg1)
{
	unsigned __int64 r0 = TESForm_GetFormByNumericID((unsigned int)auiArg1);
	if (!r0)
	{
	unsigned char r1 = BGSSaveLoadGame_IsFormIDInUse(pSaveLoadGame, (unsigned int)auiArg1);
	if (!(unsigned char)r1)
	{
	unsigned char r2 = TESForm_IsUnloadedFormID((unsigned int)auiArg1);
	if (!(unsigned char)r2)
	{
	return (unsigned char)r2;
	}
	}
	}
	return 1;
}
}   // namespace f4m_14011d930

// @f4 0x14011da80
// <lambda_a7c0039a83794f41844bfd1e701ce26f>::operator()   aiprocess.h:1380
namespace f4m_14011da90 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_a7c0039a_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14011da90

// @f4 0x14011dab0
// <lambda_111e7072b8f625326bbd3c9375094a97>::operator()   aiprocess.h:1395
namespace f4m_14011dac0 {
struct Target;
void BSTArray_Add_3(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_111e7072_op_call(Target** slot)
{
    BSTArray_Add_3(*slot);
    return 1;
}
}   // namespace f4m_14011dac0

// @f4 0x14011db00
// <lambda_2676b1836a0082a998bfce81f1c3901a>::operator()   tesdatahandler.cpp:566
namespace f4m_14011db10 {
void BGSScene_CopyInheritedPhasesAndActions(void*, void*);

int lambda_2676b183_op_call(void* apArg1, void* apArg2)
{
    BGSScene_CopyInheritedPhasesAndActions(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_14011db10

// @f4 0x14011db20
// <lambda_2676b1836a0082a998bfce81f1c3901a>::<helper_func_cdecl>   tesdatahandler.cpp:566
namespace f4m_14011db30 {
uint32_t BGSScene_CopyInheritedPhasesAndActions(void* first, void* second, void* third, void* fourth);

// Forward the incoming arguments to the queued worker and report success.
uint32_t lambda_2676b183(void* first, void* second, void* third, void* fourth)
{
    BGSScene_CopyInheritedPhasesAndActions(first, second, third, fourth);
    return 1;
}
}   // namespace f4m_14011db30

// @f4 0x14011db50
// <lambda_ea7eb199a0ac56e3ce5750cbbf329e6a>::operator()   tesdatahandler.cpp:1137
namespace f4m_14011db60 {
// lambda_ea7eb199_op_call: 41 bytes.
// With a non-null object argument it runs both calls on the object,
// in order, and reports success either way. The object type is not
// in the shared headers yet, so it is only declared.

struct GuardedObject;

void TESFile_RemoveFromOwnedIDMap(GuardedObject* object);
void TESFile_ClearCompileIndex(GuardedObject* object);

int lambda_ea7eb199_op_call(void* context, GuardedObject* object)
{
    if (object != nullptr)
    {
        TESFile_RemoveFromOwnedIDMap(object);
        TESFile_ClearCompileIndex(object);
    }
    return 1;
}
}   // namespace f4m_14011db60

// @f4 0x14011db80
// <lambda_ea7eb199a0ac56e3ce5750cbbf329e6a>::<helper_func_cdecl>   tesdatahandler.cpp:1146
namespace f4m_14011db90 {
void TESFile_ClearCompileIndex(void*);
void TESFile_RemoveFromOwnedIDMap(void*);

int lambda_ea7eb199(void* apArg1)
{
    if (apArg1 != 0)
    {
        TESFile_RemoveFromOwnedIDMap(apArg1);
        TESFile_ClearCompileIndex(apArg1);
    }
    return 1;
}
}   // namespace f4m_14011db90

// @f4 0x14011dbc0
// `anonymous namespace'::ClearStartsEnabledQuestsMap   tesdatahandler.cpp:1774
namespace f4m_14011dbd0 {
// src: PC_PDB_2019 0x14011dbd0
// Shared/FileIO/TESDataHandler.cpp
// Clears the quest-start bookkeeping table before the loaded data is discarded.

struct QuestStartEntry
{
    unsigned int uiQuestID;      // +0x00
    bool bStartsEnabled;         // +0x04
    QuestStartEntry* pNextEntry; // +0x08
};

struct QuestStartTable
{
    unsigned int uiUnk00;       // +0x00
    unsigned int uiCount;       // +0x04
    unsigned int uiCapacity;    // +0x08
    unsigned int uiUnk0C;       // +0x0C
    unsigned int uiUnk10;       // +0x10
    unsigned int uiUnk14;       // +0x14
    unsigned int uiUnk18;       // +0x18
    unsigned int uiUnk1C;       // +0x1C
    QuestStartEntry* pEntries;  // +0x20
};

extern "C"
{
    void BSTScatterTableKernel_NoOpFunctor(const unsigned int& auiQuestID, const bool& abStartsEnabled);
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitState);
    void MemoryManager_Deallocate(char* apBuffer, void* apData, bool abUnknown);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern QuestStartTable DAT_1436d5390;
}

inline void operator delete(void* apData)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, apData, false);
}

void ClearStartsEnabledQuestsMap()
{
    if (DAT_1436d5390.pEntries)
    {
        QuestStartEntry* pEntry = DAT_1436d5390.pEntries;
        unsigned int i = DAT_1436d5390.uiCount;
        while (i != 0)
        {
            --i;
            if (pEntry->pNextEntry)
            {
                BSTScatterTableKernel_NoOpFunctor(pEntry->uiQuestID, pEntry->bStartsEnabled);
                pEntry->pNextEntry = nullptr;
            }
            ++pEntry;
        }
        operator delete(DAT_1436d5390.pEntries);
        DAT_1436d5390.pEntries = nullptr;
    }
    *reinterpret_cast<unsigned __int64*>(&DAT_1436d5390.uiCount) = 0;
    DAT_1436d5390.uiUnk0C = 0;
}
}   // namespace f4m_14011dbd0

// @f4 0x14011dc70
// `anonymous namespace'::IsStartsEnabledQuestID   tesdatahandler.cpp:1780
namespace f4m_14011dc80 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

extern uint32_t DAT_1436d5394;
extern void* DAT_1436d53a0;
extern void* DAT_1436d53b0;

struct QuestIDEntry_1436d53b0 {
    uint32_t key;
    uint8_t pad04[4];
    QuestIDEntry_1436d53b0* next;
};

namespace {

// src: PC_PDB_2019 0x14011dc80
bool IsStartsEnabledQuestID(unsigned int auiID)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, auiID, 0);

    QuestIDEntry_1436d53b0* result = 0;
    QuestIDEntry_1436d53b0* entries = (QuestIDEntry_1436d53b0*)DAT_1436d53b0;
    if (entries) {
        QuestIDEntry_1436d53b0* entry = &entries[hash & (DAT_1436d5394 - 1)];
        if (entry && entry->next) {
            QuestIDEntry_1436d53b0* sentinel = (QuestIDEntry_1436d53b0*)DAT_1436d53a0;
            do {
                if (entry->key == auiID) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result ? true : false;
}

}
}   // namespace f4m_14011dc80

// @f4 0x14011dfa0
// `anonymous namespace'::SortScriptArray   tesdatahandler.cpp:2120
namespace f4m_14011dfb0 {
// Orders two named objects by their case-insensitive name.
struct NamedObject {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void VFunc0E();
    virtual void VFunc0F();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc1A();
    virtual void VFunc1B();
    virtual void VFunc1C();
    virtual void VFunc1D();
    virtual void VFunc1E();
    virtual void VFunc1F();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc2A();
    virtual void VFunc2B();
    virtual void VFunc2C();
    virtual void VFunc2D();
    virtual void VFunc2E();
    virtual void VFunc2F();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual const char* GetName();  // vtable slot 0x3a; src: reasoned name
};

// src: reasoned name
int CompareNamedObjects(NamedObject* left, NamedObject* right)  // SortScriptArray_f
{
    const char* rightName = right->GetName();
    int cmp = _stricmp(left->GetName(), rightName);
    if (cmp > 0)
        return 1;
    return (cmp >= 0) - 1;
}
}   // namespace f4m_14011dfb0

// @f4 0x14011e230
// <lambda_4760523d9fb2d74e1ad35634c5dff9f5>::operator()   tesdatahandler.cpp:2964
namespace f4m_14011e240 {
// addr: 0x14011e240
// src: public symbols, PC_PDB_2019 0x14011e240
// Door reference visitor: records whether the door leads to a cell of the
// wanted kind and tells the caller to stop once that was seen.
extern "C" void* TESObjectREFR_GetTeleport(const void*);
extern "C" void* DoorTeleportData_GetTeleportCell(void*);
unsigned int lambda_4760523d_op_call(bool** self, const void* apRef) {
    if (apRef) {
        void* teleport = TESObjectREFR_GetTeleport(apRef);
        if (teleport) {
            **self = DoorTeleportData_GetTeleportCell(teleport) && *((unsigned char*)DoorTeleportData_GetTeleportCell(teleport) + 0x44) == 8;
        }
    }
    return **self == false;
}
}   // namespace f4m_14011e240

// @f4 0x14011e4c0
// <lambda_cdd531773f32ff55273e9e324ed2d19e>::operator()   tesdatahandler.cpp:3705
namespace f4m_14011e4d0 {
extern "C" bool TESFile_IsCompiledFile(void* self);
extern "C" bool TESFile_GetCompileIndex(void* self);
extern "C" bool BSGameDataSystemUtility_IsDLCMasterOrCCFile(void* self);

extern "C" bool lambda_cdd53177_op_call(uint8_t** self, void* obj)
{
    if (obj != nullptr) {
        if (TESFile_IsCompiledFile(obj)) {
            if (TESFile_GetCompileIndex(obj)) {
                if (!BSGameDataSystemUtility_IsDLCMasterOrCCFile(reinterpret_cast<uint8_t*>(obj) + 0x70)) {
                    *self[0] = 1;
                }
            }
        }
    }
    return *self[0] == 0;
}
}   // namespace f4m_14011e4d0

// @f4 0x14011e540
// <lambda_39c10eae3610cdae4031bc4639f0eb9e>::operator()   tesdatahandler.cpp:3732
namespace f4m_14011e550 {
class TESFile
{
public:
    bool HasAllMasters() const;
    void SetChecked(bool checked);
};

class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    TESFile** data;             // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_14011e550 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct Manager_14011e550;
struct Name_14011e550;

extern Manager_14011e550* DAT_1458cf080;
Name_14011e550* BSFixedString_QString(void* name);
TESFile* TESDataHandler_GetListFile(Manager_14011e550* manager, Name_14011e550* name);
bool IsInArray_f(void* context, void* name);

struct Closure_14011e550
{
    ScrapArray_14011e550* files;    // 0x00
    bool* failed;                   // 0x08
    void* context;                  // 0x10
    bool* found;                    // 0x18

    int lambda_39c10eae_op_call(void* name);
};

int Closure_14011e550::lambda_39c10eae_op_call(void* name)
{
    TESFile* file = TESDataHandler_GetListFile(DAT_1458cf080, BSFixedString_QString(name));
    if (file && file->HasAllMasters())
    {
        ScrapArray_14011e550* array = files;
        uint32_t capacity = array->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
        uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(TESFile*));
        if (index != 0xffffffff)
            new (array->data + index) TESFile*(file);
        if (!*failed && IsInArray_f(context, name))
        {
            file->SetChecked(true);
            *found = true;
        }
    }
    return 1;
}
}   // namespace f4m_14011e550

// @f4 0x14011e630
// <lambda_ad3285264b2e83d3d25e225a73166f2e>::operator()   tesdatahandler.cpp:4191
namespace f4m_14011e640 {
extern "C" bool TESFile_OpenTES(void* self, int param2, int param3);
extern "C" int iTotalForms;

extern "C" int lambda_ad328526_op_call(void* self, void* obj)
{
    if (TESFile_OpenTES(obj, 0, 0)) {
        iTotalForms += *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(obj) + 0x32C);
    }
    return 1;
}
}   // namespace f4m_14011e640

// @f4 0x14011e690
// <lambda_e042c9363bcbd9fa0f89905d551c1da1>::operator()   tesdatahandler.cpp:4228
namespace f4m_14011e6a0 {
uint64_t TESDataHandler_ConstructObjectList(uint64_t, uint64_t, uint32_t);

uint32_t lambda_e042c936_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1);
    TESDataHandler_ConstructObjectList(value2, arg2, static_cast<uint32_t>(value3));
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint8_t*>(value5) = 0;
    return 1;
}
}   // namespace f4m_14011e6a0

// @f4 0x14011e6f0
// <lambda_f8d35099d25c16e0d533757e04f9cf5e>::operator()   tesdatahandler.cpp:4303
namespace f4m_14011e700 {
// src: PC_PDB_2019 0x14011e700

class TESObjectWEAP;
class BGSEquipSlot;
class TESRace;
class BGSBodyPartData;
class TESDataHandler;
class ScrapHeap;

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

template <class T>
struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class TESContainer {
public:
    uint8_t unk00[8];
    void* data;
    uint32_t count;
    uint32_t unk14;
};

class TESNPC {
public:
    uint8_t unk00[0xd0];
    TESContainer container;
    uint8_t unkD8[0xd0];
    TESRace* race;
};

class TESRace {
public:
    uint8_t unk00[0x1b8];
    BGSBodyPartData* bodyPartData;
};

class BGSBodyPart {
public:
    uint8_t unk00[0x100];
    BGSEquipSlot* equipSlot;
};

class BGSBodyPartData {
};

struct ModEntry {
    BGSMod::Attachment::Mod* mod;
    uint8_t slot;
    uint8_t pad[7];
};

struct OuterClosure {
    TESNPC** ppNpc;
    TESDataHandler* dataHandler;
};

struct PartClosure {
    const char* psearch;
    BSScrapArray<TESObjectWEAP*>* eresult;
    TESObjectWEAP** pneededweap;
    int* allmatchA;
    TESDataHandler** dataHandler;
};

void BSTArrayBase_ctor(BSTArrayBase* self);
void BSTArrayBase_dtor(BSTArrayBase* self);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* self);

TESObjectWEAP* TESObjectWEAP_FindEmbeddedWeaponForModAndEquipSlot(BGSMod::Attachment::Mod* mod, BGSEquipSlot* slot, BSScrapArray<TESObjectWEAP*>* result);
BGSBodyPartData* TESRace_GetBodyPartData(TESRace* race);
void BGSBodyPartData_ForEachPart(BGSBodyPartData* bodyPartData, PartClosure* functor);
int TESContainer_GetObjectCount(TESContainer* container, const TESObjectWEAP* weapon);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char DAT_142c572f4[];

int lambda_f8d35099_op_call(OuterClosure* self, ModEntry* arMod)
{
    if (!arMod->mod)
        return true;

    BSScrapArray<TESObjectWEAP*> eresult;
    eresult.allocator.heap = 0;
    eresult.allocator.data = 0;
    eresult.allocator.capacity = 0;
    BSTArrayBase_ctor(&eresult.base);

    TESObjectWEAP* pneededweap = TESObjectWEAP_FindEmbeddedWeaponForModAndEquipSlot(arMod->mod, 0, &eresult);
    if (pneededweap) {
        if (eresult.base.size > 1) {
            BGSBodyPartData* bodyPartData = TESRace_GetBodyPartData((*self->ppNpc)->race);
            if (bodyPartData) {
                char psearch[10];
                FormatTextBuffer(psearch, 10, DAT_142c572f4, arMod->slot);
                int allmatchA = 1;
                PartClosure functor;
                functor.psearch = psearch;
                functor.eresult = &eresult;
                functor.pneededweap = &pneededweap;
                functor.allmatchA = &allmatchA;
                functor.dataHandler = &self->dataHandler;
                BGSBodyPartData_ForEachPart(bodyPartData, &functor);
            }
        }
        TESContainer_GetObjectCount(&(*self->ppNpc)->container, pneededweap);
    }

    if (eresult.allocator.data) {
        BSScrapArrayAllocator_Deallocate(&eresult.allocator);
        eresult.base.size = 0;
    }
    BSTArrayBase_dtor(&eresult.base);
    return true;
}
}   // namespace f4m_14011e700

// @f4 0x14011e860
// <lambda_79303b831d39311b953c178dfb7287c3>::operator()   tesdatahandler.cpp:4321
namespace f4m_14011e870 {
struct FixedString
{
    const void* entry;
};

struct LinkedObject;
struct Form;
struct Candidate;
struct Component;

struct NamedObject
{
    FixedString name;
    unsigned char objectState[0xf8];
    LinkedObject* link;
};

struct FormList
{
    Form** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;

    Form** At(uint32_t index) const
    {
        if (!size)
            return 0;
        return entries + index;
    }

    Form** Begin() const { return At(0); }
    Form** End() const { return At(size); }
};

struct FormRegistry
{
    void* registryHeader;
    FormList formLists[129];
};

struct MatchContext
{
    NamedObject* object;
    Candidate* candidates;
    Component** matchedComponent;
    int32_t* status;
};

const char* BSFixedString_QString(const FixedString* name);
const char* BSstristr_f(const char* text, const char* substring);
int32_t lambda_2e7a9eb9_op_call(MatchContext* context, Form* form);

struct ObjectSearch
{
    const char* nameFilter;
    Candidate* candidates;
    Component** matchedComponent;
    int32_t* status;
    FormRegistry** registry;

    bool lambda_79303b83_op_call(NamedObject* object) const;
};

bool ObjectSearch::lambda_79303b83_op_call(NamedObject* object) const
{
    if (BSFixedString_QString(&object->name) &&
        BSstristr_f(BSFixedString_QString(&object->name), nameFilter) && object->link)
    {
        MatchContext context = {object, candidates, matchedComponent, status};
        const FormList& list = (*registry)->formLists[128];
        Form** current = list.Begin();
        Form** end = list.End();

        for (; current != end; ++current)
        {
            Form* form = *current;
            if (form && lambda_2e7a9eb9_op_call(&context, form) == 0)
                break;
        }
    }
    return *status == 1;
}
}   // namespace f4m_14011e870

// @f4 0x14011e960
// <lambda_2e7a9eb9046d81b3d1c58dd3ec6b2f02>::operator()   tesdatahandler.cpp:4326
namespace f4m_14011e970 {
struct ExtraList;
struct SearchItem;

// Component at 0xf0 of a member: slot 7 returns its extra data list.
class ExtraOwner
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ExtraList* GetExtraList(int index);
};

// A group member.
struct Member
{
    uint8_t unk000[0xf0];
    ExtraOwner extras;  // 0xf0
};

// BSTArray<Member*>.
struct MemberArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Member** begin() const { return size == 0 ? 0 : static_cast<Member**>(data); }
    Member** end() const { return size == 0 ? 0 : static_cast<Member**>(data) + size; }
};

struct MemberGroup
{
    uint64_t unk00;
    MemberArray members;  // 0x08
};

struct GroupOwner
{
    uint8_t unk000[0x100];
    void* parent;  // 0x100
};

struct SearchItem
{
    uint8_t unk00[0x40];
    void* parent;  // 0x40
};

// What the callback searches with.
struct MemberSearch
{
    GroupOwner* owner;
    MemberGroup* group;  // 0x08
    Member** found;      // 0x10
    int* status;         // 0x18
};

bool BGSEquipSlot_UsesSlot(ExtraList* list, SearchItem* item, bool exact);

// For items under the owner, finds the member whose extra list holds the item; returns the status (0 once found).
int lambda_2e7a9eb9_op_call(MemberSearch* search, SearchItem* item)
{
    if (item->parent == search->owner->parent)
    {
        MemberArray& members = search->group->members;
        Member** it = members.begin();
        Member** last = members.end();
        for (; it != last; ++it)
        {
            Member* member = *it;
            ExtraList* list = member->extras.GetExtraList(0);
            if (list && BGSEquipSlot_UsesSlot(list, item, true))
            {
                *search->found = member;
                *search->status = 0;
                break;
            }
        }
    }
    return *search->status;
}
}   // namespace f4m_14011e970

// @f4 0x14011ea50
// <lambda_b49f5b4847d4797e701babc52643858e>::operator()   tesdatahandler.cpp:4582
namespace f4m_14011ea60 {
void TESQuest_InitSearchTables(void*, void*);

int lambda_b49f5b48_op_call(void* apArg1, void* apArg2)
{
    TESQuest_InitSearchTables(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_14011ea60

// @f4 0x14011ea70
// <lambda_b49f5b4847d4797e701babc52643858e>::<helper_func_cdecl>   tesdatahandler.cpp:4585
namespace f4m_14011ea80 {
void TESQuest_InitSearchTables();

int lambda_b49f5b48()
{
    TESQuest_InitSearchTables();
    return 1;
}
}   // namespace f4m_14011ea80

// @f4 0x14011eaa0
// <lambda_b0b98d4494840ff10f6dcd650f0df788>::operator()   tesdatahandler.cpp:5019
namespace f4m_14011eab0 {
uint64_t TESRace_InitializeRootBehaviorGraphNames(uint64_t);

uint32_t lambda_b0b98d44_op_call(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
    if (value1 != 0x11) {
        return 1;
    }
    TESRace_InitializeRootBehaviorGraphNames(arg2);
    return 1;
}
}   // namespace f4m_14011eab0

// @f4 0x14011ead0
// <lambda_b0b98d4494840ff10f6dcd650f0df788>::<helper_func_cdecl>   tesdatahandler.cpp:5024
namespace f4m_14011eae0 {
extern "C" {
    void TESRace_InitializeRootBehaviorGraphNames(void* param_rcx);
}

struct FUN_14011eae0_Struct {
    uint8_t unk00[0x1a];
    uint8_t flag;
};

int32_t lambda_b0b98d44(void* param_rcx)
{
    if (param_rcx != nullptr)
    {
        FUN_14011eae0_Struct* p_struct = (FUN_14011eae0_Struct*)param_rcx;
        if (p_struct->flag == 0x11)
        {
            TESRace_InitializeRootBehaviorGraphNames(param_rcx);
        }
    }

    return 1;
}
}   // namespace f4m_14011eae0

// @f4 0x14011eb10
// <lambda_75764778e18b534ddcc29b113ef362a8>::operator()   tesdatahandler.cpp:5224
namespace f4m_14011eb20 {
void TESObjectCELL_Clear3D(void*);
void TESObjectCELL_ClearWaterObjects(void*);
void TESObjectCELL_ClearReference3D(void*);
void TESObjectCELL_Detach(void*, unsigned char, int);

int lambda_75764778_op_call(void* apArg1, void* apArg2)
{
    TESObjectCELL_Detach(apArg2, 1, 0);
    TESObjectCELL_ClearWaterObjects(apArg2);
    TESObjectCELL_ClearReference3D(apArg2);
    TESObjectCELL_Clear3D(apArg2);
    return 1;
}
}   // namespace f4m_14011eb20

// @f4 0x14011eb50
// <lambda_75764778e18b534ddcc29b113ef362a8>::<helper_func_cdecl>   tesdatahandler.cpp:5231
namespace f4m_14011eb60 {
void TESObjectCELL_Clear3D(void*);
void TESObjectCELL_ClearWaterObjects(void*);
void TESObjectCELL_ClearReference3D(void*);
void TESObjectCELL_Detach(void*, unsigned char, int);

int lambda_75764778(void* apArg1)
{
    TESObjectCELL_Detach(apArg1, 1, 0);
    TESObjectCELL_ClearWaterObjects(apArg1);
    TESObjectCELL_ClearReference3D(apArg1);
    TESObjectCELL_Clear3D(apArg1);
    return 1;
}
}   // namespace f4m_14011eb60

// @f4 0x14011eba0
// <lambda_dbd4a93301733886c0bf8b2cc9a06480>::operator()   tesdatahandler.cpp:5375
namespace f4m_14011ebb0 {
void TESObjectCELL_Clear3D(void*);
void TESObjectCELL_ClearWaterObjects(void*);
void TESObjectCELL_ClearReference3D(void*);
void TESObjectCELL_Detach(void*, unsigned char, int);

int lambda_dbd4a933_op_call(void* apArg1, void* apArg2)
{
    TESObjectCELL_Detach(apArg2, 1, 0);
    TESObjectCELL_ClearWaterObjects(apArg2);
    TESObjectCELL_ClearReference3D(apArg2);
    TESObjectCELL_Clear3D(apArg2);
    return 1;
}
}   // namespace f4m_14011ebb0

// @f4 0x14011ebe0
// <lambda_dbd4a93301733886c0bf8b2cc9a06480>::<helper_func_cdecl>   tesdatahandler.cpp:5382
namespace f4m_14011ebf0 {
void TESObjectCELL_Clear3D(void*);
void TESObjectCELL_ClearWaterObjects(void*);
void TESObjectCELL_ClearReference3D(void*);
void TESObjectCELL_Detach(void*, unsigned char, int);

int lambda_dbd4a933(void* apArg1)
{
    TESObjectCELL_Detach(apArg1, 1, 0);
    TESObjectCELL_ClearWaterObjects(apArg1);
    TESObjectCELL_ClearReference3D(apArg1);
    TESObjectCELL_Clear3D(apArg1);
    return 1;
}
}   // namespace f4m_14011ebf0

// @f4 0x14011ec30
// <lambda_48af346b56d411614bb4dfa8e4c83a56>::operator()   tesdatahandler.cpp:5387
namespace f4m_14011ec40 {
extern "C" void* tes_f;
extern "C" void TESObjectCELL_AttachToWorld(void* self, void* arg);
extern "C" void TESObjectCELL_AttachModels(void* self, bool flag);

extern "C" int lambda_48af346b_op_call(void* self, void* arg)
{
    void* p = tes_f;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x20);
    TESObjectCELL_AttachToWorld(arg, q);
    TESObjectCELL_AttachModels(arg, true);
    return 1;
}
}   // namespace f4m_14011ec40

// @f4 0x14011ec70
// <lambda_48af346b56d411614bb4dfa8e4c83a56>::<helper_func_cdecl>   tesdatahandler.cpp:5392
namespace f4m_14011ec80 {
uint64_t TESObjectCELL_AttachToWorld(uint64_t, uint64_t);
uint64_t TESObjectCELL_AttachModels(uint64_t, uint8_t);

extern uint64_t tes_f;

uint32_t lambda_48af346b(uint64_t arg1)
{
    const uint64_t value1 = tes_f;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x20);
    TESObjectCELL_AttachToWorld(arg1, value2);
    TESObjectCELL_AttachModels(arg1, 1);
    return 1;
}
}   // namespace f4m_14011ec80

// @f4 0x14011ecc0
// <lambda_f1eb1234b07534c9552c01c45f134189>::operator()   tesdatahandler.cpp:5540
namespace f4m_14011ecd0 {
struct ActorProcess;

struct ReferenceHandle
{
    uint32_t value;
};

struct HandleRefObject
{
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    long packedRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct Actor
{
    void* formVtable;
    void* formOwner;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formType;
    HandleRefObject handleRef;
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const ReferenceHandle* handle, Actor** actor);
void Actor_ForceUpdateCachedMovementType(Actor* actor);

uint32_t lambda_f1eb1234_op_call(ActorProcess* process, const ReferenceHandle* actorHandle)
{
    Actor* resolvedActor = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(actorHandle, &resolvedActor);
    Actor* actor = resolvedActor;
    if (actor)
    {
        Actor_ForceUpdateCachedMovementType(actor);
        actor->handleRef.Release();
    }
    return 1;
}
}   // namespace f4m_14011ecd0

// @f4 0x14011ed20
// <lambda_f1eb1234b07534c9552c01c45f134189>::<helper_func_cdecl>   tesdatahandler.cpp:5544
namespace f4m_14011ed30 {
// Resolves a weak actor handle and refreshes the cached movement type.

extern "C" {
void BSPointerHandleManagerInterface_GetSmartPointer(void* handle, void* outPointer);
void Actor_ForceUpdateCachedMovementType(void* actor);
}

struct BSPointerHandle
{
    unsigned int value;
};

struct NiPointerActor
{
    void* m_pObject;
};

// BSHandleRefObject subobject of Actor. // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount; // +8
};

struct ActorObject
{
    char pad[0x20];
    BSHandleRefObject handleRefObject; // +0x20
};

__int64 lambda_f1eb1234(unsigned int* ahActor)
{
    BSPointerHandle handle;
    NiPointerActor spActor;
    handle.value = *ahActor;
    spActor.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &spActor);

    ActorObject* actor = (ActorObject*)spActor.m_pObject;
    if (actor != nullptr)
    {
        Actor_ForceUpdateCachedMovementType(actor);
        BSHandleRefObject* refObject = &actor->handleRefObject;
        if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3FF) == 0)
            refObject->DeleteThis();
    }
    return 1;
}
}   // namespace f4m_14011ed30

// @f4 0x14011edb0
// <lambda_38d013ea106a30b312362fc105a42149>::operator()   tesdatahandler.cpp:7597
namespace f4m_14011edc0 {
struct TESForm {
    void* vtable;
};

struct TESObjectCELL {
    void* vtable;
    char pad_8[0x12];
    unsigned char cFormType; // offset 0x1a
    char pad_1b[0xd2];
    unsigned short usPreCombineDate; // offset 0xee
};

struct TESObjectREFR {
    void* vtable;
    virtual void* slot00() {}
    virtual void* slot01() {}
    virtual void* slot02() {}
    virtual void* slot03() {}
    virtual void* slot04() {}
    virtual void* slot05() {}
    virtual void* slot06() {}
    virtual void* slot07() {}
    virtual void* slot08() {}
    virtual void* slot09() {}
    virtual void* slot10() {}
    virtual void* slot11() {}
    virtual void* slot12() {}
    virtual void* slot13() {}
    virtual void* slot14() {}
    virtual void* slot15() {}
    virtual void* slot16() {}
    virtual void* slot17() {}
    virtual void* slot18() {}
    virtual void* slot19() {}
    virtual void* slot20() {}
    virtual void* slot21() {}
    virtual void* slot22() {}
    virtual void* slot23() {}
    virtual void* slot24() {}
    virtual void* slot25() {}
    virtual void* slot26() {}
    virtual void* slot27() {}
    virtual void* slot28() {}
    virtual void* slot29() {}
    virtual void* slot30() {}
    virtual void* slot31() {}
    virtual void* slot32() {}
    virtual void* slot33() {}
    virtual void* slot34() {}
    virtual void* slot35() {}
    virtual void* slot36() {}
    virtual void* slot37() {}
    virtual void* slot38() {}
    virtual void* slot39() {}
    virtual void* slot40() {}
    virtual void* slot41() {}
    virtual void* slot42() {}
    virtual void* slot43() {}
    virtual void* slot44() {}
    virtual void* slot45() {}
    virtual void* slot46() {}
    virtual void* slot47() {}
    virtual void* slot48() {}
    virtual void* slot49() {}
    virtual void* slot50() {}
    virtual TESObjectREFR* IsReference_2() = 0; // slot 51 (offset 0x198)
};

// TESObjectCELL::ClearPreCalcedData  // src: PDB 1.10.155
void TESObjectCELL_ClearPreCalcedData(TESObjectCELL* aThis);

// TESObjectREFR::InvalidatesPreCalcDataForCell  // src: PDB 1.10.155
char TESObjectREFR_InvalidatesPreCalcDataForCell(TESObjectCELL* apCell, TESObjectCELL* a3);

// <lambda_38d013ea106a30b312362fc105a42149>::operator()  // src: PDB 1.10.155
void lambda_38d013ea_op_call(TESForm* apChildForm, TESObjectCELL* apCell, TESObjectCELL* a3)
{
    if (a3 != nullptr) {
        void** vtable = (void**)apChildForm->vtable;
        void* dtr_BaseFormComponent = vtable[0];
        if (dtr_BaseFormComponent != nullptr) {
            unsigned int preCombineDate = a3->usPreCombineDate;
            if (preCombineDate != 0) {
                unsigned int v6 = *(unsigned short*)((char*)dtr_BaseFormComponent + 0x2ac);
                if (v6 == 0 || preCombineDate < v6) {
                    char v7 = 1;
                    if (apCell != nullptr) {
                        TESObjectREFR* pRef = (TESObjectREFR*)apCell;
                        TESObjectREFR* refResult = pRef->IsReference_2();
                        if (refResult != nullptr) {
                            v7 = TESObjectREFR_InvalidatesPreCalcDataForCell(apCell, a3);
                        } else {
                            v7 = (apCell->cFormType != 0x4c);
                        }
                    }
                    if (v7) {
                        TESObjectCELL_ClearPreCalcedData(a3);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14011edc0

// @f4 0x14011ee40
// `anonymous namespace'::SortGlobArray   tesdatahandler.cpp:11359
namespace f4m_14011ee50 {
class TESForm
{
public:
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
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetEditorID();
};

namespace {
// src: PC_PDB_2019 0x14011ee50
int SortGlobArray(TESForm* apFormID1, TESForm* apFormID2)
{
    const char* a = apFormID2->GetEditorID();
    const char* b = apFormID1->GetEditorID();
    int result = _stricmp(b, a);
    if (result > 0)
        return 1;
    return result < 0 ? -1 : 0;
}
}
}   // namespace f4m_14011ee50

// @f4 0x14011eeb0
// `anonymous namespace'::SortRaceArray   tesdatahandler.cpp:11365
namespace f4m_14011eec0 {
extern "C" int (__cdecl* imp_stricmp)(const char*, const char*);

struct Vtbl_14011eec0 {
    uint8_t unk00[0x40];
    const char* (__fastcall* getString)(void* self);
};

struct Obj_14011eec0 {
    uint8_t unk00[0x20];
    Vtbl_14011eec0* vtbl;
};

extern "C" int SortRaceArray_f(Obj_14011eec0* self, Obj_14011eec0* other)
{
    const char* a = other->vtbl->getString(&other->vtbl);
    const char* b = self->vtbl->getString(&self->vtbl);
    int cmp = imp_stricmp(b, a);
    if (cmp > 0) {
        return 1;
    }
    return cmp >= 0 ? 0 : -1;
}
}   // namespace f4m_14011eec0

// @f4 0x14011efb0
// <lambda_aaae21d478e9d42e014ec64081af99e7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14011efc0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_aaae21d4_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14011efc0

// @f4 0x14011f030
// <lambda_0b23ba47f4d498b654894e51e73b7609>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14011f040 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_0b23ba47_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14011f040

// @f4 0x14011f0b0
// <lambda_25767eaeed49886c7b11996af551cd3d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14011f0c0 {
extern void* DAT_1458d08a8;

void BSResource_Streamer_RescheduleEntry_4(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_25767eae_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_4(static_cast<char*>(DAT_1458d08a8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14011f0c0

// @f4 0x14011f140
// <lambda_cdeafdc8937d1b91cb88838bad1abaab>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14011f150 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_cdeafdc8_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14011f150

// @f4 0x14011f160
// <lambda_cdeafdc8937d1b91cb88838bad1abaab>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14011f170 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_cdeafdc8(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14011f170

// @f4 0x14011f1d0
// <lambda_611978a579f2bac03854b42212daf091>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14011f1e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_611978a5_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14011f1e0

// @f4 0x14011f220
// <lambda_611978a579f2bac03854b42212daf091>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14011f230 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_611978a5(ManagedObject* const& object)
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
}   // namespace f4m_14011f230

// @f4 0x14011f280
// <lambda_bc92677679183938012b2d21d689c6c2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14011f290 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bc926776_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14011f290

// @f4 0x14011f2d0
// <lambda_bc92677679183938012b2d21d689c6c2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14011f2e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bc926776(ManagedObject* const& object)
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
}   // namespace f4m_14011f2e0

// @f4 0x14011f350
// <lambda_a2657beb6dbc205ea89b8cb9f34311a6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14011f360 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a2657beb_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14011f360

// @f4 0x14011f3a0
// <lambda_a2657beb6dbc205ea89b8cb9f34311a6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14011f3b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a2657beb(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14011f3b0

// @f4 0x14011f4d0
// <lambda_c108a69086b62f75662e27ae8637ff49>::operator()   aiprocess.h:1441
namespace f4m_14011f4e0 {
class TESForm;
class FormEntryArray;

struct FormEntry14011f4e0 {
    TESForm* form;
};

struct FormTypeCollector14011f4e0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add_2(FormEntryArray* output, const FormEntry14011f4e0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14011f4e0(FormTypeCollector14011f4e0* collector, const FormEntry14011f4e0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add_2(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14011f4e0

// @f4 0x14011f510
// <lambda_5f1dc0156a7f40e26301ce3cce8d3000>::operator()   aiprocess.h:1453
namespace f4m_14011f520 {
void BSTArray_Add_3(void* apArg1);

int lambda_5f1dc015_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_3(apArg1);
    return 1;
}
}   // namespace f4m_14011f520

// @f4 0x14011f600
// <lambda_207c96812ea6ae7883b1180379171a4d>::operator()   aiprocess.h:1441
namespace f4m_14011f610 {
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

void BSTArray_Add_3(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_207c9681_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_3(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14011f610

// @f4 0x1401202e0
// BSTArray<BGSDefaultObject *,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::FormAdder>   bstarray.h:676
namespace f4m_1401202f0 {
class Item;
class ItemProcessor;

extern "C" void TESDataHandler_AddFormToDataHandler(ItemProcessor* processor, Item* item);

extern ItemProcessor* DAT_1458cf080;

class ItemList
{
public:
    uint32_t BSTArray_ForEach_3();

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemList::BSTArray_ForEach_3()
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (; begin != end; ++begin)
    {
        TESDataHandler_AddFormToDataHandler(DAT_1458cf080, *begin);
    }
    return 1;
}
}   // namespace f4m_1401202f0

// @f4 0x140120340
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_158d6047d1d9959d507b235cbde74d18> >   bstarray.h:712
namespace f4m_140120350 {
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
int BSTArray_ForEach_4(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140120350

// @f4 0x1401203c0
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::ForEach<<lambda_39c10eae3610cdae4031bc4639f0eb9e> >   bstarray.h:700
namespace f4m_1401203d0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_39c10eae_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_5(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_39c10eae_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401203d0

// @f4 0x140120430
// BSTArray<TESFile *,BSTArrayHeapAllocator>::ForEach<<lambda_ad3285264b2e83d3d25e225a73166f2e> >   bstarray.h:712
namespace f4m_140120440 {
class TESFile {
public:
    uint32_t fileState[0x32c / sizeof(uint32_t)];
    uint32_t recordCount;
};

enum class FileOpenMode : uint32_t { Read = 0 };

bool TESFile_OpenTES(TESFile* file, FileOpenMode mode, bool temporary);
extern uint32_t iTotalForms;

namespace BSContainer {
enum ForEachResult { kContinue = 1 };
}

struct PluginFileArray : BSTArrayHeapAllocator, BSTArrayBase {
    class ConstIterator {
    public:
        explicit ConstIterator(TESFile* const* item) : current(item) {}
        TESFile* const& operator*() const { return *current; }
        bool operator!=(const ConstIterator& other) const { return current != other.current; }
        void operator++() { ++current; }

    private:
        TESFile* const* current;
    };

    ConstIterator begin() const
    {
        return ConstIterator(size == 0 ? 0 : static_cast<TESFile* const*>(data));
    }

    ConstIterator end() const
    {
        return ConstIterator(size == 0 ? 0 : static_cast<TESFile* const*>(data) + size);
    }
};

BSContainer::ForEachResult BSTArray_ForEach_6(const PluginFileArray& plugins)
{
    for (TESFile* const& entry : plugins) {
        TESFile* file = entry;
        if (TESFile_OpenTES(file, FileOpenMode::Read, false))
            iTotalForms += file->recordCount;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140120440

// @f4 0x1401204a0
// BSTArray<TESFile *,BSTArrayHeapAllocator>::ForEach<<lambda_cdd531773f32ff55273e9e324ed2d19e> >   bstarray.h:712
namespace f4m_1401204b0 {
// A file record; only the filename field at offset 0x70 is used here.
// src: PDB 1.10.155
struct TESFile
{
    char pad0[0x70];
    char m_Filename[8];
};

// src: PDB 1.10.155
extern "C" bool TESFile_IsCompiledFile(TESFile* file);
// src: PDB 1.10.155
extern "C" bool TESFile_GetCompileIndex(TESFile* file);
// src: PDB 1.10.155
extern "C" bool BSGameDataSystemUtility_IsDLCMasterOrCCFile(const void* filename);

// The array of files being walked. src: PDB 1.10.155
struct FileArray
{
    TESFile** pBuffer;
    char pad0[8];
    uint32_t iSize;
};

// The functor's captured flag. src: PDB 1.10.155
struct CheckModsFunctor
{
    bool* bmodded;
};

// BSTArray<TESFile*, BSTArrayHeapAllocator>::ForEach for the
// CheckModsLoaded lambda. src: PDB 1.10.155
int BSTArray_ForEach(FileArray* self, CheckModsFunctor* functor)
{
    TESFile** pBuffer;
    TESFile** end;
    if (self->iSize == 0)
        pBuffer = nullptr;
    else
        pBuffer = self->pBuffer;
    if (self->iSize == 0)
        end = nullptr;
    else
        end = self->pBuffer + self->iSize;
    if (pBuffer != end)
    {
        int result;
        do
        {
            TESFile* file = *pBuffer;
            if (file != nullptr && TESFile_IsCompiledFile(file) && TESFile_GetCompileIndex(file)
                && !BSGameDataSystemUtility_IsDLCMasterOrCCFile(&file->m_Filename))
            {
                *functor->bmodded = true;
            }
            result = (*functor->bmodded == false);
            if (result != 1)
                break;
            ++pBuffer;
        } while (pBuffer != end);
        return result;
    }
    return 1;
}
}   // namespace f4m_1401204b0

// @f4 0x140120560
// BSTArray<TESFile *,BSTArrayHeapAllocator>::ForEach<<lambda_ea7eb199a0ac56e3ce5750cbbf329e6a> >   bstarray.h:712
namespace f4m_140120570 {
class Item;

extern "C" void TESFile_RemoveFromOwnedIDMap(Item* item);
extern "C" void TESFile_ClearCompileIndex(Item* item);

class ItemContainer
{
public:
    uint32_t BSTArray_ForEach_7();

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemContainer::BSTArray_ForEach_7()
{
    Item** current = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
    {
        Item* item = *current;
        if (item != 0)
        {
            TESFile_RemoveFromOwnedIDMap(item);
            TESFile_ClearCompileIndex(item);
        }
    }
    return 1;
}
}   // namespace f4m_140120570

// @f4 0x140120670
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<BarterFindFunctor>   bstarray.h:688
namespace f4m_140120680 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_uiHandle;
};

// A handle to a reference of a given class.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    bool operator==(const BSPointerHandle& akOther) const { return this->m_uiHandle == akOther.m_uiHandle; }
    bool operator!=(const BSPointerHandle& akOther) const { return this->m_uiHandle != akOther.m_uiHandle; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// The handle that stands for no reference.
extern const ObjectRefHandle BSUntypedPointerHandle_hNull;

class TESBoundObject;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();

    char unk00[0xE0];
    TESBoundObject* pBaseObject;
};

class ExtraDataList {
public:
    ObjectRefHandle GetOriginalReference() const;
};

// The items of one kind in an inventory: the object and a chain of stacks.
class BGSInventoryItem {
public:
    struct Stack {
        uint64_t unk00;
        uint64_t unk08;
        Stack* pNextStack;
        ExtraDataList* pExtra;
    };

    TESBoundObject* pObject;
    Stack* pStackData;
};

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

// Looks for the inventory item that came from a given reference.
class BarterFindFunctor {
public:
    // The first original reference recorded on the item's stacks; it is also kept in the functor.
    ObjectRefHandle FindOriginal(const BGSInventoryItem& arItem)
    {
        BGSInventoryItem::Stack* pStack = arItem.pStackData;
        do {
            if (!pStack) {
                break;
            }
            m_hOriginal = pStack->pExtra->GetOriginalReference();
            pStack = pStack->pNextStack;
        } while (m_hOriginal == BSUntypedPointerHandle_hNull);
        return m_hOriginal;
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        m_bFound = arItem.pObject == m_pRef->pBaseObject && FindOriginal(arItem) == m_pRef->GetHandle();
        return m_bFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    TESObjectREFR* m_pRef;
    bool m_bFound;
    ObjectRefHandle m_hOriginal;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const { return size == 0 ? 0 : static_cast<const T*>(this->data); }
    const T* end() const { return size == 0 ? 0 : static_cast<const T*>(this->data) + size; }

    // src: PC_PDB_2019 0x140120680
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        const T* pIter = begin();
        const T* pEnd = end();
        while (pIter != pEnd) {
            eResult = functor(*pIter);
            if (eResult != BSContainer::kContinue) {
                break;
            }
            ++pIter;
        }
        return eResult;
    }
};

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<BarterFindFunctor>(BarterFindFunctor&) const;
}   // namespace f4m_140120680

// @f4 0x140120790
// GridCellArray::ForEachAttachedCell<`anonymous namespace'::ObstacleAdder>   gridcell.h:118
namespace f4m_1401207a0 {
struct Form
{
    uint8_t formHeader[0x44];
    uint8_t type;
};

struct FormMatrix
{
    Form*** rows;
    void* storage;
    uint32_t count;
};

Form** GridCellArray_Get(FormMatrix* matrix, uint32_t row, uint32_t column);
void TESObjectCELL_AddObstaclesAndDoors(Form* form);

uint32_t GridCellArray_ForEachAttachedCell(FormMatrix* matrix, void* context, Form* selected)
{
    for (uint32_t row = 0; row < matrix->count; ++row)
    {
        for (uint32_t column = 0; column < matrix->count; ++column)
        {
            Form* form = *GridCellArray_Get(matrix, row, column);
            if (form && form->type == 8)
            {
                if (!selected)
                {
                    TESObjectCELL_AddObstaclesAndDoors(form);
                }
                else if (selected == form)
                {
                    selected = 0;
                    TESObjectCELL_AddObstaclesAndDoors(form);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_1401207a0

// @f4 0x140120820
// GridCellArray::ForEachAttachedCell<`anonymous namespace'::ObstacleRemover>   gridcell.h:118
namespace f4m_140120830 {
// GridCellArray_ForEachAttachedCell_2: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to
// TESObjectCELL_RemoveObstaclesAndDoors. When a start occupant is given, the walk begins at it (the occupants before it are passed over).
// Always returns 1; the second argument is not used. The grid and its occupants are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

Occupant** GridCellArray_Get(Grid* grid, uint32_t column, uint32_t row);
void TESObjectCELL_RemoveObstaclesAndDoors(Occupant* occupant);

uint32_t GridCellArray_ForEachAttachedCell_2(Grid* grid, void* context, Occupant* start)
{
    for (uint32_t column = 0; column < grid->dimension; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension; ++row)
        {
            Occupant* occupant = *GridCellArray_Get(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                TESObjectCELL_RemoveObstaclesAndDoors(occupant);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140120830

// @f4 0x1401208b0
// GridCellArray::ForEachAttachedCell<<lambda_48af346b56d411614bb4dfa8e4c83a56> >   gridcell.h:118
namespace f4m_1401208c0 {
extern uint64_t tes_f;
uint64_t GridCellArray_Get(uint64_t, uint32_t, uint32_t);
void TESObjectCELL_AttachToWorld(uint64_t, uint64_t);
void TESObjectCELL_AttachModels(uint64_t, uint8_t);

uint64_t GridCellArray_ForEachAttachedCell_3(int64_t argument1,uint64_t argument2,int64_t argument3)

{
  int64_t value1;
  uint32_t value2;
  int64_t *value3;
  uint32_t value4;
  uint32_t value5;
  
  value2 = *(uint32_t *)(argument1 + 0x10);
  value5 = 0;
  if (value2 != 0) {
    do {
      value4 = 0;
      if (value2 != 0) {
        do {
          value3 = (int64_t *)GridCellArray_Get((uint64_t)(argument1),(uint32_t)(value5),(uint32_t)(value4));
          value1 = *value3;
          if ((value1 != 0) && (*(char *)(value1 + 0x44) == '\b')) {
            if (argument3 != 0) {
              if (argument3 != value1) goto finish;
              argument3 = 0;
            }
            TESObjectCELL_AttachToWorld((uint64_t)(value1),(uint64_t)(*(uint64_t *)(tes_f + 0x20)));
            TESObjectCELL_AttachModels((uint64_t)(value1),(uint8_t)(1));
          }
finish:
          value4 = value4 + 1;
        } while (value4 < *(uint32_t *)(argument1 + 0x10));
      }
      value2 = *(uint32_t *)(argument1 + 0x10);
      value5 = value5 + 1;
    } while (value5 < value2);
  }
  return 1;
}
}   // namespace f4m_1401208c0

// @f4 0x140120970
// GridCellArray::ForEachAttachedCell<<lambda_75764778e18b534ddcc29b113ef362a8> >   gridcell.h:118
namespace f4m_140120980 {
uint64_t GridCellArray_Get(uint64_t, uint32_t, uint32_t);
void TESObjectCELL_Detach(uint64_t, uint8_t, uint64_t);
void TESObjectCELL_ClearWaterObjects(uint64_t);
void TESObjectCELL_ClearReference3D(uint64_t);
void TESObjectCELL_Clear3D(uint64_t);

uint64_t GridCellArray_ForEachAttachedCell_4(int64_t argument1,uint64_t argument2,int64_t argument3)

{
  int64_t value1;
  uint32_t value2;
  int64_t *value3;
  uint32_t value4;
  uint32_t value5;
  
  value2 = *(uint32_t *)(argument1 + 0x10);
  value5 = 0;
  if (value2 != 0) {
    do {
      value4 = 0;
      if (value2 != 0) {
        do {
          value3 = (int64_t *)GridCellArray_Get((uint64_t)(argument1),(uint32_t)(value5),(uint32_t)(value4));
          value1 = *value3;
          if ((value1 != 0) && (*(char *)(value1 + 0x44) == '\b')) {
            if (argument3 != 0) {
              if (argument3 != value1) goto finish;
              argument3 = 0;
            }
            TESObjectCELL_Detach((uint64_t)(value1),(uint8_t)(1),(uint64_t)(0));
            TESObjectCELL_ClearWaterObjects((uint64_t)(value1));
            TESObjectCELL_ClearReference3D((uint64_t)(value1));
            TESObjectCELL_Clear3D((uint64_t)(value1));
          }
finish:
          value4 = value4 + 1;
        } while (value4 < *(uint32_t *)(argument1 + 0x10));
      }
      value2 = *(uint32_t *)(argument1 + 0x10);
      value5 = value5 + 1;
    } while (value5 < value2);
  }
  return 1;
}
}   // namespace f4m_140120980

// @f4 0x140120a30
// GridCellArray::ForEachAttachedCell<<lambda_dbd4a93301733886c0bf8b2cc9a06480> >   gridcell.h:118
namespace f4m_140120a40 {
uint64_t GridCellArray_Get(uint64_t, uint32_t, uint32_t);
void TESObjectCELL_Detach(uint64_t, uint8_t, uint64_t);
void TESObjectCELL_ClearWaterObjects(uint64_t);
void TESObjectCELL_ClearReference3D(uint64_t);
void TESObjectCELL_Clear3D(uint64_t);

uint64_t GridCellArray_ForEachAttachedCell_5(int64_t argument1,uint64_t argument2,int64_t argument3)

{
  int64_t value1;
  uint32_t value2;
  int64_t *value3;
  uint32_t value4;
  uint32_t value5;
  
  value2 = *(uint32_t *)(argument1 + 0x10);
  value5 = 0;
  if (value2 != 0) {
    do {
      value4 = 0;
      if (value2 != 0) {
        do {
          value3 = (int64_t *)GridCellArray_Get((uint64_t)(argument1),(uint32_t)(value5),(uint32_t)(value4));
          value1 = *value3;
          if ((value1 != 0) && (*(char *)(value1 + 0x44) == '\b')) {
            if (argument3 != 0) {
              if (argument3 != value1) goto finish;
              argument3 = 0;
            }
            TESObjectCELL_Detach((uint64_t)(value1),(uint8_t)(1),(uint64_t)(0));
            TESObjectCELL_ClearWaterObjects((uint64_t)(value1));
            TESObjectCELL_ClearReference3D((uint64_t)(value1));
            TESObjectCELL_Clear3D((uint64_t)(value1));
          }
finish:
          value4 = value4 + 1;
        } while (value4 < *(uint32_t *)(argument1 + 0x10));
      }
      value2 = *(uint32_t *)(argument1 + 0x10);
      value5 = value5 + 1;
    } while (value5 < value2);
  }
  return 1;
}
}   // namespace f4m_140120a40

// @f4 0x140120af0
// BGSMod::Container::ForEachAttachment<<lambda_f8d35099d25c16e0d533757e04f9cf5e> >   bgsmod_container.h:208
namespace f4m_140120b00 {
struct RecordTable_140120b00 {
    uint8_t* payload;    
    uint32_t length;     
    uint32_t unk0c;      
};

struct TableEntry_140120b00 {
    uint64_t unk00;      
    uint64_t unk08;      
};

int lambda_f8d35099_op_call(void* context, TableEntry_140120b00* entry);

int BGSMod_Container_ForEachAttachment(RecordTable_140120b00* table, void* context)
{
    uint32_t index = 0;
    uint32_t count = 0;
    TableEntry_140120b00* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 2; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 4;
                    entries = (TableEntry_140120b00*)(payload + offset);
                    count &= 0xfffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    int result = 1;
    do
    {
        if (index >= count)
            break;
        result = lambda_f8d35099_op_call(context, &entries[index]);
        ++index;
    } while (result == 1);
    return result;
}
}   // namespace f4m_140120b00

// @f4 0x140120ba0
// BGSEquipSlot::ForEachBaseSlot<<lambda_d079204da9bbe4f0d34e47f98dd32262>,<lambda_106cba1f811a336f32853bad8ffd68d7> >   bgsequipslot.h:126
namespace f4m_140120bb0 {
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
}   // namespace f4m_140120bb0

// @f4 0x140120c70
// TESDataHandler::ForEachCompiledFileInLoadOrder<<lambda_e042c9363bcbd9fa0f89905d551c1da1> >   tesdatahandler.h:570
namespace f4m_140120c80 {
struct TESFile;

// src: RTTI (class name)
class TESDataHandler
{
public:
	uint8_t ConstructObjectList(TESFile* file, bool flag);
};

struct LoadContext_140120c80
{
	TESDataHandler* handler;
	bool* flag;
};

bool TESFile_IsCompiledFile(TESFile* file);

class FileOwner_140120c80
{
public:
	char pad[0xfa8];
	TESFile* activeFile;                     // 0xfa8
	BSSimpleList<TESFile*> files;            // 0xfb0

	int TESDataHandler_ForEachCompiledFileInLoadOrder(LoadContext_140120c80* context);
};

int FileOwner_140120c80::TESDataHandler_ForEachCompiledFileInLoadOrder(LoadContext_140120c80* context)
{
	BSSimpleList<TESFile*>* node = &files;
	while (node && (node->m_pkNext || node->m_item)) {
		TESFile* file = node->m_item;
		node = node->m_pkNext;
		if (TESFile_IsCompiledFile(file) && file != activeFile) {
			context->handler->ConstructObjectList(file, *context->flag);
			*context->flag = false;
		}
	}
	if (activeFile) {
		context->handler->ConstructObjectList(activeFile, *context->flag);
		*context->flag = false;
	}
	return 1;
}
}   // namespace f4m_140120c80

// @f4 0x140120e20
// BGSDefaultObject::ForEachDefaultObject<`anonymous namespace'::FormAdder>   bgsdefaultobject.h:32
namespace f4m_140120e30 {
struct Object;

struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool empty() const { return base.size == 0; }
    Object** begin() const { return empty() ? 0 : static_cast<Object**>(allocator.data); }
    Object** end() const { return empty() ? 0 : static_cast<Object**>(allocator.data) + base.size; }
};

struct Manager;
extern ObjectArray* BGSDefaultObject_pAllObjectsA;
extern Manager* DAT_1458cf080;
void TESDataHandler_AddFormToDataHandler(Manager* manager, Object* object);

void BGSDefaultObject_ForEachDefaultObject()
{
    if (BGSDefaultObject_pAllObjectsA) {
        Object** begin = BGSDefaultObject_pAllObjectsA->begin();
        Object** end = BGSDefaultObject_pAllObjectsA->end();
        for (Object** entry = begin; entry != end; ++entry) {
            TESDataHandler_AddFormToDataHandler(DAT_1458cf080, *entry);
        }
    }
}
}   // namespace f4m_140120e30

// @f4 0x140120e90
// BGSInventoryItem::ForEachExtraList<BarterFindFunctor>   bgsinventoryitem.h:274
namespace f4m_140120ea0 {
struct ListedObject;

// Link of a singly linked object list.
struct ObjectNode
{
    uint8_t headerData[0x10];
    ObjectNode* next;       // 0x10
    ListedObject* object;   // 0x18
};

// Object list: its first link at 0x08.
struct ObjectList
{
    void* vtable;
    ObjectNode* head;  // 0x08

    int BGSInventoryItem_ForEachExtraList(struct HandleResult* result);
};

// Receives the handle found for an object.
struct HandleResult
{
    uint8_t headerData[0xc];
    uint32_t handle;  // 0x0c
};

extern uint32_t BSUntypedPointerHandle_hNull;

const uint32_t* ExtraDataList_GetOriginalReference(ListedObject* object, uint32_t* handle);

// Stores the first valid handle among the objects; returns 1 when none was found.
int ObjectList::BGSInventoryItem_ForEachExtraList(HandleResult* result)
{
    int keepLooking = 1;
    for (ObjectNode* node = head; keepLooking == 1 && node; node = node->next)
    {
        uint32_t handle;
        result->handle = *ExtraDataList_GetOriginalReference(node->object, &handle);
        keepLooking = result->handle == BSUntypedPointerHandle_hNull;
    }
    return keepLooking;
}
}   // namespace f4m_140120ea0

// @f4 0x140120ee0
// TESFileCollection::ForEachFile<<lambda_ad3285264b2e83d3d25e225a73166f2e> >   tesfile.h:836
namespace f4m_140120ef0 {
struct Object {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

int BSTArray_ForEach_6(void* object, void* value);

int TESFileCollection_ForEachFile(Object* object, void* value)
{
    int result = BSTArray_ForEach_6(object, value);
    if (result == 1)
        result = BSTArray_ForEach_6(&object->unknown018, value);
    return result;
}
}   // namespace f4m_140120ef0

// @f4 0x140120f20
// TESFileCollection::ForEachFile<<lambda_cdd531773f32ff55273e9e324ed2d19e> >   tesfile.h:836
namespace f4m_140120f30 {
struct Obj { uint8_t unknown0[0x18]; void* f18; };
int BSTArray_ForEach(void* a, void* b);
// Queries the object, and on a positive result queries its sub-slot.
void TESFileCollection_ForEachFile_2(Obj* a, void* b)
{
    if (BSTArray_ForEach(a, b) == 1)
        BSTArray_ForEach(&a->f18, b);
}
}   // namespace f4m_140120f30

// @f4 0x140120f60
// TESFileCollection::ForEachFile<<lambda_ea7eb199a0ac56e3ce5750cbbf329e6a> >   tesfile.h:836
namespace f4m_140120f70 {
class Object;
class ObjectHolder;

void TESFile_RemoveFromOwnedIDMap(Object* object);
void TESFile_ClearCompileIndex(Object* object);
bool TESFileCollection_ForEachSmallFile(ObjectHolder* holder, Object* context);

// An engine dynamic array holding object pointers.
struct ObjectPointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    Object** begin();
    Object** end();
};

inline Object** ObjectPointerArray::begin() { if (!size) return 0; return static_cast<Object**>(data); }
inline Object** ObjectPointerArray::end() { if (!size) return 0; return static_cast<Object**>(data) + size; }

// Holds the arrays of live and pending objects.
class ObjectHolder {
public:
    ObjectPointerArray active;   // 0x00
    ObjectPointerArray pending;  // 0x18

    bool TESFileCollection_ForEachFile_3(Object* context);
};

// Retires every live object, then the pending ones.
bool ObjectHolder::TESFileCollection_ForEachFile_3(Object* context)
{
    Object** first = active.begin();
    Object** last = active.end();
    for (Object** it = first; it != last; ++it) {
        Object* object = *it;
        if (object) {
            TESFile_RemoveFromOwnedIDMap(object);
            TESFile_ClearCompileIndex(object);
        }
    }
    return TESFileCollection_ForEachSmallFile(this, context);
}
}   // namespace f4m_140120f70

// @f4 0x140121050
// TESDataHandler::ForEachFormOfType<<lambda_2676b1836a0082a998bfce81f1c3901a> >   tesdatahandler.h:413
namespace f4m_1401210d0 {
class TESForm;

void BGSScene_CopyInheritedPhasesAndActions(TESForm* form);

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

class TESDataHandler {
public:
    void TESDataHandler_ForEachFormOfType(int32_t formType);

    uint64_t unk00;
    uint64_t unk08;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t unk60;
    BSTFormArray formArrays[159];
};

void TESDataHandler::TESDataHandler_ForEachFormOfType(int32_t formType)
{
    BSTFormArray& forms = formArrays[formType];
    for (TESForm* form : forms) {
        if (form) {
            BGSScene_CopyInheritedPhasesAndActions(form);
        }
    }
}
}   // namespace f4m_1401210d0

// @f4 0x1401210b0
// TESDataHandler::ForEachFormOfType<<lambda_2e7a9eb9046d81b3d1c58dd3ec6b2f02> >   tesdatahandler.h:413
namespace f4m_140121060 {
class TESForm;

int lambda_2e7a9eb9_op_call(void* visitor, TESForm* form);

// An engine array of form pointers: the heap block, then the element count.  src: modding community (layout)
class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

// The game's form tables, one array per form type from offset 0x68.  src: modding community (layout)
class TESDataHandler {
public:
    void ForEachFormOfType(int32_t formType, void* visitor);

    uint64_t unk00;
    uint64_t unk08;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t unk60;
    BSTFormArray formArrays[159];
};

// Hands every form of one type to the visitor until it returns 0.  src: reasoned name
void TESDataHandler::ForEachFormOfType(int32_t formType, void* visitor)
{
    BSTFormArray& forms = formArrays[formType];
    for (TESForm* form : forms) {
        if (form && !lambda_2e7a9eb9_op_call(visitor, form)) {
            break;
        }
    }
}
}   // namespace f4m_140121060

// @f4 0x140121120
// TESDataHandler::ForEachFormOfType<<lambda_b0b98d4494840ff10f6dcd650f0df788> >   tesdatahandler.h:413
namespace f4m_140121130 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
};

// A race.  src: RTTI
class TESRace : public TESForm {
public:
    // TESRace::InitializeRootBehaviorGraphNames  // src: modding community (Buffout 4 PDB)
    void TESRace_InitializeRootBehaviorGraphNames();
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kRACE = 0x11
};

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<_lambda_b0b98d4494840ff10f6dcd650f0df788_>  // src: modding community
    // (Buffout 4 PDB)
    template <class F>
    void TESDataHandler_ForEachFormOfType_2(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// _lambda_b0b98d4494840ff10f6dcd650f0df788_: sets up the behavior graph names of each race (its type has no name in
// C++).
struct InitRacesB0b98d44 {
    BSContainer::ForEachResult operator()(TESForm* form)
    {
        if (form && form->formType == kRACE) {
            static_cast<TESRace*>(form)->TESRace_InitializeRootBehaviorGraphNames();
        }
        return BSContainer::kContinue;
    }
};

// Calls the lambda on each form of one type until it says to stop.
template <>
void TESDataHandler::TESDataHandler_ForEachFormOfType_2<InitRacesB0b98d44>(ENUM_FORM_ID type, InitRacesB0b98d44& functor)
{
    for (TESForm*& form : formArrays[type]) {
        if (functor(form) != BSContainer::kContinue) {
            break;
        }
    }
}
}   // namespace f4m_140121130

// @f4 0x140121180
// TESDataHandler::ForEachFormOfType<<lambda_b49f5b4847d4797e701babc52643858e> >   tesdatahandler.h:413
namespace f4m_140121190 {
class TESForm;

void TESQuest_InitSearchTables(TESForm* form);

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

class TESDataHandler {
public:
    void TESDataHandler_ForEachFormOfType_3(int32_t formType);

    uint64_t unk00;
    uint64_t unk08;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t unk60;
    BSTFormArray formArrays[159];
};

void TESDataHandler::TESDataHandler_ForEachFormOfType_3(int32_t formType)
{
    BSTFormArray& forms = formArrays[formType];
    for (TESForm* form : forms) {
        if (form) {
            TESQuest_InitSearchTables(form);
        }
    }
}
}   // namespace f4m_140121190

// @f4 0x1401211e0
// TESObjectREFR::ForEachInventoryItem<BarterFindFunctor>   tesobjectrefr.h:1004
namespace f4m_1401211f0 {
struct QueuedItem;
struct ItemList;
struct EventSource;
struct EventManager;

// BSSpinLock (public modding-community layout).
struct SpinLock
{
    uint32_t owningThread;
    uint32_t lockCount;
};

// Shared pending-item storage guarded by its own lock.
struct PendingData
{
    uint8_t headerData[0x58];
    uint8_t list[0x20];  // 0x58
    SpinLock lock;       // 0x78
};

struct PendingOwner
{
    uint8_t headerData[0xf8];
    PendingData* pending;  // 0xf8
};

// The event handed to the manager when there is no pending storage.
struct ItemEvent
{
    EventSource* source;
    QueuedItem* item;
};

void BSReadWriteLock_LockForRead(SpinLock* lock);
void BSReadWriteLock_UnlockRead(SpinLock* lock);
void BSTArray_ForEach_8(ItemList* list, QueuedItem* item);
EventManager* TESObjectREFR_HasContainer();
EventSource* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject(EventManager* manager, ItemEvent* event);

// Queues item on the owner's pending storage, or reports it to the event manager when there is none.
void TESObjectREFR_ForEachInventoryItem(PendingOwner* owner, QueuedItem* item, bool silent)
{
    PendingData* pending = owner->pending;
    if (pending)
    {
        SpinLock* lock = &pending->lock;
        BSReadWriteLock_LockForRead(lock);
        BSTArray_ForEach_8(reinterpret_cast<ItemList*>(pending->list), item);
        if (lock)  // auto-lock release: unlocks only a lock it holds
            BSReadWriteLock_UnlockRead(lock);
    }
    else if (!silent)
    {
        EventManager* manager = TESObjectREFR_HasContainer();
        if (manager)
        {
            ItemEvent event = { BGSInventoryItem_GetScratchItem(), item };
            TESContainer_ForEachContainerObject(manager, &event);
        }
    }
}
}   // namespace f4m_1401211f0

// @f4 0x140121270
// TES::ForEachLoadedCell<`anonymous namespace'::ObstacleAdder>   tes.h:522
namespace f4m_140121280 {
// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, layouts)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (the virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base, the cell states, cCellState, GetAttached, AddObstaclesAndDoors); a private stand-in until
// include/ has it
class TESObjectCELL : public TESForm
{
public:
    enum CELL_STATE
    {
        CS_NOTLOADED = 0,
        CS_UNLOADING = 1,
        CS_LOADINGDATA = 2,
        CS_LOADING = 3,
        CS_LOADED = 4,
        CS_DETACHING = 5,
        CS_ATTACHQUEUED = 6,
        CS_ATTACHING = 7,
        CS_ATTACHED = 8
    };

    bool GetAttached() const { return cCellState == CS_ATTACHED; }
    void AddObstaclesAndDoors();

private:
    uint8_t unknown020[0x24];
    unsigned char cCellState;
};

namespace
{
// src: PDB 1.10.155 (the call operator with its parameter): adds the obstacles and doors of every loaded cell
struct ObstacleAdder
{
    BSContainer::ForEachResult operator()(TESObjectCELL& arCell) const
    {
        arCell.AddObstaclesAndDoors();
        return BSContainer::Continue;
    }
};
}

// src: PDB 1.10.155; ForEachAttachedCell's instance over ObstacleAdder has no map name and is declared under its
// placeholder
class GridCellArray
{
public:
    // GridCellArray::ForEachAttachedCell<ObstacleAdder> (src: PDB 1.10.155)
    BSContainer::ForEachResult GridCellArray_ForEachAttachedCell(const ObstacleAdder& arFunctor, TESObjectCELL* apStartCell);
};

// src: PDB 1.10.155 (the virtual destructor)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

namespace BSResource
{
namespace Archive2
{
struct StreamOpenedEvent;
}
}

class PositionPlayerEvent;

// src: PDB 1.10.155 (bases, pGridCellA, pInteriorCell, GetSkyCell, GetInterior, ForEachLoadedCell with its
// parameters); a private stand-in until include/ has it
class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent>
{
public:
    TESObjectCELL* GetSkyCell() const;
    TESObjectCELL* GetInterior() const { return pInteriorCell; }

    template <class Func>
    BSContainer::ForEachResult ForEachLoadedCell(const Func& arFunc, TESObjectCELL* apStartCell) const;

private:
    uint8_t unknown010[0x8];
    GridCellArray* pGridCellA;
    uint8_t unknown020[0x38];
    TESObjectCELL* pInteriorCell;
    uint8_t unknown060[0xD8];
};

// tes (src: PDB 1.10.155), the game's TES instance: a global the shared map does not name, read through its
// placeholder
extern TES* tes_f;

// The instance is written as its explicit specialization; the body is the template's: the interior cell when one is
// loaded, else every attached cell of the grid and then the sky cell when it is attached, passed to the functor while
// it answers Continue.
template <>
BSContainer::ForEachResult TES::ForEachLoadedCell<ObstacleAdder>(const ObstacleAdder& arFunc,
                                                                  TESObjectCELL* apStartCell) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pinterior = tes_f->GetInterior();
    if (pinterior)
    {
        result = arFunc(*pinterior);
    }
    else
    {
        result = pGridCellA->GridCellArray_ForEachAttachedCell(arFunc, apStartCell);
        if (result == BSContainer::Continue)
        {
            TESObjectCELL* psky = GetSkyCell();
            if (psky && psky->GetAttached())
                result = arFunc(*psky);
        }
    }
    return result;
}
}   // namespace f4m_140121280

// @f4 0x1401212f0
// TES::ForEachLoadedCell<`anonymous namespace'::ObstacleRemover>   tes.h:522
namespace f4m_140121300 {
// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, layouts)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (the virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base, the cell states, cCellState, GetAttached, RemoveObstaclesAndDoors); a private stand-in until
// include/ has it
class TESObjectCELL : public TESForm
{
public:
    enum CELL_STATE
    {
        CS_NOTLOADED = 0,
        CS_UNLOADING = 1,
        CS_LOADINGDATA = 2,
        CS_LOADING = 3,
        CS_LOADED = 4,
        CS_DETACHING = 5,
        CS_ATTACHQUEUED = 6,
        CS_ATTACHING = 7,
        CS_ATTACHED = 8
    };

    bool GetAttached() const { return cCellState == CS_ATTACHED; }
    void RemoveObstaclesAndDoors();

private:
    uint8_t unknown020[0x24];
    unsigned char cCellState;
};

namespace
{
// src: PDB 1.10.155 (the call operator with its parameter): removes the obstacles and doors of every loaded cell
struct ObstacleRemover
{
    BSContainer::ForEachResult operator()(TESObjectCELL& arCell) const
    {
        arCell.RemoveObstaclesAndDoors();
        return BSContainer::Continue;
    }
};
}

// src: PDB 1.10.155; ForEachAttachedCell's instance over ObstacleRemover has no map name and is declared under its
// placeholder
class GridCellArray
{
public:
    // GridCellArray::ForEachAttachedCell<ObstacleRemover> (src: PDB 1.10.155)
    BSContainer::ForEachResult GridCellArray_ForEachAttachedCell_2(const ObstacleRemover& arFunctor, TESObjectCELL* apStartCell);
};

// src: PDB 1.10.155 (the virtual destructor)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

namespace BSResource
{
namespace Archive2
{
struct StreamOpenedEvent;
}
}

class PositionPlayerEvent;

// src: PDB 1.10.155 (bases, pGridCellA, pInteriorCell, GetSkyCell, GetInterior, ForEachLoadedCell with its
// parameters); a private stand-in until include/ has it
class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent>
{
public:
    TESObjectCELL* GetSkyCell() const;
    TESObjectCELL* GetInterior() const { return pInteriorCell; }

    template <class Func>
    BSContainer::ForEachResult ForEachLoadedCell(const Func& arFunc, TESObjectCELL* apStartCell) const;

private:
    uint8_t unknown010[0x8];
    GridCellArray* pGridCellA;
    uint8_t unknown020[0x38];
    TESObjectCELL* pInteriorCell;
    uint8_t unknown060[0xD8];
};

// tes (src: PDB 1.10.155), the game's TES instance: a global the shared map does not name, read through its
// placeholder
extern TES* tes_f;

// The instance is written as its explicit specialization; the body is the template's: the interior cell when one is
// loaded, else every attached cell of the grid and then the sky cell when it is attached, passed to the functor while
// it answers Continue.
template <>
BSContainer::ForEachResult TES::ForEachLoadedCell<ObstacleRemover>(const ObstacleRemover& arFunc,
                                                                    TESObjectCELL* apStartCell) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pinterior = tes_f->GetInterior();
    if (pinterior)
    {
        result = arFunc(*pinterior);
    }
    else
    {
        result = pGridCellA->GridCellArray_ForEachAttachedCell_2(arFunc, apStartCell);
        if (result == BSContainer::Continue)
        {
            TESObjectCELL* psky = GetSkyCell();
            if (psky && psky->GetAttached())
                result = arFunc(*psky);
        }
    }
    return result;
}
}   // namespace f4m_140121300

// @f4 0x140121370
// TES::ForEachLoadedCell<<lambda_48af346b56d411614bb4dfa8e4c83a56> >   tes.h:522
namespace f4m_140121380 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class TESObjectCELL;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
class Lambda48af346b { public: BSContainer::ForEachResult lambda_48af346b_op_call(TESObjectCELL* apCell) const; };
typedef Lambda48af346b LoadedRefFunc;
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_3(LoadedRefFunc const& arFunc);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    void TESObjectCELL_AttachToWorld(NiNode* apRoot);
    void TESObjectCELL_AttachModels(bool abArg);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_f;

static __forceinline ForEachResult VisitCell(TESObjectCELL* apCell)
{
    apCell->TESObjectCELL_AttachToWorld(tes_f->pObjRoot);
    apCell->TESObjectCELL_AttachModels(true);
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x140121380
template<> ForEachResult TES::ForEachLoadedCell(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    if (TESObjectCELL* interior = tes_f->pInteriorCell) {
        result = VisitCell(interior);
    } else {
        ForEachResult r = pGridCellA->GridCellArray_ForEachAttachedCell_3(arFunc);
        result = r;
        if (r == BSContainer::kContinue) {
            TESObjectCELL* sky = GetSkyCell();
            if (sky && sky->cCellState == 8) {
                result = arFunc.lambda_48af346b_op_call(sky);
            }
        }
    }
    return result;
}
}   // namespace f4m_140121380

// @f4 0x140121420
// TES::ForEachLoadedCell<<lambda_75764778e18b534ddcc29b113ef362a8> >   tes.h:522
namespace f4m_140121430 {
// addr: 0x1401214e0

namespace BSContainer
{
enum ForEachResult_1401214e0 { kStop = 0, kContinue = 1 };
}

class TESObjectCELL_1401214e0
{
public:
    void TESObjectCELL_Detach(bool abFull, bool abQueued);
    void TESObjectCELL_ClearWaterObjects();
    void TESObjectCELL_ClearReference3D();
    void TESObjectCELL_Clear3D();
    bool IsAttached() const { return cCellState == 8; }

    char pad00[0x44];
    uint8_t cCellState;
};

struct LoadedCellLambda_1401214e0
{
    BSContainer::ForEachResult_1401214e0 operator()(TESObjectCELL_1401214e0* apCell) const
    {
        apCell->TESObjectCELL_Detach(true, false);   // Detach
        apCell->TESObjectCELL_ClearWaterObjects();   // ClearWaterObjects
        apCell->TESObjectCELL_ClearReference3D();   // ClearReference3D
        apCell->TESObjectCELL_Clear3D();   // Clear3D
        return BSContainer::kContinue;
    }
};

class GridCellArray_1401214e0;
BSContainer::ForEachResult_1401214e0 GridCellArray_ForEachAttachedCell_4(GridCellArray_1401214e0* apGrid, const LoadedCellLambda_1401214e0& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_1401214e0 lambda_75764778_op_call(const LoadedCellLambda_1401214e0& arFunc, TESObjectCELL_1401214e0* apCell);   // lambda call operator

class TES_1401214e0
{
public:
    TESObjectCELL_1401214e0* TES_GetSkyCell() const;   // GetSkyCell
    BSContainer::ForEachResult_1401214e0 TES_ForEachLoadedCell(const LoadedCellLambda_1401214e0& arFunc, TESObjectCELL_1401214e0* apStartCell) const;

    char pad00[0x18];
    GridCellArray_1401214e0* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_1401214e0* pInteriorCell;
};

extern TES_1401214e0* tes_f;

// src: public PC_PDB_2019 0x1401214e0 TES::ForEachLoadedCell
BSContainer::ForEachResult_1401214e0 TES_1401214e0::TES_ForEachLoadedCell(const LoadedCellLambda_1401214e0& arFunc, TESObjectCELL_1401214e0* apStartCell) const
{
    BSContainer::ForEachResult_1401214e0 result;
    TESObjectCELL_1401214e0* cell = tes_f->pInteriorCell;
    if (cell)
        result = arFunc(cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell_4(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell();
            if (cell && cell->IsAttached())
                result = lambda_75764778_op_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_140121430

// @f4 0x1401214d0
// TES::ForEachLoadedCell<<lambda_dbd4a93301733886c0bf8b2cc9a06480> >   tes.h:522
namespace f4m_1401214e0 {
// addr: 0x1401214e0

namespace BSContainer
{
enum ForEachResult_1401214e0 { kStop = 0, kContinue = 1 };
}

class TESObjectCELL_1401214e0
{
public:
    void TESObjectCELL_Detach(bool abFull, bool abQueued);
    void TESObjectCELL_ClearWaterObjects();
    void TESObjectCELL_ClearReference3D();
    void TESObjectCELL_Clear3D();
    bool IsAttached() const { return cCellState == 8; }

    char pad00[0x44];
    uint8_t cCellState;
};

struct LoadedCellLambda_1401214e0
{
    BSContainer::ForEachResult_1401214e0 operator()(TESObjectCELL_1401214e0* apCell) const
    {
        apCell->TESObjectCELL_Detach(true, false);   // Detach
        apCell->TESObjectCELL_ClearWaterObjects();   // ClearWaterObjects
        apCell->TESObjectCELL_ClearReference3D();   // ClearReference3D
        apCell->TESObjectCELL_Clear3D();   // Clear3D
        return BSContainer::kContinue;
    }
};

class GridCellArray_1401214e0;
BSContainer::ForEachResult_1401214e0 GridCellArray_ForEachAttachedCell_5(GridCellArray_1401214e0* apGrid, const LoadedCellLambda_1401214e0& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_1401214e0 lambda_dbd4a933_op_call(const LoadedCellLambda_1401214e0& arFunc, TESObjectCELL_1401214e0* apCell);   // lambda call operator

class TES_1401214e0
{
public:
    TESObjectCELL_1401214e0* TES_GetSkyCell() const;   // GetSkyCell
    BSContainer::ForEachResult_1401214e0 TES_ForEachLoadedCell_2(const LoadedCellLambda_1401214e0& arFunc, TESObjectCELL_1401214e0* apStartCell) const;

    char pad00[0x18];
    GridCellArray_1401214e0* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_1401214e0* pInteriorCell;
};

extern TES_1401214e0* tes_f;

// src: public PC_PDB_2019 0x1401214e0 TES::ForEachLoadedCell
BSContainer::ForEachResult_1401214e0 TES_1401214e0::TES_ForEachLoadedCell_2(const LoadedCellLambda_1401214e0& arFunc, TESObjectCELL_1401214e0* apStartCell) const
{
    BSContainer::ForEachResult_1401214e0 result;
    TESObjectCELL_1401214e0* cell = tes_f->pInteriorCell;
    if (cell)
        result = arFunc(cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell_5(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell();
            if (cell && cell->IsAttached())
                result = lambda_dbd4a933_op_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_1401214e0

// @f4 0x1401215a0
// TESFileCollection::ForEachNormalFile<<lambda_ea7eb199a0ac56e3ce5750cbbf329e6a> >   tesfile.h:822
namespace f4m_1401215b0 {
struct RegisteredObject;

struct RegisteredObjects
{
    RegisteredObject** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    RegisteredObject** GetIterator(uint32_t index) const
    {
        RegisteredObject** entry = 0;
        if (count)
        {
            entry = entries + index;
        }
        return entry;
    }
};

void TESFile_RemoveFromOwnedIDMap(RegisteredObject* object);
void TESFile_ClearCompileIndex(RegisteredObject* object);

uint32_t TESFileCollection_ForEachNormalFile(const RegisteredObjects* objects)
{
    RegisteredObject** current = objects->GetIterator(0);
    RegisteredObject** end = objects->GetIterator(objects->count);
    for (; current != end; ++current)
    {
        if (RegisteredObject* object = *current)
        {
            TESFile_RemoveFromOwnedIDMap(object);
            TESFile_ClearCompileIndex(object);
        }
    }
    return 1;
}
}   // namespace f4m_1401215b0

// @f4 0x140121610
// BGSBodyPartData::ForEachPart<<lambda_79303b831d39311b953c178dfb7287c3> >   bgsbodypartdata.h:75
namespace f4m_140121620 {
// BGSBodyPartData::ForEachPart functor walks the 26 body parts and invokes a
// callback on every form in the matching weapon-form array.  // src: PC_PDB_2019 0x140121620

struct BGSBodyPart {
    char reserved[0x100];
    void* pData;
};

struct BGSBodyPartData {
    char reserved[0x58];
    BGSBodyPart* pPartArray[26];
};

struct BodyPartFunctor {
    const char* psearch;
    void* allmatchA;
    unsigned __int64 pneededweap;
    int* eresult;
    void** dataHandlerRef;
};

struct FormArray {
    void* pBuffer;
    char reserved[8];
    unsigned int iSize;

    void** data() const { return (void**)pBuffer; }
    unsigned int size() const { return iSize; }
};

struct TESDataHandler {
    char reserved[0xc08];
    FormArray forms;
};

struct StackForm {
    void* vftable;
    void* sourceFiles;
    unsigned __int64 formFlags;
    unsigned __int64 inGameFlags;
};

extern "C" {
const char* BSFixedString_QString(void* part);
char* BSstristr_f(const char* text, const char* substr);
int lambda_2e7a9eb9_op_call(StackForm* form, void* match);
}

void BGSBodyPartData_ForEachPart(BGSBodyPartData* thisPtr, const BodyPartFunctor& arFunctor)
{
    bool keepGoing = true;
    unsigned int index = 0;
    BGSBodyPart** partCursor = &thisPtr->pPartArray[0];

    do
    {
        if (!keepGoing)
            break;

        BGSBodyPart* part = *partCursor;
        if (part != nullptr)
        {
            if (BSFixedString_QString(part) != nullptr)
            {
                if (BSstristr_f(BSFixedString_QString(part), arFunctor.psearch) != nullptr &&
                    part->pData != nullptr)
                {
                    void* allmatchA = arFunctor.allmatchA;
                    StackForm form;
                    form.vftable = part;
                    form.sourceFiles = allmatchA;
                    form.formFlags = arFunctor.pneededweap;
                    form.inGameFlags = (unsigned __int64)arFunctor.eresult;

                    TESDataHandler* handler = *(TESDataHandler**)arFunctor.dataHandlerRef;
                    unsigned int count = handler->forms.size();
                    void** buffer = count == 0 ? nullptr : handler->forms.data();
                    void** end = count == 0 ? nullptr : handler->forms.data() + count;
                    for (void** it = buffer; it != end; ++it)
                    {
                        if (*it != nullptr && lambda_2e7a9eb9_op_call(&form, *it) == 0)
                            break;
                    }
                }
            }
            keepGoing = *arFunctor.eresult == 1;
        }
        ++index;
        ++partCursor;
    } while (index < 26);
}
}   // namespace f4m_140121620

// @f4 0x140121730
// TESObjectCELL::ForEachReference<<lambda_4760523d9fb2d74e1ad35634c5dff9f5> >   tesobjectcell.h:780
namespace f4m_140121740 {
// addr: 0x140121740
// src: public symbol PC_PDB_2019 0x140121740
// TESObjectCELL::ForEachReference instantiated for a lambda in TESDataHandler.cpp: walks the references
// backwards under the cell lock, recording whether a door leads to an attached cell.

class TESObjectCELL_140121740;
struct DoorLambda_140121740;

class DoorTeleportData_140121740
{
public:
    TESObjectCELL_140121740* DoorTeleportData_GetTeleportCell() throw();   // DoorTeleportData::GetTeleportCell
};

class TESObjectREFR_140121740
{
public:
    DoorTeleportData_140121740* TESObjectREFR_GetTeleport() const throw();   // TESObjectREFR::GetTeleport
};

template <class T>
struct ReferenceArray_140121740
{
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
};

namespace BSContainer
{
    enum ForEachResult_140121740
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectCELL_140121740
{
public:
    bool IsAttached() const { return cCellState == 8; }

    BSContainer::ForEachResult_140121740 TESObjectCELL_ForEachReference(const DoorLambda_140121740& aFunc);

    char pad00[0x44];
    unsigned char cCellState;
    char pad45[0x70 - 0x45];
    ReferenceArray_140121740<TESObjectREFR_140121740*> references;
    char pad88[0xC0 - 0x88];
    BSSpinLock spinLock;
};

struct DoorLambda_140121740
{
    bool& rbFound;

    BSContainer::ForEachResult_140121740 operator()(TESObjectREFR_140121740* apRef) const
    {
        if (apRef)
        {
            DoorTeleportData_140121740* pTeleport = apRef->TESObjectREFR_GetTeleport();
            if (pTeleport)
            {
                rbFound = pTeleport->DoorTeleportData_GetTeleportCell() && pTeleport->DoorTeleportData_GetTeleportCell()->IsAttached();
            }
        }
        return rbFound == false ? BSContainer::kContinue : BSContainer::kStop;
    }
};

BSContainer::ForEachResult_140121740 TESObjectCELL_140121740::TESObjectCELL_ForEachReference(const DoorLambda_140121740& aFunc)
{
    BSAutoLock<BSSpinLock> kLock(spinLock);
    BSContainer::ForEachResult_140121740 eResult = BSContainer::kContinue;
    for (int i = (int)references.uiSize - 1; i >= 0 && eResult == BSContainer::kContinue; --i)
        eResult = aFunc(references.pData[i]);
    return eResult;
}
}   // namespace f4m_140121740

// @f4 0x140121850
// TESFileCollection::ForEachSmallFile<<lambda_ea7eb199a0ac56e3ce5750cbbf329e6a> >   tesfile.h:829
namespace f4m_140121860 {
// addr: 0x140121860
// src: reasoned from BSTArray layout and callee signatures

extern "C" void TESFile_RemoveFromOwnedIDMap(void* file);
extern "C" void TESFile_ClearCompileIndex(void* file);

struct PtrArray_140121860
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    bool empty() const { return base.size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

struct Collection_140121860
{
    PtrArray_140121860 normalFiles;
    PtrArray_140121860 smallFiles;

    int TESFileCollection_ForEachSmallFile() const;
};

int Collection_140121860::TESFileCollection_ForEachSmallFile() const
{
    void** it = smallFiles.begin();
    void** end = smallFiles.end();
    for (; it != end; ++it)
    {
        void* file = *it;
        if (file)
        {
            TESFile_RemoveFromOwnedIDMap(file);
            TESFile_ClearCompileIndex(file);
        }
    }
    return 1;
}
}   // namespace f4m_140121860

// @f4 0x140121930
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:342
namespace f4m_140121940 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140121940

// @f4 0x1401219f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:342
namespace f4m_140121a00 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_140121a00
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_3(HashTableHeader_140121a00* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140121a00

// @f4 0x140121a60
// BSTArray<TESForm *,BSTArrayHeapAllocator>::Insert<TESTopic *>   bstarray.inl:793
namespace f4m_140121a70 {
struct HeapPointerArray_140121a70 : BSTArrayHeapAllocator {
    BSTArrayBase count;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_Insert(HeapPointerArray_140121a70* array, uint32_t position, void* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    bool ok = BSTArrayBase_InsertUninitialized(&array->count, allocator, static_cast<void**>(array->data), array->capacity, position, sizeof(void*));
    if (ok) {
        void** target = static_cast<void**>(array->data) + position;
        if (target != 0)
            *target = value;
    }
    return ok;
}
}   // namespace f4m_140121a70

// @f4 0x140121ad0
// BSTArray<TESForm *,BSTArrayHeapAllocator>::Insert<TESWorldSpace *>   bstarray.inl:793
namespace f4m_140121ae0 {
struct PtrArray_140121ae0 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert_2(PtrArray_140121ae0* array, uint32_t index, void* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->data, array->capacity, index, sizeof(void*));
    if (inserted)
        new (&((void**)array->data)[index]) (void*)(value);
    return inserted;
}
}   // namespace f4m_140121ae0

// @f4 0x140121d80
// IsInArray<TESForm *,ArrayEqualFunctor<TESForm *,TESForm *>,BSScrapArrayAllocator,TESForm *>   bstarrayalg.h:305
namespace f4m_140121d90 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    void** entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

bool IsInArray_8(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace f4m_140121d90

// @f4 0x140121de0
// IsInArray<TESForm *,BSScrapArrayAllocator,TESForm *>   bstarrayalg.h:310
namespace f4m_140121df0 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool Contains(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder::Contains(void* const& item)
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
}   // namespace f4m_140121df0

// @f4 0x140122080
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TES   bstscattertable.h:962
namespace f4m_140122090 {
// src: modding community (BSTHashMap entry: a 32-bit key, the value, the chain link)
struct Entry_140122090
{
    uint32_t         key;   // 0x00
    uint32_t         unk04;
    uint64_t         value; // 0x08
    Entry_140122090* next;  // 0x10, NULL when the slot is free
};

void ScrapHeap_Deallocate(void* allocator, Entry_140122090* entries); // frees the entry block

// src: modding community (BSTHashMap)
struct HashMap_140122090
{
    void BSTScatterTableBase_KillTable_3(void (*visit)(uint32_t* key, uint64_t* value), bool freeMemory);

    uint32_t         unk00;
    uint32_t         capacity; // 0x04
    uint32_t         free;     // 0x08
    uint32_t         size;     // 0x0C
    uint64_t         unk10;
    void*            allocator; // 0x18
    Entry_140122090* entries;   // 0x20
};

// clear: runs the visitor on every used entry and frees the slots (and the entry block when asked).
void HashMap_140122090::BSTScatterTableBase_KillTable_3(void (*visit)(uint32_t* key, uint64_t* value), bool freeMemory)
{
    Entry_140122090* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                uint32_t key = entry->key;
                visit(&key, &entry->value);
                entry->next = NULL;
            }
            ++entry;
        }
        if (freeMemory)
        {
            ScrapHeap_Deallocate(allocator, entries);
            capacity = 0;
            entries = NULL;
        }
    }
    else
    {
        capacity = 0;
    }
    free = capacity;
    size = capacity;
}
}   // namespace f4m_140122090

// @f4 0x1401223a0
// BSResource::EntryBucketQueue<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,32>::Process<<lambda_356f30847d36d   bsresourceentryqueue.h:275
namespace f4m_1401223b0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry(sink->target, node, index);
    }
}
}   // namespace f4m_1401223b0

// @f4 0x1401224a0
// QuickSort<TESForm *,int __cdecl(TESForm *,TESForm *),BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_1401224b0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1401224b0

// @f4 0x140122660
// RemoveFirstEqual<TESForm *,ArrayEqualFunctor<TESForm *,TESForm *>,BSTArrayHeapAllocator,TESForm *>   bstarrayalg.h:409
namespace f4m_140122670 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_3(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_140122670

// @f4 0x140122700
// RemoveFirstEqual<TESForm *,BSTArrayHeapAllocator,TESForm *>   bstarrayalg.h:417
namespace f4m_140122710 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_4(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_140122710

// @f4 0x140122910
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:438
namespace f4m_140122920 {
struct ScatterEntry_140122920 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_140122920* next;

    ScatterEntry_140122920(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_140122920* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140122920;
extern ScatterEntry_140122920* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_140122920* table, ScatterEntry_140122920* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140122920 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140122920* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_140122920* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_140122920::InsertEntry(ScatterEntry_140122920* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140122920* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140122920(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140122920* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140122920* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_140122920* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140122920(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140122920), entry, sizeof(ScatterEntry_140122920));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140122920(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140122920

// @f4 0x140122a80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BS   bstscattertable.h:438
namespace f4m_140122a90 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_140122a90
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_140122a90* m_next;     // 10

	ScatterEntry_140122a90(const BSFixedString& a_key, void* const& a_value, ScatterEntry_140122a90* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_140122a90* a_entry, ScatterEntry_140122a90* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_140122a90
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_140122a90* m_eolPtr;   // 10

	ScatterEntry_140122a90* BSTScatterTableKernel_GetNewEntry_3(ScatterEntry_140122a90* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_140122a90* Find(ScatterEntry_140122a90* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_140122a90* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_2(ScatterEntry_140122a90* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_140122a90::BSTScatterTableKernel_SetAt_2(ScatterEntry_140122a90* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_140122a90* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_140122a90(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_140122a90* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_140122a90* freeEntry = BSTScatterTableKernel_GetNewEntry_3(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_140122a90* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_140122a90* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_140122a90), entry, sizeof(ScatterEntry_140122a90));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_140122a90

// @f4 0x140122bf0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:438
namespace f4m_140122c00 {
struct FixedStr_140122c00 {
    const void* pData;
};

struct StreamObj_140122c00 {
    virtual ~StreamObj_140122c00();
    uint32_t totalSize;
    volatile long refFlags;
};

struct StreamPtr_140122c00 {
    StreamObj_140122c00* ptr;

    __forceinline void Assign(const StreamPtr_140122c00& o) {
        StreamObj_140122c00* old = ptr;
        StreamObj_140122c00* np = o.ptr;
        if (np != old) {
            if (np) {
                long cur = np->refFlags;
                long prev;
                do {
                    prev = cur;
                    cur = _InterlockedCompareExchange(&np->refFlags, cur + 0x1000, cur);
                } while (cur != prev);
            }
            ptr = np;
            if (old) {
                long cur = old->refFlags;
                long prev;
                long nextVal;
                do {
                    prev = cur;
                    nextVal = cur - 0x1000;
                    cur = _InterlockedCompareExchange(&old->refFlags, nextVal, cur);
                } while (cur != prev);
                if ((nextVal & 0xFFFFF000) == 0) {
                    delete old;
                }
            }
        }
    }
};

struct ScatterEntry_140122c00;
struct ScatterTable_140122c00;

extern "C" void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_140122c00* dst, ScatterEntry_140122c00* next, const FixedStr_140122c00* key, const StreamPtr_140122c00* value);
extern ScatterEntry_140122c00* BSTScatterTableKernel_GetNewEntry_4(ScatterTable_140122c00* table, ScatterEntry_140122c00* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_140122c00 {
    FixedStr_140122c00 key;
    StreamPtr_140122c00 value;
    ScatterEntry_140122c00* next;
};

struct ScatterTable_140122c00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140122c00* sentinel;

    bool SetAt(ScatterEntry_140122c00* entries, uint32_t hash, const FixedStr_140122c00* key, const StreamPtr_140122c00* value);
};

// src: PC_PDB_2019 0x140122c00
bool ScatterTable_140122c00::SetAt(ScatterEntry_140122c00* entries, uint32_t hash, const FixedStr_140122c00* key, const StreamPtr_140122c00* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140122c00* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            BSTScatterTableKernel_ConstructEntry_2(entry, sentinel, key, value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140122c00* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140122c00* freeEntry = BSTScatterTableKernel_GetNewEntry_4(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_140122c00* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140122c00), entry, sizeof(ScatterEntry_140122c00));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_2(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140122c00

// @f4 0x140122e50
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TES   bstscattertable.h:1058
namespace f4m_140122e60 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_4(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_140122e60

// @f4 0x140122ee0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:1058
namespace f4m_140122ef0 {
struct TableEntry;
struct Value;

struct ScatterTable
{
    void* allocator;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;
    TableEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableBase_Rehash_4(ScatterTable* table);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, TableEntry* entries, uint32_t hash,
                   const uint64_t* key, const Value* value, bool* inserted);

void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t& key, const Value& value, bool* inserted)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, key, 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, hash, &key, &value, inserted))
    {
        BSTScatterTableBase_Rehash_4(table);
    }
}
}   // namespace f4m_140122ef0

// @f4 0x140123050
// BGSObjectInstanceT<TESObjectWEAP>::BGSObjectInstanceT<TESObjectWEAP>   bgsobjectinstance.h:63
namespace f4m_140123060 {
void BGSObjectInstance_ctor();

void *BGSObjectInstanceT_ctor(void *object) {
  BGSObjectInstance_ctor();
  return object;
}
}   // namespace f4m_140123060

// @f4 0x140123540
// BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *>::BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char co   bstscraphashmap.h:61
namespace f4m_140123550 {
extern const char DAT_1436d5500[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor(Entry* entry)
{
    entry->field_10 = DAT_1436d5500;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140123550

// @f4 0x1401236a0
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char    bsthashmap.h:151
namespace f4m_1401236b0 {
struct MemoryManager;
struct TableAllocator;
struct TableEntry;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const TableEntry DAT_1436d5500;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
TableAllocator* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

struct ScatterTable
{
    void* dispatch;
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const TableEntry* chainEnd;
    TableAllocator* allocator;
    TableEntry* volatile entries;
};

ScatterTable* BSTHashMapBase_ctor_2(ScatterTable* table)
{
    table->chainEnd = &DAT_1436d5500;
    table->capacity = 0;
    table->freeCount = 0;
    table->freeHint = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    table->allocator = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    table->entries = 0;
    return table;
}
}   // namespace f4m_1401236b0

// @f4 0x140123840
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TES   bstscattertable.h:1004
namespace f4m_140123850 {
extern const char DAT_1436d5500[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_2(Entry* entry)
{
    entry->field_10 = DAT_1436d5500;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140123850

// @f4 0x140123b00
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatte   bstscraphashmap.h:32
namespace f4m_140123b10 {
struct NodePool;

struct Object
{
    void* unknown000;
};

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(NodePool* pool);

Object* BSTScatterTableScrapAllocator_ctor(Object* object)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    object->unknown000 = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return object;
}
}   // namespace f4m_140123b10

// @f4 0x140123b40
// BSTScrapHashMap<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *>::BSTScrapHashMap<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *>   bstscraphashmap.h:81
namespace f4m_140123b50 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1436d5500;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_ctor(InitObject* self)
{
    self->vtable = &DAT_1436d5500;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140123b50

// @f4 0x140124050
// `anonymous namespace'::InitJL::InitJL   tesdatahandler.cpp:436
namespace f4m_140124060 {
uint64_t BSJobs_JobList_ctor(uint64_t, uint64_t, uint8_t, uint32_t, uint32_t, uint32_t, uint8_t, uint64_t, uint8_t);

uint64_t InitJL_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    BSJobs_JobList_ctor(arg1, arg2, 1, 4, 0x800, 8, 0, 0, 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    return arg1;
}
}   // namespace f4m_140124060

// @f4 0x1401241b0
// ProjectileLaunchData::ProjectileLaunchData   projectile.h:207
#pragma push_macro("ProjectileLaunchData_1401241c0")
namespace f4m_1401241c0 {
// addr: 0x1401241c0
// src: reasoned from PC_PDB_2019 0x1401241c0

#define ProjectileLaunchData_1401241c0 ProjectileLaunchData

class AlchemyItem;
class BGSProjectile;
class CombatController;
class MagicItem;
class TBO_InstanceData;
class TESAmmo;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void* BGSObjectInstance_ctor(void* self, TESForm*, TBO_InstanceData*);

struct NP_1401241c0 { float unk00; float unk04; float unk08; NP_1401241c0(){unk00=NiPoint3_ZERO;unk04=DAT_145c08da4;unk08=DAT_145c08da8;} };

class ProjectileLaunchData_1401241c0
{
public:
    ProjectileLaunchData_1401241c0();

    NP_1401241c0 Origin;   // 00 NiPoint3
    NP_1401241c0 ContactNormal;   // 0C NiPoint3
    BGSProjectile* pProjectileBase;   // 18
    TESObjectREFR* pShooter;   // 20
    CombatController* pShooterCombatController;   // 28
    uint8_t FromWeapon[0x10];   // 30 BGSObjectInstanceT<TESObjectWEAP>
    TESAmmo* pFromAmmo;   // 40
    struct { uint32_t unk00; } EquipIndex;   // 48 BGSEquipIndex
    float fZAngle;   // 4C
    float fXAngle;   // 50
    float fYAngle;   // 54
    TESObjectREFR* pHomingTarget;   // 58
    TESObjectCELL* pParentCell;   // 60
    MagicItem* pSpell;   // 68
    struct { uint32_t unk00; uint8_t pad04[0x4]; } eCastingSource;   // 70 MagicSystem::CastingSource
    AlchemyItem* pPoison;   // 78
    int iArea;   // 80
    float fPower;   // 84
    float fScale;   // 88
    float fConeOfFireRadiusMult;   // 8C
    struct { uint32_t unk00; } eTargetLimb;   // 90 BGSBodyPartDefs::LIMB_ENUM
    bool bAlwaysHit;   // 94
    bool bNoDamageOutsideCombat;   // 95
    bool bAutoAim;   // 96
    bool bUseOrigin;   // 97
    bool bDeferInitialization;   // 98
    bool bTracer;   // 99
    bool bForceConeOfFire;   // 9A
    bool bIntentionalMiss;   // 9B
    bool bAllow3D;   // 9C
    bool bPenetrates;   // 9D
    bool bIgnoreNearCollisions;   // 9E
};

ProjectileLaunchData_1401241c0::ProjectileLaunchData_1401241c0()
    : Origin(), ContactNormal()
{
    pProjectileBase = 0;
    pShooter = 0;
    pShooterCombatController = 0;
    BGSObjectInstance_ctor(&FromWeapon, 0, 0);
    pFromAmmo = 0;
    EquipIndex.unk00 = (uint32_t)0xffffffff;
    fZAngle = 0.0f;
    fXAngle = 0.0f;
    fYAngle = 0.0f;
    pHomingTarget = 0;
    pParentCell = 0;
    pSpell = 0;
    eCastingSource.unk00 = (uint32_t)0x4;
    pPoison = 0;
    iArea = 0;
    fPower = 1.0f;
    fScale = 1.0f;
    fConeOfFireRadiusMult = 1.0f;
    eTargetLimb.unk00 = (uint32_t)0xffffffff;
    bAlwaysHit = false;
    bNoDamageOutsideCombat = false;
    bAutoAim = false;
    bUseOrigin = false;
    bDeferInitialization = false;
    bTracer = false;
    bForceConeOfFire = false;
    bIntentionalMiss = false;
    bAllow3D = true;
    bPenetrates = false;
    bIgnoreNearCollisions = false;
}
}   // namespace f4m_1401241c0
#pragma pop_macro("ProjectileLaunchData_1401241c0")

// @f4 0x1401243a0
// BSScrapArray<NavMesh *>::~BSScrapArray<NavMesh *>
namespace f4m_1401243b0 {
struct NavMesh;  // NavMesh
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<NavMesh*, BSScrapArrayAllocator>
struct NavMeshPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NavMeshPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1401243b0

// @f4 0x1401243d0
// BSScrapArray<TESFile *>::~BSScrapArray<TESFile *>
namespace f4m_1401243e0 {
struct TESFile;  // TESFile
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESFile*, BSScrapArrayAllocator>
struct TESFilePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESFilePtrArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1401243e0

// @f4 0x140124400
// BSScrapArray<TESForm *>::~BSScrapArray<TESForm *>
namespace f4m_140124410 {
struct TESForm;  // TESForm
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESForm*, BSScrapArrayAllocator>
struct TESFormPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_3();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESFormPtrArrayScrap::BSScrapArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140124410

// @f4 0x140124430
// BSScrapArray<TESObjectWEAP *>::~BSScrapArray<TESObjectWEAP *>
namespace f4m_140124440 {
struct TESObjectWEAP;  // TESObjectWEAP
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESObjectWEAP*, BSScrapArrayAllocator>
struct TESObjectWEAPPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_4();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectWEAPPtrArrayScrap::BSScrapArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140124440

// @f4 0x140124860
// BSTEventSource<BGSHotloadCompletedEvent>::~BSTEventSource<BGSHotloadCompletedEvent>
namespace f4m_140124870 {
void BSTArrayHeapAllocator_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* size);
void BSTArrayHeapAllocator_dtor(void* arr);

struct ArrayAlloc {  // src: reasoned
    void* data;
    uint32_t capacity;
};

struct SubArray {  // src: reasoned
    ArrayAlloc alloc;
    uint32_t count;

    ~SubArray() {
        if (alloc.data) {
            BSTArrayHeapAllocator_Deallocate(&alloc);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Container {  // src: reasoned
    uint64_t unk00;
    SubArray arr1;
    SubArray arr2;
    SubArray arr3;

    void BSTEventSource_dtor();  // src: reasoned
};

void Container::BSTEventSource_dtor() {
    arr3.~SubArray();
    arr2.~SubArray();
    arr1.~SubArray();
}
}   // namespace f4m_140124870

// @f4 0x140124a50
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TES   bstscattertable.h:1024
namespace f4m_140124a60 {
struct MapEntry_140124a60
{
    uint32_t key;                   
    uint32_t unk04;                 
    uint64_t value;                 
    uint64_t unk10;                 
};

struct HashMap_140124a60
{
    uint32_t unk00;                 
    uint32_t count;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint32_t unk10;                 
    uint32_t unk14;                 
    void* allocator;                
    MapEntry_140124a60* buckets;    
};

void BSTScatterTableKernel_NoOpFunctor_2(uint32_t* key, uint64_t* value);
void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_dtor_2(HashMap_140124a60* map)
{
    MapEntry_140124a60* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->unk10 != 0) {
                    uint32_t key = entry->key;
                    BSTScatterTableKernel_NoOpFunctor_2(&key, &entry->value);
                    entry->unk10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_140124a60

// @f4 0x140124c70
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage> >::~BSTScatterTableScrapAllocator<BSTScatt   bstscraphashmap.h:33
namespace f4m_140124c80 {
// Does nothing (an empty override or callback).
void BSTScatterTableScrapAllocator_dtor()
{
}
}   // namespace f4m_140124c80

// @f4 0x140124c80
// BSTScrapHashMap<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *>::~BSTScrapHashMap<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *>   bstscraphashmap.h:88
namespace f4m_140124c90 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_2(void*);

void BSTScrapHashMap_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor_2(&apArg1->m8);
}
}   // namespace f4m_140124c90

// @f4 0x140124d40
// NiTList<TESForm *>::~NiTList<TESForm *>
namespace f4m_140124d50 {
extern "C" void NiTPointerListBase_RemoveAll(void* self);
// src: PC_PDB_2019 0x140124d50
void NiTList_dtor(void* self) { NiTPointerListBase_RemoveAll(self); }
}   // namespace f4m_140124d50

// @f4 0x140124db0
// std::unique_ptr<`anonymous namespace'::InitJL,std::default_delete<`anonymous namespace'::InitJL> >::~unique_ptr<`anonymous namespace'::InitJL,std::default_delete<`anonymous namespace'::InitJL> >   memory:1398
namespace f4m_140124dc0 {
struct MemoryManager;
struct OwnedObject;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSJobs_JobList_dtor(OwnedObject* object);

// Owning pointer to a heap object (destroys and frees it when the holder goes away).
struct OwnedObjectHolder
{
    OwnedObject* object;

    void std_unique_ptr_dtor();
};

// Destroys the held object and returns its memory to the game heap.
void OwnedObjectHolder::std_unique_ptr_dtor()
{
    OwnedObject* held = object;
    if (held)
    {
        BSJobs_JobList_dtor(held);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, held, false);
    }
}
}   // namespace f4m_140124dc0

// @f4 0x140124e50
// BGSStoryManagerBranchNode::~BGSStoryManagerBranchNode   bgsstorymanagerbranchnode.h:23
namespace f4m_140124e60 {
struct HeapArray_140124e60
{
    BSTArrayHeapAllocator allocator;   
    BSTArrayBase base;                 
};

struct StoryNode_140124e60
{
    void* vtable;                      
    uint8_t unk08[0x38];               
    void* unk40;                       
    HeapArray_140124e60 data;          
};

extern void* DAT_142c569c8[];
extern void* DAT_142c56748[];

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BGSStoryManagerNodeBase_ClearData(StoryNode_140124e60* node);
void TESCondition_dtor(void* item);
void TESForm_dtor(StoryNode_140124e60* node);

static inline void ClearArray_140124e60(HeapArray_140124e60* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}

void BGSStoryManagerBranchNode_dtor(StoryNode_140124e60* node)
{
    node->vtable = DAT_142c569c8;
    ClearArray_140124e60(&node->data);
    ClearArray_140124e60(&node->data);
    BSTArrayBase_dtor(&node->data.base);
    BSTArrayHeapAllocator_dtor(&node->data.allocator);
    node->vtable = DAT_142c56748;
    BGSStoryManagerNodeBase_ClearData(node);
    TESCondition_dtor(&node->unk40);
    TESForm_dtor(node);
}
}   // namespace f4m_140124e60

// @f4 0x140124f70
// NEW_REFR_DATA::~NEW_REFR_DATA
namespace f4m_140124f80 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct Record_140080790
{
    volatile long refCount;     // 0x00
    char data[0x3c];

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }
};

void ClearEmbeddedList(Record_140080790* record);

class Owner_140124f80
{
public:
    void NEW_REFR_DATA_dtor();

    char pad00[0x50];
    Record_140080790* record;   // 0x50
};

void Owner_140124f80::NEW_REFR_DATA_dtor()
{
    Record_140080790* r = record;
    if (r && _InterlockedDecrement(&r->refCount) == 0)
    {
        ClearEmbeddedList(r);
        delete r;
    }
}
}   // namespace f4m_140124f80

// @f4 0x140125070
// TESObjectREFR::operator new   tesobjectrefr.h:389
namespace f4m_140125080 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* TESObjectREFR_op_new(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_140125080

// @f4 0x1401252c0
// NiPointer<PlayerCharacter>::operator=   nismartpointer.h:155
namespace f4m_1401252d0 {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* NiPointer_op_assign(RefObject* rhs);
};

PtrHolder* PtrHolder::NiPointer_op_assign(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace f4m_1401252d0

// @f4 0x140125390
// std::unique_ptr<`anonymous namespace'::InitJL,std::default_delete<`anonymous namespace'::InitJL> >::operator=   memory:1310
namespace f4m_1401253a0 {
extern "C" void BSJobs_JobList_dtor(void* ptr);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct FUN_1401253a0_Struct {
    void* ptr;
};

extern "C" FUN_1401253a0_Struct* std_unique_ptr_op_assign(FUN_1401253a0_Struct* self)
{
    void* ptr = self->ptr;
    if (ptr != nullptr) {
        BSJobs_JobList_dtor(ptr);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
        self->ptr = nullptr;
    }
    return self;
}
}   // namespace f4m_1401253a0

// @f4 0x140125900
// std::default_delete<`anonymous namespace'::InitJL>::operator()   memory:1149
namespace f4m_140125910 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSJobs_JobList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void std_default_delete_op_call(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSJobs_JobList_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_140125910

// @f4 0x140125970
// BarterFindFunctor::operator()   tesdatahandler.cpp:11275
namespace f4m_140125980 {
// addr: 0x140125980
// src: reasoned; PC_PDB_2019 0x140125980 (BarterFindFunctor::operator())

struct TESBoundObject_140125980;

struct ObjectRefHandle_140125980 {
    uint32_t iBits;
    bool operator==(const ObjectRefHandle_140125980& rhs) const { return iBits == rhs.iBits; }
};

// null handle value
extern uint32_t BSUntypedPointerHandle_hNull;

struct ExtraDataList_140125980 {
    // ExtraDataList::GetOriginalReference
    ObjectRefHandle_140125980 ExtraDataList_GetOriginalReference() const;
};

struct TESObjectREFR_140125980 {
    uint8_t pad00[0xe0];
    TESBoundObject_140125980* objectReference;
    // TESObjectREFR::GetHandle
    ObjectRefHandle_140125980 TESObjectREFR_GetHandle();
};

enum ForEachResult_140125980 {
    kStop_140125980 = 0,
    kContinue_140125980 = 1
};

struct Stack_140125980 {
    uint8_t pad00[0x10];
    Stack_140125980* nextStack;
    ExtraDataList_140125980* extra;
};

struct BGSInventoryItem_140125980 {
    TESBoundObject_140125980* object;
    Stack_140125980* stackData;
};

struct BarterFindFunctor_140125980 {
    TESObjectREFR_140125980& rRef;
    bool bFound;
    ObjectRefHandle_140125980 hOriginal;

    bool Matches(Stack_140125980* pStack)
    {
        while (pStack) {
            hOriginal = pStack->extra->ExtraDataList_GetOriginalReference();
            pStack = pStack->nextStack;
            if (hOriginal.iBits == BSUntypedPointerHandle_hNull) continue;
            break;
        }
        ObjectRefHandle_140125980 hCopy = hOriginal;
        return hCopy == rRef.TESObjectREFR_GetHandle();
    }
    ForEachResult_140125980 BarterFindFunctor_op_call(const BGSInventoryItem_140125980& arItem);
};

ForEachResult_140125980 BarterFindFunctor_140125980::BarterFindFunctor_op_call(const BGSInventoryItem_140125980& arItem)
{
    bFound = arItem.object == rRef.objectReference && Matches(arItem.stackData);
    return bFound ? kStop_140125980 : kContinue_140125980;
}
}   // namespace f4m_140125980

// @f4 0x140125a00
// BarterFindFunctor::operator()   tesdatahandler.cpp:11263
namespace f4m_140125a10 {
extern const uint32_t *ExtraDataList_GetOriginalReference(void *object, uint32_t *handle);
extern uint32_t BSUntypedPointerHandle_hNull;

// src: reasoned capture of a resolved handle and test for the invalid sentinel.
uint32_t StoreResolvedObjectHandle(void *capture, void *object) {
  uint32_t handle;
  uint32_t value = *ExtraDataList_GetOriginalReference(object, &handle);
  *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(capture) + 0xC) = value;
  return value == BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_140125a10

// @f4 0x140125a30
// `anonymous namespace'::FormAdder::operator()   tesdatahandler.cpp:9251
namespace f4m_140125a40 {
extern void* DAT_1458cf080;
void TESDataHandler_AddFormToDataHandler(void*);

int FormAdder_op_call()
{
    TESDataHandler_AddFormToDataHandler(DAT_1458cf080);
    return 1;
}
}   // namespace f4m_140125a40

// @f4 0x140125a70
// `anonymous namespace'::ObstacleAdder::operator()   tesdatahandler.cpp:5063
namespace f4m_140125a80 {
void TESObjectCELL_AddObstaclesAndDoors(void*, void*);

int ObstacleAdder_op_call(void* apArg1, void* apArg2)
{
    TESObjectCELL_AddObstaclesAndDoors(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_140125a80

// @f4 0x140125a90
// `anonymous namespace'::ObstacleRemover::operator()   tesdatahandler.cpp:5069
namespace f4m_140125aa0 {
void TESObjectCELL_RemoveObstaclesAndDoors(void*, void*);

int ObstacleRemover_op_call(void* apArg1, void* apArg2)
{
    TESObjectCELL_RemoveObstaclesAndDoors(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_140125aa0

// @f4 0x140125b10
// BSTEventSink<BSResource::Archive2::ClearRegistryEvent>::`scalar deleting destructor'
namespace f4m_140125b20 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c57290;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c57290;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140125b20

// @f4 0x140125bb0
// BSTEventSink<BSResource::Archive2::RegisteredEvent>::`scalar deleting destructor'
namespace f4m_140125bc0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c56428;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor_3(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c56428;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140125bc0

// @f4 0x140125ca0
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140125cb0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, char*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry::BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140125cb0

// @f4 0x140126020
// `anonymous namespace'::ArchiveClearRegistrationListener::`scalar deleting destructor'
namespace f4m_140126030 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c57290;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ArchiveClearRegistrationListener_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c57290;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140126030

// @f4 0x140126070
// TESDataHandler::ArchiveRegistrationListener::`scalar deleting destructor'
namespace f4m_140126080 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c56428;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESDataHandler_ArchiveRegistrationListener_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c56428;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140126080

// @f4 0x1401260c0
// BGSCameraPathManager::`scalar deleting destructor'
namespace f4m_1401260d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSCameraPathManager_dtor(void* object);

void* BGSCameraPathManager_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BGSCameraPathManager_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1401260d0

// @f4 0x1401261e0
// BGSStoryManagerBranchNode::`scalar deleting destructor'
namespace f4m_1401261f0 {
class BGSStoryManagerBranchNode {
public:
    void* BGSStoryManagerBranchNode_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSStoryManagerBranchNode_dtor(void* object);

void* BGSStoryManagerBranchNode::BGSStoryManagerBranchNode_scalar_deleting_destructor(unsigned int flags)
{
    BGSStoryManagerBranchNode_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1401261f0

// @f4 0x140126370
// `anonymous namespace'::InitJL::`scalar deleting destructor'
namespace f4m_140126380 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSJobs_JobList_dtor(void* object);

void* InitJL_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BSJobs_JobList_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140126380

// @f4 0x1401263d0
// TESDataHandler::PSGRegistrationListener::`scalar deleting destructor'
namespace f4m_1401263e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c56458;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESDataHandler_PSGRegistrationListener_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c56458;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401263e0

// @f4 0x140126420
// TESFile::`scalar deleting destructor'
namespace f4m_140126430 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void TESFile_dtor(void* object);

void* TESFile_scalar_deleting_destructor(void* object, unsigned int flags)
{
    TESFile_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140126430

// @f4 0x1401264f0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquir   bsresourceentrycache.h:167
namespace f4m_140126500 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_140126500

// @f4 0x140126a10
// BSSimpleList<TESFile *>::AddHead   bssimplelist.inl:93
namespace f4m_140126a20 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140126a20

// @f4 0x140126ab0
// BSSimpleList<TESRegion *>::AddHead   bssimplelist.inl:93
namespace f4m_140126ac0 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead_2(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140126ac0

// @f4 0x140126d90
// BSSimpleList<TESFile *>::AddTail   bssimplelist.inl:237
namespace f4m_140126da0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode140126da0 {
    explicit ListNode140126da0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode140126da0* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode140126da0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode140126da0::BSSimpleList_AddTail(void* const& value, ListNode140126da0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode140126da0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode140126da0), 0, false);
        node->next = memory ? new (memory) ListNode140126da0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_140126da0

// @f4 0x140127210
// BSstristr   bsstring.h:223
namespace f4m_140127220 {
char* BSstristr(char* apString1, const char* apString2);

// src: PC_PDB_2019 0x140127220
char* BSstristr(char* apString1, const char* apString2) {
    int iLength1 = static_cast<int>(strlen(apString1));
    int iLength2 = static_cast<int>(strlen(apString2));
    for (int i = 0; i < iLength1 - iLength2 + 1; ++i) {
        int j;
        for (j = 0; j < iLength2; ++j) {
            if (tolower(apString1[i + j]) != tolower(apString2[j]))
                break;
        }
        if (j == iLength2)
            return apString1 + i;
    }
    return 0;
}
}   // namespace f4m_140127220

// @f4 0x140127740
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Clear   bsresourceentrycache.h:756
namespace f4m_140127750 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_140127750

// @f4 0x140127800
// TESFileCollection::Clear   tesfile.h:755
namespace f4m_140127810 {
struct HeapArray_140127810 : BSTArrayHeapAllocator, BSTArrayBase { void Clear() { if (data) { Deallocate(); size = 0; } } };
struct ArrayPair_140127810 { HeapArray_140127810 first; HeapArray_140127810 second; void Clear(); };
void ArrayPair_140127810::Clear() { first.Clear(); second.Clear(); }
}   // namespace f4m_140127810

// @f4 0x140127910
// BGSRelationship::ClearRelationshipMap   bgsrelationship.h:143
namespace f4m_140127920 {
// addr: 0x140127920
// src: public PDB name BGSRelationship::ClearRelationshipMap, PC_PDB_2019 0x140127920

struct RelationshipEntry_140127920 {
    void* key;
    void* value;
    RelationshipEntry_140127920* next;
};

struct RelationshipMap_140127920 {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    void* sentinel;
    void* pad20;
    RelationshipEntry_140127920* entries;
};

extern RelationshipMap_140127920 BGSRelationship_RelationshipMap;
extern void BSTScatterTableKernel_NoOpFunctor_3(RelationshipEntry_140127920* entry, void** value);

void BGSRelationship_ClearRelationshipMap()
{
    RelationshipEntry_140127920* entry = BGSRelationship_RelationshipMap.entries;
    if (entry) {
        uint32_t count = BGSRelationship_RelationshipMap.capacity;
        while (count) {
            --count;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
    } else {
        BGSRelationship_RelationshipMap.capacity = 0;
    }
    BGSRelationship_RelationshipMap.free = BGSRelationship_RelationshipMap.capacity;
    BGSRelationship_RelationshipMap.good = BGSRelationship_RelationshipMap.capacity;
}
}   // namespace f4m_140127920

// @f4 0x1401279b0
// BSLensFlareSpriteRenderData::ClearTexture   bsimagespaceshaderlensflare.h:90
namespace f4m_1401279c0 {
extern "C" void BSResource_RHandleType_op_assign(void* self, uint32_t value);

struct RefCounted_1401279c0 {
    virtual void unused0();
    virtual void Release();
    long refCount;
};

struct Object_1401279c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    RefCounted_1401279c0* unk48;
};

extern "C" void BSLensFlareSpriteRenderData_ClearTexture(Object_1401279c0* self)
{
    RefCounted_1401279c0* ptr = self->unk48;
    if (ptr != nullptr) {
        self->unk48 = nullptr;
        if (_InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Release();
        }
    }
    BSResource_RHandleType_op_assign(&self->unk40, 0);
}
}   // namespace f4m_1401279c0

// @f4 0x140127fc0
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::Destroy   bspointerhandlemanager.h:338
namespace f4m_140127fd0 {
// Handle table entry: 16 bytes. The first word chains the free entries in bits 0-20, holds
// the generation of the handle that owns the entry in bits 21-25 and an in-use bit.
struct HandleEntry_140127fd0
{
    union
    {
        struct
        {
            uint32_t index : 21;
            uint32_t generation : 5;
            uint32_t allocated : 1;
            uint32_t reserved : 5;
        };
        uint32_t packed;
    };
    uint32_t unk04;     // 04
    void* object;       // 08
};

// Object a handle refers to: a virtual interface and a reference count word.
class HandleObject_140127fd0
{
public:
    virtual void unk00();
    virtual void unk08();

    long refcount;  // 08
};

// The table the handles index into.
struct HandleTable_140127fd0
{
    volatile uint32_t lastFreed;        // 00
    volatile uint32_t freeListHead;     // 04
    BSSpinLock lock;            // 08
    HandleEntry_140127fd0 entries[1];     // 10
};

extern HandleTable_140127fd0 BSPointerHandleManager_iFreeListHead;

void BSReadWriteLock_LockForWrite(BSSpinLock* lock);
void BSReadWriteLock_UnlockWrite(BSSpinLock* lock);

void BSPointerHandleManagerInterface_Destroy(uint32_t* handle)
{
    if (*handle == 0)
        return;

    BSReadWriteLock_LockForWrite(&BSPointerHandleManager_iFreeListHead.lock);

    uint32_t id = *handle;
    uint32_t index = id & 0x1FFFFF;
    HandleEntry_140127fd0* entry = &BSPointerHandleManager_iFreeListHead.entries[index];

    uint32_t packed = entry->packed;
    if ((packed & 0x04000000) != 0 && ((packed ^ id) & 0x03E00000) == 0)
    {
        HandleObject_140127fd0* first = (HandleObject_140127fd0*)entry->object;
        entry->packed = packed & ~0x04000000u;
        first->refcount &= 0x3FF;

        HandleObject_140127fd0* object = (HandleObject_140127fd0*)entry->object;
        if (object != 0)
        {
            entry->object = 0;
            if ((_InterlockedDecrement(&object->refcount) & 0x3FF) == 0)
                object->unk08();
        }

        uint32_t head = BSPointerHandleManager_iFreeListHead.freeListHead;
        if (head == 0xFFFFFFFF)
        {
            BSPointerHandleManager_iFreeListHead.lastFreed = index;
        }
        else
        {
            BSPointerHandleManager_iFreeListHead.entries[BSPointerHandleManager_iFreeListHead.freeListHead].index = index;
        }

        entry->index = index;
        BSPointerHandleManager_iFreeListHead.freeListHead = index;
    }

    BSReadWriteLock_UnlockWrite(&BSPointerHandleManager_iFreeListHead.lock);
}
}   // namespace f4m_140127fd0

// @f4 0x140128280
// `anonymous namespace'::InitJL::DoCopyPhasesAndActions   tesdatahandler.cpp:564
namespace f4m_140128290 {
// addr: 0x140128290
// src: reasoned name

struct SceneBase140128290 {
    char pad[1];
};

struct BGSScene : public SceneBase140128290 {
    void CopyInheritedPhasesAndActions();
};

struct InitJLPhaseList140128290 {
    char pad_0000[0xc38];
    BGSScene** items;
    char pad_0c40[0x8];
    uint32_t count;
};

struct InitJLState140128290 {
    char pad_0000[0x8];
    InitJLPhaseList140128290* phases;
};

extern InitJLState140128290* DAT_1458d31b0;

void InitJL_DoCopyPhasesAndActions(void*)
{
    InitJLPhaseList140128290* list = DAT_1458d31b0->phases;
    BGSScene** cur = nullptr;
    if (list->count) cur = list->items;
    BGSScene** end = nullptr;
    if (list->count) {
        end = list->items;
        end = end + list->count;
    }
    for (; cur != end; cur++) {
        if (*cur != nullptr) {
            (*cur)->CopyInheritedPhasesAndActions();
        }
    }
}
}   // namespace f4m_140128290

// @f4 0x1401282e0
// `anonymous namespace'::InitJL::DoExtInit   tesdatahandler.cpp:604
namespace f4m_1401282f0 {
// src: PC_PDB_2019 0x140152bc0
class TESForm {
public:
    void InitItem();
};

// src: PC_PDB_2019 0x1404969b0
class TESWorldSpace {
public:
    static void PutAllFullLODRefsInSky();
};

// src: reasoned from the form array iterator and contiguous pointer storage
class FormIterator {
public:
    FormIterator() : entry(nullptr) {}
    explicit FormIterator(TESForm* const* entry) : entry(entry) {}

    FormIterator& operator++()
    {
        ++entry;
        return *this;
    }

    FormIterator& operator+=(uint32_t count)
    {
        entry += count;
        return *this;
    }

    bool operator!=(const FormIterator& other) const { return entry != other.entry; }
    TESForm* const& operator*() const { return *entry; }

private:
    TESForm* const* entry;
};

// src: reasoned from the allocator and count fields of the form arrays
struct FormArray : BSTArrayHeapAllocator, BSTArrayBase {
    FormIterator begin() const
    {
        FormIterator result;
        if (size)
            result = FormIterator(static_cast<TESForm* const*>(data));
        return result;
    }

    FormIterator end() const
    {
        FormIterator result;
        if (size)
            result = FormIterator(static_cast<TESForm* const*>(data) + size);
        return result;
    }
};

// src: reasoned from the worldspace form type and the data handler's form table
struct TESObjectList; // src: TESDataHandler::ConstructObjectList

struct TESDataHandler {
    enum { kWorldSpace = 0x4A }; // src: RTTI for the worldspace form factory

    bool singletonInitialized;
    BSSpinLock eventLock;
    FormArray eventSinks;
    FormArray pendingRegistrations;
    FormArray pendingUnregistrations;
    bool notifyingSinks;
    TESObjectList* objectList;
    FormArray formArrays[kWorldSpace + 1];
};

namespace {
// src: PC_PDB_2019 0x1401282f0
class InitJL {
public:
    static void DoExtInit(void*);

    void* jobList; // src: reasoned from the initialization job context
    TESDataHandler* dataHandler;
};
}

extern std::unique_ptr<InitJL> DAT_1458d31b0; // src: spInitJL

namespace {
// src: PC_PDB_2019 0x1401282f0
void InitJL::DoExtInit(void*)
{
    const FormArray& forms = DAT_1458d31b0->dataHandler->formArrays[TESDataHandler::kWorldSpace];
    for (TESForm* form : forms) {
        if (form)
            form->InitItem();
    }
    return TESWorldSpace::PutAllFullLODRefsInSky();
}
}
}   // namespace f4m_1401282f0

// @f4 0x140128340
// `anonymous namespace'::InitJL::DoGetNVInfoMap   tesdatahandler.cpp:587
namespace f4m_140128350 {
extern void* tes_f;

void* TES_GetNavMeshInfoMap(void*);
void TESForm_InitItem(void*);

void InitJL_DoGetNVInfoMap()
{
    TESForm_InitItem(TES_GetNavMeshInfoMap(tes_f));
}
}   // namespace f4m_140128350

// @f4 0x140128360
// `anonymous namespace'::InitJL::DoInitAV   tesdatahandler.cpp:573
namespace f4m_140128370 {
// Same code as 0x14019c020 (matched). Original name unknown.
void ActorValue_InitializeActorValues();

void InitJL_DoInitAV_2(void)
{
    ActorValue_InitializeActorValues();
    return;
}
}   // namespace f4m_140128370

// @f4 0x140128370
// `anonymous namespace'::InitJL::DoInitStoryNodes   tesdatahandler.cpp:577
namespace f4m_140128380 {
// src: PC_PDB_2019 0x140128380 (Shared/FileIO/TESDataHandler.cpp)

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced to the iteration used here)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        T* p = 0;
        if (size)
            p = (T*)data;
        return p;
    }

    T* end() { return !size ? 0 : (T*)data + size; }

    template <class F>
    void ForEach(F& aFunctor)
    {
        for (T* it = begin(), *last = end(); it != last; ++it)
            aFunctor(*it);
    }
};

// src: PC_PDB_2019
class TESForm
{
public:
    void InitItem();
};

class BGSStoryManagerBranchNode : public TESForm {};
class BGSStoryManagerQuestNode : public TESForm {};
class BGSStoryManagerEventNode : public TESForm {};

// src: PC_PDB_2019 (TESDataHandler, reduced to the story manager node arrays)
class TESDataHandler
{
public:
    char m_unk000[0xb48];
    BSTArray<BGSStoryManagerBranchNode*> BranchNodes;   // b48 (form type array)
    BSTArray<BGSStoryManagerQuestNode*> QuestNodes;     // b60
    BSTArray<BGSStoryManagerEventNode*> EventNodes;     // b78
};

namespace
{
    // calls InitItem on every form it is given  (reasoned name)
    struct InitItemFunctor
    {
        void operator()(TESForm* apForm)
        {
            if (apForm)
                apForm->InitItem();
        }
    };

    // src: PC_PDB_2019
    class InitJL
    {
    public:
        static void DoInitStoryNodes(void* apData);

        void* pJobList;                    // 00 (reasoned name)
        TESDataHandler* pDataHandler;      // 08 (reasoned name)
    };
}

extern std::unique_ptr<InitJL> DAT_1458d31b0;   // InitJL::spInitJL

void InitJL::DoInitStoryNodes(void* apData)
{
    InitItemFunctor functor;
    DAT_1458d31b0->pDataHandler->BranchNodes.ForEach(functor);
    DAT_1458d31b0->pDataHandler->QuestNodes.ForEach(functor);
    DAT_1458d31b0->pDataHandler->EventNodes.ForEach(functor);
}
}   // namespace f4m_140128380

// @f4 0x140128470
// `anonymous namespace'::InitJL::DoInits   tesdatahandler.cpp:552
namespace f4m_140128480 {
void TESForm_InitItem(void* object);

struct Slot_140128480
{
    char pad00[0x68];
    void** data;                // 0x68
    char pad70[0x8];
    uint32_t size;              // 0x78
    char pad7c[0x4];

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct Manager_140128480
{
    char pad00[0x8];
    char* slots;                // 0x08
};

extern Manager_140128480* DAT_1458d31b0;

void InitJL_DoInits(int index)
{
    Slot_140128480* slot = (Slot_140128480*)(DAT_1458d31b0->slots + (int64_t)index * 0x18);
    void** it = slot->begin();
    void** last = slot->end();
    for (; it != last; ++it)
    {
        if (*it)
            TESForm_InitItem(*it);
    }
}
}   // namespace f4m_140128480

// @f4 0x1401284e0
// `anonymous namespace'::InitJL::DoIntInit   tesdatahandler.cpp:616
namespace f4m_1401284f0 {
struct Object2;

struct Object2
{
    uint8_t pad0[0xf60];
    void* mf60;
    uint8_t padf68[0x2];
    uint16_t mf6a;
};

struct StackObj20
{
    void* m0;
    void* m8;
    void* m10;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
};

extern unsigned char DAT_142c56c68[];
extern uint8_t* DAT_1458d31b0;
void* TESObjectCELL_InitItem(void*, void*);
void* BGSLoadFormData_ctor(void*);
void* BGSLoadGameBuffer_ctor(void*);
void* BGSLoadGameBuffer_dtor(void*);
void* ScrapHeap_Deallocate(void*, void*);

void InitJL_DoIntInit()
{
    StackObj20 tmp;
    unsigned char tmp2[40];
    BGSLoadGameBuffer_ctor(&tmp);
    BGSLoadFormData_ctor(tmp2);
    tmp.m0 = (void*)DAT_142c56c68;
    Object2* value8 = (Object2*)(*((uint64_t*)DAT_1458d31b0 + 1));
    int count = value8->mf6a;
    if (count != 0)
    {
        Object2* value4 = value8;
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)count;
        do
        {
            if ((*(void**)((uint8_t*)value4->mf60 + cur)) != 0)
            {
                TESObjectCELL_InitItem((*(void**)((uint8_t*)value4->mf60 + cur)), &tmp);
            }
            cur = cur + 8;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    ScrapHeap_Deallocate(tmp.m10, tmp.m8);
    tmp.m8 = 0;
    tmp.m10 = 0;
    tmp.m18 = 0;
    tmp.m20 = 0;
    BGSLoadGameBuffer_dtor(&tmp);
}
}   // namespace f4m_1401284f0

// @f4 0x1401285b0
// `anonymous namespace'::InitJL::DoIt   tesdatahandler.cpp:521
namespace f4m_1401285c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_1458d31b0;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSJobs_JobList_dtor(void*);
void BSJobs_JobList_Submit(void*, int, int);
void BSJobs_JobList_Wait(void*);

void InitJL_DoIt()
{
    BSJobs_JobList_Submit(DAT_1458d31b0, 0, 0);
    BSJobs_JobList_Wait(DAT_1458d31b0);
    void* value = DAT_1458d31b0;
    if (value != 0) {
        BSJobs_JobList_dtor(value);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        DAT_1458d31b0 = 0;
    }
}
}   // namespace f4m_1401285c0

// @f4 0x140128630
// `anonymous namespace'::InitJL::DoTemplateActorBaseCopy   tesdatahandler.cpp:583
namespace f4m_140128640 {
class TESDataHandler;

struct InitJobListData
{
    uint64_t unk00;                // the job list itself starts here
    TESDataHandler* dataHandler;   // 0x08
};
extern InitJobListData* DAT_1458d31b0;

void TESDataHandler_TemplateActorBaseCopy(TESDataHandler* dataHandler);

// Job "TemplateActorBC" that TESDataHandler::InitAllForms adds to its job list; the argument of the job is not used.
void InitJL_DoTemplateActorBaseCopy_2(void* jobData)
{
    TESDataHandler_TemplateActorBaseCopy(DAT_1458d31b0->dataHandler);
}
}   // namespace f4m_140128640

// @f4 0x140128750
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::FlushReleaseQueue   bsresourceentrydb.h:966
namespace f4m_140128760 {
extern "C" void BSResource_EntryBucketQueue_Process(void* arg1, void* arg2);

extern "C" void BSResource_EntryDBBase_FlushReleaseQueue(void* self)
{
    void* ptr = self;
    BSResource_EntryBucketQueue_Process((uint8_t*)self + 0x22600, &ptr);
}
}   // namespace f4m_140128760

// @f4 0x140128770
// BSResource::EntryDB<BShkbHkxDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1700
namespace f4m_140128780 {
namespace BShkbHkxDB
{
  struct DBTraits; // src: PDB 1.10.155
}

// An entry bucket queue drains one released entry per Process call.
struct EntryBucketQueue
{
  char data[0x10];
};

// The database base: a large directory followed by its release queue.
struct EntryDBBase  // src: PDB 1.10.155
{
  char data[0x22600];
  EntryBucketQueue queue;
};

template <class Traits>
struct EntryDB  // src: PDB 1.10.155
{
  char pad00[0x100];
  EntryDBBase base;

  void FlushReleases(bool abFullQueue);
};

void BSResource_EntryBucketQueue_Process(EntryBucketQueue* queue, void* functor);

// Drains the release queue, either all 32 of its buckets or a single entry.
template <class Traits>
void EntryDB<Traits>::FlushReleases(bool abFullQueue)
{
  if ( abFullQueue )
  {
    EntryDBBase* base = &this->base;
    auto functor = [base](void*) {};
    for ( __int64 i = 32; i != 0; --i )
      BSResource_EntryBucketQueue_Process(&base->queue, &functor);
  }
  else
  {
    EntryDBBase* base = &this->base;
    auto functor = [base](void*) {};
    BSResource_EntryBucketQueue_Process(&base->queue, &functor);
  }
}

template struct EntryDB<BShkbHkxDB::DBTraits>;
}   // namespace f4m_140128780

// @f4 0x140128930
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:301
namespace f4m_140128940 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FindEntry32(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FindEntry32(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140128940

// @f4 0x140128ac0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TES   bstscattertable.h:1133
namespace f4m_140128ad0 {
// Hash helper: writes the dword hash of key into *out.
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);

struct LookupEntry {
    uint32_t key;
    void* value;
    LookupEntry* next;
};

struct LookupTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    LookupEntry* terminator;
    uint32_t unk18;
    uint32_t unk1c;
    LookupEntry* buckets;
};

struct LookupKey {
    uint32_t key;
};

bool BSTScatterTableBase_GetAtImpl_2(LookupTable* tableObj, LookupKey* keyKey, void** out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, keyKey->key, 0);

    LookupEntry* found = nullptr;
    LookupEntry* buckets = tableObj->buckets;
    if (buckets) {
        size_t index = (size_t)(tableObj->bucketCount - 1) & (size_t)hash;
        LookupEntry* entry = &buckets[index];
        if (entry) {
            if (entry->next) {
                uint32_t wanted = keyKey->key;
                do {
                    if (entry->key == wanted) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != tableObj->terminator);
            }
        }
    }

    bool result = found != nullptr;
    if (result) {
        *out = found->value;
    }
    return result;
}
}   // namespace f4m_140128ad0

// @f4 0x140128ba0
// TESFileCollection::GetFileForID   tesfile.h:802
namespace f4m_140128bb0 {
struct FUN_140128bb0_Struct {
    uint64_t* unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t* unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* TESFileCollection_GetFileForID(FUN_140128bb0_Struct* self, uint32_t handle)
{
    uint32_t high = handle >> 0x18;
    if (high == 0xFE) {
        uint32_t idx = (handle >> 0xC) & 0xFFF;
        if (idx < self->unk28) {
            return reinterpret_cast<void*>(self->unk18[idx]);
        }
    } else if (high < self->unk10) {
        return reinterpret_cast<void*>(self->unk00[high]);
    }
    return nullptr;
}
}   // namespace f4m_140128bb0

// @f4 0x140128be0
// TESDataHandler::GetFileList   tesdatahandler.h:373
namespace f4m_140128bf0 {
struct Obj { char m_pad[1]; };
Obj* TESDataHandler_GetFileList(Obj* self) { return (Obj*)((char*)self + 0xfb0); }
}   // namespace f4m_140128bf0

// @f4 0x140128c60
// BSSystemDir::GetInfo   bssystemdir_win32.inl:32
namespace f4m_140128c70 {
uint8_t BSSystemDir_GetInfo(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x114);
    *reinterpret_cast<uint64_t*>(arg2 + 0x10) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x11c);
    *reinterpret_cast<uint64_t*>(arg2) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x124);
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x130);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg1 + 0x12c);
    *reinterpret_cast<uint64_t*>(arg2 + 0x18) = ((static_cast<uint64_t>(value8) << 0x20) | static_cast<uint64_t>(value7));
    return 1;
}
}   // namespace f4m_140128c70

// @f4 0x140128ca0
// Sky::GetInstance   sky.h:438
namespace f4m_140128cb0 {
class Sky;
struct MemoryManager;

extern Sky* Sky_pInstance;
extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

Sky* Sky_ctor(void* memory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateSky()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, 0x480, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

Sky* Sky_GetInstance()
{
    Sky* sky = Sky_pInstance;
    if (!sky)
    {
        AllocationContextScope scope;
        scope.Enter(0x5a);
        void* memory = AllocateSky();
        sky = memory ? Sky_ctor(memory) : 0;
        scope.Leave();
        Sky_pInstance = sky;
    }
    return sky;
}
}   // namespace f4m_140128cb0

// @f4 0x140128dc0
// `anonymous namespace'::InitJL::GetNVInfoMap   tesdatahandler.cpp:487
namespace f4m_140128dd0 {
extern void* DAT_1458d31b0;
extern void* tes_f;

void* TES_GetNavMeshInfoMap(void*);
void InitJL_DoGetNVInfoMap();
void BSJobs_JobList_AddJob(void*, void (*)(), int, const char*);

void InitJL_GetNVInfoMap()
{
    if (TES_GetNavMeshInfoMap(tes_f) != 0) {
        BSJobs_JobList_AddJob(DAT_1458d31b0, InitJL_DoGetNVInfoMap, 0, "GetNVInfoMap");
    }
}
}   // namespace f4m_140128dd0

// @f4 0x140128e50
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:236
namespace f4m_140128e60 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, char*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values char*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* BSTScatterTableKernel_GetNewEntry_2(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntryKernel::BSTScatterTableKernel_GetNewEntry_2(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140128e60

// @f4 0x140129040
// BarterFindFunctor::GetOriginalReference   tesdatahandler.cpp:11269
namespace f4m_140129050 {
extern int BSUntypedPointerHandle_hNull;
uint8_t * ExtraDataList_GetOriginalReference(uint8_t *, uint8_t *);

inline uint8_t * acc_0x18_0(uint8_t *r) { return *(uint8_t * *)(r + 0x18); }

uint8_t * BarterFindFunctor_GetOriginalReference(uint8_t *self, uint8_t *a1, uint8_t *a2)
{
    int v1;
    uint8_t *v2;
    int64_t v3;
    uint64_t home_8;

    v3 = *(int64_t *)(a2 + 8);
    do {
        if (v3 == 0) break;
        v2 = ExtraDataList_GetOriginalReference(acc_0x18_0((uint8_t *)(v3)),(uint8_t *)(&home_8));
        v1 = *(int *)v2;
        *(int *)(self + 0xc) = v1;
        v3 = *(int64_t *)(v3 + 0x10);
    } while (v1 == BSUntypedPointerHandle_hNull);
    *(uint32_t *)a1 = *(uint32_t *)(self + 0xc);
    return a1;
}
}   // namespace f4m_140129050

// @f4 0x140129200
// NEW_REFR_DATA::HandlePre3D   tesdatahandler.h:295
namespace f4m_140129210 {
struct NEW_REFR_DATA;
class TESObjectREFR;

// src: RTTI and CommonLibF4, NEW_REFR_DATA::HandlePre3D, slot 0.
extern "C" void NEW_REFR_DATA_HandlePre3D(NEW_REFR_DATA*, TESObjectREFR*)
{
}
}   // namespace f4m_140129210

// @f4 0x140129210
// TESObjectREFR::HasInventoryChanges   tesobjectrefr.h:1091
namespace f4m_140129220 {
struct Obj {
    char m_pad_0x0[0xf8];
    void* m_value;
};

bool TESObjectREFR_HasInventoryChanges(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140129220

// @f4 0x1401292a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:217
namespace f4m_1401292b0 {
// Hash table header: capacity is a power of two.
struct HashTableHeader {
    uint32_t pad00;
    uint32_t capacity;   // 04
};

struct HashBucket {
    uint8_t data[0x18];
};

// Returns the bucket a hash falls into: buckets[hash & (capacity - 1)].
HashBucket* BSTScatterTableKernel_HashToEntry_5(HashTableHeader* table, HashBucket* buckets, uint32_t hash)
{
    return &buckets[hash & (table->capacity - 1)];
}
}   // namespace f4m_1401292b0

// @f4 0x1401292c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:215
namespace f4m_1401292d0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_6(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1401292d0

// @f4 0x140129360
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:213
namespace f4m_140129370 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_3(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140129370

// @f4 0x1401297e0
// ExtraDataList::IsExtraListEmpty   extradatalist.h:853
namespace f4m_1401297f0 {
struct Object_1401297f0
{
    bool ExtraDataList_IsExtraListEmpty() const;

    uint8_t unk00[0x8];
    void* value; // 0x08
};

// Compares the field with zero.
bool Object_1401297f0::ExtraDataList_IsExtraListEmpty() const
{
    return value == NULL;
}
}   // namespace f4m_1401297f0

// @f4 0x140129810
// TESFileContainer::IsInArray   tesfilecontainer.h:111
namespace f4m_140129820 {
extern uint32_t TESFileArray_IndexInArray(void *object);

// src: reasoned test for a changed cached identifier on an optional object.
bool HasChangedObjectIdentifier(void *const *capture) {
  void *object = *capture;
  if (object) {
    uint32_t previous = *reinterpret_cast<const uint32_t *>(
        static_cast<const uint8_t *>(object) + 8);
    return TESFileArray_IndexInArray(object) != previous;
  }
  return false;
}
}   // namespace f4m_140129820

// @f4 0x1401298d0
// TESForm::IsInFile   tesform.h:459
namespace f4m_1401298e0 {
struct VersionedEntry;
struct VersionedOwner;
extern uint32_t TESFileArray_IndexInArray(VersionedEntry* entry);

bool TESForm_IsInFile(const VersionedOwner* owner)
{
    VersionedEntry* entry = *reinterpret_cast<VersionedEntry* const*>(reinterpret_cast<const uint8_t*>(owner) + 8);
    if (entry) {
        uint32_t stored = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(entry) + 8);
        return TESFileArray_IndexInArray(entry) != stored;
    }
    return false;
}
}   // namespace f4m_1401298e0

// @f4 0x140129bf0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:148
namespace f4m_140129c00 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140129c00

// @f4 0x14012a8a0
// BSResource::EntryQueue<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> >::Pop   bsresourceentryqueue.h:71
namespace f4m_14012a8b0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_14012a8b0

// @f4 0x14012a940
// `anonymous namespace'::ArchiveClearRegistrationListener::ProcessEvent   tesdatahandler.cpp:682
namespace f4m_14012a950 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock: one lock word; spins with Sleep(0), then Sleep(1) after 10000 tries)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

class BSFixedString;

namespace BSResource
{
class Stream;

namespace Archive2
{
struct ClearRegistryEvent
{
};
}
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pObject;
};

struct BSTScatterTableDefaultKVStorage;

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class Key, class T, class Storage>
struct BSTScatterTableEntry;

template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class Key, class T, class Storage, class HashPolicy, class Allocator, unsigned int Shift>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef T mapped_type;
};

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

private:
    template <class Functor>
    void KillTable(Functor& aFunctor, bool abFreeMemory);
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    static void NoOpFunctor(const typename Traits::key_type& aKey, const typename Traits::mapped_type& aValue);

    void clear() { this->KillTable(NoOpFunctor, false); }
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPointer;
typedef BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, StreamPointer, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, StreamPointer, BSTScatterTableDefaultKVStorage> >,
    8> > RegisteredPluginArchiveMap;

extern RegisteredPluginArchiveMap DAT_1436d5358;              // the registered plugin archives
extern BSNonReentrantSpinLock DAT_1458d30a4;   // RegisteredPluginArchiveLock

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& aEvent, BSTEventSource<Event>* apSource) = 0;
};

namespace
{
class ArchiveClearRegistrationListener : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::ClearRegistryEvent&,
        BSTEventSource<BSResource::Archive2::ClearRegistryEvent>*);
};

// src: PC_PDB_2019 0x14012a950
BSEventNotifyControl ArchiveClearRegistrationListener::ProcessEvent(const BSResource::Archive2::ClearRegistryEvent&,
    BSTEventSource<BSResource::Archive2::ClearRegistryEvent>*)
{
    DAT_1458d30a4.Lock();
    DAT_1436d5358.clear();
    DAT_1458d30a4.Unlock();
    return BSEventNotifyControl_Continue;
}
}
}   // namespace f4m_14012a950

// @f4 0x14012b0e0
// TESQuest::QRunning   tesquest.h:323
namespace f4m_14012b0f0 {
// src: PC_PDB_2019 0x14012b0f0

class TESQuest
{
public:
    bool QRunning() const;

private:
    char m_kUnused00[0xf4];  // +0x00

    union
    {
        unsigned char ucFlags;           // +0xf4
        volatile unsigned char vcFlags;  // +0xf4
    };

    char m_kUnusedF5[0x2d0 - 0xf5];  // +0xf5
    void* spPromoteTask;             // +0x2d0
};

bool TESQuest::QRunning() const
{
    unsigned char ucStopped;

    return (ucFlags & 1) != 0 && ((ucStopped = vcFlags >> 7) & 1) == 0 && spPromoteTask == 0;
}
}   // namespace f4m_14012b0f0

// @f4 0x14012b130
// BSResource::Archive2::DataReader::QStream   bsresourcearchive2.h:129
namespace f4m_14012b140 {
// Returns the object itself.
void* Archive2_DataReader_QStream(void* self) { return self; }
}   // namespace f4m_14012b140

// @f4 0x14012b150
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:163
namespace f4m_14012b160 {
// src: reasoned name

extern unsigned char DAT_1436d5500[];

void* BSTScatterTableKernel_QTerminatorAddr_2()
{
    return DAT_1436d5500;
}
}   // namespace f4m_14012b160

// @f4 0x14012b180
// GameVM::QVM   bgsgamevm.h:178
namespace f4m_14012b190 {
struct RefObject_14012b190
{
    virtual void Release(int flags) = 0;

    long refCount;              
};

struct SourceObject_14012b190
{
    uint8_t unk00[0xB0];
    RefObject_14012b190* ref;             
};

void GameVM_QVM(SourceObject_14012b190* source, RefObject_14012b190** slot)
{
    RefObject_14012b190* incoming = source->ref;
    RefObject_14012b190* previous = *slot;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}
}   // namespace f4m_14012b190

// @f4 0x14012b1c0
// HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *>::QValue   handletypes.h:118
namespace f4m_14012b1d0 {
// Returns the address of the second pointer-sized field of the object.
void** HandleDetail_AsKeyStorage_QValue(void** self)
{
    return &self[1];
}
}   // namespace f4m_14012b1d0

// @f4 0x14012b240
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14012b250 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14012b250

// @f4 0x14012b280
// Actor::QVendorFaction   actor.h:2474
namespace f4m_14012b290 {
struct Obj {
    char m_pad_0x0[0x330];
    void* m_value;
};

void* Actor_QVendorFaction(Obj* self) { return self->m_value; }
}   // namespace f4m_14012b290

// @f4 0x14012b290
// TESQuest::QWaitingOnPromote   tesquest.h:319
namespace f4m_14012b2a0 {
struct Obj {
    char m_pad_0x0[0x2d0];
    void* m_value;
};

bool TESQuest_QWaitingOnPromote(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_14012b2a0

// @f4 0x14012b2d0
// BSResource::Stream::Read   bsresourcestream.h:88
namespace f4m_14012b2e0 {
// Reasoned: the size: 8 while flag 1 (at 0x0c) is set, else virtual 0x30.
class FUN_14012b2e0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();    virtual uint64_t GetSize(); // 0x30

    uint64_t BSResource_Stream_Read();

    uint32_t unk08;
    uint8_t  flags; // 0x0c
};

uint64_t FUN_14012b2e0_Object::BSResource_Stream_Read()
{
    if (flags & 1)
        return 8;
    return GetSize();
}
}   // namespace f4m_14012b2e0

// @f4 0x14012b400
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TES   bstscattertable.h:916
namespace f4m_14012b410 {
struct Entry_14012b410 {
    uint32_t key;
    uint8_t pad_key[12];
    Entry_14012b410* next;
};

extern "C" Entry_14012b410* ScrapHeap_Allocate(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_6(void* table, Entry_14012b410* entries, uint32_t hash, Entry_14012b410* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct ScatterTable_14012b410 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry_14012b410* entries;
    void Rehash();
};

static inline Entry_14012b410* AllocEntries_14012b410(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate(alloc, sizeof(Entry_14012b410) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable_14012b410::Rehash()
{
    uint32_t oldCap = capacity;
    Entry_14012b410* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry_14012b410* newEntries = AllocEntries_14012b410(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry_14012b410* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry_14012b410* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                BSTScatterTableKernel_SetAt_6(this, entries, h, cur);
            }
            ++cur;
        }
        ScrapHeap_Deallocate(alloc, oldEntries);
    }
}
}   // namespace f4m_14012b410

// @f4 0x14012b760
// BSSimpleList<TESFile *>::Remove   bssimplelist.inl:125
namespace f4m_14012b770 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_RemoveAll(second, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_RemoveAll(node, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_14012b770

// @f4 0x14012bfb0
// BSSimpleList<TESFile *>::RemoveHead   bssimplelist.inl:190
namespace f4m_14012bfc0 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void BSSimpleList_RemoveHead(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            BSSimpleList_RemoveAll(node, 0, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_14012bfc0

// @f4 0x14012c2e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<T   bstscattertable.h:370
namespace f4m_14012c2f0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14012c2f0

// @f4 0x14012c7b0
// TESForm::AllFormsByEditorID::SetAt   tesform.h:1005
namespace f4m_14012c7c0 {
struct Object;
struct AllFormsByEditorID;
struct Object3;

struct Object
{
    void* m0;
};

struct AllFormsByEditorID
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
};

struct StackObj60
{
};

unsigned char BSTScatterTableKernel_SetAt_2(Object3*, void*, int, Object*, void*, void*);
void BSTScatterTableBase_Rehash_4(Object3*);
void BSCRC32_GenerateCRC(void*, void*, int);
Object* BSFixedString_ctor(void*, const char*);
void BSFixedString_dtor(void*);

uint8_t TESForm_AllFormsByEditorID_SetAt(AllFormsByEditorID* apThis, const char* apStr, void* apValue)
{
    unsigned char tmp[16];
    int tmp2;
    StackObj60 tmp3;
    Object* result = BSFixedString_ctor(tmp, apStr);
    Object3* sub = (Object3*)&apThis->m8;
    BSCRC32_GenerateCRC(&tmp2, result->m0, 0);
    int value4 = tmp2;
    unsigned char result3 = BSTScatterTableKernel_SetAt_2(sub, sub->m20, tmp2, result, &apValue, &tmp3);
    unsigned char value8 = result3;
    if (result3 == 0)
    {
        unsigned char result5;
        do
        {
            BSTScatterTableBase_Rehash_4(sub);
            result5 = BSTScatterTableKernel_SetAt_2(sub, sub->m20, value4, result, &apValue, &tmp3);
        } while (result5 == 0);
        value8 = result5;
    }
    BSFixedString_dtor(tmp);
    return value8;
}
}   // namespace f4m_14012c7c0

// @f4 0x14012c9a0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<TES   bstscattertable.h:1077
namespace f4m_14012c9b0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14012c9b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_14012c9b0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_14012c9b0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_6(HashMap_14012c9b0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_14012c9b0

// @f4 0x14012cbc0
// TESObjectREFR::SetExtra   tesobjectrefr.h:679
namespace f4m_14012cbd0 {
extern "C" void BSTSmartPointer_op_assign_2(void* self);
extern "C" void ExtraDataList_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14012cbd0 {
    uint8_t unk00[0x100];
};

struct RefCounted_14012cbd0 {
    volatile long refCount;
};

extern "C" void TESObjectREFR_SetExtra(Cls_14012cbd0* self, void** ptr)
{
    BSTSmartPointer_op_assign_2(reinterpret_cast<uint8_t*>(self) + 0x100);
    RefCounted_14012cbd0* obj = static_cast<RefCounted_14012cbd0*>(*ptr);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            ExtraDataList_dtor(obj);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_14012cbd0

// @f4 0x14012cf30
// BSImagespaceShaderLensFlare::SetSolarLensFlareDO   bsimagespaceshaderlensflare.h:204
namespace f4m_14012cf40 {
extern void* BSImagespaceShaderLensFlare_pSolarLensFlare_DO;

void BSLensFlareRenderData_ClearTextures(void*);
void BSLensFlareRenderData_LoadTextures(void*);

void BSImagespaceShaderLensFlare_SetSolarLensFlareDO(void* object)
{
    if (object != BSImagespaceShaderLensFlare_pSolarLensFlare_DO) {
        if (BSImagespaceShaderLensFlare_pSolarLensFlare_DO != 0) {
            BSLensFlareRenderData_ClearTextures(BSImagespaceShaderLensFlare_pSolarLensFlare_DO);
        }
        BSImagespaceShaderLensFlare_pSolarLensFlare_DO = object;
        if (object != 0) {
            BSLensFlareRenderData_LoadTextures(object);
        }
    }
}
}   // namespace f4m_14012cf40

// @f4 0x14012d130
// std::unique_ptr<`anonymous namespace'::InitJL,std::default_delete<`anonymous namespace'::InitJL> >::_Delete   memory:1442
namespace f4m_14012d140 {
struct MemoryManager;

struct Reference
{
    void* object;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void BSJobs_JobList_dtor(void* object);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void std_unique_ptr_Delete(Reference* reference)
{
    void* object = reference->object;
    if (object == NULL)
        return;
    BSJobs_JobList_dtor(object);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_14012d140

// @f4 0x14012d5d0
// std::unique_ptr<`anonymous namespace'::InitJL,std::default_delete<`anonymous namespace'::InitJL> >::reset   memory:1432
namespace f4m_14012d5e0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Heap object torn down by BSJobs_JobList_dtor.
struct OwnedObject
{
    uint64_t data;
};

void BSJobs_JobList_dtor(OwnedObject* object);

// Sole owner of one heap object.
struct OwnedPointer
{
    OwnedObject* object;

    void std_unique_ptr_reset(OwnedObject* replacement);
};

// Replaces the owned object, destroying and freeing the previous one.
void OwnedPointer::std_unique_ptr_reset(OwnedObject* replacement)
{
    OwnedObject* previous = object;
    if (replacement != previous)
    {
        if (previous)
        {
            BSJobs_JobList_dtor(previous);
            GameHeapFree(previous);
        }
        object = replacement;
    }
}
}   // namespace f4m_14012d5e0

// @f4 0x1429a98a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429a98b0 {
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
}   // namespace f4m_1429a98b0

// @f4 0x1429a98d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429a98e0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429a98e0

// @f4 0x1429a9900
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a9910 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429a9910

// @f4 0x1429a9910
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResourc   bsresourcestreamer.h:162
namespace f4m_1429a9920 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429a9920

// @f4 0x1429a9920
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429a9930 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429a9930

// @f4 0x1429a9930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeomet   bsresourcestreamer.h:162
namespace f4m_1429a9940 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429a9940

// @f4 0x1429a9940
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429a9950 {
extern uint8_t destroy_MaxKeyValue_7;
void* atexit_f(void*);

void* init_MaxKeyValue_7(void) {
    return atexit_f(&destroy_MaxKeyValue_7);
}
}   // namespace f4m_1429a9950

// @f4 0x1429a9950
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a9960 {
extern uint8_t destroy_MaxKeyValue_8;
void* atexit_f(void*);

void* init_MaxKeyValue_8(void) {
    return atexit_f(&destroy_MaxKeyValue_8);
}
}   // namespace f4m_1429a9960

// @f4 0x1429a9960
// `dynamic initializer for 'TESDataHandler::spBarterContainer''   tesdatahandler.cpp:668
namespace f4m_1429a9970 {
extern uint8_t destroy_spBarterContainer;
void* atexit_f(void*);

void* init_spBarterContainer(void) {
    return atexit_f(&destroy_spBarterContainer);
}
}   // namespace f4m_1429a9970

// @f4 0x1429a9970
// `dynamic initializer for '`anonymous namespace'::InitJL::spInitJL''   tesdatahandler.cpp:662
namespace f4m_1429a9980 {
void destroy_spInitJL();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spInitJL()
{
    atexit_f(destroy_spInitJL);
}
}   // namespace f4m_1429a9980

// @f4 0x1429a9980
// `dynamic initializer for 'ChemlabMenuCraftingLoopSound_DO''   tesdatahandler.cpp:299
namespace f4m_1429a9990 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BGSDefaultObject_ctor(void* object, const char* name, uint8_t flag, const char* description);
int atexit_f(void* destructor);

extern unsigned char ChemlabMenuCraftingLoopSound_DO_f[];
extern unsigned char destroy_ChemlabMenuCraftingLoopSound_DO[];

void init_ChemlabMenuCraftingLoopSound_DO()
{
    BGSDefaultObject_ctor(ChemlabMenuCraftingLoopSound_DO_f, "CraftingLoopSound_Chemlab_DO", 0x84, "Loop played while cooking a recipe.");
    atexit_f(destroy_ChemlabMenuCraftingLoopSound_DO);
}
}   // namespace f4m_1429a9990

// @f4 0x1429a99c0
// `dynamic initializer for 'CookingMenuCraftingLoopSound_DO''   tesdatahandler.cpp:298
namespace f4m_1429a99d0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char CookingMenuCraftingLoopSound_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_CookingMenuCraftingLoopSound_DO();

void init_CookingMenuCraftingLoopSound_DO()
{
    BGSDefaultObject_ctor(CookingMenuCraftingLoopSound_DO_f, "CraftingLoopSound_Cooking_DO", 0x84, "Loop played while cooking a recipe.");
    atexit_f(destroy_CookingMenuCraftingLoopSound_DO);
}
}   // namespace f4m_1429a99d0

// @f4 0x1429a9a50
// `dynamic initializer for 'ExamineMenuCraftingLoopSound_DO''   tesdatahandler.cpp:300
namespace f4m_1429a9a60 {
extern unsigned char ExamineMenuCraftingLoopSound_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ExamineMenuCraftingLoopSound_DO();

void init_ExamineMenuCraftingLoopSound_DO()
{
    BGSDefaultObject_ctor(ExamineMenuCraftingLoopSound_DO_f, "CraftingLoopSound_Examine_DO", 0x84, "Loop played while crafting a mod via the examine menu.");
    atexit_f(destroy_ExamineMenuCraftingLoopSound_DO);
}
}   // namespace f4m_1429a9a60

// @f4 0x1429a9a90
// `dynamic initializer for 'NextIDLock''   tesdatahandler.cpp:8346
namespace f4m_1429a9aa0 {
extern uint32_t DAT_1458d31c4;

void init_NextIDLock()
{
    DAT_1458d31c4 = 0;
}
}   // namespace f4m_1429a9aa0

// @f4 0x1429a9aa0
// `anonymous namespace'::`dynamic initializer for 'RegisteredPluginArchiveLock''   tesdatahandler.cpp:674
namespace f4m_1429a9ab0 {
extern uint8_t destroy_RegisteredPluginArchiveLock;
void* atexit_f(void*);

void* init_RegisteredPluginArchiveLock(void) {
    return atexit_f(&destroy_RegisteredPluginArchiveLock);
}
}   // namespace f4m_1429a9ab0

// @f4 0x1429a9ab0
// `anonymous namespace'::`dynamic initializer for 'RegisteredPluginArchiveStreams''   tesdatahandler.cpp:673
namespace f4m_1429a9ac0 {
void destroy_RegisteredPluginArchiveStreams();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_RegisteredPluginArchiveStreams()
{
    atexit_f(destroy_RegisteredPluginArchiveStreams);
}
}   // namespace f4m_1429a9ac0

// @f4 0x1429a9ac0
// `anonymous namespace'::`dynamic initializer for 'RegistryClearListener''   tesdatahandler.cpp:687
namespace f4m_1429a9ad0 {
void destroy_RegistryClearListener();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1436d5380 is statically initialised with the `anonymous namespace'::ArchiveClearRegistrationListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ArchiveClearRegistrationListener object.
int RegisterExitDestructor_ArchiveClearRegistrationListener()
{
    return atexit_f(destroy_RegistryClearListener);
}
}   // namespace f4m_1429a9ad0

// @f4 0x1429a9ad0
// `anonymous namespace'::`dynamic initializer for 'StartsEnabledQuestsMap''   tesdatahandler.cpp:1770
namespace f4m_1429a9ae0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1436d5394;
extern uint32_t DAT_1436d5398;
extern uint32_t DAT_1436d539c;
extern uint8_t* DAT_1436d53b0;
extern uint8_t destroy_StartsEnabledQuestsMap[];

extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void atexit_f(void* object);

struct QuestStartEntry {
    uint64_t unk00;
    uint64_t unk08;
};

// src: PC_PDB_2019 0x1429a9ae0
void init_StartsEnabledQuestsMap()
{
    uint32_t capacity = 1;
    uint32_t remaining = 31;
    do {
        uint32_t current = remaining;
        --remaining;
        if (current == 0)
            break;
        capacity += capacity;
    } while (capacity < 0x200);

    DAT_1436d5394 = capacity;
    DAT_1436d5398 = capacity;
    DAT_1436d539c = capacity;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    uint8_t* buffer = (uint8_t*)MemoryManager_Allocate(DAT_1438cc980, (size_t)capacity << 4, 0, false);
    DAT_1436d53b0 = buffer;

    if (buffer) {
        uint32_t count = DAT_1436d5394;
        if (count) {
            QuestStartEntry* entry = (QuestStartEntry*)buffer;
            do {
                entry->unk08 = 0;
                ++entry;
            } while (--count);
        }
    }

    atexit_f(destroy_StartsEnabledQuestsMap);
}
}   // namespace f4m_1429a9ae0

// @f4 0x1429a9b70
// `dynamic initializer for 'VendorKeywordLinkedRefFormList''   tesdatahandler.cpp:303
namespace f4m_1429a9b80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BGSDefaultObject_ctor(void* object, const char* name, uint8_t flag, void* data);
int atexit_f(void* destructor);

extern unsigned char VendorKeywordLinkedRefFormList_f[];
extern unsigned char DAT_142c56e28[];
extern unsigned char destroy_VendorKeywordLinkedRefFormList[];

void init_VendorKeywordLinkedRefFormList()
{
    BGSDefaultObject_ctor(VendorKeywordLinkedRefFormList_f, "VendorKeywordLinkedRefFormList", 0x5e, DAT_142c56e28);
    atexit_f(destroy_VendorKeywordLinkedRefFormList);
}
}   // namespace f4m_1429a9b80

// @f4 0x1429aa090
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429aa0a0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429aa0a0

// @f4 0x1429aa0b0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429aa0c0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429aa0c0

// @f4 0x1429aa0d0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429aa0e0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429aa0e0

// @f4 0x1429aa0f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429aa100 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429aa100

// @f4 0x1429aa110
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429aa120 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429aa120

// @f4 0x1429aa190
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_1429aa1a0 {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    return atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_1429aa1a0

// @f4 0x1429aa220
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_1429aa230 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_1429aa230

// @f4 0x1429aa430
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_1429aa440 {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    return atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_1429aa440

// @f4 0x1429aa460
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_1429aa470 {
struct BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    return atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_1429aa470

// @f4 0x1429aa490
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_1429aa4a0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_1429aa4a0

// @f4 0x1429aa4c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429aa4d0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d31e4;
extern "C" float DAT_1458d31e8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d31e4 = v;
    DAT_1458d31e8 = v;
}
}   // namespace f4m_1429aa4d0

// @f4 0x1429aa4f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429aa500 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d31d4;
extern "C" float DAT_1458d31d8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d31d4 = v;
    DAT_1458d31d8 = v;
}
}   // namespace f4m_1429aa500

// @f4 0x142b56820
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b56830 {
class BSHandleRefObject142b56830 {
public:
    virtual ~BSHandleRefObject142b56830();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b56830 {
    BSHandleRefObject142b56830* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b56830 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b56830()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b56830* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b56830* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b56830

// @f4 0x142b568a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b568b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b568b0

// @f4 0x142b568b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSR
namespace f4m_142b568c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b568c0

// @f4 0x142b568c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b568d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_13()
{
}
}   // namespace f4m_142b568d0

// @f4 0x142b568d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCell
namespace f4m_142b568e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_14()
{
}
}   // namespace f4m_142b568e0

// @f4 0x142b568e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b568f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_15()
{
}
}   // namespace f4m_142b568f0

// @f4 0x142b568f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b56900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_16()
{
}
}   // namespace f4m_142b56900

// @f4 0x142b56900
// `dynamic atexit destructor for 'TESDataHandler::spBarterContainer''
namespace f4m_142b56910 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> TESDataHandler_spBarterContainer;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void destroy_spBarterContainer_2()
{
    TESDataHandler_spBarterContainer.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142b56910

// @f4 0x142b56930
// `dynamic atexit destructor for '`anonymous namespace'::InitJL::spInitJL''
namespace f4m_142b56940 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_1458d31b0;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSJobs_JobList_dtor(void*);

void destroy_spInitJL()
{
    void* value = DAT_1458d31b0;
    if (value != 0) {
        BSJobs_JobList_dtor(value);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    }
}
}   // namespace f4m_142b56940

// @f4 0x142b56990
// `dynamic atexit destructor for 'ChemlabMenuCraftingLoopSound_DO''
namespace f4m_142b569a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ChemlabMenuCraftingLoopSound_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ChemlabMenuCraftingLoopSound_DO_2() { BGSDefaultObject_dtor(&ChemlabMenuCraftingLoopSound_DO_f); }
}   // namespace f4m_142b569a0

// @f4 0x142b569a0
// `dynamic atexit destructor for 'CookingMenuCraftingLoopSound_DO''
namespace f4m_142b569b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CookingMenuCraftingLoopSound_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_CookingMenuCraftingLoopSound_DO() { BGSDefaultObject_dtor(&CookingMenuCraftingLoopSound_DO_f); }
}   // namespace f4m_142b569b0

// @f4 0x142b569b0
// `dynamic atexit destructor for 'ExamineMenuCraftingLoopSound_DO''
namespace f4m_142b569c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ExamineMenuCraftingLoopSound_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ExamineMenuCraftingLoopSound_DO() { BGSDefaultObject_dtor(&ExamineMenuCraftingLoopSound_DO_f); }
}   // namespace f4m_142b569c0

// @f4 0x142b569c0
// `anonymous namespace'::`dynamic atexit destructor for 'RegisteredPluginArchiveLock''
namespace f4m_142b569d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_RegisteredPluginArchiveLock_2()
{
}
}   // namespace f4m_142b569d0

// @f4 0x142b569d0
// `anonymous namespace'::`dynamic atexit destructor for 'RegisteredPluginArchiveStreams''
namespace f4m_142b569e0 {
extern unsigned char DAT_1436d5358[];
void BSTScatterTableBase_KillTable_5(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor(void*);
void BSTScatterTableKernel_NoOpFunctor_5();

void destroy_RegisteredPluginArchiveStreams()
{
    BSTScatterTableBase_KillTable_5(DAT_1436d5358, BSTScatterTableKernel_NoOpFunctor_5, 1);
    BSTScatterTableKernel_dtor(DAT_1436d5358);
}
}   // namespace f4m_142b569e0

// @f4 0x142b56a00
// `anonymous namespace'::`dynamic atexit destructor for 'RegistryClearListener''
namespace f4m_142b56a10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c57290;
extern void* DAT_1436d5380;

void destroy_RegistryClearListener_2()
{
    DAT_1436d5380 = &DAT_142c57290;
}
}   // namespace f4m_142b56a10

// @f4 0x142b56a10
// `anonymous namespace'::`dynamic atexit destructor for 'StartsEnabledQuestsMap''
namespace f4m_142b56a20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d5390;
void BSTScatterTableBase_dtor(void *object);

void destroy_StartsEnabledQuestsMap_2() { BSTScatterTableBase_dtor(&DAT_1436d5390); }
}   // namespace f4m_142b56a20

// @f4 0x142b56a20
// `dynamic atexit destructor for 'VendorKeywordLinkedRefFormList''
namespace f4m_142b56a30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VendorKeywordLinkedRefFormList_f;
void BGSDefaultObject_dtor(void *object);

void destroy_VendorKeywordLinkedRefFormList_2() { BGSDefaultObject_dtor(&VendorKeywordLinkedRefFormList_f); }
}   // namespace f4m_142b56a30

// @f4 0x142b56dd0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142b56de0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142b56de0

// @f4 0x142b56e20
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142b56e30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142b56e30

// @f4 0x142b56f70
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142b56f80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142b56f80

// @f4 0x142b56f80
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142b56f90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142b56f90

// @f4 0x142b56f90
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142b56fa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142b56fa0
