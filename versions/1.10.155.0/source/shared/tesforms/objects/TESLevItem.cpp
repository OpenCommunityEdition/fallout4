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

// @f4 0x14031cee0
// BSCRC32::CRC<TESLevItem *>   bscrc32.h:107
namespace f4m_14031cef0 {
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
}   // namespace f4m_14031cef0

// @f4 0x14031cf00
// BSCRC32::CRC<TESLevItem *>   bscrc32.h:96
namespace f4m_14031cf10 {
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
}   // namespace f4m_14031cf10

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

// @f4 0x14031d020
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:342
namespace f4m_14031d030 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSFixedStringCS_op_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSFixedStringCS_op_assign(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_14031d030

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

// @f4 0x14031d420
// BSTScatterTableDefaultKVStorage<TESLevItem *,BGSLocalizedString>::BSTScatterTableDefaultKVStorage<TESLevItem *,BGSLocalizedString>   bstscattertable.h:1611
namespace f4m_14031d430 {
struct RefPtr {
    void* pointee;
};

void BSFixedStringCS_ctor(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

RefCountedHolder* BSTScatterTableDefaultKVStorage_ctor(RefCountedHolder* self, const RefCountedHolder* rhs, const RefPtr* extra)
{
    self->unk00 = rhs->unk00;
    BSFixedStringCS_ctor(&self->unk08, extra);
    return self;
}
}   // namespace f4m_14031d430

// @f4 0x14031d450
// BSTScatterTableEntry<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_14031d460 {
extern "C" void BSFixedStringCS_ctor(void* self, void* src);

struct Result_14015a1f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Result_14015a1f0* BSTScatterTableEntry_ctor(Result_14015a1f0* self, uint64_t value, uint64_t* src, void* arg)
{
    self->unk00 = *src;
    BSFixedStringCS_ctor(reinterpret_cast<uint8_t*>(self) + 8, arg);
    self->unk10 = value;
    return self;
}
}   // namespace f4m_14031d460

// @f4 0x14031d4c0
// ConcreteFormFactory<TESLevItem,56>::ConcreteFormFactory<TESLevItem,56>   tesform.h:206
namespace f4m_14031d4d0 {
class TESForm;
class TESLevItem;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESLevItem, 56>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(56, this);
}
}   // namespace f4m_14031d4d0

// @f4 0x14031d570
// BSTScatterTableBase<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1024
namespace f4m_14031d580 {
struct PoolEntry2;
struct PoolTable2;

void BSTScatterTableKernel_NoOpFunctor(void*, void*);
void BSFixedStringCS_dtor(void*);
void MemoryManager_Deallocate(uint64_t*, void*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct PoolTable2
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry2* entries;
};

struct PoolEntry2
{
    uint64_t unk00;
    uint64_t unk08;
    int64_t unk10;
};

void BSTScatterTableBase_dtor(void* tablePtr)
{
    PoolTable2* table = (PoolTable2*)tablePtr;
    PoolEntry2* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->unk10 != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->unk08);
                    entry->unk10 = 0;
                    BSFixedStringCS_dtor(&entry->unk08);
                }
                ++entry;
            } while (remaining != 0);
        }
        PoolEntry2* released = table->entries;
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, released, 0);
        table->count = 0;
        table->unk08 = 0;
        table->entries = nullptr;
        table->unk0c = 0;
    }
    else
    {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace f4m_14031d580

// @f4 0x14031d6b0
// ConcreteFormFactory<TESLevItem,56>::~ConcreteFormFactory<TESLevItem,56>   tesform.h:207
namespace f4m_14031d6c0 {
class TESForm;
class TESLevItem;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESLevItem, 56>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(56);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14031d6c0

// @f4 0x14031d730
// BSTScatterTableEntry<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14031d740 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedStringCS_dtor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14031d740

// @f4 0x14031d7a0
// ConcreteFormFactory<TESLevItem,56>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031d7b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLevItem;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESLevItem, 56>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESLevItem, 56>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevItem, 56>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031d7b0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031d810
// ConcreteObjectFormFactory<TESLevItem,56,18,1>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031d820 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLevItem;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESLevItem, 56>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESLevItem, 56>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevItem, 56>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031d820
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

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

// @f4 0x14031d8e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14031d8f0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<TESLevItem*, BGSLocalizedString>: one slot of the hash table.
struct TESLevItemBGSLocalizedStringEntry {
    void* key;
    void* value;
    TESLevItemBGSLocalizedStringEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLevItem*, BGSLocalizedString>>
struct TESLevItemBGSLocalizedStringEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESLevItemBGSLocalizedStringEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(TESLevItemBGSLocalizedStringEntry), 0, false);
}
}   // namespace f4m_14031d8f0

// @f4 0x14031d930
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:209
namespace f4m_14031d940 {
struct DataNode
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSFixedStringCS_ctor(uint64_t* field, uint64_t value, const uint64_t* source);

void BSTScatterTableKernel_ConstructEntry(DataNode* object, uint64_t data, const uint64_t* source, uint64_t value)
{
    if (object)
    {
        object->unknown000 = *source;
        BSFixedStringCS_ctor(&object->unknown008, value, source);
        object->unknown010 = data;
    }
}
}   // namespace f4m_14031d940

// @f4 0x14031da00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14031da10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14031da10

// @f4 0x14031da70
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:301
namespace f4m_14031da80 {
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
}   // namespace f4m_14031da80

// @f4 0x14031dad0
// BSTScatterTableBase<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1133
namespace f4m_14031dae0 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSFixedStringCS_op_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSFixedStringCS_op_assign(destination, &found->value);
    return result;
}
}   // namespace f4m_14031dae0

// @f4 0x14031db70
// ConcreteFormFactory<TESLevItem,56>::GetFormID   tesform.h:219
namespace f4m_14031db80 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLevItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLevItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x38);
}
}   // namespace f4m_14031db80

// @f4 0x14031db80
// ConcreteFormFactory<TESLevItem,56>::GetFormName   tesform.h:215
namespace f4m_14031db90 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031db90

// @f4 0x14031db90
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:236
namespace f4m_14031dba0 {
// BSTScatterTableEntry<TESLevItem*, BGSLocalizedString>: one slot of the hash table.
struct TESLevItemBGSLocalizedStringEntry {
    void* key;
    void* value;
    TESLevItemBGSLocalizedStringEntry* next;
};

// BSTScatterTableKernel for keys TESLevItem* and values BGSLocalizedString: the counts of a hash table.
struct TESLevItemBGSLocalizedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESLevItemBGSLocalizedStringEntry* BSTScatterTableKernel_GetNewEntry(TESLevItemBGSLocalizedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESLevItemBGSLocalizedStringEntry* TESLevItemBGSLocalizedStringEntryKernel::BSTScatterTableKernel_GetNewEntry(TESLevItemBGSLocalizedStringEntry* entries)
{
    TESLevItemBGSLocalizedStringEntry* entry = nullptr;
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
}   // namespace f4m_14031dba0

// @f4 0x14031dbf0
// ConcreteObjectFormFactory<TESLevItem,56,18,1>::GetObjectCategory   tesform.h:235
namespace f4m_14031dc00 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESLevItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESLevItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_14031dc00

// @f4 0x14031dc00
// ConcreteObjectFormFactory<TESLevItem,56,18,1>::GetObjectName   tesform.h:233
namespace f4m_14031dc10 {
void* ConcreteObjectFormFactory_GetObjectName(void** block)
{
    return block[1];
}
}   // namespace f4m_14031dc10

// @f4 0x14031dc10
// ConcreteObjectFormFactory<TESLevItem,56,18,1>::GetObjectType   tesform.h:234
namespace f4m_14031dc20 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESLevItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESLevItemFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x12);
}
}   // namespace f4m_14031dc20

// @f4 0x14031dc20
// BSTScatterTableDefaultHashPolicy<TESLevItem *>::Hash   bstscattertable.h:1634
namespace f4m_14031dc30 {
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
}   // namespace f4m_14031dc30

// @f4 0x14031dcb0
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:148
namespace f4m_14031dcc0 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14031dcc0

// @f4 0x14031dcc0
// BSTScatterTableDefaultKVStorage<TESLevItem *,BGSLocalizedString>::QKey   bstscattertable.h:1615
namespace f4m_14031dcd0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_14031dcd0

// @f4 0x14031dcd0
// BSTScatterTableEntry<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14031dce0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_14031dce0

// @f4 0x14031dce0
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:163
namespace f4m_14031dcf0 {
// src: reasoned name

extern unsigned char DAT_1436e38f0[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436e38f0;
}
}   // namespace f4m_14031dcf0

// @f4 0x14031dcf0
// BSTScatterTableDefaultKVStorage<TESLevItem *,BGSLocalizedString>::QValue   bstscattertable.h:1616
namespace f4m_14031dd00 {
// Returns the address of a field at offset 8. // src: reasoned name

void* BSTScatterTableDefaultKVStorage_QValue(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_14031dd00

// @f4 0x14031dd00
// BSTScatterTableEntry<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14031dd10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14031dd10

// @f4 0x14031dd10
// BSTScatterTableBase<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14031dd20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14031dd20
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14031de20
// BSTHashMapBase<BSTHashMapTraits<TESLevItem *,BGSLocalizedString,BSTDefaultScatterTable<TESLevItem *,BGSLocalizedString> > >::Remove   bsthashmap.h:238
namespace f4m_14031de30 {
struct UnkTable_14031de30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14031de30
{
    uint64_t unk00;
    UnkTable_14031de30 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_14031de30* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_14031de30* owner, uint64_t* key)
{
    UnkTable_14031de30* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14031de30

// @f4 0x14031de70
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:691
namespace f4m_14031de80 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_14031de80

// @f4 0x14031de90
// BSTScatterTableBase<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1159
namespace f4m_14031dea0 {
void BSCRC32_GenerateCRC(uint32_t* out, const void* value, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* buckets, uint32_t hash, const void* key, void* found);

// The owner's bucket array lives at offset 0x20.
struct KeyedTable { char pad[0x20]; void* buckets; };

// BSTScatterTableBase_RemoveImpl: hash the key's id, then remove the matching entry.
// Parameters are opaque pointers: typed struct parameters make MSVC home them
// and shift the home-space slots for `found`, saved rbx and `hash`.
bool BSTScatterTableBase_RemoveImpl(void* self, const void* key) {
    uint32_t hash;
    bool found;
    BSCRC32_GenerateCRC(&hash, *(const void* const*)key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(self, ((KeyedTable*)self)->buckets, hash, key, &found);
}
}   // namespace f4m_14031dea0

// @f4 0x14031def0
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:370
namespace f4m_14031df00 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_14031df00

// @f4 0x14031e040
// BSTScatterTableBase<BSTScatterTableTraits<TESLevItem *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1077
namespace f4m_14031e050 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash();  // grows the table
    void BSTScatterTableBase_SetAtImpl_2(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_2(const uint64_t& key, const uint64_t& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_14031e050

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
