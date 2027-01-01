#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BaseFormComponent.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14031c620
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::<lambda_b4f61d57904c0ffecd01dc78c216c0cd>   setting.h:704
namespace f4m_14031c630 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_b4f61d57_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14031c630

// @f4 0x14031c640
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14031c650 {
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
}   // namespace f4m_14031c650

// @f4 0x14031c6a0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14031c6b0 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_14031c6b0;

class Checker_14031c6b0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_14031c6b0* a_item);  // 20
};

struct Callback_14031c6b0 {
    bool*              result;   // 00
    Checker_14031c6b0* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_14031c6b0* a_item);
};

uint32_t Callback_14031c6b0::lambda_8070c6ed_op_call(void* a_key, Item_14031c6b0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_14031c6b0

// @f4 0x14031c710
// TESLevItem::TESLevItem   teslevitem.cpp:33
namespace f4m_14031c720 {
extern "C" void TESBoundObject_ctor(void* self);
extern "C" void TESLeveledList_ctor(void* self);
extern "C" void TESForm_InitializeData(void* self);
extern "C" void* DAT_142c78588;
extern "C" void* DAT_142c788c8;

struct TESLevItem_14031c720 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x4d];
    void* vtable68;
};

extern "C" TESLevItem_14031c720* TESLevItem_ctor(TESLevItem_14031c720* self)
{
    TESBoundObject_ctor(self);
    TESLeveledList_ctor(&self->vtable68);
    self->vtable = &DAT_142c78588;
    self->unk1a = 0x38;
    self->vtable68 = &DAT_142c788c8;
    TESForm_InitializeData(self);
    return self;
}
}   // namespace f4m_14031c720

// @f4 0x14031c760
// TESLevItem::~TESLevItem   teslevitem.cpp:41
namespace f4m_14031c770 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
};

extern unsigned char DAT_142c78588[];
extern unsigned char DAT_142c788c8[];
extern unsigned char DAT_1436e38c8[];
extern void* DAT_1436e38e8;
void TESLeveledList_dtor(void*);
void BSTScatterTableKernel_ConditionalRemoveAt(void*, void*, int, void*, void*);
void TESBoundObject_dtor(void*);
void BSCRC32_GenerateCRC(void*, Object*, int);

void TESLevItem_dtor(Object* apArg1)
{
    {
        void* tmp;
        int tmp2;
        char tmp3;
        tmp = apArg1;
        apArg1->m0 = DAT_142c78588;
        apArg1->m68 = DAT_142c788c8;
        BSCRC32_GenerateCRC(&tmp2, apArg1, 0);
        BSTScatterTableKernel_ConditionalRemoveAt(DAT_1436e38c8, DAT_1436e38e8, tmp2, &tmp, &tmp3);
    }
    TESLeveledList_dtor(&apArg1->m68);
    TESBoundObject_dtor(apArg1);
}
}   // namespace f4m_14031c770

// @f4 0x14031c7e0
// TESLevItem::GetMaxLevelDifference   teslevitem.cpp:115
namespace f4m_14031c7f0 {
// mov eax, dword ptr [rip -> DAT_1436e38a0]. // src: reasoned name

extern "C" { extern int DAT_1436e38a0; }

int TESLevItem_GetMaxLevelDifference(void)
{
    return DAT_1436e38a0;
}
}   // namespace f4m_14031c7f0

// @f4 0x14031c7f0
// TESLevItem::GetOverrideName   teslevitem.cpp:103
namespace f4m_14031c800 {
struct NamedForm;
struct FullNameComponent;
struct FixedString
{
    const char* text;
};

struct NameEntry
{
    const NamedForm* form;
    FixedString name;
    NameEntry* next;
};

extern NameEntry* DAT_1436e38e8;
extern NameEntry* DAT_1436e38d8;
extern uint32_t DAT_1436e38cc;

void BGSLocalizedString_ctor(FixedString* name);
const char* BGSLocalizedString_QString(const FixedString* name);
void BSCRC32_GenerateCRC(uint32_t* hash, const NamedForm* form, uint32_t seed);
void BSFixedStringCS_dtor(FixedString* name);
void BSFixedStringCS_op_assign(FixedString* destination, const FixedString* source);

inline uint32_t HashForm(const NamedForm* form)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, form, 0);
    return hash;
}

inline const NameEntry* FindFormName(const NamedForm* form, uint32_t hash)
{
    const NameEntry* found = 0;
    NameEntry* entries = DAT_1436e38e8;
    if (entries)
    {
        NameEntry* entry = entries + ((DAT_1436e38cc - 1) & hash);
        if (entry && entry->next)
        {
            const NameEntry* chainEnd = DAT_1436e38d8;
            do
            {
                if (entry->form == form)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return found;
}

const char* TESLevItem_GetOverrideName(const FullNameComponent* fullName)
{
    FixedString name;
    BGSLocalizedString_ctor(&name);
    const size_t fullNameBaseOffset = 0x68;
    const NamedForm* form = reinterpret_cast<const NamedForm*>(
        reinterpret_cast<const char*>(fullName) - fullNameBaseOffset);
    const NameEntry* entry = FindFormName(form, HashForm(form));
    if (entry)
        BSFixedStringCS_op_assign(&name, &entry->name);
    const char* result = BGSLocalizedString_QString(&name);
    BSFixedStringCS_dtor(&name);
    return result;
}
}   // namespace f4m_14031c800

// @f4 0x14031c8a0
// TESLevItem::GetCanContainFormsOfType   teslevitem.cpp:123
namespace f4m_14031c8b0 {
extern bool TESContainer_ContainerCanHoldType(uint32_t flags);
// src: RTTI for TESLevItem, reasoned acceptance of common changes and the
// item-specific flag.
bool AcceptLeveledItemChange(void *item, uint32_t flags) {
  (void)item;
  return TESContainer_ContainerCanHoldType(flags) || flags == 8;
}
}   // namespace f4m_14031c8b0

// @f4 0x14031c8d0
// TESLevItem::Load   teslevitem.cpp:49
namespace f4m_14031c8e0 {
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};


class TESFile {
public:
  char fileState[0x2b0];
  unsigned short formVersion, formVersionFlags;
  unsigned currentChunk;
  unsigned uiChunkSize;
};
class TESForm;
extern void TESForm_SetInitialized(TESForm *self, bool abInit) throw();
extern unsigned char TESFile_GetTESForm(TESFile *self) throw();
extern void TESForm_LoadForm(TESForm *self, class TESFile *apFile) throw();
extern int TESFile_GetTESChunk(TESFile *self) throw();
extern bool TESFile_GetChunkData(TESFile *self, void *apData, unsigned int auiMaxSize) throw();
extern void TESForm_LoadVMData(TESForm const *self, class TESFile *apFile) throw();
extern void Template_Items_Load(void *self, class TESFile *apFile) throw();
extern void TESForm_LoadSoundTagComponent(TESForm *self, class TESFile *apFile) throw();
extern bool TESFile_NextChunk(TESFile *self) throw();

class TESForm {
public:
  virtual ~TESForm() throw();
  virtual void Reserved1();
  virtual void Reserved2();
  virtual void Reserved3();
  virtual void Reserved4();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void Reserved7();
  virtual void ClearData() throw();
  virtual bool Load(TESFile *) throw();
  virtual void Reserved10();
  virtual void Reserved11();
  virtual void Reserved12();
  virtual void Reserved13();
  virtual void Reserved14();
  virtual void Reserved15();
  virtual void Reserved16();
  virtual void Reserved17();
  virtual void Reserved18();
  virtual void Reserved19();
  virtual void Reserved20();
  virtual void Reserved21();
  virtual void Reserved22();
  virtual void Reserved23();
  virtual void Reserved24();
  virtual void Reserved25();
  virtual void Reserved26();
  virtual void Reserved27();
  virtual void Reserved28();
  virtual void Reserved29();
  virtual void Reserved30();
  virtual void Reserved31();
  virtual void Reserved32();
  virtual void Reserved33();
  virtual void Reserved34();
  virtual void Reserved35();
  virtual void Reserved36();
  virtual void Reserved37();
  virtual void Reserved38();
  virtual void Reserved39();
  virtual void Reserved40();
  virtual void Reserved41();
  virtual void Reserved42();
  virtual void LoadBoundObjectData(TESFile *) throw();
  virtual void Reserved44();
  virtual void LoadPreviewTransform(TESFile *) throw();
  virtual void Reserved46();
  virtual void Reserved47();
  virtual void Reserved48();
  virtual void Reserved49();
  virtual void Reserved50();
  virtual void Reserved51();
  virtual void Reserved52();
  virtual void Reserved53();
  virtual void Reserved54();
  virtual void Reserved55();
  virtual void Reserved56();
  virtual void Reserved57();
  virtual void Reserved58();
  virtual bool SetFormEditorID(const char *) throw();
  virtual void Reserved60();
  virtual void Reserved61();
  virtual void Reserved62();
  virtual void Reserved63();
  virtual void Reserved64();
  virtual void Reserved65();
  virtual void Reserved66();
  virtual void Reserved67();
  virtual void *GetObjectTemplate() throw();
  char formData[0x18];
};

class TESGlobal;
class ContainerItemExtra {
public:
  TESForm *ownerForm;
  void *ownerData;
  float healthMult;
  ContainerItemExtra() throw();
};
struct LEVELED_OBJECT {
  TESForm *form;
  ContainerItemExtra *itemExtra;
};
class TESBoundObject : public TESForm {
  char boundObjectData[0x48];
};
class TESLeveledList {
public:
  void TESLeveledList_AllocateNewLeveledListArray(unsigned char auiCount) throw();
  void TESLeveledList_SetChanceNone(unsigned char acChance) throw();
  void TESLeveledList_SetSpecialGlobal(class TESGlobal *apGlobal) throw();
  struct LEVELED_OBJECT *TESLeveledList_AddLeveledObject(unsigned short asLevel, unsigned short asCount,
                                       unsigned char acChanceNone, class TESForm *apForm,
                                       class ContainerItemExtra *apExtra) throw();
  virtual ~TESLeveledList() throw();
  TESGlobal *chanceGlobal;
  void *keywordChances;
  LEVELED_OBJECT *leveledLists, **scriptAddedLists;
  unsigned char scriptListCount, baseListCount, chanceNone, llFlags, maxUseAllCount;
};
class TESLevItem : public TESBoundObject, public TESLeveledList {
public:
  virtual bool Load(TESFile *apFile) throw();
};
struct FileLeveledObject {
  unsigned short level;
  unsigned formID;
  unsigned short count;
  unsigned char chanceNone;
};
extern LEVELED_OBJECT *plastload;
extern void BGSTypedFormValuePair_Load(void *arpPairs, class TESFile *apFile) throw();
extern bool ContainerItemExtra_Load(ContainerItemExtra *self, class TESFile *apFile) throw();

class BSFixedStringCS {
public:
  const char *pText;
  ~BSFixedStringCS() throw();
};
class BGSLocalizedString : public BSFixedStringCS {
public:
  BGSLocalizedString() throw();
  void LoadChunk(TESFile &) throw();
  bool QEmpty() const throw();
};
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned) throw();
static inline unsigned HashFormPointer(const void *p) {
  unsigned value;
  BSCRC32_GenerateCRC(value, reinterpret_cast<unsigned __int64>(p), 0);
  return value;
}
struct NoOpPreviousValueFunctor {};
struct NameTable {
  char header[32];
  void *entries;
  bool BSTScatterTableKernel_SetAt(void *, unsigned, TESLevItem *const &, const BGSLocalizedString &,
                     NoOpPreviousValueFunctor &) throw();
  void BSTScatterTableBase_Rehash() throw();
  __forceinline void Insert(TESLevItem *const &key, const BGSLocalizedString &value,
                            NoOpPreviousValueFunctor &previous) {
    const unsigned hash = HashFormPointer(key);
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, previous))
      BSTScatterTableBase_Rehash();
  }
  __forceinline void SetAt(TESLevItem *const &key, const BGSLocalizedString &value, NoOpPreviousValueFunctor &previous) {
    Insert(key, value, previous);
  }
};
extern NameTable DAT_1436e38c8;

// src: PC_PDB_2019 0x14031c8e0
bool TESLevItem::Load(TESFile *apFile) throw() {
  if (TESFile_GetTESForm(apFile) != 0x38)
    return false;
  TESForm_LoadForm(this, apFile);
  union {
    unsigned char uccount;
    unsigned char cdata;
    unsigned itempint;
    NoOpPreviousValueFunctor previous;
  } temp;
  do {
    switch (TESFile_GetTESChunk(apFile)) {
    case 'DIDE': {
      MemoryContext context(0x62);
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = static_cast<char *>(scrap.pPtr);
      TESFile_GetChunkData(apFile, buffer, apFile->uiChunkSize);
      SetFormEditorID(buffer);
      break;
    }
    case 'DAMV':
      TESForm_LoadVMData(this, apFile);
      break;
    case 'DNBO':
      LoadBoundObjectData(apFile);
      break;
    case 'NRTP':
      LoadPreviewTransform(apFile);
      break;
    case 'PCTS':
      TESForm_LoadSoundTagComponent(this, apFile);
      break;
    case 'ETBO':
    case 'LMBO':
    case 'TLBO':
      if (void *items = GetObjectTemplate())
        Template_Items_Load(items, apFile);
      break;
    case 'MANO': {
      BGSLocalizedString name;
      name.LoadChunk(*apFile);
      if (!name.QEmpty())
        DAT_1436e38c8.SetAt(this, name, temp.previous);
      break;
    }
    case 'CKLL':
      BGSTypedFormValuePair_Load(&keywordChances, apFile);
      break;
    case 'FLVL':
      TESFile_GetChunkData(apFile, &llFlags, 1);
      break;
    case 'MLVL':
      TESFile_GetChunkData(apFile, &maxUseAllCount, 1);
      break;
    case 'DLVL': {
      temp.cdata = 0;
      TESFile_GetChunkData(apFile, &temp.cdata, sizeof(temp.cdata));
      TESLeveledList_SetChanceNone(temp.cdata);
      break;
    }
    case 'GLVL': {
      temp.itempint = 0;
      TESFile_GetChunkData(apFile, &temp.itempint, sizeof(temp.itempint));
      chanceGlobal = reinterpret_cast<TESGlobal *>(static_cast<uintptr_t>(temp.itempint));
      break;
    }
    case 'GSVL': {
      temp.itempint = 0;
      TESFile_GetChunkData(apFile, &temp.itempint, sizeof(temp.itempint));
      TESLeveledList_SetSpecialGlobal(reinterpret_cast<TESGlobal *>(static_cast<uintptr_t>(temp.itempint)));
      break;
    }
    case 'FOLL':
    case 'ADTC':
    case 'DEOC':
    case 'OLVL':
    case 'TCLL':
      switch (TESFile_GetTESChunk(apFile)) {
      case 'TCLL': {
        temp.uccount = 0;
        TESFile_GetChunkData(apFile, &temp.uccount, sizeof(temp.uccount));
        TESLeveledList_AllocateNewLeveledListArray(temp.uccount);
        break;
      }
      case 'OLVL': {
        FileLeveledObject fileLevObj = {};
        TESFile_GetChunkData(apFile, &fileLevObj, sizeof(fileLevObj));
        if (apFile->formVersion < 69)
          fileLevObj.chanceNone = 0;
        plastload = TESLeveledList_AddLeveledObject(
            fileLevObj.level, fileLevObj.count, fileLevObj.chanceNone,
            reinterpret_cast<TESForm *>(static_cast<uintptr_t>(fileLevObj.formID)), 0);
        break;
      }
      case 'DEOC':
        if (plastload) {
          MemoryContext context(0x62);
          void *memory = MemoryManager::Instance().Allocate(sizeof(ContainerItemExtra), 0, false);
          ContainerItemExtra *extra = memory ? new (memory) ContainerItemExtra : 0;
          ContainerItemExtra_Load(extra, apFile);
          plastload->itemExtra = extra;
        }
        break;
      }
      break;
    }
  } while (TESFile_NextChunk(apFile));
  TESForm_SetInitialized(this, false);
  return true;
}
}   // namespace f4m_14031c8e0

// @f4 0x14031cde0
// TESLevItem::ClearData   teslevitem.cpp:94
namespace f4m_14031cdf0 {
class TESLevItem {
public:
    virtual void ClearData();
};

class LeveledItemTable;
class LeveledItemEntry;
extern LeveledItemTable DAT_1436e38c8;
extern LeveledItemEntry* DAT_1436e38e8;
void BSCRC32_GenerateCRC(uint32_t* hash, uintptr_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(LeveledItemTable* table, LeveledItemEntry* entries,
                   uint32_t hash, TESLevItem* const& key, void* scratch);

// src: TESLevItem RTTI slot 8 and TESForm::ClearData in CommonLibF4.
void TESLevItem::ClearData()
{
    TESLevItem* key = this;
    uint32_t hash;
    uint8_t scratch;
    BSCRC32_GenerateCRC(&hash, reinterpret_cast<uintptr_t>(this), 0);
    BSTScatterTableKernel_ConditionalRemoveAt(&DAT_1436e38c8, DAT_1436e38e8, hash, key, &scratch);
}
}   // namespace f4m_14031cdf0

// @f4 0x14031ce30
// TESLevItem::SaveGame   teslevitem.cpp:131
namespace f4m_14031ce40 {
void TESForm_SaveGame(void*, void*);
void TESLeveledList_SaveGame(void*, void*);

void TESLevItem_SaveGame(void* apArg1, void* apArg2)
{
    TESForm_SaveGame(apArg1, apArg2);
    TESLeveledList_SaveGame((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031ce40

// @f4 0x14031ce70
// TESLevItem::LoadGame   teslevitem.cpp:139
namespace f4m_14031ce80 {
void TESForm_LoadGame(void*, void*);
void TESLeveledList_LoadGame(void*, void*);

void TESLevItem_LoadGame(void* apArg1, void* apArg2)
{
    TESForm_LoadGame(apArg1, apArg2);
    TESLeveledList_LoadGame((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031ce80

// @f4 0x14031ceb0
// TESLevItem::Revert   teslevitem.cpp:147
namespace f4m_14031cec0 {
void TESForm_Revert(void*, void*);
void TESLeveledList_Revert(void*, void*);

void TESLevItem_Revert(void* apArg1, void* apArg2)
{
    TESForm_Revert(apArg1, apArg2);
    TESLeveledList_Revert((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031cec0

// @f4 0x14031cf20
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:606
namespace f4m_14031cf30 {
// Entry value with an out-of-line destructor.  src: reasoned (layout from use)
struct ScatterTableValue14031cf30 { void* data; };
extern void BSFixedStringCS_dtor(ScatterTableValue14031cf30* value);

struct ScatterTableEntry14031cf30
{
    uint64_t key;
    ScatterTableValue14031cf30 value;
    ScatterTableEntry14031cf30* next;
};

struct ScatterTable14031cf30
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14031cf30* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_14031cf30(ScatterTable14031cf30* table, ScatterTableEntry14031cf30* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14031cf30* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14031cf30* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14031cf30* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSFixedStringCS_dtor(&entry->value);
                    } else {
                        entry->next = 0;
                        BSFixedStringCS_dtor(&entry->value);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14031cf30

// @f4 0x14031d090
// BSTScatterTableBase<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:962
namespace f4m_14031d0a0 {
// BSTScatterTableBase_KillTable: clears a hash map keyed by names. Every occupied entry is passed to
// a_visitor before its name is released. When a_release is set the entry block goes back to
// the pool. The free and good counts are reset to the remaining capacity.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct NameKey
{
    void* data;
};

void BSFixedStringCS_dtor(NameKey* a_key);

struct NameEntry
{
    void* value;
    NameKey key;
    NameEntry* next;
};

typedef void (*EntryVisitor)(NameEntry* a_entry, NameKey* a_key);

struct NameMap
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    void* sentinel;
    void* unk18;
    NameEntry* entries;
};

void BSTScatterTableBase_KillTable(NameMap* a_map, EntryVisitor a_visitor, bool a_release)
{
    NameEntry* entry = a_map->entries;
    if (entry) {
        unsigned int remaining = a_map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                a_visitor(entry, &entry->key);
                entry->next = 0;
                BSFixedStringCS_dtor(&entry->key);
            }
            ++entry;
        }
        if (a_release) {
            NameEntry* block = a_map->entries;
            if (DAT_1438cce00.state != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            a_map->capacity = 0;
            a_map->entries = 0;
        }
    } else {
        a_map->capacity = 0;
    }
    a_map->free = a_map->capacity;
    a_map->good = a_map->capacity;
}
}   // namespace f4m_14031d0a0

// @f4 0x14031d170
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:438
namespace f4m_14031d180 {
struct ValObj_14031d180 {
    uint64_t data;
};

extern "C" {
void BSFixedStringCS_ctor(ValObj_14031d180* dst, const ValObj_14031d180* src);
void BSFixedStringCS_op_assign(ValObj_14031d180* dst, const ValObj_14031d180* src);
}

struct ScatterEntry_14031d180;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_14031d180* dst, ScatterEntry_14031d180* next, const uint64_t* key, const ValObj_14031d180* value);

struct ScatterEntry_14031d180 {
    uint64_t key;
    ValObj_14031d180 value;
    ScatterEntry_14031d180* next;

    ScatterEntry_14031d180(ScatterEntry_14031d180* nextEntry, const uint64_t& newKey, const ValObj_14031d180& newValue) {
        key = newKey;
        BSFixedStringCS_ctor(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_14031d180;
extern ScatterEntry_14031d180* BSTScatterTableKernel_GetNewEntry(ScatterTable_14031d180* table, ScatterEntry_14031d180* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_14031d180 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14031d180* sentinel;
    bool SetAt(ScatterEntry_14031d180* entries, uint32_t hash, const uint64_t* key, const ValObj_14031d180* value);
};

// src: PC_PDB_2019 0x14031d180
bool ScatterTable_14031d180::SetAt(ScatterEntry_14031d180* entries, uint32_t hash, const uint64_t* key, const ValObj_14031d180* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14031d180* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14031d180(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14031d180* cur = entry;
            do {
                if (cur->key == *key) {
                    BSFixedStringCS_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14031d180* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_14031d180* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14031d180), entry, sizeof(ScatterEntry_14031d180));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14031d180

// @f4 0x14031d2e0
// BSTScatterTableBase<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1058
namespace f4m_14031d2f0 {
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
}   // namespace f4m_14031d2f0

// @f4 0x14031d880
// TESLevItem::`scalar deleting destructor'
namespace f4m_14031d890 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESLevItem_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESLevItem_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESLevItem_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14031d890

// @f4 0x1429c3fb0
// `dynamic initializer for 'TESLevItem::iLevItemLevelDifferenceMax''   teslevitem.cpp:28
namespace f4m_1429c3fc0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESLevItem_iLevItemLevelDifferenceMax[];
void SettingT_InitCollection();
void destroy_iLevItemLevelDifferenceMax();
int atexit_f(void (*callback)());

// src: string iLevItemLevelDifferenceMax; registers the game setting and its exit handler.
int RegisterILevItemLevelDifferenceMax() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESLevItem_iLevItemLevelDifferenceMax);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iLevItemLevelDifferenceMax);
}
}   // namespace f4m_1429c3fc0

// @f4 0x1429c4010
// `anonymous namespace'::`dynamic initializer for 'AllOverrideNamesMap''   teslevitem.cpp:23
namespace f4m_1429c4020 {
extern uint8_t destroy_AllOverrideNamesMap;
void* atexit_f(void*);

void* init_AllOverrideNamesMap(void) {
    return atexit_f(&destroy_AllOverrideNamesMap);
}
}   // namespace f4m_1429c4020

// @f4 0x1429c4020
// `anonymous namespace'::`dynamic initializer for 'sLeveledItemFactory''   teslevitem.cpp:20
namespace f4m_1429c4030 {
extern void* sLeveledItemFactory_f;
extern void* DAT_142c78988[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sLeveledItemFactory();
int atexit_f(void (*apFunc)());

void init_sLeveledItemFactory()
{
	IFormFactory_RegisterFormFactory(0x38, &sLeveledItemFactory_f);
	sLeveledItemFactory_f = DAT_142c78988;
	atexit_f(destroy_sLeveledItemFactory);
}
}   // namespace f4m_1429c4030

// @f4 0x142b641c0
// `dynamic atexit destructor for 'TESLevItem::iLevItemLevelDifferenceMax''
namespace f4m_142b641d0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iLevItemLevelDifferenceMax" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESLevItem_iLevItemLevelDifferenceMax;

void SettingDestructor_iLevItemLevelDifferenceMax()
{
    TESLevItem_iLevItemLevelDifferenceMax = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESLevItem_iLevItemLevelDifferenceMax);

    Setting_dtor(&TESLevItem_iLevItemLevelDifferenceMax);
}
}   // namespace f4m_142b641d0

// @f4 0x142b64200
// `anonymous namespace'::`dynamic atexit destructor for 'AllOverrideNamesMap''
namespace f4m_142b64210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e38c8;
void BSTScatterTableBase_dtor(void *object);

void destroy_AllOverrideNamesMap_2() { BSTScatterTableBase_dtor(&DAT_1436e38c8); }
}   // namespace f4m_142b64210
