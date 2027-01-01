#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>
#include <string.h>
#include "BSSimpleList.h"
#include "TESForm.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140618850
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140618860 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140618860

// @f4 0x1406188a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406188b0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406188b0

// @f4 0x140618910
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140618920 {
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
}   // namespace f4m_140618920

// @f4 0x140618970
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140618980 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140618980;

class Checker_140618980 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140618980* a_item);  // 20
};

struct Callback_140618980 {
    bool*              result;   // 00
    Checker_140618980* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_140618980* a_item);
};

uint32_t Callback_140618980::lambda_8070c6ed_op_call(void* a_key, Item_140618980* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140618980

// @f4 0x140618cb0
// TESTopic::Load   testopic.cpp:549
namespace f4m_140618cc0 {
void *__cdecl operator new[](size_t);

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
  unsigned unk2bc;
  unsigned uiFileOffset;
};
class TESForm;
class TESTopic;
extern void TESForm_SetInitialized(TESForm *self, bool abInit) throw();
extern unsigned char TESFile_GetTESForm(TESFile *self) throw();
extern void TESForm_LoadForm(TESForm *self, class TESFile *apFile) throw();
extern int TESFile_GetTESChunk(TESFile *self) throw();
extern bool TESFile_GetChunkData(TESFile *self, void *apData, unsigned int auiMaxSize) throw();
extern void TESForm_LoadVMData(TESForm const *self, class TESFile *apFile) throw();
extern void Template_Items_Load(void *self, class TESFile *apFile) throw();
extern void TESForm_LoadSoundTagComponent(TESForm *self, class TESFile *apFile) throw();
extern bool TESFile_NextChunk(TESFile *self) throw();
extern void TESFullName_LoadFullNameChunk(void *apName, TESFile *apFile) throw();
extern unsigned short TESTopic_GetDialogueSubtypeFrom4CC(unsigned int auiID) throw();
extern TESFile *TESForm_GetFile(TESForm *self, int aiIndex) throw();
extern void TESForm_AddCompileIndex(unsigned int &auiFormID, TESFile *apFile) throw();
extern TESForm *TESForm_GetFormByNumericID(unsigned int auiFormID) throw();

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

class TESQuest : public TESForm {};
class BGSDialogueBranch;
class BGSKeyword;
class TESTopicInfo;

struct DIALOGUE_DATA {
  unsigned char cFlags;
  unsigned char cType;
  unsigned short sSubtype;
};
struct TopicTypeInfo_140618cc0 {
  unsigned char cType;
  char pad[39];
};
extern TopicTypeInfo_140618cc0 DAT_143716438[];

class TESTopic : public TESForm {
public:
  virtual bool Load(TESFile *pFile) throw();
  void TESTopic_SetTopicPriority(float afPriority) throw();
  __forceinline void SetJournalIndex(unsigned short asIndex) { uiJournalIndex = asIndex; }
  void *pFullNameVtbl;
  const char *pFullName;
  DIALOGUE_DATA m_Data;
  unsigned uiJournalIndex : 24;
  unsigned uiPriority : 8;
  BGSDialogueBranch *pOwnerBranch;
  TESQuest *pOwnerQuest;
  BGSKeyword *pSubtypeKeyword;
  TESTopicInfo **pTopicInfosA;
  void *pInfoTree;
  unsigned uiNumTopicInfos;
  unsigned uiTopicInfoAllocSize;
  unsigned uiFirstFileOffset;
  const char *cFormEditorID;
};
extern TESTopic *TESTopic_pLastTopic;

extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned) throw();
static inline unsigned HashFormPointer(const void *p) {
  unsigned value;
  BSCRC32_GenerateCRC(value, reinterpret_cast<unsigned __int64>(p), 0);
  return value;
}
struct NoOpPreviousValueFunctor {};
struct QuestTopicTable {
  char header[32];
  void *entries;
  bool BSTScatterTableKernel_SetAt(void *, unsigned, TESTopic *const &, const unsigned &,
                     NoOpPreviousValueFunctor &) throw();
  void BSTScatterTableBase_Rehash() throw();
  __forceinline void Insert(TESTopic *const &key, const unsigned &value,
                            NoOpPreviousValueFunctor &previous) {
    const unsigned hash = HashFormPointer(key);
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, previous))
      BSTScatterTableBase_Rehash();
  }
  __forceinline void SetAt(TESTopic *const &key, const unsigned &value, NoOpPreviousValueFunctor &previous) {
    Insert(key, value, previous);
  }
};
extern QuestTopicTable DAT_1437178c8;

// src: PC_PDB_2019 0x140618cc0
bool TESTopic::Load(TESFile *pFile) throw() {
  if (TESFile_GetTESForm(pFile) != 0x4e)
    return false;
  if (uiFirstFileOffset == 0)
    uiFirstFileOffset = pFile->uiFileOffset;
  TESForm_LoadForm(this, pFile);
  union {
    unsigned uinumInfos;
    unsigned uiID;
    NoOpPreviousValueFunctor previous;
  } temp;
  int chunk;
  while ((chunk = TESFile_GetTESChunk(pFile)) != 0) {
    switch (chunk) {
    case 'DIDE': {
      MemoryContext context(0x62);
      MemoryManager::AutoScrapBuffer scrap(pFile->uiChunkSize, 8);
      char *buffer = static_cast<char *>(scrap.pPtr);
      TESFile_GetChunkData(pFile, buffer, pFile->uiChunkSize);
      SetFormEditorID(buffer);
      break;
    }
    case 'DAMV':
      TESForm_LoadVMData(this, pFile);
      break;
    case 'CFIT':
      if (uiNumTopicInfos == 0) {
        temp.uinumInfos = 0;
        TESFile_GetChunkData(pFile, &temp.uinumInfos, 4);
        if (temp.uinumInfos) {
          pTopicInfosA = new TESTopicInfo *[temp.uinumInfos];
          for (unsigned i = 0; i < temp.uinumInfos; ++i)
            pTopicInfosA[i] = 0;
        }
        uiTopicInfoAllocSize = temp.uinumInfos;
        uiNumTopicInfos = temp.uinumInfos;
      }
      break;
    case 'ATAD':
      TESFile_GetChunkData(pFile, &m_Data, 4);
      break;
    case 'DNBO':
      LoadBoundObjectData(pFile);
      break;
    case 'ETBO':
    case 'LMBO':
    case 'TLBO':
      if (void *items = GetObjectTemplate())
        Template_Items_Load(items, pFile);
      break;
    case 'LLUF':
      TESFullName_LoadFullNameChunk(&pFullNameVtbl, pFile);
      break;
    case 'MANB': {
      unsigned iid;
      TESFile_GetChunkData(pFile, &iid, 4);
      pOwnerBranch = reinterpret_cast<BGSDialogueBranch *>(static_cast<uintptr_t>(iid));
      break;
    }
    case 'MANS': {
      temp.uiID = 0;
      TESFile_GetChunkData(pFile, &temp.uiID, 4);
      m_Data.sSubtype = TESTopic_GetDialogueSubtypeFrom4CC(temp.uiID);
      if (m_Data.sSubtype == 0x7d)
        m_Data.sSubtype = 0;
      m_Data.cType = DAT_143716438[m_Data.sSubtype].cType;
      break;
    }
    case 'MANQ': {
      unsigned uiid;
      TESFile_GetChunkData(pFile, &uiid, 4);
      pOwnerQuest = reinterpret_cast<TESQuest *>(static_cast<uintptr_t>(uiid));
      uiid = static_cast<unsigned>(reinterpret_cast<uintptr_t>(pOwnerQuest));
      if (uiid) {
        TESForm_AddCompileIndex(uiid, TESForm_GetFile(this, -1));
        pOwnerQuest = dynamic_cast<TESQuest *>(TESForm_GetFormByNumericID(uiid));
        if (!pOwnerQuest)
          DAT_1437178c8.SetAt(this, uiid, temp.previous);
      }
      break;
    }
    case 'MANP': {
      float fpriority = 0.0f;
      TESFile_GetChunkData(pFile, &fpriority, 4);
      TESTopic_SetTopicPriority(fpriority);
      break;
    }
    case 'MANK': {
      unsigned iid;
      TESFile_GetChunkData(pFile, &iid, 4);
      pSubtypeKeyword = reinterpret_cast<BGSKeyword *>(static_cast<uintptr_t>(iid));
      break;
    }
    case 'NRTP':
      LoadPreviewTransform(pFile);
      break;
    case 'XDIX': {
      int ijournalIndex;
      TESFile_GetChunkData(pFile, &ijournalIndex, 4);
      SetJournalIndex(static_cast<unsigned short>(ijournalIndex));
      break;
    }
    case 'PCTS':
      TESForm_LoadSoundTagComponent(this, pFile);
      break;
    }
    if (!TESFile_NextChunk(pFile))
      break;
  }
  TESForm_SetInitialized(this, false);
  TESTopic_pLastTopic = this;
  return true;
}
}   // namespace f4m_140618cc0

// @f4 0x1406191c0
// TESTopic::InitItemImpl   testopic.cpp:732
namespace f4m_1406191d0 {
class TESFile;

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

class TESForm
{
public:
    virtual ~TESForm();

    // src: symbol map (TESForm::GetFormByNumericID)
    static TESForm* TESForm_GetFormByNumericID(uint32_t formID);
    // src: symbol map (TESForm::GetFile)
    TESFile* TESForm_GetFile(int32_t index);
    // src: symbol map (TESForm::AddCompileIndex)
    static void TESForm_AddCompileIndex(uint32_t& formID, TESFile* file);
    // src: symbol map (TESForm::SetInitialized)
    void TESForm_SetInitialized(bool initialized);
    // src: symbol map (TESForm::InitItem)
    void TESForm_InitItem();

    bool IsInitialized() const { return (m_flags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_flags;       // 10
    uint8_t pad14[0x1a - 0x14];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class TESFullName
{
public:
    virtual ~TESFullName();

    uint8_t pad08[0x10 - 0x08];
};

class TESTopic;

class TESQuest : public TESForm
{
public:
    // src: symbol map (TESQuest::AddTopic)
    void TESQuest_AddTopic(TESTopic* topic);
};

class BGSDialogueBranch : public TESForm
{
};

class BGSKeyword : public TESForm
{
};

class TESTopicInfo : public TESForm
{
public:
    // src: symbol map (TESTopicInfo::SetInfoIndex)
    void TESTopicInfo_SetInfoIndex(uint16_t index);

    TESTopic* pParentTopic;     // 20
};

// src: PC_PDB_2019 (DIALOGUE_DATA)
struct DIALOGUE_DATA
{
    uint8_t cFlags;     // 00
    uint8_t eType;      // 01
    uint16_t eSubtype;  // 02
};

// src: reasoned name (the topic -> owner quest form ID table filled while the topics load)
struct TopicQuestMap
{
    struct Entry
    {
        TESTopic* key;      // 00
        uint32_t value;     // 08
        Entry* next;        // 10
    };

    Entry* Find(TESTopic* key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, (uint64_t)key, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    bool GetAt(TESTopic* key, uint32_t& value) const
    {
        Entry* entry = Find(key);
        const bool found = entry != 0;
        if (found)
            value = entry->value;
        return found;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;    // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;      // 18
    uint8_t pad20[0x28 - 0x20];
    Entry* m_entries;       // 28
};

extern TopicQuestMap OldFileFormIDMap_f;

class TESTopic : public TESForm, public TESFullName
{
public:
    // src: PC_PDB_2019 (TESTopic::InfoTree)
    struct InfoTree;

    virtual void InitItemImpl();

    // src: symbol map (TESTopic::Compact)
    void TESTopic_Compact(bool shrink);
    // src: symbol map (TESTopic::InitInfoTree)
    void TESTopic_InitInfoTree();

    DIALOGUE_DATA m_Data;                   // 30
    uint32_t m_uiPriorityAndJournalIndex;   // 34
    BGSDialogueBranch* pOwnerBranch;        // 38
    TESQuest* pOwnerQuest;                  // 40
    BGSKeyword* pSubtypeKeyword;            // 48
    TESTopicInfo** pTopicInfosA;            // 50
    InfoTree* pInfoTree;                    // 58
    uint32_t uiNumTopicInfos;               // 60
    uint32_t uiTopicInfoAllocSize;          // 64
    uint32_t uiFirstFileOffset;             // 68
    BSFixedString cFormEditorID;            // 70
};

// src: PC_PDB_2019 0x1406191d0
void TESTopic::InitItemImpl()
{
    if (IsInitialized())
        return;
    TESForm_SetInitialized(true);
    TESTopic_Compact(true);
    for (uint16_t i = 0; i < uiNumTopicInfos; ++i) {
        if (pTopicInfosA[i])
            pTopicInfosA[i]->TESTopicInfo_SetInfoIndex(i);
    }
    uint32_t uiid;
    if (!pOwnerQuest) {
        uiid = 0;
        uint32_t questID = 0;
        if (OldFileFormIDMap_f.GetAt(this, questID) && questID) {
            pOwnerQuest = (TESQuest*)(uintptr_t)questID;
            uiid = (uint32_t)(uintptr_t)pOwnerQuest;
            if (uiid) {
                TESForm_AddCompileIndex(uiid, TESForm_GetFile(-1));
                pOwnerQuest = dynamic_cast<TESQuest*>(TESForm_GetFormByNumericID(uiid));
            }
        }
    }
    if (pOwnerBranch) {
        uiid = (uint32_t)(uintptr_t)pOwnerBranch;
        TESForm_AddCompileIndex(uiid, TESForm_GetFile(-1));
        TESForm* form = TESForm_GetFormByNumericID(uiid);
        if (form && form->m_formType == 0x77)
            pOwnerBranch = static_cast<BGSDialogueBranch*>(form);
        else
            pOwnerBranch = 0;
    }
    if (pOwnerQuest)
        pOwnerQuest->TESQuest_AddTopic(this);
    for (uint16_t i = 0; i < uiNumTopicInfos; ++i) {
        TESTopicInfo* info = pTopicInfosA[i];
        if (info) {
            info->pParentTopic = this;
            info->TESForm_InitItem();
            info->TESTopicInfo_SetInfoIndex(i);
        }
    }
    TESTopic_InitInfoTree();
    uint32_t tempID = (uint32_t)(uintptr_t)pSubtypeKeyword;
    if (tempID) {
        TESForm_AddCompileIndex(tempID, TESForm_GetFile(-1));
        pSubtypeKeyword = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(tempID));
    }
    if (pSubtypeKeyword && m_Data.eSubtype != 0)
        pSubtypeKeyword = 0;
}
}   // namespace f4m_1406191d0

// @f4 0x140619420
// TESTopic::SetAltered   testopic.cpp:2125
namespace f4m_140619430 {
struct FormV {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void SetDelete(bool);
};
struct TESTopic {
    void* vt; char pad[8]; unsigned int flags; char pad2[0x2c]; FormV* owner;
    void TESForm_SetAltered(bool);
    void TESTopic_SetAltered(bool deleted);
};
void TESTopic::TESTopic_SetAltered(bool deleted) {
    unsigned int f = flags;
    if (!(static_cast<unsigned char>(f >> 14) & 1) && deleted && (static_cast<unsigned char>(f >> 3) & 1) && owner)
        owner->SetDelete(true);
    TESForm_SetAltered(deleted);
}
}   // namespace f4m_140619430

// @f4 0x140619480
// TESTopic::BelongsInGroup   testopic.cpp:2147
namespace f4m_140619490 {
// addr: 0x140619490
// src: public PC_PDB_2019 0x140619490 TESTopic::BelongsInGroup

struct GroupForm_140619490
{
    unsigned int form;
    unsigned int length;
    unsigned int label;
    unsigned int groupType;
};

struct Quest_140619490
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
    virtual bool BelongsInGroup(GroupForm_140619490* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
};

struct Topic_140619490
{
    char pad00[0x40];
    Quest_140619490* pOwnerQuest;
};

extern unsigned int DAT_1436d6810;
extern unsigned int DAT_1436d6f30;

bool TESForm_FormIDMatchesWithoutIndex(const Quest_140619490* apForm, unsigned int aiFormID);

bool TESTopic_BelongsInGroup(Topic_140619490* self, GroupForm_140619490* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool result = false;
    if (apGroupFORM && apGroupFORM->form == DAT_1436d6810)
    {
        Quest_140619490* quest = self->pOwnerQuest;
        if (quest)
        {
            if (abAllowParentGroups)
                result = quest->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            if (!result)
            {
                if (apGroupFORM->groupType == 10 && TESForm_FormIDMatchesWithoutIndex(quest, apGroupFORM->label))
                    result = true;
                else if (apGroupFORM->groupType == 0 && apGroupFORM->label == DAT_1436d6f30)
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_140619490

// @f4 0x140619550
// TESTopic::CreateGroupData   testopic.cpp:2215
namespace f4m_140619560 {
// Fills a group header for the form's quest when there is a header, a top-level quest group as the parent, and a quest: group type 10 labelled with the quest's form ID. Without that, only the header's record code is cleared.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// FORM after CommonLibF4 TESFile.h.
struct FORM
{
    uint32_t form;             // 00
    uint32_t length;           // 04
    uint32_t flags;            // 08
    uint32_t formID;           // 0C
    uint32_t versionControl;   // 10
    uint16_t formVersion;      // 14
    uint16_t vcVersion;        // 16
};

// FORM_GROUP (CommonLibF4 TESFile.h names the type only); its fields are named by their offset.
struct FORM_GROUP
{
    unsigned char unknown00[0x8];
    uint32_t unknown08;   // 08
    uint32_t unknown0C;   // 0C
};

// One entry of the game's table of form types; the record code is named in our own words.
struct FormTypeEntry
{
    uint32_t recordCode;   // 00
    unsigned char unknown04[0x14];
};

extern FormTypeEntry DAT_1436d67e0[];   // the form type table

// src: RTTI (TESForm); formID after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0xC];
    uint32_t formID;   // 014
    unsigned char unknown018[0x8];
};

// src: RTTI (TESQuest)
class TESQuest : public TESForm
{
};

// src: RTTI (TESTopic); ownerQuest after CommonLibF4 TESForms.h
class TESTopic : public TESForm
{
public:
    void TESTopic_CreateGroupData(FORM* header, FORM_GROUP* group);   // CreateGroupData

    unsigned char unknown020[0x20];
    TESQuest* ownerQuest;   // 040
};

void TESTopic::TESTopic_CreateGroupData(FORM* header, FORM_GROUP* group)
{
    if (header)
    {
        header->form = 0;
        if (group)
        {
            TESQuest* owner = ownerQuest;
            if (owner && group->unknown0C == 0 && group->unknown08 == DAT_1436d67e0[0x50].recordCode)
            {
                header->form = DAT_1436d67e0[2].recordCode;
                header->formID = 10;
                header->flags = owner->formID;
                header->length = 0;
                header->versionControl = 0;
            }
        }
    }
}
}   // namespace f4m_140619560

// @f4 0x1406195a0
// TESTopic::GetDialogueSubtypeFrom4CC   testopic.cpp:524
namespace f4m_1406195b0 {
extern char DAT_14371643c[];
struct Rec { int key; char rest[0x24]; };
int TESTopic_GetDialogueSubtypeFrom4CC(int key)
{
    const Rec* table = (const Rec*)DAT_14371643c;
    int found = 0x7d;
    unsigned int index = 0;
loop:
    if (index >= 0x7d) goto done;
    if (table[index].key == key) found = (int)index;
    ++index;
    if (found == 0x7d) goto loop;
done:
    return found;
}
}   // namespace f4m_1406195b0

// @f4 0x1406195d0
// TESTopic::SetTopicPriority   testopic.cpp:537
namespace f4m_1406195e0 {
extern "C" float DAT_142c4b7a8;
extern "C" float DAT_142c48d60;

extern "C" void TESTopic_SetTopicPriority(void* self, float value)
{
    uint32_t eax = 0;
    if (value > DAT_142c4b7a8) {
        eax = 0xFF;
    } else if (value >= DAT_142c48d60) {
        eax = static_cast<uint32_t>(static_cast<int64_t>(value));
    }
    uint32_t* field = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x34);
    *field = (*field & 0xFFFFFF) | (eax << 24);
}
}   // namespace f4m_1406195e0

// @f4 0x140619610
// TESTopic::IsNonMenuTopic   testopic.cpp:518
namespace f4m_140619620 {
struct FUN_140619620_Info
{
    uint8_t flag;
    uint8_t unk01[0x27];
};

extern const FUN_140619620_Info DAT_143716444[]; // per-type flags (40-byte stride)

// Reasoned: whether the flag for this object's type (0x32) is clear.
struct FUN_140619620_Object
{
    bool TESTopic_IsNonMenuTopic() const;

    uint8_t  unk00[0x32];
    uint16_t type; // 0x32
};

bool FUN_140619620_Object::TESTopic_IsNonMenuTopic() const
{
    return DAT_143716444[type].flag == 0;
}
}   // namespace f4m_140619620

// @f4 0x140619630
// TESTopic::GetInfoByID   testopic.cpp:995
namespace f4m_140619640 {
class TESTopicInfo
{
public:
    unsigned int GetFormID() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 20); }
};
class TESTopic
{
public:
    unsigned int GetInfoCount() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 96); }
    TESTopicInfo* GetInfo(unsigned int index) const
    {
        if (index >= GetInfoCount())
            return 0;
        return (*reinterpret_cast<TESTopicInfo* const* const*>(reinterpret_cast<const char*>(this) + 80))[index];
    }
    TESTopicInfo* GetInfoByID(unsigned int aiInfoID, bool abReverse);
};

// src: PC_PDB_2019 0x140619640
TESTopicInfo* TESTopic::GetInfoByID(unsigned int aiInfoID, bool abReverse)
{
    TESTopicInfo* found = 0;
    if (abReverse && GetInfoCount())
    {
        for (unsigned int i = GetInfoCount(); i; --i)
        {
            TESTopicInfo* info = (*reinterpret_cast<TESTopicInfo***>(reinterpret_cast<char*>(this) + 80))[i - 1];
            if (info && info->GetFormID() == aiInfoID)
            {
                found = info;
                i = 1;
            }
        }
    }
    else
    {
        for (unsigned int i = 0; i < GetInfoCount(); ++i)
        {
            TESTopicInfo* info = GetInfo(i);
            if (info && info->GetFormID() == aiInfoID)
            {
                found = info;
                i = GetInfoCount();
            }
        }
    }
    return found;
}
}   // namespace f4m_140619640

// @f4 0x1406196e0
// TESTopic::GetValidInfoByIndex   testopic.cpp:1030
namespace f4m_1406196f0 {
struct EntryItem // src: reasoned
{
    uint64_t headerData[2]; // src: reasoned
    uint32_t flags;         // src: reasoned

    bool IsFilteredOut() const // src: reasoned
    {
        return ( ( flags >> 5 ) & 1 ) != 0;
    }
};

struct EntryOwner // src: reasoned
{
    void*                 vftable;   // src: reasoned
    uint64_t              field08;   // src: reasoned
    uint64_t              field10;   // src: reasoned
    uint64_t              field18;   // src: reasoned
    uint64_t              field20;   // src: reasoned
    uint64_t              field28;   // src: reasoned
    uint64_t              field30;   // src: reasoned
    uint64_t              field38;   // src: reasoned
    uint64_t              field40;   // src: reasoned
    uint64_t              field48;   // src: reasoned
    BSTArrayHeapAllocator allocator; // src: reasoned
    BSTArrayBase          arrayBase; // src: reasoned

    EntryItem* TESTopic_GetValidInfoByIndex( uint32_t targetIndex ); // src: reasoned
};

EntryItem* EntryOwner::TESTopic_GetValidInfoByIndex( uint32_t targetIndex ) // src: reasoned
{
    EntryItem* result      = nullptr;
    uint32_t   activeIndex = 0;
    uint32_t   totalCount  = arrayBase.size;

    for ( uint32_t i = 0; result == nullptr && i < totalCount; ++i )
    {
        EntryItem** entries = static_cast<EntryItem**>( allocator.data );
        EntryItem*  entry   = entries[activeIndex];
        if ( entry != nullptr && !entry->IsFilteredOut() )
        {
            if ( activeIndex == targetIndex )
            {
                result = static_cast<EntryItem**>( allocator.data )[targetIndex];
            }
            ++activeIndex;
        }
    }

    return result;
}
}   // namespace f4m_1406196f0

// @f4 0x140619790
// TESTopic::ClearSaidOnceInfos   testopic.cpp:979
namespace f4m_1406197a0 {
struct Item_1406197a0
{
    char pad[0x43];
    uint8_t flag43;
    uint16_t pad44 : 2;
    uint16_t bit2 : 1;
    bool IsBit2() const { return bit2; }
};

struct Owner_1406197a0
{
    char pad[0x50];
    Item_1406197a0** items;
    uint32_t pad58;
    uint32_t pad5c;
    uint32_t count;
};
void TESTopicInfo_ResetSaidOnceFlags(Item_1406197a0* item);
void TESTopic_ClearSaidOnceInfos(Owner_1406197a0* self)
{
    for (uint32_t i = 0; i < self->count; ++i)
    {
        Item_1406197a0* item = self->items[i];
        if (item && item->IsBit2() && item->flag43)
            TESTopicInfo_ResetSaidOnceFlags(item);
    }
}
}   // namespace f4m_1406197a0

// @f4 0x1406197f0
// TESTopic::GetFullNameLength   testopic.cpp:2086
namespace f4m_140619800 {
namespace detail
{
    template <class C, bool I> class BSFixedString;
}

unsigned int GetLocalizedFullNameLength(const detail::BSFixedString<char, true>& name);

// Type info with its default name at 8.
struct TypeInfo_1406598e0
{
    void*       unk00;
    const char* name; // 0x08
};

// A 40-byte per-type table entry.
struct Entry_1406598e0
{
    TypeInfo_1406598e0* info; // 0x00
    uint8_t             unk08[0x20];
};

extern Entry_1406598e0 DAT_143716448[];

struct Object_1406598e0
{
    uint32_t Sun_GetSunOcclusionPercent();

    void*    unk00;
    uint8_t  name[8]; // 0x08
    uint8_t  unk10[2];
    uint16_t type;    // 0x12
};

// The localised name's length, or the type's default name length.
uint32_t Object_1406598e0::Sun_GetSunOcclusionPercent()
{
    uint32_t length = GetLocalizedFullNameLength(*(const detail::BSFixedString<char, true>*)name);
    if (length)
    {
        return length;
    }
    return (uint32_t)strlen(DAT_143716448[type].info->name);
}
}   // namespace f4m_140619800

// @f4 0x140619840
// TESTopic::GetFullName   testopic.cpp:2098
namespace f4m_140619850 {
extern "C" const char* BGSLocalizedString_QString(const void* fixedString);

struct LocalizedTextEntry_140619850 {
    uint64_t unk00;
    const char* text;
};

struct LocalizedTextOwner_140619850 {
    uint64_t unk00;
    void* fixedStringA;
    uint8_t unk10;
    uint8_t unk11;
    uint16_t typeIndex;
};

extern LocalizedTextEntry_140619850* DAT_143716448[];

const char* TESTopic_GetFullName(LocalizedTextOwner_140619850* owner)
{
    if (BGSLocalizedString_QString(&owner->fixedStringA) != 0)
    {
        const char* text = BGSLocalizedString_QString(&owner->fixedStringA);
        if (*text != 0)
        {
            return BGSLocalizedString_QString(&owner->fixedStringA);
        }
    }
    uint16_t index = owner->typeIndex;
    LocalizedTextEntry_140619850** table = DAT_143716448;
    return table[index * 5]->text;
}
}   // namespace f4m_140619850

// @f4 0x1406198b0
// TESTopic::ResetInfoIndexes   testopic.cpp:1058
namespace f4m_1406198c0 {
struct SlotOwner;

void TESTopicInfo_SetInfoIndex(void* item, uint16_t index);

struct SlotOwner {
    uint8_t unk00[0x50];
    void** items;
    uint8_t unk58[0x08];
    uint32_t count;
};

void TESTopic_ResetInfoIndexes(SlotOwner* owner)
{
    for (uint16_t i = 0; i < owner->count; ++i) {
        void* item = owner->items[i];
        if (item != 0)
            TESTopicInfo_SetInfoIndex(item, i);
    }
}
}   // namespace f4m_1406198c0

// @f4 0x140619910
// TESTopic::InsertInfo   testopic.cpp:874
namespace f4m_140619920 {
struct DialogueTopic;
struct TopicInfo {
  char formHeader[0x14];
  unsigned formID;
  void *formData;
  DialogueTopic *topic;
  char responseData[0x18];
  unsigned short index;
};
extern void TESTopicInfo_SetInfoIndex(TopicInfo *, unsigned short);
extern void *op_new_array(size_t);
struct InfoSlot {
  TopicInfo *info;
  static void *operator new[](size_t bytes) { return op_new_array(bytes); }
};
struct DialogueTopic {
  char topicData[0x50];
  InfoSlot *infos;
  void *infoState;
  unsigned count, capacity;
};
static TopicInfo *findForm(DialogueTopic *topic, unsigned formID) {
  TopicInfo *previous = 0;
  if (topic->count) {
    for (unsigned i = topic->count; i; --i) {
      TopicInfo *item = topic->infos[i - 1].info;
      if (item && item->formID == formID) {
        previous = item;
        i = 1;
      }
    }
  }
  return previous;
}
extern void TESTopic_InsertTopicInfoAt(DialogueTopic *, unsigned, TopicInfo *);
extern void TESTopic_Compact(DialogueTopic *, bool);

extern void op_delete_array(void *);

static unsigned insertionPoint(DialogueTopic *topic, TopicInfo *previous) {
  unsigned position = ~0u;
  if (previous) {
    if (previous->index == 0xffff) {
      for (unsigned i = 0; i < topic->count; ++i) {
        if (topic->infos[i].info == previous) {
          position = i + 1;
          i = topic->count;
        }
      }
    } else
      position = previous->index + 1;
  } else
    position = 0;
  return position;
}
bool TESTopic_InsertInfo(DialogueTopic *topic, TopicInfo *info, unsigned after) {
  if (!info)
    return false;
  switch (after) {
  case 0: {
    TESTopic_InsertTopicInfoAt(topic, 0, info);
    TESTopic_Compact(topic, false);
    break;
  }
  case ~0u: {
    if (info->index == 0xffff) {

      if (topic->capacity) {
        unsigned index = topic->count;
        while (index &&
               (index - 1 >= topic->count || !topic->infos[index - 1].info))
          --index;
        TESTopicInfo_SetInfoIndex(info, static_cast<unsigned short>(index));
        if (index < topic->count)
          topic->infos[index].info = info;
        else if (index < topic->capacity) {
          topic->infos[topic->count].info = info;
          ++topic->count;
        } else {
          unsigned doubled = topic->capacity * 2;
          topic->capacity = doubled > 2 ? doubled : 2;
          InfoSlot *grown = new InfoSlot[topic->capacity];
          for (unsigned i = 0; i < topic->count; ++i)
            grown[i].info = topic->infos[i].info;
          grown[topic->count].info = info;
          op_delete_array(topic->infos);
          ++topic->count;
          topic->infos = grown;
        }
      } else {
        topic->infos = new InfoSlot[1];
        topic->infos[0].info = info;
        TESTopicInfo_SetInfoIndex(info, 0);
        topic->capacity = 1;
        topic->count = 1;
      }
    }
    break;
  }
  default: {
    if (info->index < topic->count)
      topic->infos[info->index].info = 0;
    TopicInfo *previous = findForm(topic, after);
    if (previous) {
      TESTopic_InsertTopicInfoAt(topic, insertionPoint(topic, previous), info);
    } else {
      TESTopic_InsertTopicInfoAt(topic, 0, info);
    }
    TESTopic_Compact(topic, false);
    break;
  }
  }
  for (unsigned short i = 0; i < topic->count; ++i) {
    if (topic->infos[i].info)
      TESTopicInfo_SetInfoIndex(topic->infos[i].info, i);
  }
  info->topic = topic;
  return true;
}
}   // namespace f4m_140619920

// @f4 0x140619ba0
// TESTopic::RemoveTopicInfo   testopic.cpp:1906
namespace f4m_140619bb0 {
// Clears the slot that holds the given item and, when one was found, refreshes the owner and tells every
// remaining item its slot number.

class SlotItem;

class SlotOwner
{
public:
    void TESTopic_RemoveTopicInfo(SlotItem* item);

    char       unknown_00[0x50];
    SlotItem** items;               // 0x50
    uint32_t   unknown_58;
    uint32_t   unknown_5c;
    uint32_t   count;               // 0x60
};

void TESTopic_Compact(SlotOwner* owner, uint32_t flags);
void TESTopicInfo_SetInfoIndex(SlotItem* item, uint16_t slot);

void SlotOwner::TESTopic_RemoveTopicInfo(SlotItem* item)
{
    uint32_t zero = 0;
    bool found = false;
    uint32_t i = zero;
    uint32_t n = count;
    if (n)
    {
        do
        {
            if (items[i] == item)
            {
                items[i] = 0;
                n = count;
                found = true;
                i = n;
            }
            ++i;
        } while (i < n);
        if (found)
        {
            TESTopic_Compact(this, 0);
            if (count > zero)
            {
                uint16_t j = 0;
                do
                {
                    if (items[j])
                        TESTopicInfo_SetInfoIndex(items[j], j);
                    ++j;
                } while (j < count);
            }
        }
    }
}
}   // namespace f4m_140619bb0

// @f4 0x140619c70
// TESTopic::AddTopicToSortedList   testopic.cpp:1078
namespace f4m_140619c80 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct SortedItem;

bool TESTopic_CompareTopics(SortedItem* current, SortedItem* item, bool flag);

struct SortedItemList {
    SortedItem* item;
    SortedItemList* next;

    bool IsEmpty() const { return !next && !item; }

    void BSSimpleList_AddTail(SortedItem* const& value, SortedItemList* (*create)(SortedItem*, void*), void* context);
};

void TESTopic_AddTopicToSortedList(SortedItem* item, SortedItemList* list, bool flag)
{
    SortedItem* value = item;
    if (!value || !list)
        return;
    if (list->IsEmpty()) {
        list->item = value;
        return;
    }
    SortedItemList* node = list;
    while (!node->IsEmpty()) {
        if (node->item == value)
            return;
        if (TESTopic_CompareTopics(node->item, value, flag)) {
            if (node->item) {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                void* memory = DAT_1438cc980.Allocate(sizeof(SortedItemList), 0, false);
                SortedItemList* moved;
                if (memory) {
                    moved = static_cast<SortedItemList*>(memory);
                    moved->item = node->item;
                    moved->next = 0;
                } else {
                    moved = 0;
                }
                moved->next = node->next;
                node->next = moved;
            }
            node->item = value;
            return;
        }
        if (!node->next) {
            node->BSSimpleList_AddTail(item, 0, 0);
            return;
        }
        node = node->next;
    }
}
}   // namespace f4m_140619c80

// @f4 0x140619da0
// TESTopic::CompareTopics   testopic.cpp:1134
namespace f4m_140619db0 {
// src: PC_PDB_2019 0x140619db0
// TESTopic layout and virtual slots (0-58) from PC_PDB_2019 (BaseFormComponent 0-6, TESForm 7-58).

struct TESFile; struct TESForm; struct BGSSaveFormBuffer; struct BGSLoadFormBuffer; struct TBO_InstanceData;
struct TESObjectREFR; struct BSFixedString; struct FORM; struct FORM_GROUP; struct CHUNK_ID;

struct BaseFormComponent
{
    virtual ~BaseFormComponent() {}
    virtual unsigned int GetFormComponentType() { return 0; }
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void InitComponent(TESForm*) {}
    virtual void CopyComponent(BaseFormComponent*) {}
    virtual void CopyComponent(BaseFormComponent*, TESForm*) {}
};

struct TESForm : BaseFormComponent
{
    virtual void InitializeData() {}
    virtual void ClearData() {}
    virtual bool Load(TESFile*) { return false; }
    virtual bool LoadPartial(TESFile*) { return false; }
    virtual bool LoadEdit(TESFile*) { return false; }
    virtual TESForm* CreateDuplicateForm(bool, void*) { return 0; }
    virtual bool AddChange(int) { return false; }
    virtual void RemoveChange(int) {}
    virtual bool FindInFileFast(TESFile*) { return false; }
    virtual bool CheckSaveGame(BGSSaveFormBuffer*) { return false; }
    virtual void SaveGame(BGSSaveFormBuffer*) {}
    virtual void LoadGame(BGSLoadFormBuffer*) {}
    virtual void InitLoadGame(BGSLoadFormBuffer*) {}
    virtual void FinishLoadGame(BGSLoadFormBuffer*) {}
    virtual void Revert(BGSLoadFormBuffer*) {}
    virtual void InitItemImpl() {}
    virtual TESFile* GetRevertFile() { return 0; }
    virtual TESFile* GetDescriptionOwnerFile() { return 0; }
    virtual int GetSavedFormType() { return 0; }
    virtual void GetFormDetailedString(char*, unsigned int) {}
    virtual bool GetKnown() { return false; }
    virtual bool GetRandomAnim() { return false; }
    virtual bool GetPlayable(const TBO_InstanceData*) { return false; }
    virtual bool IsHeadingMarker() { return false; }
    virtual bool IsHeadtrackMarker() { return false; }
    virtual bool GetDangerous() { return false; }
    virtual bool QHasCurrents() { return false; }
    virtual bool GetObstacle() { return false; }
    virtual bool QIsLODLandObject() { return false; }
    virtual bool GetOnLocalMap() { return false; }
    virtual bool GetMustUpdate() { return false; }
    virtual void SetOnLocalMap(bool) {}
    virtual bool GetIgnoredBySandbox() { return false; }
    virtual void SetDelete(bool) {}
    virtual void SetAltered(bool) {}
    virtual void SaveObjectBound() {}
    virtual void LoadObjectBound(TESFile*) {}
    virtual void SavePreviewTransform(unsigned int) {}
    virtual void LoadPreviewTransform(TESFile*) {}
    virtual bool IsBoundObject() { return false; }
    virtual bool IsObject() { return false; }
    virtual bool IsMagicItem() { return false; }
    virtual bool IsWater() { return false; }
    virtual TESObjectREFR* IsReference() { return 0; }
    virtual const TESObjectREFR* IsReference() const { return 0; }
    virtual unsigned int GetRefCount() { return 0; }
    virtual const char* GetTextForParsedSubTag(const BSFixedString&) { return 0; }
    virtual void Copy(TESForm*) {}
    virtual bool BelongsInGroup(FORM*, bool, bool) { return false; }
    virtual void CreateGroupData(FORM*, FORM_GROUP*) {}
    virtual unsigned int GetFormEditorIDLength() { return 0; }
    virtual const char* GetFormEditorID() { return 0; }

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

struct TESFullName : BaseFormComponent
{
    void* strFullName;
};

struct DIALOGUE_DATA
{
    char cFlags;
    char type;
    unsigned short iSubtype;
};

struct TESTopic : TESForm, TESFullName
{
    DIALOGUE_DATA m_Data;
    unsigned int m_uiPriorityAndJournalIndex;
};

bool TESTopic_CompareTopics(TESTopic* apTopic1, TESTopic* apTopic2, bool abUsePriority)
{
    bool bRetVal = false;
    if (apTopic1 && apTopic2)
    {
        if (abUsePriority)
        {
            unsigned int cPri1 = apTopic1->m_uiPriorityAndJournalIndex >> 24;
            unsigned int cPri2 = apTopic2->m_uiPriorityAndJournalIndex >> 24;
            bRetVal = cPri2 > cPri1 || (cPri2 == cPri1 && _stricmp(apTopic1->GetFormEditorID(), apTopic2->GetFormEditorID()) > 0);
        }
        else
        {
            bRetVal = _stricmp(apTopic1->GetFormEditorID(), apTopic2->GetFormEditorID()) > 0;
        }
    }
    return bRetVal;
}
}   // namespace f4m_140619db0

// @f4 0x14061a1c0
// TESTopic::IsParentForm   testopic.cpp:1881
namespace f4m_14061a1d0 {
class TESTopic;

bool TESTopic_IsParentForm(const TESTopic*)
{
    return true;
}
}   // namespace f4m_14061a1d0

// @f4 0x14061a1d0
// TESTopic::IsFormTypeChild   testopic.cpp:1890
namespace f4m_14061a1e0 {
// TESTopic virtual slot 62 (src: RTTI). Compares the incoming character
// against 'O' and reports whether they are equal.
class TESTopic
{
public:
    virtual bool TESTopic_IsFormTypeChild(char c);
};

bool TESTopic::TESTopic_IsFormTypeChild(char c)
{
    return c == 'O';
}
}   // namespace f4m_14061a1e0

// @f4 0x14061a1e0
// TESTopic::IsFormTypeDialogueChild   testopic.cpp:1899
namespace f4m_14061a1f0 {
bool TESTopic_IsFormTypeDialogueChild(unsigned char value)
{
    return value == 0x4fu;
}
}   // namespace f4m_14061a1f0

// @f4 0x14061a790
// TESTopic::GetMatchingInfo   testopic.cpp:1254
namespace f4m_14061a7a0 {
uint64_t TESTopic_GetMatchingInfo(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t, uint64_t, uint64_t, uint64_t);

uint64_t TESTopic_GetMatchingInfo_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint8_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = TESTopic_GetMatchingInfo(arg1, reinterpret_cast<uintptr_t>(&outputValue1), arg2, arg3, static_cast<uint8_t>(0), static_cast<uint64_t>(0), static_cast<uint64_t>(0), static_cast<uint64_t>(0));
    const uint8_t value3 = outputValue1;
    return (value3 != static_cast<uint8_t>(0)) ? static_cast<uint64_t>(0) : callResult1;
}
}   // namespace f4m_14061a7a0

// @f4 0x14061a7e0
// TESTopic::GetMatchingInfo   testopic.cpp:1269
namespace f4m_14061a7f0 {
void TESTopic_GetMatchingInfo(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64, unsigned __int64, unsigned __int64);

void TESTopic_GetMatchingInfo_3(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	TESTopic_GetMatchingInfo(auiArg0, auiArg1, auiArg2, auiArg3, 0, 0, 0, 0);
}
}   // namespace f4m_14061a7f0

// @f4 0x14061a810
// TESTopic::GetMatchingInfo   testopic.cpp:1476
namespace f4m_14061a820 {
class TESCondition;
class TESObjectREFR;
class TESQuest;
class TESTopic;
class TESTopicInfo;
struct ConditionCheckParams;
extern bool TESCondition_IsTrue(TESCondition const *self, struct ConditionCheckParams & aParamData);
extern class TESTopicInfo * TESTopic_GetMatchingInfoHelper(TESTopic const *self, class TESQuest * apQuest, bool & abDispositionFailure, class TESObjectREFR * apSpeaker, class TESObjectREFR * apTarget, bool abIsConversation, class TESTopic * apPreviousTopic, void * apConversationList, class TESTopicInfo * apAllowedInfoGroup);
struct TESFormMethods {
    void* precedingMethods[0x4c];
    TESCondition* (*GetConditions)(const TESQuest*);
};
class TESForm {
public:
    TESFormMethods* methods;
    void* sourceFiles;
    unsigned iFormFlags;
    bool IsDeleted() const { return (iFormFlags & 0x20) != 0; }
};
class TESQuest : public TESForm {
    char questState[0xdc];
public:
    unsigned short flags;
    char runningState[0x1da];
    void* spPromoteTask;
    bool IsEnabled() const { return (flags & 1) != 0; }
    bool IsStopping() const { return (flags & 0x80) != 0; }
    bool IsRunning() const { return IsEnabled() && !IsStopping() && !spPromoteTask; }
};
struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR*, TESObjectREFR*, const TESForm*);
    void* context[12];
    unsigned uiExtraFormCount;
    bool bOutDispFailure;
};
class DialogueItem;
struct DIALOGUE_DATA { unsigned char flags, category; unsigned short subtype; };
class TESTopic : public TESForm {
    char topicState[0x18];
    DIALOGUE_DATA m_Data;
    unsigned m_uiPriorityAndJournalIndex;
    void* pOwnerBranch;
    TESQuest* pOwnerQuest;
    void* pSubtypeKeyword;
    TESTopicInfo** pTopicInfosA;
    void* pInfoTree;
public:
    TESTopicInfo* GetMatchingInfo(bool&,TESObjectREFR*,TESObjectREFR*,bool,TESTopic*,BSSimpleList<DialogueItem*>*,TESTopicInfo*) const;
};

// src: PC_PDB_2019 0x14061a820
TESTopicInfo* TESTopic::GetMatchingInfo(bool& abDispositionFailure, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget,
    bool abIsConversation, TESTopic* apPreviousTopic, BSSimpleList<DialogueItem*>* apConversationList,
    TESTopicInfo* apAllowedInfoGroup) const {
    abDispositionFailure = false;
    TESTopicInfo* result = 0;
    if (!IsDeleted() && pInfoTree) {
        TESQuest* quest = pOwnerQuest;
        if (quest && quest->IsRunning()) {
            ConditionCheckParams conditionParams(apSpeaker, apTarget, quest);
            if (m_Data.subtype == 17 || TESCondition_IsTrue(quest->methods->GetConditions(quest), conditionParams))
                result = TESTopic_GetMatchingInfoHelper(this, quest, abDispositionFailure, apSpeaker, apTarget,
                                       abIsConversation, apPreviousTopic, apConversationList, apAllowedInfoGroup);
        }
    }
    return result;
}
}   // namespace f4m_14061a820

// @f4 0x14061aa50
// TESTopic::GetTopicChallangeSuccess   testopic.cpp:1529
namespace f4m_14061aa60 {
// addr: 0x14061aa60
// src: PC_PDB_2019 0x14061aa60
// src: public symbols, TESTopic::GetTopicChallangeSuccess
extern "C" unsigned int TESTopicInfo_GetSuccessLevel(void* info);
struct Topic_14061aa60 {
    char pad[0x50];
    void** pTopicInfosA;
    void* pInfoTree;
    unsigned int uiNumTopicInfos;
};
unsigned int TESTopic_GetTopicChallangeSuccess(Topic_14061aa60* self) {
    int r = -1;
    for (unsigned int i = 0; i < self->uiNumTopicInfos; i++) {
        if (r == 0) break;
        void* info = self->pTopicInfosA[i];
        if (info && (r == -1 || (int)TESTopicInfo_GetSuccessLevel(info) != -1))
            r = TESTopicInfo_GetSuccessLevel(info);
    }
    return r;
}
}   // namespace f4m_14061aa60

// @f4 0x14061aae0
// TESTopic::ResetChallengeInfos   testopic.cpp:1547
namespace f4m_14061aaf0 {
// Stand-in owner: the array of element pointers lives at 0x50, its count at 0x60.
// src: REASONED - the loop shape matches the engine's pointer-array teardown pattern.
class FUN_14061aaf0_Owner {
public:
    void TESTopic_ResetChallengeInfos();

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
    void** entries;
    uint64_t unk58;
    uint32_t count;
};

void TESTopicInfo_SetSuccessLevel(void* element, int arg);
void TESTopicInfo_SetHasPlayerHeardAlready(void* element, int arg);

void FUN_14061aaf0_Owner::TESTopic_ResetChallengeInfos() {
    for (uint32_t i = 0; i < count; ++i) {
        void* element = entries[i];
        if (element) {
            TESTopicInfo_SetSuccessLevel(element, -1);
            TESTopicInfo_SetHasPlayerHeardAlready(element, 0);
        }
    }
}
}   // namespace f4m_14061aaf0

// @f4 0x14061ab50
// TESTopic::ResetTopics   testopic.cpp:1869
namespace f4m_14061ab60 {
struct FUN_14061ab60_Sub {
    virtual void FUN_14061ab60_vf0();
    virtual void FUN_14061ab60_vf1();
    virtual void FUN_14061ab60_vf2();
    virtual void FUN_14061ab60_vf3();
    virtual void FUN_14061ab60_vf4();
    virtual void FUN_14061ab60_vf5();
    virtual void FUN_14061ab60_vf6();
    virtual void FUN_14061ab60_vf7();
    virtual void FUN_14061ab60_vf8();
    virtual void FUN_14061ab60_vf9();
    virtual void FUN_14061ab60_vf10();
    virtual void FUN_14061ab60_vf11();
    virtual void FUN_14061ab60_vf12();
    virtual void FUN_14061ab60_vf13();
    virtual void FUN_14061ab60_vf14();
    virtual void FUN_14061ab60_vf15();
    virtual void FUN_14061ab60_vf16();
    virtual void FUN_14061ab60_vf17();
    virtual void FUN_14061ab60_vf18();
    virtual void FUN_14061ab60_vf19();
    virtual void FUN_14061ab60_vf20();
    virtual void FUN_14061ab60_vf21();
    virtual void FUN_14061ab60_vf22();
    virtual void FUN_14061ab60_vf23();
    virtual void FUN_14061ab60_vf24();
    virtual void FUN_14061ab60_vf25();
    virtual void FUN_14061ab60_vf26();
    virtual void FUN_14061ab60_vf27();
    virtual void FUN_14061ab60_vf28();
    virtual void FUN_14061ab60_vf29();
    virtual void FUN_14061ab60_vf30();
    virtual void FUN_14061ab60_vf31();
    virtual void FUN_14061ab60_vf32();
    virtual void FUN_14061ab60_vf33();
    virtual void FUN_14061ab60_vf34();
    virtual void FUN_14061ab60_vf35();
    virtual void FUN_14061ab60_vf36();
    virtual void FUN_14061ab60_vf37();
    virtual void FUN_14061ab60_vf38();
    virtual void FUN_14061ab60_vf39();
    virtual void FUN_14061ab60_vf40();
    virtual void FUN_14061ab60_vf41(uint32_t arg);
};

struct FUN_14061ab60_Obj {
    uint8_t unk00[0x34];
    uint32_t flags;
    uint8_t unk38[0x18];
    FUN_14061ab60_Sub** items;
    uint8_t unk58[0x08];
    uint32_t count;
};

extern "C" void TESTopic_ResetTopics(FUN_14061ab60_Obj* self)
{
    self->flags &= 0xFF000000U;
    for (uint32_t i = 0; i < self->count; ++i) {
        FUN_14061ab60_Sub* item = self->items[i];
        item->FUN_14061ab60_vf41(0);
    }
}
}   // namespace f4m_14061ab60

// @f4 0x14061aba0
// TESTopic::GetFormEditorID   testopic.cpp:449
namespace f4m_14061abb0 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" void* DAT_142c4bb83;

extern "C" void* TESTopic_GetFormEditorID(void* self)
{
    void* sub = reinterpret_cast<uint8_t*>(self) + 0x70;
    void* result = BSFixedString_QString(sub);
    if (result != nullptr) {
        return BSFixedString_QString(sub);
    }
    return &DAT_142c4bb83;
}
}   // namespace f4m_14061abb0

// @f4 0x14061ac60
// TESTopic::GetHasSameOwnerQuest   testopic.cpp:2025
namespace f4m_14061ac70 {
// src: PC_PDB_2019 0x14061ac70

class TESFile {
public:
    char m_pad00[0x14];
    unsigned int m_compileIndex;
};

class TESForm {
public:
    TESFile* GetFile(int aFileType);
    static void AddCompileIndex(unsigned int& aIndex, TESFile* apFile);

    char m_pad00[0x10];
    unsigned int m_flags;
    char m_pad14[0x2C];
    union {
        TESFile* m_pCompileFile;
        unsigned int m_uiCompileIndex;
    };
};

bool TESTopic_GetHasSameOwnerQuest(TESForm* pSelf, TESForm* apTopic)
{
    unsigned int imyQuestID = 0;
    if (((unsigned char)(pSelf->m_flags >> 3)) & 1)
    {
        TESFile* pFile = pSelf->m_pCompileFile;
        unsigned int uiIndex = pFile ? pFile->m_compileIndex : 0;
        imyQuestID = uiIndex;
    }
    else
    {
        imyQuestID = pSelf->m_uiCompileIndex;
        TESForm::AddCompileIndex(imyQuestID, pSelf->GetFile(-1));
    }

    unsigned int iyourQuestID = 0;
    if (((unsigned char)(apTopic->m_flags >> 3)) & 1)
    {
        TESFile* pFile = apTopic->m_pCompileFile;
        iyourQuestID = pFile ? pFile->m_compileIndex : 0;
    }
    else
    {
        iyourQuestID = apTopic->m_uiCompileIndex;
        TESForm::AddCompileIndex(iyourQuestID, apTopic->GetFile(-1));
    }

    return imyQuestID == iyourQuestID;
}
}   // namespace f4m_14061ac70

// @f4 0x14061afa0
// TESTopic::KillSDM   testopic.cpp:2075
namespace f4m_14061afb0 {
extern uint8_t DAT_1438cc980[];   // the block allocator
extern int32_t DAT_1438cce00;     // its init state, 2 once ready

void MemoryManager_UpdateInitState(void* allocator, int32_t* state);
void MemoryManager_Deallocate(void* allocator, void* block, int flags);
void BSFixedString_dtor(void* str); // releases a fixed string

// src: reasoned (a table entry: an allocated name and its data)
struct Entry_14061afb0
{
    void*    name; // 0x00
    uint64_t unk08[4];
};

extern Entry_14061afb0 DAT_143716450[125];

// Frees every entry's name block in the table.
void TESTopic_KillSDM()
{
    Entry_14061afb0* entry = DAT_143716450;
    size_t count = 125;
    do
    {
        void* name = entry->name;
        if (name)
        {
            BSFixedString_dtor(name);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, name, 0);
        }
        ++entry;
    } while (--count);
}
}   // namespace f4m_14061afb0

// @f4 0x14061b020
// TESTopic::GetMatchingInfo   testopic.cpp:1518
namespace f4m_14061b030 {
void* TESTopic_GetMatchingInfo(void* a, void* b, void* c, void* d, uint8_t e, void* f, void* g, void* h);

void* TESTopic_GetMatchingInfo_4(void* a, void* b, void* c, void* d, uint8_t e, void* f, void* g) {
    if (a)
        return TESTopic_GetMatchingInfo(a, b, c, d, e, f, g, 0);
    return 0;
}
}   // namespace f4m_14061b030

// @f4 0x14061bf40
// TESTopic::Compact   testopic.cpp:680
namespace f4m_14061bf50 {
extern char DAT_1438cc980[]; // cbuffer
extern unsigned DAT_1438cce00; // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t, unsigned, bool);
    void Deallocate(void*, bool);
protected:
    static void UpdateInitState(char*, unsigned*);
};

inline void* operator new[](size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}

inline void operator delete[](void* ptr)
{
    MemoryManager::GetSingleton().Deallocate(ptr, false);
}

class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; }; // name inferred
class TESForm : public BaseFormComponent
{
    TESFileContainer SourceFiles;
    unsigned iFormFlags;
    unsigned iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BSStringPool { public: class Entry; };
class BSFixedStringCS { BSStringPool::Entry* pData; };
class BGSLocalizedString { BSFixedStringCS StringData; };
class TESFullName : public BaseFormComponent { BGSLocalizedString uiUnknown08; }; // meaning unknown

class BGSDialogueBranch;
class TESQuest;
class BGSKeyword;
class TESTopicInfo;
struct DIALOGUE_DATA
{
    unsigned char ucUnknown00; // meaning unknown
    unsigned char ucUnknown01; // meaning unknown
    unsigned short usSubtype; // name inferred
};

class TESTopic : public TESForm, public TESFullName
{
    class InfoTree;
    DIALOGUE_DATA m_Data;
    unsigned m_uiPriorityAndJournalIndex;
    BGSDialogueBranch* pOwnerBranch;
    TESQuest* pOwnerQuest;
    BGSKeyword* pSubtypeKeyword;
    TESTopicInfo** pTopicInfosA;
    InfoTree* pInfoTree;
    unsigned uiNumTopicInfos;
    unsigned uiTopicInfoAllocSize;

    void Compact(bool abForceReallocate);
};

// src: PC_PDB_2019 0x14061bf50
void TESTopic::Compact(bool abForceReallocate)
{
    const unsigned invalidIndex = ~0u;
    unsigned firstFree = invalidIndex;
    unsigned count = 0;
    for (unsigned i = 0; i < uiNumTopicInfos && firstFree == invalidIndex; ++i)
    {
        if (!pTopicInfosA[i])
            firstFree = i;
        else
            ++count;
    }
    if (firstFree != invalidIndex)
    {
        for (unsigned i = firstFree + 1; i < uiNumTopicInfos; ++i)
        {
            TESTopicInfo* info = pTopicInfosA[i];
            if (info)
            {
                pTopicInfosA[firstFree++] = info;
                ++count;
            }
        }
        uiNumTopicInfos = count;
        abForceReallocate |= count <= uiTopicInfoAllocSize / 2;
    }
    if (abForceReallocate && count < uiTopicInfoAllocSize)
    {
        uiTopicInfoAllocSize = count;
        TESTopicInfo** infos = 0;
        if (count)
        {
            infos = new TESTopicInfo*[count];
            for (unsigned i = 0; i < count; ++i)
                infos[i] = pTopicInfosA[i];
        }
        delete[] pTopicInfosA;
        pTopicInfosA = infos;
    }
}
}   // namespace f4m_14061bf50

// @f4 0x14061c0c0
// TESTopic::InsertTopicInfoAt   testopic.cpp:1924
namespace f4m_14061c0d0 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// One slot of the owner's list (a pointer), allocated on the engine heap.
struct C0D0Slot {
    void* item;   // 00

    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    static void operator delete[](void* block)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.MemoryManager_Deallocate(block, false);
    }
};

// The owner of the list: its slots at +0x50, size at +0x60 and capacity at +0x64.
struct C0D0Owner {
    char unk00[0x50];          // 00
    C0D0Slot* slots;           // 50
    char unk58[0x08];          // 58
    uint32_t size;             // 60
    uint32_t capacity;         // 64
};

void TESTopic_Compact(C0D0Owner* owner, void* unk);   // prepares the list

// src: reasoned name (inserts into the owner's list; the real name is not known yet).
// Inserts the item at the index (at most the end), moving the later items up; a full list is regrown to twice its
// capacity (at least 2) first.
void TESTopic_InsertTopicInfoAt(C0D0Owner* owner, uint32_t index, void* item)
{
    TESTopic_Compact(owner, NULL);
    const uint32_t size = owner->size;
    if (index > size) {
        index = size;
    }
    if (size < owner->capacity) {
        for (uint32_t i = size; i > index; --i) {
            owner->slots[i] = owner->slots[i - 1];
        }
        owner->slots[index].item = item;
        ++owner->size;
        return;
    }
    const uint32_t doubled = owner->capacity * 2;
    owner->capacity = doubled > 2 ? doubled : 2;
    C0D0Slot* slots = new C0D0Slot[owner->capacity];
    for (uint32_t i = 0; i < index; ++i) {
        slots[i] = owner->slots[i];
    }
    slots[index].item = item;
    for (uint32_t i = index; i < owner->size; ++i) {
        slots[i + 1] = owner->slots[i];
    }
    delete[] owner->slots;
    ++owner->size;
    owner->slots = slots;
}
}   // namespace f4m_14061c0d0

// @f4 0x14061c230
// TESTopic::InsertTopicInfosAt   testopic.cpp:1964
namespace f4m_14061c240 {
class MemoryManager {
public:
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
  void Deallocate(void *apMem, bool abAlignmentRequired);

protected:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
  friend MemoryManager &GetMemoryManager();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return *(MemoryManager *)DAT_1438cc980;
}
inline void *operator new[](unsigned __int64 aSize) {
  return GetMemoryManager().Allocate(aSize, 0, false);
}
inline void operator delete[](void *apMem) { GetMemoryManager().Deallocate(apMem, false); }

class ScrapHeap;
class TESTopicInfo;
template <class T> class BSScrapArray {
public:
  ScrapHeap *pHeap;
  T *pData;
  unsigned __int64 uiCapacity;
  unsigned int uiSize;
  T &operator[](unsigned int i) { return pData[i]; }
  unsigned int GetSize() const { return uiSize; }
};

class TESTopic {
  char form[0x50];

public:
  TESTopicInfo **pTopicInfosA;
  void *pInfoTree;
  unsigned int uiNumTopicInfos;
  unsigned int uiTopicInfoAllocSize;

private:
  void InsertTopicInfosAt(unsigned int auiIndex, BSScrapArray<TESTopicInfo *> &arInsertA);
};

// src: PC_PDB_2019 0x14061c240
void TESTopic::InsertTopicInfosAt(unsigned int auiIndex, BSScrapArray<TESTopicInfo *> &arInsertA) {
  if (arInsertA.GetSize()) {
    if (uiNumTopicInfos + arInsertA.GetSize() > uiTopicInfoAllocSize) {
      unsigned int uiNewCount = uiNumTopicInfos + arInsertA.GetSize();
      unsigned int uiDouble = uiTopicInfoAllocSize * 2;
      uiTopicInfoAllocSize = uiDouble > uiNewCount ? uiDouble : uiNewCount;
      TESTopicInfo **pNewA = new TESTopicInfo *[uiTopicInfoAllocSize];
      unsigned int i;
      for (i = 0; i < auiIndex; ++i)
        pNewA[i] = pTopicInfosA[i];
      for (i = 0; i < arInsertA.GetSize(); ++i)
        pNewA[auiIndex + i] = arInsertA[i];
      for (i = auiIndex; i < uiNumTopicInfos; ++i)
        pNewA[arInsertA.GetSize() + i] = pTopicInfosA[i];
      delete[] pTopicInfosA;
      pTopicInfosA = pNewA;
    } else {
      unsigned int uiDest = uiNumTopicInfos + arInsertA.GetSize() - 1;
      for (unsigned int i = uiNumTopicInfos; i > auiIndex; --i)
        pTopicInfosA[uiDest--] = pTopicInfosA[i - 1];
      for (unsigned int i = 0; i < arInsertA.GetSize(); ++i)
        pTopicInfosA[auiIndex + i] = arInsertA[i];
    }
    uiNumTopicInfos += arInsertA.GetSize();
  }
}
}   // namespace f4m_14061c240

// @f4 0x14061c3e0
// TESTopic::InitInfoTree   testopic.cpp:1566
namespace f4m_14061c3f0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t TESTopic_InfoTree_ctor(uint64_t, uint64_t, uint64_t);

void TESTopic_InitInfoTree(int64_t argument1)

{
  uint32_t value1;
  int64_t value2;
  uint64_t value3;
  
  value2 = *(int64_t *)(argument1 + 0x58);
  if (value2 != 0) {
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value2),(uint64_t)(0));
  }
  value1 = *(uint32_t *)(argument1 + 0x60);
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  value2 = MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)((uint64_t)value1 * 4 + 4),(uint64_t)(0),(uint64_t)(0));
  if (value2 != 0) {
    value3 = TESTopic_InfoTree_ctor((uint64_t)(value2),(uint64_t)(*(uint64_t *)(argument1 + 0x50)),(uint64_t)(*(uint32_t *)(argument1 + 0x60)));
    *(uint64_t *)(argument1 + 0x58) = value3;
    return;
  }
  *(uint64_t *)(argument1 + 0x58) = 0;
  return;
}
}   // namespace f4m_14061c3f0

// @f4 0x14061c4a0
// <lambda_8de6e4b69d4d54a8c76db340860fb783>::operator()   bgsbasealias.h:166
namespace f4m_14061c4b0 {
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
int lambda_8de6e4b6_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14061c4b0

// @f4 0x14061c4d0
// <lambda_8de6e4b69d4d54a8c76db340860fb783>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_14061c4e0 {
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
int lambda_8de6e4b6(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14061c4e0

// @f4 0x14061c500
// `anonymous namespace'::QuickSortTopicCompare   testopic.cpp:1157
namespace f4m_14061c510 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

struct Vtbl_14061c510 {
    uint8_t unk00[0x1d0];
    const char* (__fastcall* getName)(void* self);
};

struct Obj_14061c510 {
    Vtbl_14061c510* vtable;
};

extern "C" int QuickSortTopicCompare_f(Obj_14061c510* self, Obj_14061c510* other)
{
    const char* a = other->vtable->getName(other);
    const char* b = self->vtable->getName(self);
    return _stricmp(b, a);
}
}   // namespace f4m_14061c510

// @f4 0x14061c550
// `anonymous namespace'::QuickSortTopicCompareByPriority   testopic.cpp:1165
namespace f4m_14061c560 {
// Sort comparison of two forms: by the type byte at +0x37 first, then case-insensitively by the text from virtual
// slot 58 (the form's name/editor id). Real name unknown.

extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* lhs, const char* rhs);

class SortedForm14061c560
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetSortName() const;   // slot 58

    uint32_t GetKind() const { return kind; }

    char unk08[0x37 - 0x08];
    uint8_t kind;   // 37
};

int CompareForms14061c560(const SortedForm14061c560* lhs, const SortedForm14061c560* rhs)
{
    uint32_t lhsKind = lhs->GetKind();
    uint32_t rhsKind = rhs->GetKind();
    if (lhsKind == rhsKind)
        return _stricmp(lhs->GetSortName(), rhs->GetSortName());
    return rhsKind > lhsKind ? 1 : -1;
}
}   // namespace f4m_14061c560

// @f4 0x14061c5d0
// <lambda_054a0478ffd8f57b14347c8c31f6b38a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14061c5e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_054a0478_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14061c5e0

// @f4 0x14061c650
// <lambda_49d89b0d945c50e3ffd4bfb80b4bca65>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14061c660 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_49d89b0d_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14061c660

// @f4 0x14061c6e0
// <lambda_81c0c0d4cf8b051aea7f315092e5517a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14061c6f0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_81c0c0d4_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14061c6f0

// @f4 0x14061c730
// <lambda_81c0c0d4cf8b051aea7f315092e5517a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14061c740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_81c0c0d4(ManagedObject* const& object)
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
}   // namespace f4m_14061c740

// @f4 0x14061c7f0
// <lambda_bbfb1cf447c1bb7f6e54519246136916>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14061c800 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_bbfb1cf4_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14061c800

// @f4 0x14061c810
// <lambda_bbfb1cf447c1bb7f6e54519246136916>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14061c820 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_bbfb1cf4(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14061c820

// @f4 0x14061c940
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopic *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTo   bstscattertable.h:606
namespace f4m_14061c950 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_14061c950(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14061c950

// @f4 0x14061cd00
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopic *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTo   bstscattertable.h:438
namespace f4m_14061cd10 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14061cd10

// @f4 0x14061ce70
// BSTScatterTableBase<BSTScatterTableTraits<TESTopic *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopic *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopi   bstscattertable.h:1058
namespace f4m_14061ce80 {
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
}   // namespace f4m_14061ce80

// @f4 0x14061d1c0
// TESTopic::InfoTree::InfoTree   testopic.cpp:153
namespace f4m_14061d1d0 {
struct Target_14061d1d0 {
    char pad[0x40];
    uint16_t index;
};

struct Item_14061d1d0;
Target_14061d1d0* TESTopicInfo_GetParentInfoGroup(Item_14061d1d0* item);

struct Link_14061d1d0 {
    uint16_t next;
    uint16_t head;
};

struct Table_14061d1d0 {
    Link_14061d1d0 root;

    Table_14061d1d0* TESTopic_InfoTree_ctor(Item_14061d1d0** items, uint32_t count);
};

Table_14061d1d0* Table_14061d1d0::TESTopic_InfoTree_ctor(Item_14061d1d0** items, uint32_t count)
{
    root.next = 0xffff;
    root.head = 0xffff;
    Link_14061d1d0* links = (Link_14061d1d0*)(&root + 1);
    for (uint32_t i = 0; i < count; ++i) {
        links[i].next = 0xffff;
        links[i].head = 0xffff;
    }
    for (uint32_t i = 0; i < count; ++i) {
        if (!items[i])
            continue;
        Target_14061d1d0* t = TESTopicInfo_GetParentInfoGroup(items[i]);
        Link_14061d1d0* l = t ? &links[t->index] : &root;
        if (l->head == 0xffff) {
            l->head = (uint16_t)i;
        } else {
            uint16_t cur = l->head;
            uint16_t nxt = links[cur].next;
            while (nxt != 0xffff) {
                cur = nxt;
                nxt = links[nxt].next;
            }
            links[cur].next = (uint16_t)i;
            links[(uint16_t)i].next = 0xffff;
        }
    }
    return this;
}
}   // namespace f4m_14061d1d0

// @f4 0x14061d330
// BSSimpleList<TESTopic *>::~BSSimpleList<TESTopic *>   bssimplelist.inl:40
namespace f4m_14061d340 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_14061d340

// @f4 0x14061d7b0
// TESTopic::InfoTree::operator new   testopic.cpp:195
namespace f4m_14061d7c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* TESTopic_InfoTree_op_new(size_t baseSize, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, baseSize + static_cast<size_t>(count) * 4, 0, false);
}
}   // namespace f4m_14061d7c0

// @f4 0x14061d800
// TESTopic::InfoTree::operator delete   testopic.cpp:198
namespace f4m_14061d810 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void TESTopic_InfoTree_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14061d810

// @f4 0x14061d8f0
// BSSimpleList<TESTopic *>::`scalar deleting destructor'
namespace f4m_14061d900 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSSimpleList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSSimpleList_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSSimpleList_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14061d900

// @f4 0x14061da10
// TESTopic::InfoTree::`scalar deleting destructor'
namespace f4m_14061da20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESTopic_InfoTree_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_14061da20

// @f4 0x14061da60
// TESTopic::`scalar deleting destructor'
namespace f4m_14061da70 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESTopic_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESTopic_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESTopic_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14061da70

// @f4 0x14061db50
// BSSimpleList<TESTopic *>::AddHead   bssimplelist.inl:93
namespace f4m_14061db60 {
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
}   // namespace f4m_14061db60

// @f4 0x14061dbf0
// BSSimpleList<TESTopic *>::AddTail   bssimplelist.inl:237
namespace f4m_14061dc00 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode14061dc00 {
    explicit ListNode14061dc00(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode14061dc00* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode14061dc00* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode14061dc00::BSSimpleList_AddTail(void* const& value, ListNode14061dc00* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode14061dc00* node = this;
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
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode14061dc00), 0, false);
        node->next = memory ? new (memory) ListNode14061dc00(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_14061dc00

// @f4 0x14061df10
// BSTObjectArena<TESTopicInfo *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14061df20 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_14061df20

// @f4 0x14061e1f0
// BSSimpleList<DialogueItem *>::GetItem   bssimplelist.inl:80
namespace f4m_14061e200 {
// Returns the object itself.
void* BSSimpleList_GetItem(void* self) { return self; }
}   // namespace f4m_14061e200

// @f4 0x14061e200
// BSSimpleList<TESTopic *>::GetItem   bssimplelist.inl:80
namespace f4m_14061e210 {
// Returns the object itself.
void* BSSimpleList_GetItem_2(void* self) { return self; }
}   // namespace f4m_14061e210

// @f4 0x14061e510
// TESTopicInfo::QDoAllBeforeRepeating   testopicinfo.h:381
namespace f4m_14061e520 {
// Reasoned: true while bit 11 of the 16-bit flags at 0x44 is clear.
struct FUN_14061e520_Object
{
    bool TESTopicInfo_QDoAllBeforeRepeating() const;
    bool IsBit11() const { return bit11 ? true : false; }

    uint8_t  unk00[0x44];
    uint16_t unkLow : 11; // 0x44
    uint16_t bit11 : 1;
    uint16_t unkHigh : 4;
};

bool FUN_14061e520_Object::TESTopicInfo_QDoAllBeforeRepeating() const
{
    return IsBit11() ? false : true;
}
}   // namespace f4m_14061e520

// @f4 0x14061e530
// TESTopic::InfoTree::QFirstChild   testopic.cpp:204
namespace f4m_14061e540 {
struct Entry_14061e540
{
    unsigned short first;
    unsigned short second;
};

// src: reasoned - reads the second 16-bit field after the leading entry.
unsigned short GetEntrySecondValue(const Entry_14061e540* entries, unsigned short index)
{
    return entries[static_cast<unsigned __int64>(index) + 1].second;
}
}   // namespace f4m_14061e540

// @f4 0x14061e540
// TESTopic::InfoTree::QFirstRoot   testopic.cpp:211
namespace f4m_14061e550 {
struct UnkObject {
    uint16_t unk00;
    uint16_t unk02;
};

unsigned int TESTopic_InfoTree_QFirstRoot(UnkObject* self) {
    return self->unk02;
}
}   // namespace f4m_14061e550

// @f4 0x14061e550
// BGSDialogueBranch::QFlagIsSet   bgsdialoguebranch.h:109
namespace f4m_14061e560 {
// An object with a 32-bit set of flags at +0x20.
struct FlagHolder_14061e560
{
	void* unk00;           // 00
	void* unk08;           // 08
	void* unk10;           // 10
	void* unk18;           // 18
	unsigned int m_flags;  // 20

	bool BGSDialogueBranch_QFlagIsSet(unsigned int a_bit) const;
};

// True when flag number a_bit is set.
bool FlagHolder_14061e560::BGSDialogueBranch_QFlagIsSet(unsigned int a_bit) const
{
	return (m_flags & (1u << a_bit)) ? true : false;
}
}   // namespace f4m_14061e560

// @f4 0x14061e560
// TESTopicInfo::QHasSaidOnceBeforeRepeat   testopicinfo.h:435
namespace f4m_14061e570 {
// Reasoned: bit 15 of the 16-bit flags at 0x44.
struct FUN_14061e570_Object
{
    bool IsTop() const { return top ? true : false; }
    bool TESTopicInfo_QHasSaidOnceBeforeRepeat() const;

    uint8_t  unk00[0x44];
    uint16_t unkLow : 15; // 0x44
    uint16_t top : 1;
};

bool FUN_14061e570_Object::TESTopicInfo_QHasSaidOnceBeforeRepeat() const
{
    return IsTop();
}
}   // namespace f4m_14061e570

// @f4 0x14061e570
// TESTopicInfo::QHasTimeUntilReset   testopicinfo.h:407
namespace f4m_14061e580 {
// src: reasoned name
struct Object {
    char unknown000[0x28];
    void* data;
    char unknown030[0x16];
    uint16_t count;

    bool TESTopicInfo_QHasTimeUntilReset() const;
};

// True when the object has a count or data.
bool Object::TESTopicInfo_QHasTimeUntilReset() const
{
    return count != 0 || data != 0;
}
}   // namespace f4m_14061e580

// @f4 0x14061e5b0
// TESTopic::InfoTree::Node::QLeft   testopic.cpp:123
namespace f4m_14061e5c0 {
struct Object_14061e5c0
{
    uint16_t value; // 0x00
};

// Returns the 16-bit field at offset 0x0.
uint32_t InfoTree_Node_QLeft(const Object_14061e5c0* object)
{
    return object->value;
}
}   // namespace f4m_14061e5c0

// @f4 0x14061e5c0
// TESTopic::InfoTree::QNodeA   testopic.cpp:142
namespace f4m_14061e5d0 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* TESTopic_InfoTree_QNodeA(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_14061e5d0

// @f4 0x14061e5d0
// TESTopic::InfoTree::QNodeA   testopic.cpp:139
namespace f4m_14061e5e0 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* TESTopic_InfoTree_QNodeA_2(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_14061e5e0

// @f4 0x14061e5e0
// TESTopic::InfoTree::Node::QRight   testopic.cpp:125
namespace f4m_14061e5f0 {
struct UnkObject {
    uint16_t unk00;
    uint16_t unk02;
};

unsigned int InfoTree_Node_QRight(UnkObject* self) {
    return self->unk02;
}
}   // namespace f4m_14061e5f0

// @f4 0x14061e5f0
// TESTopic::InfoTree::QSibling   testopic.cpp:207
namespace f4m_14061e600 {
struct Entry_14061e600
{
    unsigned short first;
    unsigned short second;
};

// src: reasoned - reads the first 16-bit field after the leading entry.
unsigned short GetEntryFirstValue(const Entry_14061e600* entries, unsigned short index)
{
    return entries[static_cast<unsigned __int64>(index) + 1].first;
}
}   // namespace f4m_14061e600

// @f4 0x14061e650
// RandomUnsignedInt   bsrandom.h:66
namespace f4m_14061e660 {
void BSRandom_UnsignedInt();

void RandomUnsignedInt_f(void)
{
    BSRandom_UnsignedInt();
    return;
}
}   // namespace f4m_14061e660

// @f4 0x14061e770
// BSSimpleList<TESTopic *>::Remove   bssimplelist.inl:125
namespace f4m_14061e780 {
struct ListNode {
    void* item;
    ListNode* next;
};

void BSSimpleList_dtor(ListNode* node);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

typedef void (*NodeCallback)(ListNode* node, void* context);

// Removes the first node holding the given item from a singly linked list whose head node is embedded.
void BSSimpleList_Remove(ListNode* list, void** itemPointer, NodeCallback callback, void* context)
{
    void* item = *itemPointer;
    if (item == 0)
        return;
    ListNode* second = list->next;
    if (second == 0 && list->item == 0)
        return;
    ListNode* previous = list;
    ListNode* node = list;
    do {
        if (node->item == item)
            break;
        previous = node;
        node = node->next;
    } while (node);
    if (node == 0)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (callback) {
                callback(second, context);
                return;
            }
            BSSimpleList_dtor(second);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, second, false);
        } else {
            list->item = 0;
        }    } else {
        previous->next = node->next;
        node->next = 0;
        if (callback) {
            callback(node, context);
            return;
        }
        BSSimpleList_dtor(node);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    }
}
}   // namespace f4m_14061e780

// @f4 0x14061e8a0
// BSTHashMapBase<BSTHashMapTraits<TESTopic *,unsigned int,BSTDefaultScatterTable<TESTopic *,unsigned int> > >::Remove   bsthashmap.h:238
namespace f4m_14061e8b0 {
struct UnkTable_14061e8b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14061e8b0
{
    uint64_t unk00;
    UnkTable_14061e8b0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_14061e8b0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_14061e8b0* owner, uint64_t* key)
{
    UnkTable_14061e8b0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14061e8b0

// @f4 0x14061e8f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopic *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopic *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTo   bstscattertable.h:691
namespace f4m_14061e900 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_14061e900

// @f4 0x14061e910
// BSSimpleList<TESTopic *>::RemoveAll   bssimplelist.inl:19
namespace f4m_14061e920 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_scalar_deleting_destructor(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_RemoveAll(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            BSSimpleList_scalar_deleting_destructor(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_14061e920

// @f4 0x14061e9a0
// BSSimpleList<TESTopic *>::RemoveHead   bssimplelist.inl:190
namespace f4m_14061e9b0 {
extern "C" void BSSimpleList_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Node_14028c3f0 {
    Node_14028c3f0* next;
    Node_14028c3f0* prev;
};

struct List_14028c3f0 {
    Node_14028c3f0* head;
    Node_14028c3f0* tail;
};

extern "C" void BSSimpleList_RemoveHead(List_14028c3f0* self, void (*callback)(void*, void*), void* arg)
{
    Node_14028c3f0* node = self->tail;
    if (node != nullptr) {
        self->tail = node->prev;
        self->head = node->next;
        node->prev = nullptr;
        if (callback != nullptr) {
            callback(node, arg);
            return;
        }
        BSSimpleList_dtor(node);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        return;
    }
    self->head = nullptr;
}
}   // namespace f4m_14061e9b0

// @f4 0x14061eaa0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopic *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopic *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopi   bstscattertable.h:1159
namespace f4m_14061eab0 {
struct HashMap_14061eab0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_14061eab0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_14061eab0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14061eab0

// @f4 0x1429d83e0
// `dynamic initializer for 'TESTopic::AllTopicInSceneMap''   testopic.cpp:238
namespace f4m_1429d83f0 {
extern uint8_t destroy_AllTopicInSceneMap;
void* atexit_f(void*);

void* init_AllTopicInSceneMap(void) {
    return atexit_f(&destroy_AllTopicInSceneMap);
}
}   // namespace f4m_1429d83f0

// @f4 0x1429d83f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d8400 {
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
}   // namespace f4m_1429d8400

// @f4 0x1429d8420
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d8430 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d8430

// @f4 0x1429d8430
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d8440 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d8440

// @f4 0x1429d8440
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429d8450 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d8450

// @f4 0x1429d8450
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d8460 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d8460

// @f4 0x1429d8460
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429d8470 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429d8470

// @f4 0x1429d8470
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d8480 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429d8480

// @f4 0x1429d84c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d84d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d84d0

// @f4 0x1429d84d0
// `dynamic initializer for 'OldFileFormIDMap''   testopic.cpp:481
namespace f4m_1429d84e0 {
extern uint8_t destroy_OldFileFormIDMap;
void* atexit_f(void*);

void* init_OldFileFormIDMap(void) {
    return atexit_f(&destroy_OldFileFormIDMap);
}
}   // namespace f4m_1429d84e0

// @f4 0x1429d8540
// `anonymous namespace'::`dynamic initializer for 'cResult''   testopic.cpp:68
namespace f4m_1429d8550 {
void destroy_cResult();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_cResult()
{
    atexit_f(destroy_cResult);
}
}   // namespace f4m_1429d8550

// @f4 0x1429d8550
// `anonymous namespace'::`dynamic initializer for 'cSoundFile''   testopic.cpp:69
namespace f4m_1429d8560 {
void destroy_cSoundFile();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_cSoundFile()
{
    atexit_f(destroy_cSoundFile);
}
}   // namespace f4m_1429d8560

// @f4 0x1429d8560
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d8570 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d8570

// @f4 0x1429d8580
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d8590 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d8590

// @f4 0x1429d85a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d85b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d85b0

// @f4 0x1429d85c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d85d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d85d0

// @f4 0x1429d87c0
// `anonymous namespace'::`dynamic initializer for 'sTopicFactory''   testopic.cpp:227
namespace f4m_1429d87d0 {
extern unsigned char sTopicFactory_f[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sTopicFactory();

void init_sTopicFactory()
{
    IFormFactory_RegisterFormFactory(0x4e, sTopicFactory_f);
    atexit_f(destroy_sTopicFactory);
}
}   // namespace f4m_1429d87d0

// @f4 0x1429d87f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d8800 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459db4e4;
extern float DAT_1459db4e8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459db4e4 = fBS2HkScaleSC_f;
	DAT_1459db4e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d8800

// @f4 0x1429d8820
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d8830 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459db4d4;
extern float DAT_1459db4d8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459db4d4 = fHk2BSScaleSC;
	DAT_1459db4d8 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d8830

// @f4 0x142b6f950
// `dynamic atexit destructor for 'TESTopic::AllTopicInSceneMap''
namespace f4m_142b6f960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437177c8;
void BSTScatterTableBase_dtor_2(void *object);

void destroy_AllTopicInSceneMap_2() { BSTScatterTableBase_dtor_2(&DAT_1437177c8); }
}   // namespace f4m_142b6f960

// @f4 0x142b6f960
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6f970 {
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
void DestroyNiPtrArray_142b6f970() {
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
}   // namespace f4m_142b6f970

// @f4 0x142b6f9c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6f9d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b6f9d0

// @f4 0x142b6f9d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b6f9e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b6f9e0

// @f4 0x142b6f9e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6f9f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b6f9f0

// @f4 0x142b6f9f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b6fa00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b6fa00

// @f4 0x142b6fa00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6fa10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b6fa10

// @f4 0x142b6fa10
// `dynamic atexit destructor for 'OldFileFormIDMap''
namespace f4m_142b6fa20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437178c8;
void BSTScatterTableBase_dtor(void *object);

void destroy_OldFileFormIDMap_2() { BSTScatterTableBase_dtor(&DAT_1437178c8); }
}   // namespace f4m_142b6fa20

// @f4 0x142b6fa60
// `anonymous namespace'::`dynamic atexit destructor for 'cResult''
namespace f4m_142b6fa70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459db4b0;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void destroy_cResult()
{
    void* rbx = DAT_1459db4b0;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        DAT_1459db4b0 = 0;
    }
}
}   // namespace f4m_142b6fa70

// @f4 0x142b6fac0
// `anonymous namespace'::`dynamic atexit destructor for 'cSoundFile''
namespace f4m_142b6fad0 {
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_1459db4c0;

// Returns the global block to the memory pool and clears the pointer.
void destroy_cSoundFile()
{
    void* block = DAT_1459db4c0;
    if (block) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, block, 0);
        DAT_1459db4c0 = 0;
    }
}
}   // namespace f4m_142b6fad0
