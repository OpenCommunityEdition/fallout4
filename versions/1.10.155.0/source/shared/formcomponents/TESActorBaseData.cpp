#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "BSTArray.h"
#include <stdlib.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include <cstdint>
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140147d30
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140147d40 {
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
}   // namespace f4m_140147d40

// @f4 0x140147d80
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140147d90 {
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
}   // namespace f4m_140147d90

// @f4 0x140147df0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140147e00 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140147e00

// @f4 0x140147e50
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140147e60 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140147e60

// @f4 0x140148000
// FactionUtil::CopyFactionArray   tesactorbasedata.cpp:56
namespace f4m_140148010 {
extern void* DAT_142c496c8;
extern void* DAT_142c58b88;
extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);

struct AllocatorFunctor_140148010 {
    void* vftable;
    void* m_o08;
};

struct Elem16_140148010 {
    uint64_t m_o00;
    uint8_t m_o08;
    uint8_t m_o09[7];
};

void FactionUtil_CopyFactionArray(void* a1, void* a2) {
    char* dst = (char*)a1;
    char* src = (char*)a2;
    uint32_t count = *(uint32_t*)(src + 0x10);
    Elem16_140148010* end = nullptr;
    Elem16_140148010* begin = nullptr;
    if (count != 0) {
        begin = *(Elem16_140148010**)src;
        end = begin + count;
    }

    for (Elem16_140148010* it = begin; it != end; ++it) {
        if (it->m_o08 == 0xff) {
            continue;
        }

        uint32_t cap = *(uint32_t*)dst & 0x7fffffffu;

        AllocatorFunctor_140148010 functor;
        functor.vftable = &DAT_142c58b88;
        functor.m_o08 = dst;

        uint32_t idx = BSTArrayBase_AddUninitialized(dst + 0x408, &functor, cap, 8);
        functor.vftable = &DAT_142c496c8;

        if (idx != (uint32_t)-1) {
            uint64_t* base = (*(uint32_t*)dst & 0x80000000u) ? (uint64_t*)(dst + 8) : *(uint64_t**)(dst + 8);
            uint64_t* elem = base + idx;
            if (elem != nullptr) {
                *elem = it->m_o00;
            }
        }
    }
}
}   // namespace f4m_140148010

// @f4 0x1401480e0
// TESActorBaseData::TESActorBaseData   tesactorbasedata.cpp:121
namespace f4m_1401480f0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1401480f0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1401480f0() throw() {}
};

extern uint8_t DAT_1436d6438;

#pragma pack(push, 1)
class TESActorBaseData
{
public:
    TESActorBaseData();
    virtual ~TESActorBaseData();

    uint32_t flags;             // 0x08
    uint16_t low;               // 0x0c
    uint16_t high;              // 0x0e
    uint32_t pad10;
    uint16_t level;             // 0x14
    uint32_t pad16;
    uint16_t pad1a;
    uint32_t pad1c;
    uint64_t pad20;
    uint64_t pad28;
    uint64_t pad30;
    uint64_t pad38;
    uint64_t pad40;
    uint64_t pad48;
    BSTArray_1401480f0<void*> array;    // 0x50
};
#pragma pack(pop)

TESActorBaseData::TESActorBaseData()
{
    flags = 0;
    low = 0;
    high = 1;
    pad10 = 0;
    level = DAT_1436d6438;
    pad28 = 0;
    pad20 = 0;
    pad30 = 0;
    pad38 = 0;
    pad48 = 0;
    pad40 = 0;
    pad16 = 0;
    pad1c = 0;
}
}   // namespace f4m_1401480f0

// @f4 0x1401481c0
// TESActorBaseData::InitializeDataComponent   tesactorbasedata.cpp:138
namespace f4m_1401481d0 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned __int64 uc;
	unsigned short u14;
	unsigned int u16;
	char pad1a[0x2];
	unsigned int u1c;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
};
#pragma pack(pop)

extern unsigned char DAT_1436d6438;

void TESActorBaseData_InitializeDataComponent(Object* apThis)
{
	apThis->uc = 0x10000;
	apThis->u8 = 0;
	unsigned int v0 = DAT_1436d6438;
	apThis->u28 = 0;
	apThis->u20 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u14 = (unsigned short)v0;
	apThis->u48 = 0;
	apThis->u40 = 0;
	apThis->u16 = 0;
	apThis->u1c = 0;
}
}   // namespace f4m_1401481d0

// @f4 0x140148200
// TESActorBaseData::ClearDataComponent   tesactorbasedata.cpp:163
namespace f4m_140148210 {
struct FactionRank;
struct MemoryManager;

struct FactionStorage
{
    FactionRank* entries;
    uint32_t capacity;
};

struct FactionRanks
{
    FactionStorage storage;
    uint32_t count;
    void Clear();
};

struct ActorBaseData
{
    const void* dispatch;
    uint32_t actorFlags;
    uint16_t magickaOffset;
    uint16_t staminaOffset;
    uint16_t level;
    uint16_t minimumLevel;
    uint16_t maximumLevel;
    uint16_t speedMultiplier;
    uint16_t disposition;
    uint16_t healthOffset;
    uint32_t templateFlags;
    void* deathItem;
    void* voiceType;
    void* templateActor;
    void* templateForms;
    void* legendaryChance;
    void* dialogueData;
    FactionRanks factions;

    void TESActorBaseData_ClearDataComponent();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSTArrayHeapAllocator_Deallocate(FactionStorage* storage);

inline void FreeTemplateForms(void* forms)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, forms, false);
}

inline void FactionRanks::Clear()
{
    if (storage.entries)
    {
        BSTArrayHeapAllocator_Deallocate(&storage);
        count = 0;
    }
}

void ActorBaseData::TESActorBaseData_ClearDataComponent()
{
    factions.Clear();
    FreeTemplateForms(templateForms);
    templateForms = 0;
}
}   // namespace f4m_140148210

// @f4 0x140148480
// TESActorBaseData::InitComponent   tesactorbasedata.cpp:940
namespace f4m_140148490 {
class TESForm {
public:
  virtual ~TESForm();
  const void *sourceFiles;
  unsigned flags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  bool isActorTemplate() const {
    enum { NPC = 45, LeveledNPC = 46 };
    return formType == NPC || formType == LeveledNPC;
  }
};
class TESFaction : public TESForm {};
class TESGlobal : public TESForm {};
class TESLevItem : public TESForm {};
class BGSVoiceType : public TESForm {};
class TESFile;
extern TESFile *TESForm_GetFile(TESForm *, int);
extern void TESForm_AddCompileIndex(unsigned &, TESFile *);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned mode) : previous(etMemContextS) {
    etMemContextS = mode;
  }
  void restore() const { etMemContextS = previous; }
};
struct FactionRank {
  TESFaction *faction;
  signed char rank;
};
struct FactionIterator {
  FactionRank *value;
  FactionIterator(FactionRank *p) : value(p) {}
  FactionRank *operator->() const { return value; }
  bool operator!=(const FactionIterator &other) const {
    return value != other.value;
  }
  FactionIterator &operator++() {
    ++value;
    return *this;
  }
};
struct FactionRanks : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  FactionRank *entries() const { return static_cast<FactionRank *>(data); }
  FactionRank *begin() const { return empty() ? 0 : entries(); }
  FactionRank *end() const { return empty() ? 0 : entries() + size; }
  FactionRank *erase(FactionRank *it) {
    unsigned index = static_cast<unsigned>(it - entries());
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(FactionRank));
      --size;
    }
    if (!size)
      return 0;
    return entries() + index;
  }
};

template <class T> inline unsigned storedID(T *form) {
  return static_cast<unsigned>(reinterpret_cast<uintptr_t>(form));
}
template <class T> inline void linkFile(T *&form, TESFile *file, unsigned &id) {
  id = storedID(form);
  if (id) {
    TESForm_AddCompileIndex(id, file);
    form = dynamic_cast<T *>(TESForm_GetFormByNumericID(id));
  }
}
inline bool linkTemplate(TESForm *&form, TESForm *owner, unsigned &id) {
  id = storedID(form);
  if (id && owner) {
    TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
    form = TESForm_GetFormByNumericID(id);
    return form != 0;
  }
  return true;
}
class TESActorBaseData {
public:
  virtual ~TESActorBaseData();
  unsigned actorBaseFlags;
  short xpOffset;
  unsigned short level, minLevel, maxLevel, disposition, templateFlags;
  short bleedoutOverride;
  int changeFlags;
  TESLevItem *deathItem;
  BGSVoiceType *voiceType;
  TESForm *baseTemplateForm;
  TESForm **templateForms;
  TESGlobal *legendChance;
  TESForm *legendTemplate;
  FactionRanks factions;

  void InitComponent(TESForm *owner);
};

// src: RTTI TESActorBaseData and public BaseFormComponent slot 4.
void TESActorBaseData::InitComponent(TESForm *owner) {
  MemoryContext context(98);
  TESFile *file = owner ? TESForm_GetFile(owner, -1) : 0;
  for (FactionIterator it = factions.begin(); it != factions.end();) {
    if (it->faction) {
      unsigned factionID = storedID(it->faction);
      TESForm_AddCompileIndex(factionID, file);
      it->faction = dynamic_cast<TESFaction *>(TESForm_GetFormByNumericID(factionID));
      if (it->faction) {
        ++it;
        continue;
      }
    }
    it = factions.erase(it.value);
  }

  unsigned id;
  linkFile(voiceType, file, id);
  linkFile(deathItem, file, id);
  if (linkTemplate(baseTemplateForm, owner, id) && baseTemplateForm &&
      !baseTemplateForm->isActorTemplate())
    baseTemplateForm = 0;
  if (linkTemplate(legendTemplate, owner, id) && legendTemplate &&
      !legendTemplate->isActorTemplate())
    legendTemplate = 0;
  id = storedID(legendChance);
  if (id && owner) {
    TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
    legendChance = dynamic_cast<TESGlobal *>(TESForm_GetFormByNumericID(id));
  }
  if (templateForms) {
    for (unsigned i = 0; i < 13; ++i) {
      if (linkTemplate(templateForms[i], owner, id) && templateForms[i] &&
          !templateForms[i]->isActorTemplate())
        templateForms[i] = 0;
    }
  }
  context.restore();
}
}   // namespace f4m_140148490

// @f4 0x1401487e0
// TESActorBaseData::QCopiedTemplate   tesactorbasedata.cpp:236
namespace f4m_1401487f0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t ShiftRightWordAt16ByF(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[11]) >> 0xf;
}
}   // namespace f4m_1401487f0

// @f4 0x1401487f0
// TESActorBaseData::SetCopiedTemplate   tesactorbasedata.cpp:242
namespace f4m_140148800 {
struct FlaggedRecord
{
    const void* dispatch;
    void* owner;
    uint32_t identifier;
    uint16_t state;
    uint16_t flags;
};

void TESActorBaseData_SetCopiedTemplate(FlaggedRecord* record, bool enabled)
{
    const uint16_t enabledMask = 0x8000;
    if (enabled)
        record->flags |= enabledMask;
    else
        record->flags &= static_cast<uint16_t>(~enabledMask);
}
}   // namespace f4m_140148800

// @f4 0x140148810
// TESActorBaseData::SetTemplateUseFlag   tesactorbasedata.cpp:251
namespace f4m_140148820 {
// Reasoned: sets or clears one of the 16 flags (0x16); a negative index is ignored.
struct FUN_140148820_Object
{
    void TESActorBaseData_SetTemplateUseFlag(int32_t index, bool set);

    uint8_t  unk00[0x16];
    uint16_t flags; // 0x16
};

void FUN_140148820_Object::TESActorBaseData_SetTemplateUseFlag(int32_t index, bool set)
{
    if (index >= 0)
    {
        uint16_t mask = (uint16_t)(1 << index);
        if (set)
            flags |= mask;
        else
            flags &= ~mask;
    }
}
}   // namespace f4m_140148820

// @f4 0x140148840
// TESActorBaseData::GetTemplateUseFlag   tesactorbasedata.cpp:267
namespace f4m_140148850 {
// Reasoned: whether the given flag (0x16) is set; a negative index counts as set.
struct FUN_140148850_Object
{
    bool TESActorBaseData_GetTemplateUseFlag(int32_t index) const;

    uint8_t  unk00[0x16];
    uint16_t flags; // 0x16
};

bool FUN_140148850_Object::TESActorBaseData_GetTemplateUseFlag(int32_t index) const
{
    if (index >= 0)
        return (flags & (uint16_t)(1 << index)) ? true : false;
    return true;
}
}   // namespace f4m_140148850

// @f4 0x140148870
// TESActorBaseData::QBaseTemplateForm   tesactorbasedata.cpp:280
namespace f4m_140148880 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* TESActorBaseData_QBaseTemplateForm(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_140148880

// @f4 0x140148880
// TESActorBaseData::GetTemplateForm   tesactorbasedata.cpp:286
namespace f4m_140148890 {
// addr: 0x140148890
// src: reasoned name

struct Self_140148890
{
    char pad000[0x16];
    uint16_t m_w16;
    char pad018[0x18];
    void* m_p30;
    void** m_p38;
};

void* TESActorBaseData_GetTemplateForm(Self_140148890* self, int a2)
{
    void* p = NULL;
    bool ok = true;
    if (a2 >= 0)
        ok = (self->m_w16 & (uint16_t)(1 << a2)) != 0;
    if (ok)
    {
        if (self->m_p38)
            p = self->m_p38[a2];
        if (!p)
            p = self->m_p30;
    }
    return p;
}
}   // namespace f4m_140148890

// @f4 0x1401488d0
// TESActorBaseData::SetBaseTemplateForm   tesactorbasedata.cpp:302
namespace f4m_1401488e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void TESActorBaseData_SetBaseTemplateForm(UnkObject* self, void* value) {
    self->unk30 = value;
}
}   // namespace f4m_1401488e0

// @f4 0x1401488e0
// TESActorBaseData::SetTemplateForm   tesactorbasedata.cpp:308
#pragma push_macro("MemoryManager_1401488f0")
namespace f4m_1401488f0 {
// addr: 0x1401488f0
// src: reasoned from PC_PDB_2019 0x1401488f0

#define MemoryManager_1401488f0 MemoryManager

class TESForm_1401488f0;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager_1401488f0 {
public:
    static MemoryManager_1401488f0& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager_1401488f0*>(DAT_1438cc980);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned) throw();
    void Deallocate(void* apMemory, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

// Which part of an actor base a template form supplies.
enum TEMPLATE_USE_FLAG_1401488f0 {
    TEMPLATE_USE_FLAG_COUNT_1401488f0 = 13
};

class TESActorBaseData_1401488f0 {
public:
    // SetTemplateForm
    void TESActorBaseData_SetTemplateForm(TESForm_1401488f0* apTemplate, TEMPLATE_USE_FLAG_1401488f0 aeFlag);

private:
    void* pVtbl;                            // +0x00
    uint8_t actorData[20];                  // +0x08
    int32_t iChangeFlags;                   // +0x1c
    void* pDeathItem;                       // +0x20
    void* pVoiceType;                       // +0x28
    TESForm_1401488f0* pBaseTemplateForm;   // +0x30
    TESForm_1401488f0** ppTemplateFormA;    // +0x38
};

// Stores the template form for one use flag. The per-flag table is allocated on
// first use and released again once every slot is empty.
void TESActorBaseData_1401488f0::TESActorBaseData_SetTemplateForm(TESForm_1401488f0* apTemplate, TEMPLATE_USE_FLAG_1401488f0 aeFlag)
{
    if (aeFlag >= TEMPLATE_USE_FLAG_COUNT_1401488f0)
        return;

    if (apTemplate != nullptr)
    {
        if (ppTemplateFormA == nullptr)
        {
            ppTemplateFormA = (TESForm_1401488f0**)MemoryManager_1401488f0::GetSingleton().Allocate(
                sizeof(TESForm_1401488f0*) * TEMPLATE_USE_FLAG_COUNT_1401488f0, 0, false);
            memset(ppTemplateFormA, 0, sizeof(TESForm_1401488f0*) * TEMPLATE_USE_FLAG_COUNT_1401488f0);
        }
        ppTemplateFormA[aeFlag] = apTemplate;
        return;
    }

    if (ppTemplateFormA == nullptr)
        return;

    ppTemplateFormA[aeFlag] = nullptr;
    bool bAnyRemaining = false;
    for (uint32_t i = 0; i < TEMPLATE_USE_FLAG_COUNT_1401488f0 && !bAnyRemaining; ++i)
        bAnyRemaining = (ppTemplateFormA[i] != nullptr);
    if (bAnyRemaining)
        return;

    TESForm_1401488f0** ppOldForms = ppTemplateFormA;
    MemoryManager_1401488f0::GetSingleton().Deallocate(ppOldForms, false);
    ppTemplateFormA = nullptr;
}
}   // namespace f4m_1401488f0
#pragma pop_macro("MemoryManager_1401488f0")

// @f4 0x140148a10
// TESActorBaseData::GetUsesLeveledTemplate   tesactorbasedata.cpp:352
namespace f4m_140148a20 {
// Answers whether an actor base takes any of the checked template parts from a leveled character: with all parts
// checked the base template form alone may answer, otherwise each checked part's template form is tested in turn.
// An actor base that uses no template parts answers false.
// Names from the PDB (src: PDB 1.10.155): TESActorBaseData with GetUsesLeveledTemplate, actorData, pBaseTemplateForm
// and ppTemplateFormA, ACTOR_BASE_DATA with sTemplateUseFlags, TESForm's cFormType, LVLN_ID; class names also from RTTI.
// The types are private stand-ins until include/ has them, with offset names for the ranges this function does not
// touch.

// src: PDB 1.10.155
enum ENUM_FORM_ID
{
    LVLN_ID = 0x2E
};

// src: RTTI; member from PDB 1.10.155
class TESForm
{
public:
    uint8_t unknown000[0x1A];
    uint8_t cFormType;   // 1A
};

// src: PDB 1.10.155 (member)
struct ACTOR_BASE_DATA
{
    uint8_t  unknown000[0xE];
    uint16_t sTemplateUseFlags;   // 0E
    uint8_t  unknown010[0x4];
};

// src: RTTI; members from PDB 1.10.155
class TESActorBaseData
{
public:
    bool GetUsesLeveledTemplate(uint32_t checkFlags) const;

    uint8_t         unknown000[0x8];
    ACTOR_BASE_DATA actorData;           // 08
    uint8_t         unknown01C[0x14];
    TESForm*        pBaseTemplateForm;   // 30
    TESForm**       ppTemplateFormA;     // 38
};

bool TESActorBaseData::GetUsesLeveledTemplate(uint32_t checkFlags) const
{
    if (actorData.sTemplateUseFlags)
    {
        if (checkFlags == static_cast<uint32_t>(-1) && pBaseTemplateForm && pBaseTemplateForm->cFormType == LVLN_ID)
            return true;

        bool usesLeveled = false;
        if (ppTemplateFormA)
        {
            // one template form per template use flag
            for (uint32_t i = 0; i < 13 && !usesLeveled; ++i)
                usesLeveled = (checkFlags & (1 << i)) > 0 && ppTemplateFormA[i] && ppTemplateFormA[i]->cFormType == LVLN_ID;
        }
        return usesLeveled;
    }
    return false;
}
}   // namespace f4m_140148a20

// @f4 0x140148a80
// TESActorBaseData::GetUsesTemplate   tesactorbasedata.cpp:377
namespace f4m_140148a90 {
struct FUN_140148a90_Obj {  // src: reasoned
    uint8_t pad0[0x16];
    uint16_t count;
    uint8_t pad1[0x30 - 0x18];
    void* direct;
    void** table;
    bool TESActorBaseData_GetUsesTemplate();
};

bool FUN_140148a90_Obj::TESActorBaseData_GetUsesTemplate()
{
    bool found = false;
    if (count != 0) {
        found = direct != 0;
        if (!found) {
            void** p = table;
            if (p) {
                for (uint32_t i = 0; i < 13 && !found; i++)
                    found = p[i] != 0;
            }
        }
    }
    return found;
}
}   // namespace f4m_140148a90

// @f4 0x140148ad0
// TESActorBaseData::IsTemplateLeveled   tesactorbasedata.cpp:397
namespace f4m_140148ae0 {
// Attached object; only its type byte is read.
struct AttachedObject
{
    uint8_t headerData[0x1a];
    uint8_t type;  // 0x1a
};

// Container with one primary attachment and thirteen masked slots.
struct AttachmentSet
{
    uint8_t headerData[0x16];
    uint16_t count;                // 0x16
    uint8_t pad[0x18];
    AttachedObject* primary;       // 0x30
    AttachedObject** slots;        // 0x38
};

// True when the primary (for an all-slots mask) or any slot selected by mask holds a type 0x2e object.
bool TESActorBaseData_IsTemplateLeveled(const AttachmentSet* set, uint32_t mask)
{
    if (set->count)
    {
        if (mask == 0xffffffff && set->primary && set->primary->type == 0x2e)
            return true;

        AttachedObject** slots = set->slots;
        bool found = false;
        if (slots)
        {
            uint32_t index = 0;
            uint32_t bit = 1;
            for (; index < 13; ++index)
            {
                if (found)
                    break;
                found = (mask & bit) > 0 && *slots && (*slots)->type == 0x2e;
                bit = _rotl(bit, 1);
                ++slots;
            }
        }
        return found;
    }
    return false;
}
}   // namespace f4m_140148ae0

// @f4 0x140148b40
// TESActorBaseData::ShouldCalcLegendary   tesactorbasedata.cpp:417
namespace f4m_140148b50 {
struct Target_140148b50
{
    char pad[0x30];
    float chance;       // 0x30
};

struct Owner_140148b50
{
    char pad[0x40];
    Target_140148b50* target;   // 0x40
    void* other;                // 0x48
};

extern uint32_t DAT_1436d6490;
extern uint32_t uimundanecount;
extern void* pPlayer;

uint32_t PlayerCharacter_GetDifficultyLevel(void* p);
void GamePlayFormulas_GetDifficultyLegendaryMultipliers(uint32_t id, float* a, float* b);
uint32_t BSRandom_UnsignedInt(uint32_t lo, uint32_t hi);

bool TESActorBaseData_ShouldCalcLegendary(Owner_140148b50* self)
{
    float base = (float)DAT_1436d6490;
    float chance;
    if (self->target)
        chance = self->target->chance;
    else
        chance = 0.0f;
    float a = 1.0f;
    float b = 1.0f;
    GamePlayFormulas_GetDifficultyLegendaryMultipliers(PlayerCharacter_GetDifficultyLevel(pPlayer), &a, &b);
    chance = chance * a;
    ++uimundanecount;
    if (uimundanecount > (uint32_t)(int64_t)(b * base))
    {
        if (self->other && self->target)
        {
            if (!((float)BSRandom_UnsignedInt(0, 100) >= chance))
            {
                uimundanecount = 0;
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140148b50

// @f4 0x140149400
// TESActorBaseData::HasCircularTemplateHierarchy   tesactorbasedata.cpp:601
#pragma push_macro("checkedmap_f")
#pragma push_macro("DAT_1458d3600")
#pragma push_macro("DAT_1458d3608")
#pragma push_macro("DAT_1458d3610")
#pragma push_macro("DAT_1458d3618")
#pragma push_macro("DAT_1458d361c")
namespace f4m_140149410 {
extern "C" uint64_t DAT_142c58b08;
extern "C" uint64_t DAT_142c58b48;
extern "C" char HasCircularTemplateHierarchy_2_destroy_checkedmap[];
extern "C" uint8_t uimundanecount[];
#define checkedmap_f (*(uint64_t*)(uimundanecount + 0x8))
#define DAT_1458d3600 (*(uint32_t*)(uimundanecount + 0x10))
#define DAT_1458d3608 (*(uint64_t*)(uimundanecount + 0x18))
#define DAT_1458d3610 (*(uint32_t*)(uimundanecount + 0x20))
#define DAT_1458d3618 (*(uint32_t*)(uimundanecount + 0x28))
#define DAT_1458d361c (*(uint32_t*)(uimundanecount + 0x2c))

void* NiMalloc(uint64_t size);
void atexit_f(void* cleanup);
void NiTMapBase_SetAt(void* map, void* key, bool value);
void lambda_8357fd8f_op_call(bool** result, void* form);
void NiTMapBase_RemoveAll(void* map);

struct Actor_140149410
{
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
    void* templateForm;  
    void** templates;    
};

struct MapItem_140149410
{
    MapItem_140149410* next; 
    void* key;               
    uint8_t value;           
};

struct MapVTable_140149410
{
    void* unk00;                                        
    uint32_t (*getIndex)(void* map, void* key);         
    bool (*compare)(void* map, void* key1, void* key2); 
};

struct MapObject_140149410
{
    MapVTable_140149410* vtable; 
};

bool TESActorBaseData_HasCircularTemplateHierarchy(Actor_140149410* actor)
{
    uint64_t slot = 0;
    uint32_t flags = DAT_1458d3618;

    if ((flags & 1) == 0)
    {
        DAT_1458d3600 = 0x25;
        DAT_1458d3618 = flags | 1;
        checkedmap_f = reinterpret_cast<uint64_t>(&DAT_142c58b08);
        DAT_1458d3610 = static_cast<uint32_t>(slot);
        void* buckets = NiMalloc(0x128);
        DAT_1458d3608 = reinterpret_cast<uint64_t>(buckets);
        memset(buckets, 0, static_cast<size_t>(DAT_1458d3600) * 8);
        checkedmap_f = reinterpret_cast<uint64_t>(&DAT_142c58b48);
        atexit_f(reinterpret_cast<void*>(&HasCircularTemplateHierarchy_2_destroy_checkedmap));
    }

    bool found = false;

    if (actor->templateForm == 0 && actor->templates == 0)
        return false;

    ++DAT_1458d361c;
    NiTMapBase_SetAt(reinterpret_cast<void*>(&checkedmap_f), actor, true);

    bool* resultSlot = &found;
    if (actor->templateForm != 0)
        lambda_8357fd8f_op_call(&resultSlot, actor->templateForm);

    if (actor->templates != 0)
    {
        MapObject_140149410* map = reinterpret_cast<MapObject_140149410*>(&checkedmap_f);
        uint64_t remaining = 13;

        while (remaining != 0)
        {
            void* templ = actor->templates[slot];
            if (templ != 0)
            {
                uint32_t itemIndex = map->vtable->getIndex(map, templ);
                MapItem_140149410* item = reinterpret_cast<MapItem_140149410**>(DAT_1458d3608)[itemIndex];

                while (item != 0)
                {
                    if (map->vtable->compare(map, templ, item->key))
                    {
                        if (item->value != 0)
                            found = true;
                        else
                            found = TESActorBaseData_HasCircularTemplateHierarchy(reinterpret_cast<Actor_140149410*>(templ));
                        break;
                    }
                    item = item->next;
                }

                if (item == 0)
                    found = TESActorBaseData_HasCircularTemplateHierarchy(reinterpret_cast<Actor_140149410*>(templ));
            }

            ++slot;
            --remaining;
        }
    }

    --DAT_1458d361c;
    if (DAT_1458d361c == 0)
        NiTMapBase_RemoveAll(reinterpret_cast<void*>(&checkedmap_f));

    return found;
}
}   // namespace f4m_140149410
#pragma pop_macro("checkedmap_f")
#pragma pop_macro("DAT_1458d3600")
#pragma pop_macro("DAT_1458d3608")
#pragma pop_macro("DAT_1458d3610")
#pragma pop_macro("DAT_1458d3618")
#pragma pop_macro("DAT_1458d361c")

// @f4 0x1401495c0
// TESActorBaseData::IsActorBaseInTemplateHierarchy   tesactorbasedata.cpp:653
namespace f4m_1401495d0 {
struct Node_1401495d0 {
    uint8_t unk00[0x1a];
    uint8_t type;              
};

struct Container_1401495d0 {
    uint8_t unk00[0x98];
    Node_1401495d0* child;     
    Node_1401495d0** slots;    
};

bool TESActorBaseData_IsActorBaseInTemplateHierarchy(Node_1401495d0* self, Container_1401495d0* container);

bool TESActorBaseData_IsActorBaseInTemplateHierarchy(Node_1401495d0* self, Container_1401495d0* container)
{
    bool found = false;
    Node_1401495d0* child = container->child;
    if (child != 0) {
        if (child == self) {
            found = true;
        } else if (child->type == 0x2d) {
            found = TESActorBaseData_IsActorBaseInTemplateHierarchy(self, (Container_1401495d0*)child);
        }
    }
    if (container->slots != 0) {
        for (uint32_t i = 0; i < 0xd; ++i) {
            if (found)
                break;
            Node_1401495d0* slot = container->slots[i];
            if (slot != 0) {
                if (slot == self) {
                    found = true;
                } else if (slot->type == 0x2d) {
                    found = TESActorBaseData_IsActorBaseInTemplateHierarchy(self, (Container_1401495d0*)slot);
                }
            }
        }
    }
    return found;
}
}   // namespace f4m_1401495d0

// @f4 0x140149680
// TESActorBaseData::GetLeveledTemplateForFlagInHierarchy   tesactorbasedata.cpp:686
namespace f4m_140149690 {
struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
};

struct TemplatedForm : Form
{
    uint8_t templateState[0x7e - sizeof(Form)];
    uint16_t templateFlags;
    uint64_t templateMetadata[3];
    Form* defaultTemplate;
    Form** templates;

    Form* TESActorBaseData_GetLeveledTemplateForFlagInHierarchy(int32_t slot) const;

    Form* GetTemplate(int32_t slot) const
    {
        Form* source = 0;
        bool useTemplate = true;
        if (slot >= 0)
        {
            useTemplate = UsesTemplate(slot);
        }
        if (useTemplate)
        {
            if (templates)
            {
                source = templates[slot];
            }
            if (!source)
            {
                source = defaultTemplate;
            }
        }
        return source;
    }

    bool UsesTemplate(int32_t slot) const
    {
        const uint16_t mask = static_cast<uint16_t>(1u << slot);
        return (templateFlags & mask) ? true : false;
    }
};

Form* TESActorBaseData_GetLeveledTemplateForFlagInHierarchy(const TemplatedForm* form, int32_t slot);

Form* TemplatedForm::TESActorBaseData_GetLeveledTemplateForFlagInHierarchy(int32_t slot) const
{
    Form* source = GetTemplate(slot);
    if (source)
    {
        const uint8_t templatedFormType = 0x2d;
        const uint8_t terminalFormType = 0x2e;
        const uint8_t formType = source->formType;
        if (formType == templatedFormType)
        {
            return f4m_140149690::TESActorBaseData_GetLeveledTemplateForFlagInHierarchy(static_cast<const TemplatedForm*>(source), slot);
        }
        if (formType != terminalFormType)
        {
            source = 0;
        }
    }
    return source;
}
}   // namespace f4m_140149690

// @f4 0x1401496f0
// TESActorBaseData::SetFlags   tesactorbasedata.cpp:1086
namespace f4m_140149700 {
// The record that holds the part at 0x68 (virtual 0x68).
class FUN_140149700_Outer
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();    virtual void Notify(int32_t kind);
};

// Reasoned: a part that stores a value and tells its record (kind 2).
struct FUN_140149700_Part
{
    uint64_t unk00;
    uint32_t value; // 0x08
};

void TESActorBaseData_SetFlags(FUN_140149700_Part* part, uint32_t value)
{
    part->value = value;
    FUN_140149700_Outer* outer = reinterpret_cast<FUN_140149700_Outer*>(reinterpret_cast<char*>(part) - 0x68);
    if (outer)
        outer->Notify(2);
}
}   // namespace f4m_140149700

// @f4 0x140149710
// TESActorBaseData::SetFlagBit   tesactorbasedata.cpp:1094
namespace f4m_140149720 {
// Sets or clears one flag bit of the actor base data. For the first flag, and when a record is
// set, it also tells the owning form that it changed (marking the save game change when one exists).

struct BGSChangeFlags {
    uint32_t flags;
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0a();
    virtual void V0b();
    virtual void V0c();
    virtual void MarkChanged(uint32_t flags);       // +0x68
    virtual void MarkChangedForSave(uint32_t flags);  // +0x70
    uint8_t unk08[0x60];
};

class TESActorBaseData {
public:
    virtual ~TESActorBaseData();
    void SetFlag(uint32_t mask, bool value, bool notify);
    uint32_t flags;  // +0x08
};

class TESNPC : public TESForm, public TESActorBaseData {
};

class BGSSaveLoadGame {
public:
    bool GetChange(TESForm* form, BGSChangeFlags flags);
};

extern BGSSaveLoadGame* pSaveLoadGame;

// src: RTTI (class names); reasoned name for the member
void TESActorBaseData::SetFlag(uint32_t mask, bool value, bool notify)
{
    bool current = (flags & mask) != 0;
    if (current != value) {
        if (mask == 1) {
            TESForm* form = dynamic_cast<TESForm*>(this);
            if (form) {
                BGSChangeFlags change = { 0x1000000 };
                bool changed = pSaveLoadGame->GetChange(form, change);
                TESNPC* npc = static_cast<TESNPC*>(this);
                if (!changed) {
                    if (npc)
                        npc->MarkChanged(0x1000000);
                } else {
                    if (npc)
                        npc->MarkChangedForSave(0x1000000);
                }
            }
        } else if (notify) {
            TESNPC* npc = static_cast<TESNPC*>(this);
            if (npc)
                npc->MarkChanged(2);
        }
    }
    if (value)
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140149720

// @f4 0x1401497e0
// TESActorBaseData::GetLevel   tesactorbasedata.cpp:1152
namespace f4m_1401497f0 {
// src: PC_PDB_2019 0x1401497f0

extern float DAT_142c4b194;                   // level multiplier
extern struct PlayerCharacter* pPlayer; // player singleton

struct TESNPC;

struct PlayerCharacter
{
    uint8_t pad00[0xe0];
    TESNPC* actorBase;                        // 0xe0
};

struct TESActorBaseData
{
    void* vtable;                             // 0x00
    uint32_t flags;                           // 0x08
    uint16_t unk0C;                           // 0x0c
    uint16_t level;                           // 0x0e
    uint16_t calcMinLevel;                    // 0x10
    uint16_t calcMaxLevel;                    // 0x12

    unsigned short GetLevel() const;
};

struct TESNpcHead
{
    void* vtable;                             // 0x00
    uint8_t pad[0x60];                        // 0x08
};

struct TESNPC : TESNpcHead, TESActorBaseData
{
};

unsigned short TESActorBaseData::GetLevel() const
{
    const bool pcLevelMult = ((this->flags >> 7) & 1) != 0;
    unsigned short level = this->level;

    if (pcLevelMult) {
        float mult = (float)level * DAT_142c4b194;

        TESNPC* npc = pPlayer->actorBase;
        TESActorBaseData* base = npc;
        if (base != 0) {
            level = (unsigned short)((float)base->level * mult);
        }

        if (this->calcMinLevel != 0 && level < this->calcMinLevel) {
            return this->calcMinLevel;
        }

        if (this->calcMaxLevel != 0 && level > this->calcMaxLevel) {
            level = this->calcMaxLevel;
        }
    }

    return level;
}
}   // namespace f4m_1401497f0

// @f4 0x140149860
// TESActorBaseData::SetLevel   tesactorbasedata.cpp:1186
namespace f4m_140149870 {
// src: reasoned — updates a component word and marks its containing form
// changed.
void SetFormComponentWord7(void *component, uint16_t value) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<uint16_t *>(data + 0xE) = value;
  void *form = data - 0x68;
  if (form) {
    typedef void (*AddChange)(void *form, uint32_t flags);
    AddChange *methods = *static_cast<AddChange **>(form);
    methods[13](form, 2);
  }
}
}   // namespace f4m_140149870

// @f4 0x140149880
// TESActorBaseData::SetCalcLevelMin   tesactorbasedata.cpp:1123
namespace f4m_140149890 {
// src: reasoned — updates a component word and marks its containing form
// changed.
void SetFormComponentWord8(void *component, uint16_t value) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<uint16_t *>(data + 0x10) = value;
  void *form = data - 0x68;
  if (form) {
    typedef void (*AddChange)(void *form, uint32_t flags);
    AddChange *methods = *static_cast<AddChange **>(form);
    methods[13](form, 2);
  }
}
}   // namespace f4m_140149890

// @f4 0x1401498a0
// TESActorBaseData::SetCalcLevelMax   tesactorbasedata.cpp:1132
namespace f4m_1401498b0 {
// src: reasoned — updates a component word and marks its containing form
// changed.
void SetFormComponentWord9(void *component, uint16_t value) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<uint16_t *>(data + 0x12) = value;
  void *form = data - 0x68;
  if (form) {
    typedef void (*AddChange)(void *form, uint32_t flags);
    AddChange *methods = *static_cast<AddChange **>(form);
    methods[13](form, 2);
  }
}
}   // namespace f4m_1401498b0

// @f4 0x1401498c0
// TESActorBaseData::SetBaseDisposition   tesactorbasedata.cpp:1141
namespace f4m_1401498d0 {
// src: reasoned — updates a component word and marks its containing form
// changed.
void SetFormComponentWord10(void *component, uint16_t value) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<uint16_t *>(data + 0x14) = value;
  void *form = data - 0x68;
  if (form) {
    typedef void (*AddChange)(void *form, uint32_t flags);
    AddChange *methods = *static_cast<AddChange **>(form);
    methods[13](form, 2);
  }
}
}   // namespace f4m_1401498d0

// @f4 0x1401498e0
// TESActorBaseData::SetXPValueOffset   tesactorbasedata.cpp:1197
namespace f4m_1401498f0 {
// src: reasoned — updates a component word and marks its containing form
// changed.
void SetFormComponentWord6(void *component, uint16_t value) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<uint16_t *>(data + 0xC) = value;
  void *form = data - 0x68;
  if (form) {
    typedef void (*AddChange)(void *form, uint32_t flags);
    AddChange *methods = *static_cast<AddChange **>(form);
    methods[13](form, 2);
  }
}
}   // namespace f4m_1401498f0

// @f4 0x140149900
// TESActorBaseData::GetFactionReaction   tesactorbasedata.cpp:1212
namespace f4m_140149910 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apEntry) throw() : pEntry(apEntry) {}

    T& operator*() const throw() { return *pEntry; }
    BSTArrayIterator& operator++() throw() { ++pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& arRhs) const throw() { return pEntry != arRhs.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    __forceinline iterator begin() throw()
    {
        T* first;
        if (!size)
            first = 0;
        else
            first = static_cast<T*>(this->data);
        return iterator(first);
    }

    __forceinline iterator end() throw()
    {
        T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<T*>(this->data) + size;
        return iterator(last);
    }
};

class TESFullName : public BaseFormComponent {
public:
    void* sFullName;
};

class TESReactionForm : public BaseFormComponent {
public:
    int GetReaction(TESForm* apForm) throw();

    char reactionData[0x20];
};

struct FACTION_DATA {
    unsigned int iFlags;
};

class TESFaction : public TESForm, public TESFullName, public TESReactionForm {
public:
    FACTION_DATA data;
};

struct FACTION_RANK {
    TESFaction* pFaction;
    signed char cRank;
};

struct ACTOR_BASE_DATA {
    char data[20];
};

class TESActorBase;

class TESActorBaseData : public BaseFormComponent {
public:
    int GetFactionReaction(TESActorBase* apActorBase, int& airank) throw();

    ACTOR_BASE_DATA actorData;
    int iChangeFlags;
    TESForm* pDeathItem;
    TESForm* pVoiceType;
    TESForm* pBaseTemplateForm;
    TESForm** ppTemplateFormA;
    TESForm* pLegendChance;
    TESForm* pLegendTemplate;
    BSTArray<FACTION_RANK> FactionsA;
};

class TESBoundAnimObject : public TESForm {
public:
    char boundObjectData[0x48];
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {
};

class PlayerCharacter;
TESActorBase* Actor_GetActorBase(PlayerCharacter* apActor) throw();
extern PlayerCharacter* pPlayer;

// src: PC_PDB_2019 0x140149910
int TESActorBaseData::GetFactionReaction(TESActorBase* apActorBase, int& airank) throw()
{
    int iBestReaction = 0;
    int iBestRank = 0;
    int iWorstRank = 0;
    int iWorstReaction = 10000;

    for (FACTION_RANK& mine : FactionsA) {
        for (FACTION_RANK& theirs : apActorBase->FactionsA) {
            if (theirs.cRank > -1) {
                if ((unsigned char)(theirs.pFaction->data.iFlags >> 2) & 1) {
                    if (apActorBase == Actor_GetActorBase(pPlayer))
                        continue;
                }
                int iReaction = mine.pFaction->GetReaction(theirs.pFaction);
                if (theirs.pFaction == mine.pFaction && iBestReaction < iReaction) {
                    iBestRank = theirs.cRank;
                    iBestReaction = iReaction;
                } else if (iReaction != 0 && iWorstReaction > iReaction) {
                    iWorstRank = theirs.cRank;
                    iWorstReaction = iReaction;
                }
            }
        }
    }

    if (iBestReaction != 0) {
        airank = iBestRank;
        return iBestReaction;
    }
    if (iWorstReaction != 10000) {
        airank = iWorstRank;
        return iWorstReaction;
    }
    return 0;
}
}   // namespace f4m_140149910

// @f4 0x140149a70
// TESActorBaseData::GetFactionRank   tesactorbasedata.cpp:866
namespace f4m_140149a80 {
struct TargetObject // src: reasoned
{
    uint64_t unk00[11];
    uint32_t flags;

    bool HasFlag2() const
    {
        return ( ( flags >> 2 ) & 1 ) != 0;
    }
};

struct ObjectByteEntry // src: reasoned
{
    TargetObject* object;
    uint8_t value;
};

struct ObjectByteTable // src: reasoned
{
    uint64_t unk00[10];
    ObjectByteEntry* data;
    uint32_t capacity;
    uint32_t unk5C;
    uint32_t size;

    bool empty() const
    {
        return size == 0;
    }

    ObjectByteEntry* begin() const
    {
        return empty() ? nullptr : data;
    }

    ObjectByteEntry* end() const
    {
        return empty() ? nullptr : ( data + size );
    }

    uint8_t TESActorBaseData_GetFactionRank( TargetObject* target, bool filterFlag ) const;
};

uint8_t ObjectByteTable::TESActorBaseData_GetFactionRank( TargetObject* target, bool filterFlag ) const
{
    ObjectByteEntry* it = begin();
    ObjectByteEntry* last = end();
    while ( it != last )
    {
        TargetObject* obj = it->object;
        if ( target == obj && ( !filterFlag || !obj->HasFlag2() ) )
        {
            return it->value;
        }
        ++it;
    }
    return 0xfe;
}
}   // namespace f4m_140149a80

// @f4 0x140149c70
// TESActorBaseData::SetVoiceType   tesactorbasedata.cpp:2952
namespace f4m_140149c80 {
void TESActorBaseData_SetVoiceType(unsigned char* object, uint64_t value)
{
    *reinterpret_cast<uint64_t*>(object + 0x28) = value;
}
}   // namespace f4m_140149c80

// @f4 0x140149c80
// TESActorBaseData::AddFormChange   tesactorbasedata.cpp:2800
namespace f4m_140149c90 {
// The record that holds the part at 0x68 (virtual 0x68).
class FUN_140149c90_Outer
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();    virtual void Run();
};

struct FUN_140149c90_Inner;

// Reasoned: runs the record a part belongs to (both may be NULL).
void TESActorBaseData_AddFormChange(FUN_140149c90_Inner* part)
{
    if (part)
    {
        FUN_140149c90_Outer* outer = reinterpret_cast<FUN_140149c90_Outer*>(reinterpret_cast<char*>(part) - 0x68);
        if (outer)
            outer->Run();
    }
}
}   // namespace f4m_140149c90

// @f4 0x140149ca0
// TESActorBaseData::RemoveFormChange   tesactorbasedata.cpp:2811
namespace f4m_140149cb0 {
// The record that holds the part at 0x68 (virtual 0x70).
class FUN_140149cb0_Outer
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();    virtual void Run();
};

struct FUN_140149cb0_Inner;

// Reasoned: runs the record a part belongs to (both may be NULL).
void TESActorBaseData_RemoveFormChange(FUN_140149cb0_Inner* part)
{
    if (part)
    {
        FUN_140149cb0_Outer* outer = reinterpret_cast<FUN_140149cb0_Outer*>(reinterpret_cast<char*>(part) - 0x68);
        if (outer)
            outer->Run();
    }
}
}   // namespace f4m_140149cb0

// @f4 0x140149cc0
// TESActorBaseData::AddChangeFlags   tesactorbasedata.cpp:2822
namespace f4m_140149cd0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140149cd0 {
    uint8_t unknown0[0x1c];
    int value;
};

// Merges the incoming flags into the object's field.
void TESActorBaseData_AddChangeFlags(Owner_140149cd0* p, int value)
{
    p->value |= value;
}
}   // namespace f4m_140149cd0

// @f4 0x140149cd0
// TESActorBaseData::RemoveChangeFlags   tesactorbasedata.cpp:2827
namespace f4m_140149ce0 {
// The object this accessor works on; the flags it clears live in the 32-bit word at 0x1c.
struct Rec140149ce0 {
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    uint64_t unk10;   // 0x10
    uint32_t unk18;   // 0x18
    uint32_t unk1C;   // 0x1c
};

// Clears the given flag bits.
void TESActorBaseData_RemoveChangeFlags(Rec140149ce0* self, uint32_t mask)
{
    self->unk1C &= ~mask;
}
}   // namespace f4m_140149ce0

// @f4 0x140149ce0
// TESActorBaseData::SaveGame   tesactorbasedata.cpp:2835
namespace f4m_140149cf0 {
class TESForm;
class TESFaction;

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveDataEndian(const void* data, unsigned int size, unsigned int elementSize, unsigned int flags);
    void SaveVariableSizedValue(unsigned int value);
    void SaveFormID(const TESForm* form, unsigned int flags);

    void SaveByte(unsigned char value)
    {
        const unsigned int end = position + 1;
        if (end > capacity)
            ExpandBuffer(end);
        buffer[position] = value;
        position = end;
    }

protected:
    void ExpandBuffer(unsigned int capacity);

private:
    unsigned char* buffer;
    unsigned int capacity;
    unsigned int position;
};

#pragma pack(push, 1)
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
    unsigned char header[3];
    unsigned int changeFlags;

public:
    enum ChangeFlag { kActorBaseData = 1, kFactions = 6 };
    bool HasChange(ChangeFlag change) const { return (changeFlags >> change & 1) != 0; }
};
#pragma pack(pop)

struct ACTOR_BASE_DATA {
    unsigned int flags;
    unsigned short experienceOffset;
    unsigned short level;
    unsigned short calcMinLevel;
    unsigned short calcMaxLevel;
    unsigned short baseDisposition;
    unsigned short templateUseFlags;
    unsigned char padding[4];
};

struct FACTION_RANK {
    TESForm* faction;
    signed char rank;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

class TESActorBaseData {
public:
    virtual ~TESActorBaseData();
    void SaveGame(BGSSaveFormBuffer* saveBuffer);

private:
    ACTOR_BASE_DATA actorData;
    unsigned char beforeFactions[0x50 - 8 - sizeof(ACTOR_BASE_DATA)];
    BSTArray<FACTION_RANK> factions;
};

// src: PC_PDB_2019 0x140149cf0
void TESActorBaseData::SaveGame(BGSSaveFormBuffer* saveBuffer)
{
    if (saveBuffer->HasChange(BGSSaveFormBuffer::kActorBaseData))
        saveBuffer->SaveDataEndian(&actorData, sizeof(actorData), 1, 0);

    if (saveBuffer->HasChange(BGSSaveFormBuffer::kFactions)) {
        const unsigned int count = &factions ? factions.size : 0;
        saveBuffer->SaveVariableSizedValue(count);
        for (unsigned int index = 0; index < count; ++index) {
            const FACTION_RANK& rank = factions[index];
            saveBuffer->SaveFormID(rank.faction, 0);
            saveBuffer->SaveByte(static_cast<unsigned char>(rank.rank));
        }
    }
}
}   // namespace f4m_140149cf0

// @f4 0x14014a0c0
// TESActorBaseData::SetPCFactionFlags   tesactorbasedata.cpp:2903
namespace f4m_14014a0d0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (TESFaction: its flags at 0x58)
class TESFaction
{
public:
    bool IsFlag2Set() const { return ((uiFlags >> 2) & 1) != 0; }

    char cTESFaction[0x58];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (FACTION_RANK, 16 bytes)
struct FACTION_RANK
{
    TESFaction* pFaction;
    signed char cRank;
};

enum PC_FACTION_FLAG
{
};

// src: PC_PDB_2019 (TESActorBaseData, 104 bytes: FactionsA at 0x50)
class TESActorBaseData
{
public:
    void SetPCFactionFlags(PC_FACTION_FLAG aeflag);

    void* pVTable;
    char cData[0x48];
    BSTArray<FACTION_RANK> FactionsA;
};

// src: PC_PDB_2019 (TESActorBase: its TESActorBaseData at 0x68)
class TESActorBase
{
public:
    char cTESActorBase[0x68];
    TESActorBaseData kActorBaseData;
};

// src: PC_PDB_2019 (Actor::GetActorBase)
class Actor
{
public:
    TESActorBase* GetActorBase() const;
};

extern Actor* pPlayer;   // the player

// The faction flag setters of TESActorBaseData.cpp, by PC_FACTION_FLAG.
void SetFactionPCMurder_f(TESFaction* apFaction);
void SetFactionPCAttack_f(TESFaction* apFaction);
void SetFactionPCAnEnemy_f(TESFaction* apFaction);

// The rank the actor base data has in the faction: -1 when it is listed with no rank, -2 when it is not listed (a faction
// with flag 2 never counts).
inline signed char GetFactionRank(const TESActorBaseData& arData, const TESFaction* apFaction)
{
    for (BSTArray<FACTION_RANK>::const_iterator it = arData.FactionsA.begin(), itEnd = arData.FactionsA.end(); it != itEnd; ++it)
    {
        if (apFaction == it->pFaction && !it->pFaction->IsFlag2Set())
            return it->cRank;
    }
    return -2;
}

// Sets a faction flag on each faction of the actor base, except those the player is listed in with no rank.
// src: PC_PDB_2019 0x14014a0d0
void TESActorBaseData::SetPCFactionFlags(PC_FACTION_FLAG aeflag)
{
    void (*pSetFlag)(TESFaction*) = 0;
    switch (aeflag)
    {
    case 0:
        pSetFlag = &SetFactionPCMurder_f;
        break;
    case 1:
        pSetFlag = &SetFactionPCAttack_f;
        break;
    case 2:
        pSetFlag = &SetFactionPCAnEnemy_f;
        break;
    }
    if (pSetFlag)
    {
        for (BSTArray<FACTION_RANK>::const_iterator it = FactionsA.begin(), itEnd = FactionsA.end(); it != itEnd; ++it)
        {
            TESFaction* pFaction = it->pFaction;
            if (pFaction && GetFactionRank(pPlayer->GetActorBase()->kActorBaseData, pFaction) != -1)
                pSetFlag(it->pFaction);
        }
    }
}
}   // namespace f4m_14014a0d0

// @f4 0x14014a1d0
// TESActorBaseData::IsInFaction   tesactorbasedata.cpp:2934
namespace f4m_14014a1e0 {
struct Entry_14014a1e0 {
    uint64_t key;
    int8_t value;
    char pad[7];
};

struct Table_14014a1e0 {
    char pad[0x50];
    Entry_14014a1e0* data;
    uint32_t capacity;
    uint32_t pad2;
    uint32_t size;
};

bool TESActorBaseData_IsInFaction(Table_14014a1e0* self, uint64_t key)
{
    Entry_14014a1e0* last = 0;
    Entry_14014a1e0* it = last;
    uint32_t n = self->size;
    if (n != 0) {
        it = self->data;
        last = it + n;
    }
    bool found = false;
    for (; it != last; ++it) {
        if (key == it->key) {
            found = it->value > -1;
            break;
        }
    }
    return found;
}
}   // namespace f4m_14014a1e0

// @f4 0x14014a220
// TESActorBaseData::ClearFactions   tesactorbasedata.cpp:172
namespace f4m_14014a230 {
// The thread-local state word at .tls offset 0x9c0.  src: data in the executable
extern "C" { extern __declspec(thread) uint32_t etMemContextS; }

// The saved thread-local state.  src: reasoned name
struct TlsState {
    uint32_t m_uSaved;   // +0x00
};

// The object whose field is cleared.  src: reasoned name
struct GuardObject {
    uint8_t m_pad00[0x50];
    void* m_pField50;      // +0x50
    uint8_t m_pad58[8];
    uint32_t m_uField60;   // +0x60
};

// Guards the thread-local state while clearing the field.  src: reasoned name
void TESActorBaseData_ClearFactions(GuardObject* self)
{
    TlsState state;
    state.m_uSaved = etMemContextS;
    etMemContextS = 0x62;

    if (self->m_pField50)
        self->m_uField60 = 0;

    etMemContextS = state.m_uSaved;
}
}   // namespace f4m_14014a230

// @f4 0x14014a260
// TESActorBaseData::CopyFactions   tesactorbasedata.cpp:179
namespace f4m_14014a270 {
extern __declspec(thread) int32_t etMemContextS;

struct FACTION_RANK {
    uint32_t faction;
    uint8_t rank;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear() {
        if (data) {
            size = 0;
        }
    }

    template <class U, class V>
    bool CopyTo(BSTArray<U, V>& dest) const;
};

struct ACTOR_BASE_DATA {
    uint32_t flags;
    uint16_t magickaOffset;
    uint16_t staminaOffset;
    uint16_t level;
    uint16_t calcMinLevel;
    uint16_t calcMaxLevel;
    uint16_t speedMult;
    uint16_t baseDisposition;
    uint16_t templateFlags;
};

struct BaseFormComponent {
    void* vftable;
};

class TESLevItem;
class BGSVoiceType;
class TESForm;
class TESGlobal;

class TESActorBaseData : public BaseFormComponent {
public:
    ACTOR_BASE_DATA actorData;
    int32_t iChangeFlags;
    TESLevItem* pDeathItem;
    BGSVoiceType* pVoiceType;
    TESForm* pBaseTemplateForm;
    TESForm** ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionsA;

protected:
    void CopyFactions(TESActorBaseData const& arCopyFrom);
};

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() {
        etMemContextS = previous;
    }
};

// src: PC_PDB_2019 0x14014a270
void TESActorBaseData::CopyFactions(TESActorBaseData const& arCopyFrom) {
    AllocationContextScope scope;
    scope.Enter(0x62);

    BSTArray<FACTION_RANK, BSTArrayHeapAllocator>* factions = &FactionsA;
    factions->Clear();

    etMemContextS = 0x62;
    arCopyFrom.FactionsA.CopyTo<FACTION_RANK, BSTArrayHeapAllocator>(*factions);
    scope.Leave();
}
}   // namespace f4m_14014a270

// @f4 0x14014a310
// <lambda_8357fd8f106728cbcb726714431d0311>::operator()   tesactorbasedata.cpp:615
namespace f4m_14014a320 {
struct TESForm;
struct FormMap;

struct FormEntry
{
    FormEntry* next;
    TESForm* key;
    bool value;
};

struct FormMapDispatch
{
    void* destroy;
    uint32_t (*BucketFor)(FormMap* map, TESForm* form);
    bool (*KeysEqual)(FormMap* map, TESForm* left, TESForm* right);
};

struct FormMap
{
    const FormMapDispatch* dispatch;
    uint32_t bucketCount;
    FormEntry** buckets;

    bool HasTrueValue(TESForm* form)
    {
        uint32_t index = dispatch->BucketFor(this, form);
        FormEntry* entry = buckets[index];
        while (entry)
        {
            if (dispatch->KeysEqual(this, form, entry->key))
                return entry->value;
            entry = entry->next;
        }
        return false;
    }
};

struct FormQuery
{
    bool* result;
};

extern FormMap checkedmap_f;
bool TESActorBaseData_HasCircularTemplateHierarchy(TESForm* form);

void lambda_8357fd8f_op_call(FormQuery* query, TESForm* form)
{
    if (checkedmap_f.HasTrueValue(form))
        *query->result = true;
    else
        *query->result = TESActorBaseData_HasCircularTemplateHierarchy(form);
}
}   // namespace f4m_14014a320

// @f4 0x14014a3e0
// <lambda_94e5e77ed1e75d53162ccaef72eaca88>::operator()   tesactorbasedata.cpp:657
namespace f4m_14014a3f0 {
uint64_t TESActorBaseData_IsActorBaseInTemplateHierarchy(uint64_t);

void lambda_94e5e77e_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value161 = *reinterpret_cast<const uint64_t*>(value101);
        if (!(arg2 != value161)) {
            const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            *reinterpret_cast<uint8_t*>(value241) = 1;
        } else {
            const uint8_t value371 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
            if (!(value371 != 0x2d)) {
                const uint64_t callResult431 = TESActorBaseData_IsActorBaseInTemplateHierarchy(value161);
                const uint64_t value481 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                *reinterpret_cast<uint8_t*>(value481) = static_cast<uint8_t>(callResult431);
            }
        }
    }
}
}   // namespace f4m_14014a3f0

// @f4 0x14014a4b0
// `anonymous namespace'::SetFactionPCAttack   tesactorbasedata.cpp:2889
namespace f4m_14014a4c0 {
void TESFaction_SetFlag(void*, unsigned, bool);

void SetFactionPCAttack_f(void* self)
{
    TESFaction_SetFlag(self, 0x10, true);
}
}   // namespace f4m_14014a4c0

// @f4 0x14014a4d0
// `anonymous namespace'::SetFactionPCMurder   tesactorbasedata.cpp:2893
namespace f4m_14014a4e0 {
void TESFaction_SetFlag(void*, unsigned, bool);

void SetFactionPCMurder_f(void* self)
{
    TESFaction_SetFlag(self, 0x20, true);
}
}   // namespace f4m_14014a4e0

// @f4 0x14014a4f0
// `anonymous namespace'::SetFactionPCAnEnemy   tesactorbasedata.cpp:2897
namespace f4m_14014a500 {
class TESFaction { public: void SetPCAnEnemy(bool, bool); };

void SetFactionPCAnEnemy_f(TESFaction* self)
{
    self->SetPCAnEnemy(true, true);
}
}   // namespace f4m_14014a500

// @f4 0x14014a520
// <lambda_169b9149a99695de050b21ee50886070>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14014a530 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_169b9149_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014a530

// @f4 0x14014a5a0
// <lambda_479fe448404075d41320b242f0bf4e78>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14014a5b0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_479fe448_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014a5b0

// @f4 0x14014a630
// <lambda_91d0013bd8d25f40d74c5fc8a9eec890>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14014a640 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_91d0013b_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14014a640

// @f4 0x14014a680
// <lambda_91d0013bd8d25f40d74c5fc8a9eec890>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14014a690 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_91d0013b(ManagedObject* const& object)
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
}   // namespace f4m_14014a690

// @f4 0x14014a700
// <lambda_ac45c1753600c090dff3e0baa21ca27e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14014a710 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_ac45c175_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014a710

// @f4 0x14014a720
// <lambda_ac45c1753600c090dff3e0baa21ca27e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14014a730 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_ac45c175(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014a730

// @f4 0x14014a770
// BSCRC32::CRC<TESLevCharacter *>   bscrc32.h:107
namespace f4m_14014a780 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14014a780

// @f4 0x14014a790
// BSCRC32::CRC<TESLevCharacter *>   bscrc32.h:96
namespace f4m_14014a7a0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_14014a7a0

// @f4 0x14014a950
// BSTArray<FACTION_RANK,BSTArrayHeapAllocator>::CopyTo<FACTION_RANK,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_14014a960 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14014a960Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown14014a960Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown14014a960Iterator {
public:
    explicit Unknown14014a960Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown14014a960Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14014a960Iterator& other) const { return item != other.item; }

    T* item;
};

// One 16-byte item of the array.
struct Unknown14014a960Item {
    uint64_t unk00;
    uint64_t unk08;
};

// A BSTArray of 16-byte items on the heap allocator.
class Unknown14014a960Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown14014a960Item T;

    Unknown14014a960Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown14014a960Iterator<const T>(first);
    }
    Unknown14014a960Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown14014a960Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown14014a960Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown14014a960Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo(const Unknown14014a960Array* source, Unknown14014a960Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->BSTArray_SetSize(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_14014a960

// @f4 0x14014aaf0
// Find<TESFaction *,ArrayEqualFunctor<TESFaction *,TESFaction *>,BSTSmallArrayHeapAllocator<1024>,TESFaction *>   bstarrayalg.h:197
namespace f4m_14014ab00 {
uint32_t Find_f(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 0x408);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_14014ab00

// @f4 0x14014ab50
// Find<TESFaction *,BSTSmallArrayHeapAllocator<1024>,TESFaction *>   bstarrayalg.h:220
namespace f4m_14014ab60 {
struct TESFaction;  // src: PDB 1.10.155

// BSTArray<TESFaction*, BSTSmallArrayHeapAllocator<1024>> // src: PDB 1.10.155
struct BSTArray_TESFaction_1024 {
    union {
        struct {
            uint32_t uiAllocSize : 31;
            uint32_t uiUsingInternalBuffer : 1;
            union {
                unsigned char InternalA[8];
                void* pExternal;
            } Buffer;
        } Core;
        unsigned char BufferSpaceExtension[1032];
    } ExtendedBuffer;
    uint32_t size;
};

// Find<TESFaction*, BSTSmallArrayHeapAllocator<1024>, TESFaction*>  // src: PDB 1.10.155
int Find_2(const BSTArray_TESFaction_1024* arArray, TESFaction* const* arValue)
{
    uint32_t iSize = arArray->size;
    int result = -1;
    uint32_t i = 0;

    if (iSize == 0)
        goto done;
    void** pBuffer;
scan:
    if (result != -1)
        goto done;
    if (arArray->ExtendedBuffer.Core.uiUsingInternalBuffer)
        pBuffer = (void**)arArray->ExtendedBuffer.Core.Buffer.InternalA;
    else
        pBuffer = (void**)arArray->ExtendedBuffer.Core.Buffer.pExternal;
    if (pBuffer[i] == (void*)*arValue)
        result = (int)i;
    ++i;
    if (i < iSize)
        goto scan;
done:
    return result;
}
}   // namespace f4m_14014ab60

// @f4 0x14014abb0
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:342
namespace f4m_14014abc0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_14014abc0

// @f4 0x14014ac30
// TESForm::InitItemTT<TESGlobal,TESForm::DefaultFormIDResolver<TESGlobal> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESGlobal_DEFINED")
namespace f4m_14014ac40 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESGlobal_DEFINED
#define F4_FORM_REFERENCE_TESGlobal_DEFINED
class TESGlobal : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<TESGlobal>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESGlobal*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14014ac40
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESGlobal_DEFINED")

// @f4 0x14014acb0
// IsInArray<TESFaction *,ArrayEqualFunctor<TESFaction *,TESFaction *>,BSTSmallArrayHeapAllocator<1024>,TESFaction *>   bstarrayalg.h:305
namespace f4m_14014acc0 {
bool IsInArray_f(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 0x408);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_14014acc0

// @f4 0x14014ad20
// IsInArray<TESFaction *,BSTSmallArrayHeapAllocator<1024>,TESFaction *>   bstarrayalg.h:310
namespace f4m_14014ad30 {
bool IsInArray_2(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 1032);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_14014ad30

// @f4 0x14014ad90
// BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTableE   bstscattertable.h:962
namespace f4m_14014ada0 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_14014ada0

// @f4 0x14014ae30
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:438
namespace f4m_14014ae40 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14014ae40

// @f4 0x14014afa0
// BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTableE   bstscattertable.h:1058
namespace f4m_14014afb0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_14014afb0

// @f4 0x14014b030
// BSScrapArray<CALCED_OBJECT>::BSScrapArray<CALCED_OBJECT>   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14014b040 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 88);
    return storage;
}
}   // namespace f4m_14014b040
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14014b0a0
// BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>::BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14014b0b0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 88);
    return storage;
}
}   // namespace f4m_14014b0b0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14014b130
// BSTDefaultScrapScatterTable<TESLevCharacter *,TESForm *>::BSTDefaultScrapScatterTable<TESLevCharacter *,TESForm *>   bstscraphashmap.h:63
namespace f4m_14014b140 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScrapScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14014b140

// @f4 0x14014b150
// BSTHashMapBase<BSTHashMapTraits<TESLevCharacter *,TESForm *,BSTDefaultScrapScatterTable<TESLevCharacter *,TESForm *> > >::BSTHashMapBase<BSTHashMapTraits<TESLevCharacter *,TESForm *,BSTDefaultScrapSca   bsthashmap.h:153
namespace f4m_14014b160 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_14014b160

// @f4 0x14014b170
// BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTableE   bstscattertable.h:1012
namespace f4m_14014b180 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1436d64f4;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_14014b180 {
    uint64_t payload[2];
    ScrapEntry_14014b180* next;
};

struct ScrapStorage_14014b180 {
    ScrapHeap* heap;
    ScrapEntry_14014b180* entries;

    ScrapStorage_14014b180() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_14014b180 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_14014b180 storage;

    void ClearEntries() {
        ScrapEntry_14014b180* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_14014b180(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_14014b180(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_14014b180::ScrapTable_14014b180(uint32_t initialSize)
    : capacity(CalcPow2Cap_14014b180(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1436d64f4),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_14014b180*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_14014b180), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_14014b180

// @f4 0x14014b300
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *,TESForm *,BSTSca   bstscraphashmap.h:32
namespace f4m_14014b310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_14014b310

// @f4 0x14014b340
// BSTScrapHashMap<TESLevCharacter *,TESForm *>::BSTScrapHashMap<TESLevCharacter *,TESForm *>   bstscraphashmap.h:83
namespace f4m_14014b350 {
void BSTScatterTableBase_ctor(void*);

void* BSTScrapHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_14014b350

// @f4 0x14014b360
// NiTMap<TESForm *,bool>::NiTMap<TESForm *,bool>   nitmap.h:66
namespace f4m_14014b370 {
class TESForm;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc(unsigned int size);
void* memset_f(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc(hashSize * 8));
        memset_f(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }
    virtual ~NiTMapBase();

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
public:
    NiTMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTMap@PEAVTESForm@@_N@@6B@)
template <>
NiTMap<TESForm*, bool>::NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<TESForm*, bool> >, TESForm*, bool>(hashSize)
{
}
}   // namespace f4m_14014b370

// @f4 0x14014b3c0
// NiTMapBase<DFALL<NiTMapItem<TESForm *,bool> >,TESForm *,bool>::NiTMapBase<DFALL<NiTMapItem<TESForm *,bool> >,TESForm *,bool>   nitmapbase.inl:21
namespace f4m_14014b3d0 {
extern "C" void *NiMalloc(unsigned int bytes);
extern "C" char DAT_142c58b08;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142c58b08;
    this->size = 0;

    void *table = NiMalloc(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_14014b3d0

// @f4 0x14014b420
// BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>::~BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14014b430 {
// Heap storage of an array: the element buffer and its capacity.
struct ArrayStorage
{
    void* reserved00;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;

    void BSScrapArrayAllocator_Deallocate();
};

// Element count of an array.
struct ArrayCount
{
    uint32_t size;
    uint32_t reserved04;

    void BSTArrayBase_dtor();
};

// Array owned by each element; released when the element is destroyed.
struct OwnedArray
{
    ArrayStorage storage;
    ArrayCount count;

    void Release()
    {
        if (storage.data)
        {
            storage.BSScrapArrayAllocator_Deallocate();
            count.size = 0;
        }
        count.BSTArrayBase_dtor();
    }
};

// Named part of an element, released through its own routine.
struct ElementName
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;

    void ContainerItemExtra_dtor();
};

struct ArrayElement
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    ElementName name;
    OwnedArray children;

    void Release()
    {
        children.Release();
        name.ContainerItemExtra_dtor();
    }
};

struct ElementArray
{
    ArrayStorage storage;
    ArrayCount count;

    void BSTArray_dtor();
};

void ElementArray::BSTArray_dtor()
{
    ArrayElement* element = static_cast<ArrayElement*>(storage.data);
    if (element)
    {
        const uint32_t size = count.size;
        if (size)
        {
            size_t remaining = size;
            do
            {
                element->Release();
                ++element;
            } while (--remaining);
        }
        storage.BSScrapArrayAllocator_Deallocate();
        count.size = 0;
    }
    count.BSTArrayBase_dtor();
}
}   // namespace f4m_14014b430

// @f4 0x14014b4e0
// BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTableE   bstscattertable.h:1024
namespace f4m_14014b4f0 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_14014b4f0

// @f4 0x14014b5d0
// NiTMap<TESForm *,bool>::~NiTMap<TESForm *,bool>   nitmap.inl:17
namespace f4m_14014b5e0 {
// NiTMap<TESForm*, bool> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_TESForm_bool {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142c58b48[];
extern const void* const DAT_142c58b08[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll(NiTMap_TESForm_bool* map);
// NiFree
void NiFree_f(void* memory);

// src: RTTI: destructor of NiTMap<TESForm*, bool> (NiTMapBase destructor inlined)
void DestroyNiTMap_TESForm_bool(NiTMap_TESForm_bool* map)
{
    map->vtable = DAT_142c58b48;
    NiTMapBase_RemoveAll(map);
    map->vtable = DAT_142c58b08;
    NiTMapBase_RemoveAll(map);
    NiFree_f(map->m_ppkHashTable);
}
}   // namespace f4m_14014b5e0

// @f4 0x14014b610
// NiTMapBase<DFALL<NiTMapItem<TESForm *,bool> >,TESForm *,bool>::~NiTMapBase<DFALL<NiTMapItem<TESForm *,bool> >,TESForm *,bool>   nitmapbase.inl:34
namespace f4m_14014b620 {
uint64_t NiTMapBase_RemoveAll();
uint64_t NiFree_f(uint64_t);

extern unsigned char DAT_142c58b08[];

uint64_t NiTMapBase_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c58b08);
    NiTMapBase_RemoveAll();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return NiFree_f(value3);
}
}   // namespace f4m_14014b620

// @f4 0x14014b640
// CALCED_OBJECT::~CALCED_OBJECT
namespace f4m_14014b650 {
void BSTArrayBase_dtor(BSTArrayBase* base);

struct ScrapAllocator {
    void BSScrapArrayAllocator_Deallocate();

    void* allocator;
    void* data;
    uint32_t capacity;
};

template <class T>
struct ScrapArray : ScrapAllocator, BSTArrayBase {
    __forceinline void Destroy() {
        if (data) {
            BSScrapArrayAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct Member18 {
    void ContainerItemExtra_dtor();
    uint8_t unk00[0x20];
};

struct Owner {
    void CALCED_OBJECT_dtor();

    uint8_t unk00[0x18];
    Member18 member;
    ScrapArray<void*> items;
};

// Destroys the scrap array and the member at +0x18.
void Owner::CALCED_OBJECT_dtor() {
    items.Destroy();
    member.ContainerItemExtra_dtor();
}
}   // namespace f4m_14014b650

// @f4 0x14014b6d0
// TESForm::DefaultFormIDResolver<TESGlobal>::operator()   tesform.h:1147
namespace f4m_14014b6e0 {
class TESGlobal : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and TESGlobal; looks up a form and checks the requested type.
TESGlobal* LookupGlobalForm(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<TESGlobal*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_14014b6e0

// @f4 0x14014b700
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> >::`scalar deleting destructor'
namespace f4m_14014b710 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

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
}   // namespace f4m_14014b710

// @f4 0x14014b750
// BSTScatterTableEntry<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14014b760 {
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

// BSTScatterTableEntry<TESLevCharacter*, TESForm*>: one slot of the hash table.
struct TESLevCharacterTESFormEntry {
    void* key;
    void* value;
    TESLevCharacterTESFormEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESLevCharacterTESFormEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESLevCharacterTESFormEntry* TESLevCharacterTESFormEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14014b760

// @f4 0x14014b7a0
// NiTMap<TESForm *,bool>::`scalar deleting destructor'
namespace f4m_14014b7b0 {
void NiTMapBase_RemoveAll(void* map);
void NiFree_f(void* storage);
extern const void* const DAT_142c58b48[];
extern const void* const DAT_142c58b08[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapTESFormBool; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapTESFormBool(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c58b48;
    NiTMapBase_RemoveAll(object);
    *static_cast<const void* const**>(object) = DAT_142c58b08;
    NiTMapBase_RemoveAll(object);
    NiFree_f(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14014b7b0

// @f4 0x14014b820
// NiTMapBase<DFALL<NiTMapItem<TESForm *,bool> >,TESForm *,bool>::`scalar deleting destructor'
namespace f4m_14014b830 {
struct MemoryManager;
struct FormMapEntry;

struct FormMap
{
    const void* const* vtable;
    uint32_t bucketCount;
    FormMapEntry** buckets;
    uint32_t entryCount;
};

extern const void* const DAT_142c58b08[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NiTMapBase_RemoveAll(FormMap* map);
void NiFree_f(void* memory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeMap(FormMap* map)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, map, false);
}

FormMap* NiTMapBase_scalar_deleting_destructor(FormMap* map, uint32_t deletionFlags)
{
    map->vtable = DAT_142c58b08;
    NiTMapBase_RemoveAll(map);
    NiFree_f(map->buckets);
    if (deletionFlags & 1)
        FreeMap(map);
    return map;
}
}   // namespace f4m_14014b830

// @f4 0x14014b920
// TESActorBaseData::`scalar deleting destructor'
namespace f4m_14014b930 {
extern const unsigned char DAT_142c4bf38[];
extern const unsigned char DAT_142c58988[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void TESActorBaseData_ClearDataComponent(void* component);
void MemoryManager_Deallocate(void* manager, void* memory, bool noFree);
void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PDB 1.10.155
struct TESActorBaseData {
    void* vftable;
    unsigned char unk_08[0x48];
    BSTArrayHeapAllocator FactionsA;
    BSTArrayBase FactionsABase;
};

// TESActorBaseData::`scalar deleting destructor'  src: PDB 1.10.155
TESActorBaseData* TESActorBaseData_scalar_deleting_destructor(TESActorBaseData* self, int flag) {
    self->vftable = (void*)DAT_142c58988;
    TESActorBaseData_ClearDataComponent(self);
    if (self->FactionsA.data != nullptr) {
        self->FactionsA.Deallocate();
        self->FactionsABase.size = 0;
    }
    BSTArrayBase_dtor(&self->FactionsABase);
    BSTArrayHeapAllocator_dtor(&self->FactionsA);
    self->vftable = (void*)DAT_142c4bf38;
    if ((flag & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14014b930

// @f4 0x14014b9c0
// BSTArray<TESFaction *,BSTSmallArrayHeapAllocator<1024> >::Add   bstarray.inl:584
namespace f4m_14014b9d0 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<1024> SmallPointerStorage_14014b9d0;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_14014b9d0> SmallPointerAllocator_14014b9d0;

// An array of up to 128 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_14014b9d0 : public SmallPointerStorage_14014b9d0
{
public:
    BSTArrayBase base;  // 0x408
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(SmallPointerArray_14014b9d0* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_14014b9d0 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_14014b9d0

// @f4 0x14014ba40
// BSTArray<TESFaction *,BSTSmallArrayHeapAllocator<1024> >::AddUninitialized   bstarray.inl:731
namespace f4m_14014ba50 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x400>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x400> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_14014ba50

// @f4 0x14014ba80
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> >::Allocate   bstarray.h:838
namespace f4m_14014ba90 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 1024); }
}   // namespace f4m_14014ba90

// @f4 0x14014ba90
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscraphashmap.h:38
namespace f4m_14014baa0 {
extern "C" {
    void ScrapHeap_Allocate(void* rcx, uint64_t rdx, uint32_t r8);
}

struct TargetObject {
    void* ptr;
};

void BSTScatterTableScrapAllocator_Allocate(TargetObject* rcx, uint32_t edx) {
    void* rcx_val = rcx->ptr;
    uint64_t rdx = (uint64_t)edx;
    rdx = (rdx + rdx * 2) << 3;
    uint32_t r8 = 0x10;

    ScrapHeap_Allocate(rcx_val, rdx, r8);
}
}   // namespace f4m_14014baa0

// @f4 0x14014bab0
// BSTSmallArrayHeapAllocator<1024>::Allocate   bstsmallarray.inl:36
namespace f4m_14014bac0 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x400);
}
}   // namespace f4m_14014bac0

// @f4 0x14014bac0
// DFALL<NiTMapItem<TESForm *,bool> >::Allocate   nitdefaultallocator.h:30
namespace f4m_14014bad0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_14014bad0

// @f4 0x14014bb00
// BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14014bb10 {
// Heap storage of an array: the element buffer and its capacity.
struct ArrayStorage
{
    void* reserved00;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;

    void BSScrapArrayAllocator_Deallocate();
};

// Element count of an array.
struct ArrayCount
{
    uint32_t size;
    uint32_t reserved04;

    void BSTArrayBase_dtor();
};

// Array owned by each element; released when the element is destroyed.
struct OwnedArray
{
    ArrayStorage storage;
    ArrayCount count;

    void Release()
    {
        if (storage.data)
        {
            storage.BSScrapArrayAllocator_Deallocate();
            count.size = 0;
        }
        count.BSTArrayBase_dtor();
    }
};

// Named part of an element, released through its own routine.
struct ElementName
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;

    void ContainerItemExtra_dtor();
};

struct ArrayElement
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    ElementName name;
    OwnedArray children;

    void Release()
    {
        children.Release();
        name.ContainerItemExtra_dtor();
    }
};

struct ElementArray
{
    ArrayStorage storage;
    ArrayCount count;

    void BSTArray_Clear(bool freeStorage);
};

// Releases every element and empties the array; freeStorage also returns the element buffer.
void ElementArray::BSTArray_Clear(bool freeStorage)
{
    ArrayElement* elements = static_cast<ArrayElement*>(storage.data);
    if (elements)
    {
        uint32_t size = count.size;
        for (uint32_t index = 0; index < size; ++index)
        {
            elements[index].Release();
        }
        if (freeStorage)
        {
            storage.BSScrapArrayAllocator_Deallocate();
        }
        count.size = 0;
    }
}
}   // namespace f4m_14014bb10

// @f4 0x14014bb90
// NiTMapBase<DFALL<NiTMapItem<TESForm *,bool> >,TESForm *,bool>::ClearValue   nitmapbase.inl:197
namespace f4m_14014bba0 {
// Does nothing (an empty override or callback).
void NiTMapBase_ClearValue()
{
}
}   // namespace f4m_14014bba0

// @f4 0x14014bba0
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:209
namespace f4m_14014bbb0 {
void BSTScatterTableKernel_ConstructEntry(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_14014bbb0

// @f4 0x14014bbc0
// TESActorBaseData::CopyFromTemplateForms   tesactorbasedata.h:184
namespace f4m_14014bbd0 {
// Does nothing (an empty override or callback).
void TESActorBaseData_CopyFromTemplateForms()
{
}
}   // namespace f4m_14014bbd0

// @f4 0x14014bbd0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> >::Deallocate   bstarray.h:847
namespace f4m_14014bbe0 {
struct Self14014bbe0 {
    long long unk00;
    void* ptr;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* p);

// src: reasoned — tail-call BSTSmallArrayHeapAllocatorCore_Deallocate with the pointer field at offset 8
void BSTArrayAllocatorFunctor_Deallocate(Self14014bbe0* self)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(self->ptr);
}
}   // namespace f4m_14014bbe0

// @f4 0x14014bbe0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscraphashmap.h:43
namespace f4m_14014bbf0 {
void ScrapHeap_Deallocate(void*);

void BSTScatterTableScrapAllocator_Deallocate(void* apArg1)
{
    ScrapHeap_Deallocate(*(void**)apArg1);
}
}   // namespace f4m_14014bbf0

// @f4 0x14014bc00
// DFALL<NiTMapItem<TESForm *,bool> >::Deallocate   nitdefaultallocator.h:34
namespace f4m_14014bc10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void DFALL_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14014bc10

// @f4 0x14014bc40
// NiTMap<TESForm *,bool>::DeleteItem   nitmap.inl:33
namespace f4m_14014bc50 {
class TESForm;
class MemoryManager;

template<class Key, class Value>
struct NiTMapItem {
    NiTMapItem* next;
    Key key;
    Value value;
};

template<class Key, class Value> class NiTMap;

template<>
class NiTMap<TESForm*, bool> {
public:
    void NiTMap_DeleteItem(NiTMapItem<TESForm*, bool>* item);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// RTTI: NiTMap<TESForm*, bool>, slot 6 (free_value).
void NiTMap<TESForm*, bool>::NiTMap_DeleteItem(NiTMapItem<TESForm*, bool>* item)
{
    item->value = false;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, item, false);
}
}   // namespace f4m_14014bc50

// @f4 0x14014bca0
// BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14014bcb0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    unsigned capacity;
};

extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

class TESBoundObject;
class TESForm;
class TESGlobal;
class BGSKeyword;
class ContainerItemExtra;
extern void ContainerItemExtra_dtor(ContainerItemExtra*) throw();

class ContainerItemExtra {
public:
    ~ContainerItemExtra() { ContainerItemExtra_dtor(this); }
    TESForm* ownerForm;
    union {
        TESGlobal* ownerGlobal;
        int ownerRank;
    } conditional;
    float healthMult;
};

template<class T, class U> struct BSTTuple {
    T first;
    U second;
};

struct INSTANCE_FILTER {
    unsigned levelOverride;
    unsigned char tierStartLevel;
    unsigned char altLevelsPerTier;
    bool epic;
    BSTArray<BSTTuple<BGSKeyword*, unsigned>, BSScrapArrayAllocator> keywordChances;
};

struct CALCED_OBJECT {
    TESBoundObject* object;
    const char* overrideName;
    int count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;
};

template<>
// src: PC_PDB_2019 0x14014bcb0
void BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    CALCED_OBJECT* next = static_cast<CALCED_OBJECT*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~CALCED_OBJECT();
}
}   // namespace f4m_14014bcb0

// @f4 0x14014bd20
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:301
namespace f4m_14014bd30 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace f4m_14014bd30

// @f4 0x14014bd80
// NiTMapBase<DFALL<NiTMapItem<TESForm *,bool> >,TESForm *,bool>::GetAt   nitmapbase.inl:148
namespace f4m_14014bd90 {
struct Cls_14014bd90 {
    void** vtable;
    uint8_t unk08[8];
    void** buckets;
};

extern "C" bool NiTMapBase_GetAt(Cls_14014bd90* self, void* key, uint8_t* out)
{
    uint32_t hash = reinterpret_cast<uint32_t(*)(Cls_14014bd90*)>(self->vtable[1])(self);
    void* node = self->buckets[hash];
    if (node != nullptr) {
        do {
            void* value = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8);
            if (reinterpret_cast<bool(*)(Cls_14014bd90*, void*, void*)>(self->vtable[2])(self, key, value)) {
                *out = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(node) + 0x10);
                return true;
            }
            node = *reinterpret_cast<void**>(node);
        } while (node != nullptr);
    }
    return false;
}
}   // namespace f4m_14014bd90

// @f4 0x14014be00
// BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTableE   bstscattertable.h:1133
namespace f4m_14014be10 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_14014be10

// @f4 0x14014bef0
// TESActorBaseData::GetInvulnerable   tesactorbasedata.h:305
namespace f4m_14014bf00 {
// Reasoned: the top bit of the word at 0x08.
struct FUN_14014bf00_Object
{
    bool TESActorBaseData_GetInvulnerable() const;

    uint64_t unk00;
    int32_t  flags; // 0x08
};

bool FUN_14014bf00_Object::TESActorBaseData_GetInvulnerable() const
{
    return (flags & (int32_t)0x80000000) != 0;
}
}   // namespace f4m_14014bf00

// @f4 0x14014bf00
// TESActorBaseData::GetIsGhost   tesactorbasedata.h:298
namespace f4m_14014bf10 {
// Tells whether the actor base is a ghost: actor base flag bit 29.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h.
struct ACTOR_BASE_DATA
{
    uint32_t actorBaseFlags;
};

// src: RTTI (TESActorBaseData); the target is its GetIsGhost (src: CommonLibF4 FormComponents.h, slot 08).
class TESActorBaseData
{
public:
    virtual ~TESActorBaseData();

    bool TESActorBaseData_GetIsGhost() const;

    ACTOR_BASE_DATA actorData;
};

bool TESActorBaseData::TESActorBaseData_GetIsGhost() const
{
    return ((actorData.actorBaseFlags >> 29) & 1) ? true : false;
}
}   // namespace f4m_14014bf10

// @f4 0x14014bf10
// TESActorBaseData::GetLevelExact   tesactorbasedata.h:319
namespace f4m_14014bf20 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
    uint16_t unk0E;
};

unsigned int TESActorBaseData_GetLevelExact(UnkObject* self) {
    return self->unk0E;
}
}   // namespace f4m_14014bf20

// @f4 0x14014bf20
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:236
namespace f4m_14014bf30 {
// BSTScatterTableEntry<TESLevCharacter*, TESForm*>: one slot of the hash table.
struct TESLevCharacterTESFormEntry {
    void* key;
    void* value;
    TESLevCharacterTESFormEntry* next;
};

// BSTScatterTableKernel for keys TESLevCharacter* and values TESForm*: the counts of a hash table.
struct TESLevCharacterTESFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESLevCharacterTESFormEntry* BSTScatterTableKernel_GetNewEntry(TESLevCharacterTESFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESLevCharacterTESFormEntry* TESLevCharacterTESFormEntryKernel::BSTScatterTableKernel_GetNewEntry(TESLevCharacterTESFormEntry* entries)
{
    TESLevCharacterTESFormEntry* entry = nullptr;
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
}   // namespace f4m_14014bf30

// @f4 0x14014bfb0
// BSTScatterTableDefaultHashPolicy<TESLevCharacter *>::Hash   bstscattertable.h:1634
namespace f4m_14014bfc0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14014bfc0

// @f4 0x14014c020
// BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14014c030 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 88);
}
}   // namespace f4m_14014c030

// @f4 0x14014c090
// NiTMapBase<DFALL<NiTMapItem<TESForm *,bool> >,TESForm *,bool>::IsKeysEqual   nitmapbase.inl:181
namespace f4m_14014c0a0 {
// The map's key type.  src: RTTI (NiTMapItem<TESForm*, bool>)
class TESForm;

// Stand-in for NiTMapBase<DFALL<NiTMapItem<TESForm*, bool>>, TESForm*, bool>,
// modelling only its key-equality virtual (vtable slot 2).  src: RTTI (class key)
class NiTMapBase_TESForm_bool {
public:
    // src: reasoned name (Gamebryo NiTMapBase key-equality virtual; RTTI owner)
    virtual bool CompareKeys(TESForm* lhs, TESForm* rhs);
};

// Reports whether two map keys are the same form.
bool NiTMapBase_TESForm_bool::CompareKeys(TESForm* lhs, TESForm* rhs) {
    return lhs == rhs;
}
}   // namespace f4m_14014c0a0

// @f4 0x14014c0a0
// NiTMapBase<DFALL<NiTMapItem<TESForm *,bool> >,TESForm *,bool>::KeyToHashIndex   nitmapbase.inl:171
namespace f4m_14014c0b0 {
unsigned int NiTMapBase_KeyToHashIndex(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}
}   // namespace f4m_14014c0b0

// @f4 0x14014c0b0
// BSTArray<TESFaction *,BSTSmallArrayHeapAllocator<1024> >::MoveItems   bstarray.inl:1478
namespace f4m_14014c0c0 {
extern "C" void BSTArrayBase_MoveItems(BSTArrayBase* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array_14014c0c0 {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint8_t unk10[0x3F8];
    BSTArrayBase base;
};

extern "C" void BSTArray_MoveItems(Array_14014c0c0* self, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    BSTArrayBase_MoveItems(&self->base, items, destIndex, srcIndex, count, 8);
}
}   // namespace f4m_14014c0c0

// @f4 0x14014c0f0
// NiTMap<TESForm *,bool>::NewItem   nitmap.inl:26
namespace f4m_14014c100 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

class TESForm;
template <class Key, class Value>
class NiTMap;

template <class Key, class Value>
class NiTMapItem {
public:
    NiTMapItem* next;
    Key first;
    Value second;
};

// src: RTTI and modding community, map item allocation.
NiTMapItem<TESForm*, bool>* NiTMap_NewItem(NiTMap<TESForm*, bool>*)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return static_cast<NiTMapItem<TESForm*, bool>*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiTMapItem<TESForm*, bool>), 0, false));
}
}   // namespace f4m_14014c100

// @f4 0x14014c130
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:148
namespace f4m_14014c140 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14014c140

// @f4 0x14014c140
// BSTArray<FACTION_RANK,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_14014c150 {
int BSTArray_QAllocSize(int* record)
{
    return record[2];
}
}   // namespace f4m_14014c150

// @f4 0x14014c150
// BSTSmallArrayHeapAllocator<1024>::QAllocSize   bstsmallarray.inl:28
namespace f4m_14014c160 {
unsigned BSTSmallArrayHeapAllocator_QAllocSize(unsigned* value) {
    return *value & 0x7FFFFFFFu;
}
}   // namespace f4m_14014c160

// @f4 0x14014c160
// BSTSmallArrayHeapAllocator<1024>::QBuffer   bstsmallarray.inl:68
namespace f4m_14014c170 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14014c170 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_QBuffer();
};

void* Cls14014c170::BSTSmallArrayHeapAllocator_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_14014c170

// @f4 0x14014c180
// BSTSmallArrayHeapAllocator<1024>::QBuffer   bstsmallarray.inl:77
namespace f4m_14014c190 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14014c190 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_QBuffer_2();
};

void* Cls14014c190::BSTSmallArrayHeapAllocator_QBuffer_2()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_14014c190

// @f4 0x14014c1a0
// TESActorBaseData::QCalcForAllTemplates   tesactorbasedata.h:166
namespace f4m_14014c1b0 {
struct Record_14014c1b0
{
    unsigned __int64 unk00;
    unsigned int flags;
};
unsigned char TESActorBaseData_QCalcForAllTemplates(const Record_14014c1b0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 9);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14014c1b0

// @f4 0x14014c1b0
// BSTScatterTableDefaultKVStorage<TESLevCharacter *,TESForm *>::QKey   bstscattertable.h:1615
namespace f4m_14014c1c0 {
void* BSTScatterTableDefaultKVStorage_QKey(void* owner)
{
    return owner;
}
}   // namespace f4m_14014c1c0

// @f4 0x14014c1c0
// BSTScatterTableEntry<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14014c1d0 {
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_14014c1d0

// @f4 0x14014c1d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:163
namespace f4m_14014c1e0 {
// src: reasoned name

extern unsigned char DAT_1436d64f4[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436d64f4;
}
}   // namespace f4m_14014c1e0

// @f4 0x14014c1e0
// BSTScatterTableDefaultKVStorage<TESLevCharacter *,TESForm *>::QValue   bstscattertable.h:1616
namespace f4m_14014c1f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14014c1f0

// @f4 0x14014c1f0
// BSTScatterTableEntry<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14014c200 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14014c200

// @f4 0x14014c200
// TESActorBaseData::QXPValueOffset   tesactorbasedata.h:353
namespace f4m_14014c210 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
};

unsigned int TESActorBaseData_QXPValueOffset(UnkObject* self) {
    return self->unk0C;
}
}   // namespace f4m_14014c210

// @f4 0x14014c240
// BSTSmallArrayHeapAllocator<1024>::Reallocate   bstsmallarray.inl:50
namespace f4m_14014c250 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
};

// Moves the items into a block with room for minCount (local or on the heap).  src: modding community (Buffout 4 PDB)
template <>
bool BSTSmallArrayHeapAllocator<1024>::Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, 1024);
}
}   // namespace f4m_14014c250

// @f4 0x14014c270
// BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTableE   bstscattertable.h:916
namespace f4m_14014c280 {
// Element of the hashed array (0x18 bytes).
struct Node14014c280 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls14014c280 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node14014c280* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_2(Cls14014c280*, Node14014c280*, int, Node14014c280*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls14014c280::BSTScatterTableBase_Rehash()
{
    uint32_t count = f04;
    Node14014c280* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node14014c280* data = (Node14014c280*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node14014c280), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node14014c280* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node14014c280* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace f4m_14014c280

// @f4 0x14014c340
// NiTMapBase<DFALL<NiTMapItem<TESForm *,bool> >,TESForm *,bool>::RemoveAll   nitmapbase.inl:130
namespace f4m_14014c350 {
// src: New Vegas Hash-map clear; second address reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10(MapEntry*);
    virtual void vf14();
    virtual void vf18(MapEntry*);

    unsigned int unk04;
    MapEntry** unk08;
    int unk0C;

    void __thiscall NiTMapBase_RemoveAll();
};
void __thiscall PointerMap::NiTMapBase_RemoveAll()
{
    unsigned int index;

    for (index = 0; index < this->unk04; ++index)
    {
        while (this->unk08[index] != 0)
        {
            MapEntry* item = this->unk08[index];
            this->unk08[index] = this->unk08[index]->next;
            this->vf10(item);
            this->vf18(item);
        }
    }

    this->unk0C = 0;
}
}   // namespace f4m_14014c350

// @f4 0x14014c3f0
// BSTArray<TESFaction *,BSTSmallArrayHeapAllocator<1024> >::RemoveFast   bstarray.inl:1146
namespace f4m_14014c400 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize8_14014c400(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x408);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x8);
    entries->size -= count;
}
}   // namespace f4m_14014c400

// @f4 0x14014c490
// BSTArray<FACTION_RANK,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14014c4a0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_14014c4a0

// @f4 0x14014c4e0
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:370
namespace f4m_14014c4f0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14014c4f0

// @f4 0x14014c630
// NiTMapBase<DFALL<NiTMapItem<TESForm *,bool> >,TESForm *,bool>::SetAt   nitmapbase.inl:53
namespace f4m_14014c640 {
// Reference: FNV nitmapbase.cpp insertion; target key is 64-bit and value is one byte.
struct Node {Node* next;unsigned __int64 key;unsigned char value;};
struct Map {virtual void slot0();virtual unsigned int Hash(unsigned __int64);virtual bool Equals(unsigned __int64,unsigned __int64);virtual void Initialize(Node*,unsigned __int64,unsigned char);virtual void slot4();virtual Node* Allocate();unsigned int buckets;Node** table;unsigned int count;void NiTMapBase_SetAt(unsigned __int64,unsigned char);};
void Map::NiTMapBase_SetAt(unsigned __int64 key,unsigned char value){unsigned int index=Hash(key);Node* item=table[index];while(item){if(Equals(key,item->key)){item->value=value;return;}item=item->next;}item=Allocate();Initialize(item,key,value);item->next=table[index];table[index]=item;++count;}
}   // namespace f4m_14014c640

// @f4 0x14014c700
// BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTableE   bstscattertable.h:1077
namespace f4m_14014c710 {
struct HashMap_14014c710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14014c710* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14014c710* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14014c710* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14014c710

// @f4 0x14014c7f0
// NiTMapBase<DFALL<NiTMapItem<TESForm *,bool> >,TESForm *,bool>::SetValue   nitmapbase.inl:189
namespace f4m_14014c800 {
// src: RTTI vtable NiTMapBase_VDFALL_VNiTMapItem_PEAVTESForm slot 3

struct NiTMapItemStore
{
    char pad[8];
    void* value;
    uint8_t flag;
};

void NiTMapBase_VDFALL_VNiTMapItem_PEAVTESForm_vf3(void* self, NiTMapItemStore* item, void* value, bool flag)
{
    item->value = value;
    item->flag = flag;
}
}   // namespace f4m_14014c800

// @f4 0x1429ab250
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429ab260 {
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
}   // namespace f4m_1429ab260

// @f4 0x1429ab280
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429ab290 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429ab290

// @f4 0x1429ab290
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429ab2a0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429ab2a0

// @f4 0x1429ab2a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429ab2b0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429ab2b0

// @f4 0x1429ab2b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429ab2c0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429ab2c0

// @f4 0x1429ab2c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429ab2d0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429ab2d0

// @f4 0x1429ab2d0
// `dynamic initializer for 'TESActorBaseData::fAlignEvilMaxKarma''   tesactorbasedata.cpp:90
namespace f4m_1429ab2e0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESActorBaseData_fAlignEvilMaxKarma;
void DestroyGameSetting_fAlignEvilMaxKarma();
int atexit_f(void (*apFunc)());

// src: STRING "fAlignEvilMaxKarma"
void InitGameSetting_fAlignEvilMaxKarma()
{
    GameSettingCollection::Register(&TESActorBaseData_fAlignEvilMaxKarma, -250.0f);
    atexit_f(DestroyGameSetting_fAlignEvilMaxKarma);
}
}   // namespace f4m_1429ab2e0

// @f4 0x1429ab3b0
// `dynamic initializer for 'TESActorBaseData::fAlignVeryEvilMaxKarma''   tesactorbasedata.cpp:92
namespace f4m_1429ab3c0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESActorBaseData_fAlignVeryEvilMaxKarma;
void DestroyGameSetting_fAlignVeryEvilMaxKarma();
int atexit_f(void (*apFunc)());

// src: STRING "fAlignVeryEvilMaxKarma"
void InitGameSetting_fAlignVeryEvilMaxKarma()
{
    GameSettingCollection::Register(&TESActorBaseData_fAlignVeryEvilMaxKarma, -750.0f);
    atexit_f(DestroyGameSetting_fAlignVeryEvilMaxKarma);
}
}   // namespace f4m_1429ab3c0

// @f4 0x1429ab420
// `dynamic initializer for 'TESActorBaseData::fAlignVeryGoodMinKarma''   tesactorbasedata.cpp:93
namespace f4m_1429ab430 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESActorBaseData_fAlignVeryGoodMinKarma;
void DestroyGameSetting_fAlignVeryGoodMinKarma();
int atexit_f(void (*apFunc)());

// src: STRING "fAlignVeryGoodMinKarma"
void InitGameSetting_fAlignVeryGoodMinKarma()
{
    GameSettingCollection::Register(&TESActorBaseData_fAlignVeryGoodMinKarma, 750.0f);
    atexit_f(DestroyGameSetting_fAlignVeryGoodMinKarma);
}
}   // namespace f4m_1429ab430

// @f4 0x1429ab490
// `dynamic initializer for 'TESActorBaseData::iBaseDisposition''   tesactorbasedata.cpp:88
namespace f4m_1429ab4a0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESActorBaseData_iBaseDisposition[];
void SettingT_InitCollection();
void destroy_iBaseDisposition();
int atexit_f(void (*callback)());

// src: string iBaseDisposition; registers the game setting and its exit handler.
int RegisterIBaseDisposition() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESActorBaseData_iBaseDisposition);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iBaseDisposition);
}
}   // namespace f4m_1429ab4a0

// @f4 0x1429ab4f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429ab500 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429ab500

// @f4 0x1429ab510
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429ab520 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429ab520

// @f4 0x1429ab530
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429ab540 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429ab540

// @f4 0x1429ab540
// `dynamic initializer for 'FallBackLeveledActorBase''   tesactorbasedata.cpp:100
namespace f4m_1429ab550 {
extern unsigned char FallBackLeveledActorBase_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_FallBackLeveledActorBase();

void init_FallBackLeveledActorBase()
{
    BGSDefaultObject_ctor(FallBackLeveledActorBase_f, "FallBackLeveledActorBase_DO", 0x2d, "If a leveled actor fails to calculate a base object in game, use this instead.");
    atexit_f(destroy_FallBackLeveledActorBase);
}
}   // namespace f4m_1429ab550

// @f4 0x1429ab660
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429ab670 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429ab670

// @f4 0x1429ab680
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429ab690 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429ab690

// @f4 0x1429ab6a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429ab6b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429ab6b0

// @f4 0x1429ab6c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429ab6d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429ab6d0

// @f4 0x1429ab740
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429ab750 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d35e4;
extern "C" float DAT_1458d35e8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d35e4 = v;
    DAT_1458d35e8 = v;
}
}   // namespace f4m_1429ab750

// @f4 0x1429ab770
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429ab780 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d35d4;
extern "C" float DAT_1458d35d8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d35d4 = v;
    DAT_1458d35d8 = v;
}
}   // namespace f4m_1429ab780

// @f4 0x142b57580
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b57590 {
class BSHandleRefObject142b57590 {
public:
    virtual ~BSHandleRefObject142b57590();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b57590 {
    BSHandleRefObject142b57590* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b57590 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b57590()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b57590* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b57590* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b57590

// @f4 0x142b575e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b575f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b575f0

// @f4 0x142b575f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b57600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b57600

// @f4 0x142b57600
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b57610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b57610

// @f4 0x142b57610
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b57620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b57620

// @f4 0x142b57620
// `dynamic atexit destructor for 'TESActorBaseData::fAlignEvilMaxKarma''
namespace f4m_142b57630 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fAlignEvilMaxKarma".
extern SettingT<GameSettingCollection> TESActorBaseData_fAlignEvilMaxKarma;

// Exit-time destructor of the game setting "fAlignEvilMaxKarma".  src: STRING "fAlignEvilMaxKarma" (the setting's key)
void DestroyGameSetting_fAlignEvilMaxKarma()
{
    TESActorBaseData_fAlignEvilMaxKarma.~SettingT();
}
}   // namespace f4m_142b57630

// @f4 0x142b57660
// `dynamic atexit destructor for 'TESActorBaseData::fAlignGoodMinKarma''
namespace f4m_142b57670 {
class GameSettingCollection {};

template <class T>
struct SettingT {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
};

struct SettingRegistrar {
    virtual void slot0();
    virtual void slot1();
    virtual void registerSetting(SettingT<GameSettingCollection>*);
};

extern SettingT<GameSettingCollection> TESActorBaseData_fAlignGoodMinKarma;
extern SettingRegistrar* SettingT_pCollection;

void SettingT_InitCollection();
void Setting_dtor(SettingT<GameSettingCollection>*);

void destroy_fAlignGoodMinKarma()
{
    TESActorBaseData_fAlignGoodMinKarma.SettingT<GameSettingCollection>::SettingT();
    SettingT_InitCollection();
    SettingT_pCollection->registerSetting(&TESActorBaseData_fAlignGoodMinKarma);
    Setting_dtor(&TESActorBaseData_fAlignGoodMinKarma);
}
}   // namespace f4m_142b57670

// @f4 0x142b576a0
// `dynamic atexit destructor for 'TESActorBaseData::fAlignVeryEvilMaxKarma''
namespace f4m_142b576b0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fAlignVeryEvilMaxKarma".
extern SettingT<GameSettingCollection> TESActorBaseData_fAlignVeryEvilMaxKarma;

// Exit-time destructor of the game setting "fAlignVeryEvilMaxKarma".  src: STRING "fAlignVeryEvilMaxKarma" (the setting's key)
void DestroyGameSetting_fAlignVeryEvilMaxKarma()
{
    TESActorBaseData_fAlignVeryEvilMaxKarma.~SettingT();
}
}   // namespace f4m_142b576b0

// @f4 0x142b576e0
// `dynamic atexit destructor for 'TESActorBaseData::fAlignVeryGoodMinKarma''
namespace f4m_142b576f0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fAlignVeryGoodMinKarma".
extern SettingT<GameSettingCollection> TESActorBaseData_fAlignVeryGoodMinKarma;

// Exit-time destructor of the game setting "fAlignVeryGoodMinKarma".  src: STRING "fAlignVeryGoodMinKarma" (the setting's key)
void DestroyGameSetting_fAlignVeryGoodMinKarma()
{
    TESActorBaseData_fAlignVeryGoodMinKarma.~SettingT();
}
}   // namespace f4m_142b576f0

// @f4 0x142b57720
// `dynamic atexit destructor for 'TESActorBaseData::iBaseDisposition''
namespace f4m_142b57730 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "iBaseDisposition".
extern SettingT<GameSettingCollection> TESActorBaseData_iBaseDisposition;

// Exit-time destructor of the game setting "iBaseDisposition".  src: STRING "iBaseDisposition" (the setting's key)
void DestroyGameSetting_iBaseDisposition()
{
    TESActorBaseData_iBaseDisposition.~SettingT();
}
}   // namespace f4m_142b57730

// @f4 0x142b57760
// `dynamic atexit destructor for 'FallBackLeveledActorBase''
namespace f4m_142b57770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FallBackLeveledActorBase_f;
void BGSDefaultObject_dtor(void *object);

void destroy_FallBackLeveledActorBase() { BGSDefaultObject_dtor(&FallBackLeveledActorBase_f); }
}   // namespace f4m_142b57770

// @f4 0x142b57770
// `TESActorBaseData::HasCircularTemplateHierarchy'::`2'::`dynamic atexit destructor for 'checkedmap''
namespace f4m_142b57780 {
struct MapNode;

struct FormMap
{
    const void* dispatch;
    uint32_t bucketCount;
    MapNode** buckets;
    uint32_t entryCount;
};

extern FormMap checkedmap_f;
extern const void* const DAT_142c58b48[];
extern const void* const DAT_142c58b08[];

void NiTMapBase_RemoveAll(FormMap* map);
void NiFree_f(MapNode** buckets);

void HasCircularTemplateHierarchy_2_destroy_checkedmap_2()
{
    checkedmap_f.dispatch = DAT_142c58b48;
    NiTMapBase_RemoveAll(&checkedmap_f);
    checkedmap_f.dispatch = DAT_142c58b08;
    NiTMapBase_RemoveAll(&checkedmap_f);
    return NiFree_f(checkedmap_f.buckets);
}
}   // namespace f4m_142b57780
