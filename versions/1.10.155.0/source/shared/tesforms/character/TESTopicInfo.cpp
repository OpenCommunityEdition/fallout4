#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include <new>
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <cstdint>
#include <stddef.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14061ef70
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14061ef80 {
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
}   // namespace f4m_14061ef80

// @f4 0x14061efc0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14061efd0 {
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
}   // namespace f4m_14061efd0

// @f4 0x14061f030
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14061f040 {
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
}   // namespace f4m_14061f040

// @f4 0x14061f090
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14061f0a0 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_14061f0a0;

class Checker_14061f0a0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_14061f0a0* a_item);  // 20
};

struct Callback_14061f0a0 {
    bool*              result;   // 00
    Checker_14061f0a0* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_14061f0a0* a_item);
};

uint32_t Callback_14061f0a0::lambda_8070c6ed_op_call(void* a_key, Item_14061f0a0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_14061f0a0

// @f4 0x14061f0f0
// ResponseListWrapper::ClearResponseList   testopicinfo.cpp:480
namespace f4m_14061f100 {
extern "C" void TESResponse_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_14061f100 {
    Node_14061f100* next;
    Node_14061f100* prev;
};

struct List_14061f100 {
    Node_14061f100* head;
};

extern "C" void ResponseListWrapper_ClearResponseList(List_14061f100* self)
{
    Node_14061f100* node = self->head;
    if (node != nullptr) {
        Node_14061f100* next;
        do {
            next = node->prev;
            TESResponse_dtor(node);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, node, false);
            node = next;
        } while (next != nullptr);
        self->head = next;
        return;
    }
    self->head = nullptr;
}
}   // namespace f4m_14061f100

// @f4 0x14061f300
// TESTopicInfo::TESTopicInfo   testopicinfo.cpp:576
namespace f4m_14061f310 {
struct Member38
{
	char data[0x10];
};

struct Object
{
	void** pVtable;
	char pad08[0x30];
	Member38 k38;
	unsigned __int64 u48;
};
void TESForm_ctor(Object* apThis);
extern void* DAT_142cbdc98[];
void TESCondition_ctor(void* apThis);
void TESTopicInfo_InitializeData(Object* apThis);

Object* TESTopicInfo_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = DAT_142cbdc98;
	TESCondition_ctor(&apThis->k38);
	apThis->u48 = 0;
	TESTopicInfo_InitializeData(apThis);
	return apThis;
}
}   // namespace f4m_14061f310

// @f4 0x14061f340
// TESTopicInfo::~TESTopicInfo   testopicinfo.cpp:587
namespace f4m_14061f350 {
struct TESTopicInfo;
struct TopicForm {
  virtual void DeleteForm();
  char formFields[0x18];
};
struct TopicConditions {
  void *head;
  void TESCondition_dtor();
};
struct TopicResponses {
  void *head;
  void ResponseListWrapper_ClearResponseList();
};
struct TESTopicInfo : TopicForm {
  void *topic;
  void *sharedInfo;
  void *responses;
  TopicConditions conditions;
  void *data;
  TopicResponses responseData;
  void TESTopicInfo_ClearData();
  void TESTopicInfo_ClearChildInfoSaidData();
  virtual ~TESTopicInfo();
};
extern void TESForm_dtor(TopicForm *);
extern void BSCRC32_GenerateCRC(unsigned *, TESTopicInfo *, unsigned);

template <class Value> struct TopicEntry {
  TESTopicInfo *key;
  Value value;
  TopicEntry *next;
};
struct TopicLinkPair {
  void *first, *second;
};
template <class Value> struct TopicMap {
  typedef TopicEntry<Value> Entry;
  unsigned flags, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned hashKey(TESTopicInfo *key) {
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
  }
  Entry *bucket(unsigned hash) const {
    return entries + (size_t(capacity - 1) & hash);
  }
};
struct ErasePolicy {};
extern TopicMap<void *> DAT_143717aa0, DAT_143717ad0, DAT_143717b60,
    DAT_143717b30, DAT_143717b90;
extern TopicMap<TopicLinkPair> DAT_143717b00;
extern bool BSTScatterTableKernel_ConditionalRemoveAt(TopicMap<void *> *, TopicEntry<void *> *, unsigned,
                          TESTopicInfo *const &, const ErasePolicy &);

// src: RTTI and the form's deleting destructor
TESTopicInfo::~TESTopicInfo() {
  TESTopicInfo_ClearData();
  TESTopicInfo_ClearChildInfoSaidData();
  {
    TESTopicInfo *key = this;
    unsigned hash;
    ErasePolicy policy;
    BSCRC32_GenerateCRC(&hash, key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(&DAT_143717aa0, DAT_143717aa0.entries, hash, key, policy);
  }

  {
    auto &table = DAT_143717ad0;
    unsigned hash = table.hashKey(this);
    if (table.entries) {
      auto *entry = table.bucket(hash);
      if (entry->next) {
        decltype(entry) previous = nullptr;
        do {
          if (entry->key == this) {
            auto *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }

  {
    auto &table = DAT_143717b00;
    unsigned hash = table.hashKey(this);
    if (table.entries) {
      auto *entry = table.bucket(hash);
      if (entry->next) {
        decltype(entry) previous = nullptr;
        do {
          if (entry->key == this) {
            auto *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }

  {
    auto &table = DAT_143717b60;
    unsigned hash = table.hashKey(this);
    if (table.entries) {
      auto *entry = table.bucket(hash);
      if (entry->next) {
        decltype(entry) previous = nullptr;
        do {
          if (entry->key == this) {
            auto *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }

  {
    auto &table = DAT_143717b30;
    unsigned hash = table.hashKey(this);
    if (table.entries) {
      auto *entry = table.bucket(hash);
      if (entry->next) {
        decltype(entry) previous = nullptr;
        do {
          if (entry->key == this) {
            auto *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }

  {
    auto &table = DAT_143717b90;
    unsigned hash = table.hashKey(this);
    if (table.entries) {
      auto *entry = table.bucket(hash);
      if (entry->next) {
        decltype(entry) previous = nullptr;
        do {
          if (entry->key == this) {
            auto *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }
  responseData.ResponseListWrapper_ClearResponseList();
  conditions.TESCondition_dtor();
  TESForm_dtor(this);
}
}   // namespace f4m_14061f350

// @f4 0x14061f6a0
// TESTopicInfo::KillSDM   testopicinfo.cpp:604
namespace f4m_14061f6b0 {
class TESTopicInfo {
public:
    static void KillSDM();
};

class MemoryManager;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);

class BSFixedStringCS { public: const char *data; ~BSFixedStringCS(); };
class BGSLocalizedString : public BSFixedStringCS {};
struct TOPIC_INFO_SCENEDATA { unsigned scene, phase; };
struct TOPIC_INFO_QUESTSTAGEDATA { unsigned quest, stage; };
enum CHARISMA_CHALLENGE_SUCCESS : unsigned;
template<class T, class A> class BSTArray;
typedef BSTArray<unsigned, BSTArrayHeapAllocator> ResponseArray;

extern void BSTScatterTableBase_KillTable(void *, void *, bool);
extern void BSTScatterTableKernel_NoOpFunctor(TESTopicInfo const * const &, BGSLocalizedString const &);
extern void BSTScatterTableKernel_NoOpFunctor_2(TESTopicInfo const * const &, TOPIC_INFO_SCENEDATA const &);
extern void BSTScatterTableKernel_NoOpFunctor_3(TESTopicInfo const * const &, BSFixedString const &);
extern void BSTScatterTableKernel_NoOpFunctor_4(TESTopicInfo const * const &, TOPIC_INFO_QUESTSTAGEDATA const &);
extern void BSTScatterTableKernel_NoOpFunctor_5(TESTopicInfo const * const &, ResponseArray * const &);
extern void BSTScatterTableKernel_NoOpFunctor_6(TESTopicInfo const * const &, CHARISMA_CHALLENGE_SUCCESS const &);

template <class Pair> struct ScatterEntry {
  Pair value;
  ScatterEntry *next;
  void clear() {
    if (next) {
      value.visit();
      next = 0;
      value.destroy();
    }
  }
};
template <class Pair> struct ScatterTable {
  unsigned state;
  unsigned capacity;
  struct Availability {
    unsigned freeCount, freeIndex;
  } availability;
  const void *sentinel;
  void *allocator;
  ScatterEntry<Pair> *entries;
  typedef ScatterEntry<Pair> Entry;
  void releaseStorage() {
    freeMemory(entries);
    entries = 0;
    capacity = 0;
  }
  void resetFreeSlots() {
    availability.freeCount = 0;
    availability.freeIndex = 0;
  }
  void destroyEntries() {
    Entry *entry = entries;
    for (unsigned remaining = capacity; remaining--; ++entry)
      entry->clear();
  }
  static void freeMemory(void *p) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), p, false);
  }
};
extern char DAT_143717a70[];
struct TopicLocalized {
  const TESTopicInfo *key;
  BGSLocalizedString data;
  void visit() { BSTScatterTableKernel_NoOpFunctor(key, data); }
  void destroy() { data.~BGSLocalizedString(); }
};
extern ScatterTable<TopicLocalized> DAT_143717aa0;
struct TopicScene {
  const TESTopicInfo *key;
  TOPIC_INFO_SCENEDATA data;
  void visit() { BSTScatterTableKernel_NoOpFunctor_2(key, data); }
  void destroy() {}
};
extern ScatterTable<TopicScene> DAT_143717ad0;
struct TopicFixed {
  const TESTopicInfo *key;
  BSFixedString data;
  size_t storage;
  void visit() { BSTScatterTableKernel_NoOpFunctor_3(key, data); }
  void destroy() {}
};
extern ScatterTable<TopicFixed> DAT_143717b00;
struct TopicQuestStage {
  const TESTopicInfo *key;
  TOPIC_INFO_QUESTSTAGEDATA data;
  void visit() { BSTScatterTableKernel_NoOpFunctor_4(key, data); }
  void destroy() {}
};
extern ScatterTable<TopicQuestStage> DAT_143717b60;
struct TopicResponses {
  const TESTopicInfo *key;
  ResponseArray * data;
  void visit() { BSTScatterTableKernel_NoOpFunctor_5(key, data); }
  void destroy() {}
};
extern ScatterTable<TopicResponses> DAT_143717b30;
struct TopicChallenge {
  const TESTopicInfo *key;
  CHARISMA_CHALLENGE_SUCCESS data;
  void visit() { BSTScatterTableKernel_NoOpFunctor_6(key, data); }
  void destroy() {}
};
extern ScatterTable<TopicChallenge> DAT_143717b90;
// src: PC_PDB_2019 0x14061f6b0
void TESTopicInfo::KillSDM() {
    struct ResponseDeleter {} deleter;
    BSTScatterTableBase_KillTable(DAT_143717a70, &deleter, true);
  if (DAT_143717aa0.entries) {
    DAT_143717aa0.destroyEntries();
    DAT_143717aa0.releaseStorage();
  } else {
    DAT_143717aa0.capacity = 0;
  }
  DAT_143717aa0.resetFreeSlots();
  if (DAT_143717ad0.entries) {
    DAT_143717ad0.destroyEntries();
    DAT_143717ad0.releaseStorage();
  } else {
    DAT_143717ad0.capacity = 0;
  }
  DAT_143717ad0.resetFreeSlots();
  if (DAT_143717b00.entries) {
    DAT_143717b00.destroyEntries();
    DAT_143717b00.releaseStorage();
  } else {
    DAT_143717b00.capacity = 0;
  }
  DAT_143717b00.resetFreeSlots();
  if (DAT_143717b60.entries) {
    DAT_143717b60.destroyEntries();
    DAT_143717b60.releaseStorage();
  } else {
    DAT_143717b60.capacity = 0;
  }
  DAT_143717b60.resetFreeSlots();
  if (DAT_143717b30.entries) {
    DAT_143717b30.destroyEntries();
    DAT_143717b30.releaseStorage();
  } else {
    DAT_143717b30.capacity = 0;
  }
  DAT_143717b30.resetFreeSlots();
  if (DAT_143717b90.entries) {
    DAT_143717b90.destroyEntries();
    DAT_143717b90.releaseStorage();
  } else {
    DAT_143717b90.capacity = 0;
  }
  DAT_143717b90.resetFreeSlots();
}
}   // namespace f4m_14061f6b0

// @f4 0x1406203a0
// TESTopicInfo::InitItemImpl   testopicinfo.cpp:718
namespace f4m_1406203b0 {
class TESFile;
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void FormSlot01();
    virtual void FormSlot02();
    virtual void FormSlot03();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void FormSlot06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void FormSlot09();
    virtual void FormSlot10();
    virtual void FormSlot11();
    virtual void FormSlot12();
    virtual void FormSlot13();
    virtual void FormSlot14();
    virtual void FormSlot15();
    virtual void FormSlot16();
    virtual void FormSlot17();
    virtual void FormSlot18();
    virtual void FormSlot19();
    virtual void FormSlot20();
    virtual void FormSlot21();
    virtual void InitItemImpl();
    virtual void FormSlot23();
    virtual void FormSlot24();
    virtual void FormSlot25();
    virtual void GetFormDetailedString(char* buffer, unsigned int capacity) const;
    virtual void FormSlot27();
    virtual void FormSlot28();
    virtual void FormSlot29();
    virtual void FormSlot30();
    virtual void FormSlot31();
    virtual void FormSlot32();
    virtual void FormSlot33();
    virtual void FormSlot34();
    virtual void FormSlot35();
    virtual void FormSlot36();
    virtual void FormSlot37();
    virtual void FormSlot38();
    virtual void FormSlot39();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void FormSlot42();
    virtual void FormSlot43();
    virtual void FormSlot44();
    virtual void FormSlot45();
    virtual void FormSlot46();
    virtual void FormSlot47();
    virtual void FormSlot48();
    virtual void FormSlot49();
    virtual void FormSlot50();
    virtual void FormSlot51();
    virtual void FormSlot52();
    virtual void FormSlot53();
    virtual void FormSlot54();
    virtual void FormSlot55();
    virtual void FormSlot56();
    virtual void FormSlot57();
    virtual const char* GetFormEditorID() const;

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t formID);

    bool IsInitialized() const { return (formFlags >> 3) & 1; }
    bool IsDeleted() const { return (formFlags >> 6) & 1; }

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESQuest : public TESForm {
public:
    bool GetHasStage(unsigned short stage) const;
};

class TESTopic : public TESForm {
public:
    char dialogueData[0x20];
    TESQuest* pOwnerQuest;
};

class BGSSoundOutput : public TESForm {};
class TESActorBase : public TESForm {};
class BGSScene : public TESForm {};
class TESGlobal : public TESForm {};

class BGSDefaultObjectManager {
public:
    char precedingObjects[0x628];
    BGSSoundOutput* defaultDialogueOutput;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class TESCondition {
public:
    void InitItem(TESForm* owner);
    void* firstCondition;
};

class TESResponse {
public:
    void InitItem(TESForm* owner);
    void* responseData;
    TESResponse* next;
};

class ResponseListWrapper {
public:
    TESResponse* head;
};

struct TOPIC_INFO_DATA {
    enum Flag {
        kRandom = 0x0002,
        kRequiresPlayerActivation = 0x0008,
        kRandomEnd = 0x0020,
        kSoundOutputModel = 0x2000,
    };

    uint16_t flags;
    uint16_t resetHours;

    bool HasSoundOutputModel() const { return (flags >> 13) & 1; }
    bool IsInfoGroup() const { return (flags >> 8) & 1; }
    bool UsesRandomChildren() const { return (flags >> 9) & 1; }
    bool RequiresPlayerActivation() const { return (static_cast<uint8_t>(flags >> 3) & 1u) != 0; }

    static void SetFlag(uint16_t& flags, Flag flag, bool enabled) {
        flags = static_cast<uint16_t>(enabled ? flags | flag : flags & ~flag);
    }

    float GetResetHours() const { return resetHours * (1.0f / 65535.0f); }
    void SetResetHours(float hours) { resetHours = static_cast<uint16_t>(hours * 65535.0f); }
};

void SetDwordBitAt10Mask8(uint32_t* form, bool initialized);
int FormatTextBuffer(char* text, size_t capacity, const char* format, ...);

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

template <class Key, class Value> class BSTScatterTableBase {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

    const Entry* FindEntry(const Entry* storage, unsigned int hash, const Key& key) const {
        const Entry* match = nullptr;
        if (storage) {
            const Entry* entry = storage + ((capacity - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return match;
    }

public:
    bool GetAt(const Key& key, Value& value) const {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindEntry(entries, hash, key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    unsigned int bookkeeping;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
    void* allocatorState;
    const Entry* entries;
};

class TESTopicInfo;
struct TopicInfoQuestStages {
    unsigned short start;
    unsigned short end;
};
extern BSTScatterTableBase<const TESTopicInfo*, TopicInfoQuestStages> DAT_143717b60;
extern const unsigned short TESQuestStage_usInvalidStageIndexC;

class TESTopicInfo : public TESForm {
public:
    virtual void InitItemImpl();
    BGSSoundOutput* GetSoundOutputModel() const;
    void SetSoundOutputModel(BGSSoundOutput* model);
    TESTopicInfo* GetParentInfoGroup() const;
    void SetParentInfoGroup(TESTopicInfo* parent);
    TESActorBase* GetSpeaker() const;
    void SetSpeaker(TESActorBase* speaker);
    BGSScene* GetScene() const;
    void SetScene(BGSScene* scene);

private:
    TESQuest* GetOwnerQuest() const { return pParentTopic ? pParentTopic->pOwnerQuest : nullptr; }
    void GetQuestStages(unsigned short& start, unsigned short& end) const {
        TopicInfoQuestStages stages = { TESQuestStage_usInvalidStageIndexC, TESQuestStage_usInvalidStageIndexC };
        DAT_143717b60.GetAt(this, stages);
        start = stages.start;
        end = stages.end;
    }

    TESTopic* pParentTopic;
    TESGlobal* pResetGlobal;
    TESTopicInfo* pDataInfo;
    TESCondition objConditions;
    unsigned short iInfoIndex;
    unsigned char ucSubtitlePriority;
    bool bSaidOnce;
    TOPIC_INFO_DATA m_Data;
    ResponseListWrapper m_ListResponses;
};

// src: PC_PDB_2019 0x1406203b0
void TESTopicInfo::InitItemImpl() {
    if (IsInitialized())
        return;

    TESFile* file = GetFile(-1);
    uint32_t soundID = 0;
    if (m_Data.HasSoundOutputModel()) {
        BGSSoundOutput* output = GetSoundOutputModel();
        if (output) {
            soundID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(output));
            if (soundID) {
                AddCompileIndex(soundID, GetFile(-1));
                output = dynamic_cast<BGSSoundOutput*>(GetFormByNumericID(soundID));
                if (!output) {
                    m_Data.flags &= static_cast<uint16_t>(~0x2000);
                    output = nullptr;
                }
            }
            SetSoundOutputModel(output);
        } else {
            SetSoundOutputModel(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().defaultDialogueOutput);
        }
    }

    if (pDataInfo) {
        uint32_t dataInfoID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pDataInfo));
        AddCompileIndex(dataInfoID, file);
        TESForm* dataInfo = GetFormByNumericID(dataInfoID);
        if (dataInfo && dataInfo->formType == 0x4f) {
            pDataInfo = static_cast<TESTopicInfo*>(dataInfo);
        } else {
            pDataInfo = nullptr;
            char description[260];
            if (TESQuest* quest = GetOwnerQuest()) {
                const uint32_t questID = quest->formID;
                const uint32_t infoID = formID;
                const char* editorID = quest->GetFormEditorID();
                FormatTextBuffer(description, sizeof(description), "Info (%08X) in quest '%s' (%08X)",
                                 infoID, editorID, questID);
            } else {
                FormatTextBuffer(description, sizeof(description), "Info (%08X) in unknown quest", formID);
            }
        }
    }

    TESTopicInfo* parent = GetParentInfoGroup();
    if (parent) {
        uint32_t parentID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(parent));
        if (parentID) {
            AddCompileIndex(parentID, GetFile(-1));
            if (!(parent = dynamic_cast<TESTopicInfo*>(GetFormByNumericID(parentID))))
                goto setParentGroup;
        }
        if (IsDeleted())
            parent = nullptr;
    setParentGroup:
        SetParentInfoGroup(parent);
        if (parent) {
            if (!parent->m_Data.IsInfoGroup()) {
                m_Data.SetResetHours(parent->m_Data.GetResetHours());
                pResetGlobal = parent->pResetGlobal;
            }
            if (parent->m_Data.UsesRandomChildren()) {
                uint16_t flags = m_Data.flags;
                TOPIC_INFO_DATA::SetFlag(flags, TOPIC_INFO_DATA::kRandomEnd, false);
                TOPIC_INFO_DATA::SetFlag(flags, TOPIC_INFO_DATA::kRandom, true);
                m_Data.flags = flags;
            }
            if (parent->m_Data.RequiresPlayerActivation())
                m_Data.flags |= TOPIC_INFO_DATA::kRequiresPlayerActivation;
        }
    }

    if (TESActorBase* speaker = GetSpeaker()) {
        uint32_t speakerID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(speaker));
        if (speakerID) {
            AddCompileIndex(speakerID, GetFile(-1));
            speaker = dynamic_cast<TESActorBase*>(GetFormByNumericID(speakerID));
        }
        SetSpeaker(speaker);
    }

    TESCondition* conditions = &objConditions;
    if (conditions)
        conditions->InitItem(this);
    for (TESResponse* response = m_ListResponses.head; response; response = response->next)
        response->InitItem(this);

    if (BGSScene* scene = GetScene()) {
        uint32_t sceneID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(scene));
        if (sceneID) {
            AddCompileIndex(sceneID, GetFile(-1));
            scene = dynamic_cast<BGSScene*>(GetFormByNumericID(sceneID));
        }
        SetScene(scene);
    }

    unsigned short startStage;
    unsigned short endStage;
    GetQuestStages(startStage, endStage);
    TESQuest* startQuest = GetOwnerQuest();
    if (startStage != TESQuestStage_usInvalidStageIndexC && startQuest)
        startQuest->GetHasStage(startStage);
    TESQuest* endQuest = GetOwnerQuest();
    if (endStage != TESQuestStage_usInvalidStageIndexC && endQuest)
        endQuest->GetHasStage(endStage);

    if (!parent || parent->m_Data.IsInfoGroup() || !parent->IsInitialized()) {
        if (TESGlobal* resetGlobal = pResetGlobal) {
            uint32_t resetID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(resetGlobal));
            if (resetID) {
                AddCompileIndex(resetID, GetFile(-1));
                resetGlobal = dynamic_cast<TESGlobal*>(GetFormByNumericID(resetID));
            }
            pResetGlobal = resetGlobal;
        }
    }
    SetDwordBitAt10Mask8(reinterpret_cast<uint32_t*>(static_cast<TESForm*>(this)), true);
}
}   // namespace f4m_1406203b0

// @f4 0x1406208a0
// TESTopicInfo::InitializeData   testopicinfo.cpp:617
namespace f4m_1406208b0 {
extern "C" void TESTopicInfo_SetPrompt(void* self, void* a);
extern "C" void TESTopicInfo_SetSpeaker(void* self, uint32_t a);
extern "C" void TESTopicInfo_SetScene(void* self, uint32_t a);
extern "C" void TESTopicInfo_SetGreetDistance(void* self, uint32_t a);
extern "C" void TESTopicInfo_SetQuestStages(void* self, uint16_t a, uint16_t b);
extern "C" char DAT_142c4bb83;
extern "C" uint16_t TESQuestStage_usInvalidStageIndexC;

struct Cls_1406208b0 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[5];
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38[8];
    uint64_t unk40;
};

extern "C" void TESTopicInfo_InitializeData(Cls_1406208b0* self)
{
    self->unk40 = 0x1ffffULL;
    self->unk1a = 0x4f;
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    TESTopicInfo_SetPrompt(self, &DAT_142c4bb83);
    TESTopicInfo_SetSpeaker(self, 0);
    TESTopicInfo_SetScene(self, 0);
    TESTopicInfo_SetGreetDistance(self, 0);
    uint16_t dx = TESQuestStage_usInvalidStageIndexC;
    TESTopicInfo_SetQuestStages(self, dx, dx);
}
}   // namespace f4m_1406208b0

// @f4 0x140620910
// TESTopicInfo::ClearData   testopicinfo.cpp:649
namespace f4m_140620920 {
class TESTopicInfo;
class TESTopic;
class TESGlobal;
struct TESCondition {
  void *head;
};
struct ResponseListWrapper {
  void *responses;
};
extern void TESTopic_RemoveTopicInfo(TESTopic *, TESTopicInfo *);
extern void TESCondition_ClearAllConditionItems(TESCondition *);
extern void ResponseListWrapper_ClearResponseList(ResponseListWrapper *);
extern void TESTopicInfo_SetGreetDistance(TESTopicInfo *, unsigned);
extern void TESTopicInfo_SetQuestStages(TESTopicInfo *, unsigned short, unsigned short);
extern unsigned short TESQuestStage_usInvalidStageIndexC;
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);

template <class T> struct TopicTable {
  struct Entry {
    const TESTopicInfo *key;
    T value;
    Entry *next;
  };
  unsigned allocator, capacity, freeCount, freeOffset;
  Entry *sentinel;
  unsigned __int64 allocatorState;
  Entry *entries;
  void MoveEntry(Entry *entry, Entry *next) {
    entry->next = 0;
    memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
    next->next = 0;
  }

  void RemoveTail(Entry *entry, Entry *prev) {
    if (prev)
      prev->next = sentinel;
    entry->next = 0;
  }

  Entry *GetBucket(unsigned hash) const {
    return entries + (hash & (capacity - 1));
  }
};
enum CHARISMA_CHALLENGE_DIFFICULTY { ChallengeNone };
struct AlwaysMatchFunctor {};
extern TopicTable<unsigned> DAT_143717c20;
extern TopicTable<CHARISMA_CHALLENGE_DIFFICULTY> DAT_143717c50;
extern TopicTable<TESTopicInfo *> DAT_143717bc0;
extern TopicTable<BSFixedString> DAT_143717bf0;
extern bool BSTScatterTableKernel_ConditionalRemoveAt_2(TopicTable<BSFixedString> *,
                          TopicTable<BSFixedString>::Entry *, unsigned,
                          const TESTopicInfo *const &, AlwaysMatchFunctor &);
class TESTopicInfo {
public:
  virtual void ClearData();
  void *sourceFiles;
  unsigned formFlags, formID;
  unsigned __int64 formTypeData;
  TESTopic *pParentTopic;
  TESGlobal *pResetGlobal;
  TESTopicInfo *pDataInfo;
  TESCondition objConditions;
  unsigned short iInfoIndex;
  unsigned char ucSubtitlePriority;
  bool bSaidOnce;
  unsigned m_Data;
  ResponseListWrapper m_ListResponses;
  bool IsTemporary() const { return ((formFlags >> 14) & 1) != 0; }
};

// src: PC_PDB_2019 0x140620920
void TESTopicInfo::ClearData() {
  if (!IsTemporary()) {
    if (iInfoIndex != 0xffff && pParentTopic)
      TESTopic_RemoveTopicInfo(pParentTopic, this);
    TESCondition_ClearAllConditionItems(&objConditions);
    ResponseListWrapper_ClearResponseList(&m_ListResponses);
    TESTopicInfo_SetGreetDistance(this, 0);
    TESTopicInfo_SetQuestStages(this, TESQuestStage_usInvalidStageIndexC, TESQuestStage_usInvalidStageIndexC);
  }
  {
    typedef TopicTable<unsigned>::Entry Entry;
    unsigned hash;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(this), 0);
    if (DAT_143717c20.entries) {
      Entry *entry = DAT_143717c20.GetBucket(hash);
      if (entry->next) {
        Entry *prev = 0;
        do {
          if (entry->key == this) {
            Entry *next = entry->next;
            if (next == DAT_143717c20.sentinel) {
              DAT_143717c20.RemoveTail(entry, prev);
            } else {
              DAT_143717c20.MoveEntry(entry, next);
            }
            ++DAT_143717c20.freeCount;
            break;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != DAT_143717c20.sentinel);
      }
    }
  }
  {
    typedef TopicTable<CHARISMA_CHALLENGE_DIFFICULTY>::Entry Entry;
    unsigned hash;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(this), 0);
    if (DAT_143717c50.entries) {
      Entry *entry = DAT_143717c50.GetBucket(hash);
      if (entry->next) {
        Entry *prev = 0;
        do {
          if (entry->key == this) {
            Entry *next = entry->next;
            if (next == DAT_143717c50.sentinel) {
              DAT_143717c50.RemoveTail(entry, prev);
            } else {
              DAT_143717c50.MoveEntry(entry, next);
            }
            ++DAT_143717c50.freeCount;
            break;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != DAT_143717c50.sentinel);
      }
    }
  }
  {
    typedef TopicTable<TESTopicInfo *>::Entry Entry;
    unsigned hash;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(this), 0);
    if (DAT_143717bc0.entries) {
      Entry *entry = DAT_143717bc0.GetBucket(hash);
      if (entry->next) {
        Entry *prev = 0;
        do {
          if (entry->key == this) {
            Entry *next = entry->next;
            if (next == DAT_143717bc0.sentinel) {
              DAT_143717bc0.RemoveTail(entry, prev);
            } else {
              DAT_143717bc0.MoveEntry(entry, next);
            }
            ++DAT_143717bc0.freeCount;
            break;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != DAT_143717bc0.sentinel);
      }
    }
  }
  {
    const TESTopicInfo *key = this;
    unsigned hash;
    AlwaysMatchFunctor match;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    BSTScatterTableKernel_ConditionalRemoveAt_2(&DAT_143717bf0, DAT_143717bf0.entries, hash, key, match);
  }
}
}   // namespace f4m_140620920

// @f4 0x140620b80
// TESTopicInfo::RemoveInfoFromTopic   testopicinfo.cpp:683
namespace f4m_140620b90 {
extern "C" void TESTopic_RemoveTopicInfo(void* rcx, void* rdx);

extern "C" void TESTopicInfo_RemoveInfoFromTopic(void* rcx, void* rdx)
{
    if (rdx != nullptr)
    {
        TESTopic_RemoveTopicInfo(rdx, rcx);
    }
}
}   // namespace f4m_140620b90

// @f4 0x140620ba0
// TESTopicInfo::SetAltered   testopicinfo.cpp:935
namespace f4m_140620bb0 {
struct TopicForm;
typedef void (*TopicStateSetter)(TopicForm*, bool);

struct TopicForm
{
    const void* const* dispatch;
};

struct TopicInfo
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t fileIndex;
    uint8_t formType;
    TopicForm* linkedTopic;

    void TESTopicInfo_SetAltered(bool enabled);
};

void TESForm_SetAltered(TopicInfo* info, bool enabled);

void TopicInfo::TESTopicInfo_SetAltered(bool enabled)
{
    const uint32_t flags = formFlags;
    const bool isTemporary = (flags >> 14) & 1;
    if (!isTemporary && enabled)
    {
        const bool initialized = (flags >> 3) & 1;
        if (initialized && linkedTopic)
        {
            TopicForm* topic = linkedTopic;
            const size_t stateSetterSlot = 41;
            reinterpret_cast<TopicStateSetter>(topic->dispatch[stateSetterSlot])(topic, true);
        }
    }
    return TESForm_SetAltered(this, enabled);
}
}   // namespace f4m_140620bb0

// @f4 0x140620ca0
// TESTopicInfo::CreateGroupData   testopicinfo.cpp:1027
namespace f4m_140620cb0 {
uint64_t TESForm_GetFormByNumericID(uint32_t);

extern uint32_t DAT_1436d6f60;
extern uint32_t DAT_1436d6810;

struct ObservedLayout2 {
    uint32_t field0;
    uint32_t field4;
    uint32_t field8;
    uint32_t fieldc;
    uint32_t field10;
};

struct ObservedLayout3 {
    uint8_t unknown0[8];
    uint32_t field8;
    uint32_t fieldc;
};

void TESTopicInfo_CreateGroupData(uint64_t arg1, ObservedLayout2* typed2, const ObservedLayout3* typed3)
{
    if (!(reinterpret_cast<uintptr_t>(typed2) == 0)) {
        typed2->field0 = 0;
        if (!(reinterpret_cast<uintptr_t>(typed3) == 0)) {
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
            if (!(value401 == 0)) {
                const uint32_t value491 = typed3->fieldc;
                if (!(value491 == 0)) {
                    if (!(value491 != 10)) {
                        const uint32_t value621 = typed3->field8;
                        const uint64_t callResult661 = TESForm_GetFormByNumericID(value621);
                        const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value401 + 0x40);
                        if (!(callResult661 != value711)) {
                            const uint32_t value771 = DAT_1436d6810;
                            typed2->fieldc = 7;
                            typed2->field0 = value771;
                            const uint32_t value921 = *reinterpret_cast<const uint32_t*>(value401 + 0x14);
                            typed2->field4 = 0;
                            typed2->field10 = 0;
                            typed2->field8 = value921;
                        }
                    }
                } else {
                    const uint32_t value1201 = DAT_1436d6f60;
                    const uint32_t value1261 = typed3->field8;
                    if (!(value1261 != value1201)) {
                        const uint32_t value1321 = DAT_1436d6810;
                        typed2->fieldc = 10;
                        typed2->field0 = value1321;
                        const uint64_t value1471 = *reinterpret_cast<const uint64_t*>(value401 + 0x40);
                        const uint32_t value1511 = *reinterpret_cast<const uint32_t*>(value1471 + 0x14);
                        typed2->field4 = 0;
                        typed2->field10 = 0;
                        typed2->field8 = value1511;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140620cb0

// @f4 0x140620d60
// TESTopicInfo::GetFormDetailedString   testopicinfo.cpp:1100
namespace f4m_140620d70 {
// src: RTTI .?AVTESTopicInfo@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESTopicInfo {
public:
    virtual void TESTopicInfo_GetFormDetailedString();  // vtable slot 26
};

// Does nothing in this class.
void TESTopicInfo::TESTopicInfo_GetFormDetailedString()
{
}
}   // namespace f4m_140620d70

// @f4 0x140620d70
// TESTopicInfo::GetTopicType   testopicinfo.cpp:1150
namespace f4m_140620d80 {
struct FUN_140620d80_Info
{
    uint32_t value;
    uint8_t  unk04[0x24];
};

extern FUN_140620d80_Info DAT_143716438[];

struct FUN_140620d80_Data
{
    uint8_t  unk00[0x32];
    uint16_t type; // 0x32
};

// Reasoned: the table value for the data's type, 8 without data.
struct FUN_140620d80_Object
{
    uint32_t TESTopicInfo_GetTopicType() const;

    uint8_t             unk00[0x20];
    FUN_140620d80_Data* data; // 0x20
};

uint32_t FUN_140620d80_Object::TESTopicInfo_GetTopicType() const
{
    if (data)
        return DAT_143716438[data->type].value;
    return 8;
}
}   // namespace f4m_140620d80

// @f4 0x140620da0
// TESTopicInfo::SetInfoIndex   testopicinfo.cpp:2009
namespace f4m_140620db0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
};

void TESTopicInfo_SetInfoIndex(UnkObject* self, uint16_t value) {
    self->unk40 = value;
}
}   // namespace f4m_140620db0

// @f4 0x140620db0
// TESTopicInfo::GetInfoDisplayText   testopicinfo.cpp:2019
namespace f4m_140620dc0 {
// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (class name)
template <class T, int N>
class DynamicMemoryManagementPol
{
protected:
    // src: PC_PDB_2019 0x140043110 (this instantiation)
    uint64_t Allocate(uint64_t size, T*& data);
};

// src: PC_PDB_2019 (class name)
template <class T, int N, template <class, int> class Policy>
class BSStringT : public Policy<T, N>
{
public:
    // src: PC_PDB_2019 0x140044040 (this instantiation)
    bool Set(const T* text, uint64_t maxLength)
    {
        uint64_t length = text ? strlen(text) : 0;
        uint64_t needed = maxLength ? maxLength + 1 : length + 1;
        T* oldData = data;
        if (needed > capacity) {
            uint64_t allocated = this->Allocate(needed, data);
            capacity = (uint16_t)(allocated <= 0xFFFF ? allocated : 0xFFFF);
            if (capacity < needed) {
                needed = capacity;
            }
        }
        if (needed <= length) {
            length = needed - 1;
        }
        if (data) {
            if (text) {
                if (capacity >= 1) {
                    uint64_t room = capacity < length ? capacity : length;
                    if (text + length > data && data + room > text) {
                        memmove_s(data, room, text, length);
                    } else {
                        memcpy_s(data, room, text, length);
                    }
                    data[length] = 0;
                    size = (uint16_t)(length <= 0xFFFF ? length : 0xFFFF);
                } else {
                    size = 0;
                }
            } else if (needed) {
                data[0] = 0;
                size = 0;
            } else {
                data = 0;
                size = 0;
                capacity = 0;
            }
            if (oldData != data && oldData) {
                MemoryManager::Instance().Deallocate(oldData, false);
            }
        }
        return length != 0;
    }

    // src: PC_PDB_2019 0x14006e150
    BSStringT& operator+=(const T* text);

    T* data;            // 00
    uint16_t size;      // 08
    uint16_t capacity;  // 0A
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 (class name)
class TESResponse
{
public:
    // src: PC_PDB_2019 0x1406123a0
    const char* GetResponseText() const;

    uint64_t unk00;
    TESResponse* next;  // 08
};

// src: PC_PDB_2019 (class name)
class ResponseListWrapper
{
public:
    TESResponse* head;  // 00
};

// src: PC_PDB_2019 (class name)
class TESTopicInfo
{
public:
    // src: PC_PDB_2019 0x140620dc0
    void GetInfoDisplayText(BSString& text, bool firstOnly);

protected:
    // src: PC_PDB_2019 0x140623df0
    ResponseListWrapper* GetResponseList(ResponseListWrapper* buffer);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    TESTopicInfo* sharedInfo;       // 30  src: reasoned name
    uint64_t unk38;
    uint64_t unk40;
    ResponseListWrapper responses;  // 48  src: reasoned name
};

extern const char DAT_142cbe15c[];

// src: PC_PDB_2019 0x140620dc0
void TESTopicInfo::GetInfoDisplayText(BSString& text, bool firstOnly)
{
    text.Set(0, 0);

    ResponseListWrapper* list = sharedInfo ? sharedInfo->GetResponseList(0) : &responses;
    if (sharedInfo) {
        TESTopicInfo* shared = sharedInfo;
        list = shared->sharedInfo ? shared->sharedInfo->GetResponseList(0) : &shared->responses;
        text += "<<Shared>> ";
    }

    for (TESResponse* response = list->head; response; response = response->next) {
        text += response->GetResponseText();
        if (response->next) {
            text += DAT_142cbe15c;
        }
        if (firstOnly) {
            break;
        }
    }
}
}   // namespace f4m_140620dc0

// @f4 0x140620f10
// TESTopicInfo::CheckChildInfoSaid   testopicinfo.cpp:1700
namespace f4m_140620f20 {
// The lock guarding the global map.
struct F20Lock {
    char unk00[0x08];  // 00
};

void BSReadWriteLock_LockForRead(F20Lock* lock) throw();   // locks for reading
void BSReadWriteLock_UnlockRead(F20Lock* lock) throw();   // unlocks for reading

// Holds a read lock while in scope.
struct F20ReadLocker {
    F20Lock* lock;

    explicit F20ReadLocker(F20Lock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~F20ReadLocker()
    {
        BSReadWriteLock_UnlockRead(lock);
    }
};

// A list of ids.
struct F20IdList {
    uint32_t* data;        // 00
    char unk08[0x08];      // 08
    uint32_t size;         // 10
};

// One entry of the global map (24 bytes): its form, its id list and the chain link.
struct F20Entry {
    const void* key;       // 00
    F20IdList* ids;        // 08
    F20Entry* next;        // 10
};

// A form as this code reads it: flags at +0x10 and +0x44.
struct F20Form {
    char unk00[0x10];      // 00
    uint32_t flags;        // 10
    char unk14[0x30];      // 14
    uint16_t moreFlags;    // 44
};

// What is looked for: its id at +0x14.
struct F20Item {
    char unk00[0x14];      // 00
    uint32_t id;           // 14
};

extern F20Lock DAT_1459db510;       // the map's lock
extern uint32_t DAT_143717a74;      // the map's capacity
extern F20Entry* DAT_143717a80;     // the map's sentinel
extern F20Entry* DAT_143717a90;     // the map's entries

void BSCRC32_GenerateCRC(uint32_t* result, const void* key, uint32_t seed) throw();  // hashes a key

// The id list filed for a form.
__forceinline bool F20Lookup(const F20Form* form, F20IdList*& ids)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, form, 0);
    F20Entry* found = NULL;
    F20Entry* entries = DAT_143717a90;
    if (entries) {
        F20Entry* entry = &entries[hash & (DAT_143717a74 - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == form) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != DAT_143717a80);
        }
    }
    const bool hasEntry = found != NULL;
    if (hasEntry) {
        ids = found->ids;
    }
    return hasEntry;
}

inline bool F20Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

inline bool F20Clear16(uint16_t flags, int bit)
{
    return ~(flags >> bit) & 1;
}

// src: reasoned name (whether a form lists an item; the real name is not known yet).
// For a form with flag 6 set and flag 11 of its second flags clear: whether the id list filed for it (under the
// map's read lock) holds the item's id.
bool TESTopicInfo_CheckChildInfoSaid(F20Form* form, F20Item* item)
{
    bool result = false;
    if (F20Bit(form->flags, 6) && F20Clear16(form->moreFlags, 11)) {
        F20ReadLocker locker(&DAT_1459db510);
        F20IdList* ids;
        if (F20Lookup(form, ids) && ids) {
            const uint32_t size = ids->size;
            const uint32_t id = item->id;
            uint32_t index = 0xFFFFFFFF;
            for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i) {
                if (ids->data[i] == id) {
                    index = i;
                }
            }
            result = index != 0xFFFFFFFF;
        }
    }
    return result;
}
}   // namespace f4m_140620f20

// @f4 0x140621200
// TESTopicInfo::ClearChildInfoSaidData   testopicinfo.cpp:1740
namespace f4m_140621210 {
class MemoryManager;
extern void BSCRC32_GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();
extern void BSTArrayBase_dtor(BSTArrayBase* self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self) throw();
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class BSReadWriteLock {
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() throw() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    static void operator delete(void* p) throw() {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), p, false);
    }
};


struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
    typedef typename Traits::Key K;
    typedef typename Traits::Value V;
    typedef typename Traits::Entry Entry;
    struct NoOpPreviousValueFunctor {};
    unsigned int traits, capacity, freeCount, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    static unsigned int Hash(const K& key) {
        unsigned int hash;
        BSCRC32_GenerateCRC(hash, (unsigned __int64)key, 0);
        return hash;
    }
    template <class Previous> bool SetAt(Entry* apTable, unsigned int auiHashValue, const K& aKey, const V& aValue, Previous& arPreviousValueHandler) throw();
    __forceinline bool find(const K& key, Entry*& found) const {
        unsigned int hash = Hash(key);
        found = 0;
        if (entries) {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found != 0;
    }
    __forceinline bool GetAt(const K& key, V& value) const {
        Entry* entry;
        bool found = find(key, entry);
        if (found)
            value = entry->value;
        return found;
    }
    __forceinline bool RemoveAt(const K& key) {
        unsigned int hash = Hash(key);
        if (entries) {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry->next) {
                Entry* prev = 0;
                do {
                    if (entry->key == key) {
                        Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                            next->next = 0;
                        }
                        ++freeCount;
                        return true;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
        return false;
    }
};
template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    void Rehash() throw();

public:
    __forceinline void SetAt(typename Traits::Key key, typename Traits::Value value) {

        unsigned int hash = Kernel::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor previous;
        while (!Kernel::SetAt(this->entries, hash, key, value, previous))
            Rehash();
    }
};

class TESTopicInfo;
typedef BSTArray<unsigned int, BSTArrayHeapAllocator> InfoIDArray;
typedef BSTScatterTableEntry<const TESTopicInfo*, InfoIDArray*, BSTScatterTableDefaultKVStorage> InfoSaidEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<const TESTopicInfo*, InfoIDArray*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>, BSTScatterTableHeapAllocator<InfoSaidEntry>, 8> > InfoSaidMap;

extern BSReadWriteLock DAT_1459db510;
extern InfoSaidMap DAT_143717a70;

class TESTopicInfo {
public:
    void* vtable;
    char formBase[8];
    unsigned int formFlags;
    unsigned int formID;
    char topicData[0x44 - 0x18];
    struct {
        unsigned short flags, timeUntilReset;
    } m_Data;

    unsigned int GetFormID() const { return formID; }
    bool IsGroup() const { return (formFlags >> 6) & 1; }
    bool CanRepeatChildren() const { return ((~(m_Data.flags >> 11)) & 1) != 0; }
    void ClearChildInfoSaidData();
};

// src: PC_PDB_2019 0x140621210
void TESTopicInfo::ClearChildInfoSaidData() {
    if (IsGroup()) {
        BSAutoWriteLock lock(&DAT_1459db510);
        InfoIDArray* parray;
        if (DAT_143717a70.GetAt(this, parray)) {
            DAT_143717a70.RemoveAt(this);
            delete parray;
        }
    }
}
}   // namespace f4m_140621210

// @f4 0x1406213b0
// TESTopicInfo::SetHasPlayerHeardAlready   testopicinfo.cpp:1955
namespace f4m_1406213c0 {
struct Cls_1406213c0 {
    void* vtable;
    uint8_t unk08[0x3C];
    uint16_t flags44;
};

extern "C" void TESTopicInfo_SetHasPlayerHeardAlready(Cls_1406213c0* self, bool enable)
{
    void** vt = *reinterpret_cast<void***>(self);
    if (enable) {
        reinterpret_cast<void(__fastcall*)(Cls_1406213c0*, uint32_t)>(vt[0x68 / 8])(self, 0x40000000U);
        self->flags44 |= 0x4000U;
    } else {
        reinterpret_cast<void(__fastcall*)(Cls_1406213c0*, uint32_t)>(vt[0x70 / 8])(self, 0x40000000U);
        self->flags44 &= 0xBFFFU;
    }
}
}   // namespace f4m_1406213c0

// @f4 0x1406213f0
// TESTopicInfo::GetParentInfoGroup   testopicinfo.cpp:122
namespace f4m_140621400 {
struct BSReadWriteLock;
extern BSReadWriteLock DAT_1459db510;
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSCRC32_GenerateCRC(uint32_t& crc, const void* key, uint32_t seed);

struct MapEntry {
    const void* key;
    void* value;
    MapEntry* next;
};

extern uint32_t DAT_143717bc4;
extern MapEntry* DAT_143717bd0;
extern MapEntry* DAT_143717be0;
// Lookup result: the matching entry, or null.
struct MapIterator {
    MapEntry* entry;
    MapIterator(MapEntry* e) : entry(e) {}
};
inline MapIterator FindEntry(const void* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    MapEntry* found = 0;
    if (DAT_143717be0) {
        MapEntry* e = &DAT_143717be0[hash & (DAT_143717bc4 - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != DAT_143717bd0);
        }
    }
    return MapIterator(found);
}
// Returns the value mapped to key in the global lock-guarded map, or null.
void* TESTopicInfo_GetParentInfoGroup(const void* key)
{
    const void* lookup = key;
    BSReadWriteLock_LockForRead(&DAT_1459db510);
    void* result = 0;
    MapIterator it = FindEntry(lookup);
    if (it.entry)
        result = it.entry->value;
    BSReadWriteLock_UnlockRead(&DAT_1459db510);
    return result;
}
}   // namespace f4m_140621400

// @f4 0x140621490
// TESTopicInfo::SetParentInfoGroup   testopicinfo.cpp:135
namespace f4m_1406214a0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

class TESTopicInfo;


// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, TESTopicInfo*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, TESTopicInfo*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db510;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<OverrideTraits> DAT_143717bc0;        // TESTopicInfo -> parent info group

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetParentInfoGroup(TESTopicInfo* apGroup);
};

// src: PC_PDB_2019 0x1406214a0
void TESTopicInfo::SetParentInfoGroup(TESTopicInfo* apGroup)
{
    DAT_1459db510.LockForWrite();
    if (apGroup)
        DAT_143717bc0.SetAt(this, apGroup);
    else
        DAT_143717bc0.Remove(this);
    DAT_1459db510.UnlockWrite();
}
}   // namespace f4m_1406214a0

// @f4 0x140621610
// TESTopicInfo::GetOverrideFilename   testopicinfo.cpp:147
namespace f4m_140621620 {
class BSFixedString
{
public:
    void BSFixedString_ctor();
    void BSFixedString_dtor();
    BSFixedString& BSFixedString_op_assign(const BSFixedString& rhs);
    unsigned int BSFixedString_QLength() const;
    const char* BSFixedString_QString() const;
    const char* data;
};

class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
    volatile unsigned int uiWriterThread;
    volatile long iLock;
};

void BSCRC32_GenerateCRC(unsigned int& crc, unsigned __int64 key, unsigned int seed);

class TESTopicInfo;

struct OverrideEntry
{
    const TESTopicInfo* key;
    BSFixedString value;
    OverrideEntry* next;
};

extern BSReadWriteLock DAT_1459db510;
extern unsigned int DAT_143717bf4;
extern OverrideEntry* DAT_143717c00;
extern OverrideEntry* DAT_143717c10;

__forceinline OverrideEntry* FindEntry(const TESTopicInfo* const& key)
{
    unsigned int crc;
    BSCRC32_GenerateCRC(crc, (unsigned __int64)key, 0);
    OverrideEntry* pResult = 0;
    if (DAT_143717c10)
    {
        OverrideEntry* e = &DAT_143717c10[crc & (DAT_143717bf4 - 1)];
        if (e && e->next != pResult)
        {
            do
            {
                if (e->key == key)
                {
                    pResult = e;
                    break;
                }
                e = e->next;
            } while (e && e != DAT_143717c00);
        }
    }
    return pResult;
}

__forceinline bool GetAt(const TESTopicInfo* const& key, BSFixedString& value)
{
    OverrideEntry* pEntry = FindEntry(key);
    bool bResult = pEntry != 0;
    if (bResult)
        value.BSFixedString_op_assign(pEntry->value);
    return bResult;
}

class TESTopicInfo
{
public:
    const char* GetOverrideFilename() const;
    unsigned char pad[0x50];
};

// src: PC_PDB_2019 0x140621620
const char* TESTopicInfo::GetOverrideFilename() const
{
    DAT_1459db510.BSReadWriteLock_LockForRead();
    const char* filename = 0;
    BSFixedString str;
    str.BSFixedString_ctor();
    if (GetAt(this, str))
    {
        if (str.BSFixedString_QLength())
            filename = str.BSFixedString_QString();
    }
    str.BSFixedString_dtor();
    DAT_1459db510.BSReadWriteLock_UnlockRead();
    return filename;
}
}   // namespace f4m_140621620

// @f4 0x140621700
// TESTopicInfo::SetOverrideFilename   testopicinfo.cpp:161
namespace f4m_140621710 {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_143717bf0[];
extern unsigned char DAT_1459db510[];
extern void* DAT_143717c10;
void* BSTScatterTableKernel_ConditionalRemoveAt_2(void*, void*, int, void*, void*);
unsigned char BSTScatterTableKernel_SetAt(void*, void*, int, void*, void*, void*);
void* BSTScatterTableBase_Rehash(void*);
void* BSCRC32_GenerateCRC(void*, void*, int);
void* BSReadWriteLock_LockForWrite(void*, void*);
void BSReadWriteLock_UnlockWrite(void*);
void* BSFixedString_ctor_2(void*, void*);
void* BSFixedString_dtor(void*);

void TESTopicInfo_SetOverrideFilename(void* apThis, Object* apFilename)
{
    BSReadWriteLock_LockForWrite(DAT_1459db510, apFilename);
    {
        unsigned char tmp[16];
        void* tmp2;
        int tmp3;
        char tmp4;
        if (apFilename != 0 && apFilename->m0 != 0)
        {
            tmp2 = apThis;
            void* result2 = BSFixedString_ctor_2(tmp, apFilename);
            BSCRC32_GenerateCRC(&tmp3, apThis, 0);
            int value4 = tmp3;
            unsigned char result4 = BSTScatterTableKernel_SetAt(DAT_143717bf0, DAT_143717c10, tmp3, &tmp2, result2, &tmp4);
            if (result4 == 0)
            {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash(DAT_143717bf0);
                    result6 = BSTScatterTableKernel_SetAt(DAT_143717bf0, DAT_143717c10, value4, &tmp2, result2, &tmp4);
                } while (result6 == 0);
            }
            BSFixedString_dtor(tmp);
        }
        else
        {
            tmp2 = apThis;
            BSCRC32_GenerateCRC(&tmp3, apThis, 0);
            BSTScatterTableKernel_ConditionalRemoveAt_2(DAT_143717bf0, DAT_143717c10, tmp3, &tmp2, &tmp4);
        }
    }
    BSReadWriteLock_UnlockWrite(DAT_1459db510);
}
}   // namespace f4m_140621710

// @f4 0x1406218d0
// TESTopicInfo::SetForcedAlias   testopicinfo.cpp:185
namespace f4m_1406218e0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};



// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db510;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<OverrideTraits> DAT_143717c20;        // TESTopicInfo -> forced alias

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetForcedAlias(uint32_t auiAliasID);
};

// src: PC_PDB_2019 0x1406218e0
void TESTopicInfo::SetForcedAlias(uint32_t auiAliasID)
{
    DAT_1459db510.LockForWrite();
    if (auiAliasID == (uint32_t)-1)
        DAT_143717c20.Remove(this);
    else
        DAT_143717c20.SetAt(this, auiAliasID);
    DAT_1459db510.UnlockWrite();
}
}   // namespace f4m_1406218e0

// @f4 0x140621af0
// TESTopicInfo::SetChallengeLevel   testopicinfo.cpp:208
namespace f4m_140621b00 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// src: PC_PDB_2019
enum CHARISMA_CHALLENGE_DIFFICULTY
{
};



// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, CHARISMA_CHALLENGE_DIFFICULTY, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, CHARISMA_CHALLENGE_DIFFICULTY,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db510;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<OverrideTraits> DAT_143717c50;        // TESTopicInfo -> challenge level

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetChallengeLevel(CHARISMA_CHALLENGE_DIFFICULTY aueLevel);
};

// src: PC_PDB_2019 0x140621b00
void TESTopicInfo::SetChallengeLevel(CHARISMA_CHALLENGE_DIFFICULTY aueLevel)
{
    DAT_1459db510.LockForWrite();
    if (aueLevel == 0)
        DAT_143717c50.Remove(this);
    else
        DAT_143717c50.SetAt(this, aueLevel);
    DAT_1459db510.UnlockWrite();
}
}   // namespace f4m_140621b00

// @f4 0x140621c70
// TESTopicInfo::IsRepeatableSpeechChallenge   testopicinfo.cpp:219
namespace f4m_140621c80 {
// Returns the current state value.  src: reasoned name
extern "C" int TESTopicInfo_GetChallengeLevel(void);

// Reports whether the state value is in the small range.
// src: reasoned name
bool TESTopicInfo_IsRepeatableSpeechChallenge()
{
    int result = TESTopicInfo_GetChallengeLevel();
    bool flag = false;
    switch (result)
    {
    case 5:
    case 6:
    case 7:
        flag = true;
        break;
    }
    return flag;
}
}   // namespace f4m_140621c80

// @f4 0x140621d40
// TESTopicInfo::SetSuccessLevel   testopicinfo.cpp:248
namespace f4m_140621d50 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// src: PC_PDB_2019
enum CHARISMA_CHALLENGE_DIFFICULTY
{
};

// src: PC_PDB_2019
enum CHARISMA_CHALLENGE_SUCCESS
{
};



// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, CHARISMA_CHALLENGE_SUCCESS, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, CHARISMA_CHALLENGE_SUCCESS,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db510;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<OverrideTraits> DAT_143717b90;        // TESTopicInfo -> speech challenge success level

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void AddRepeatableSpeechChallengeTopicInfo(const TESTopicInfo* apInfo);
};

extern PlayerCharacter* pPlayer;  // the player

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetSuccessLevel(CHARISMA_CHALLENGE_SUCCESS aueLevel);
    CHARISMA_CHALLENGE_DIFFICULTY GetChallengeLevel() const;
};

// src: PC_PDB_2019 0x140621d50
void TESTopicInfo::SetSuccessLevel(CHARISMA_CHALLENGE_SUCCESS aueLevel)
{
    DAT_1459db510.LockForWrite();
    if (aueLevel == -1) {
        DAT_143717b90.Remove(this);
    } else {
        switch (GetChallengeLevel()) {
        case 5:
        case 6:
        case 7:
            pPlayer->AddRepeatableSpeechChallengeTopicInfo(this);
            break;
        }
        DAT_143717b90.SetAt(this, aueLevel);
    }
    DAT_1459db510.UnlockWrite();
}
}   // namespace f4m_140621d50

// @f4 0x140621fe0
// TESTopicInfo::SetPrompt   testopicinfo.cpp:290
namespace f4m_140621ff0 {
// Globals used by TESTopicInfo::SetPrompt. // src: PDB 1.10.155
extern "C" unsigned char DAT_143717aa0[];
extern "C" unsigned __int64 DAT_143717ac0;
extern "C" unsigned char DAT_1459db510[];

// BSReadWriteLock::LockForWrite / UnlockWrite.
void __fastcall BSReadWriteLock_LockForWrite(void* lock);
void __fastcall BSReadWriteLock_UnlockWrite(void* lock);

// BGSLocalizedString construction and fixed-string destruction.
struct BGSLocalizedString
{
    const void* StringData;
};
BGSLocalizedString* __fastcall BGSLocalizedString_ctor(BGSLocalizedString* dst, const char* src);
void __fastcall BSFixedStringCS_dtor(const void* str);

// BSCRC32::GenerateCRC writes the CRC of the key into the first argument.
void __fastcall BSCRC32_GenerateCRC(unsigned int* crc, unsigned __int64 key, unsigned int seed);

// Scatter-table operations on the all-prompts map.
struct NoOpPreviousValueFunctor
{
};
struct AlwaysMatchFunctor
{
};
char __fastcall BSTScatterTableKernel_SetAt_2(void* base, void* table, unsigned int crc,
                              const void** key, const BGSLocalizedString* value,
                              NoOpPreviousValueFunctor* previous);
void __fastcall BSTScatterTableBase_Rehash_2(void* base);
void __fastcall BSTScatterTableKernel_ConditionalRemoveAt(void* base, void* table, unsigned int crc,
                              const void** key, AlwaysMatchFunctor* match);

// TESTopicInfo::SetPrompt // src: PDB 1.10.155
void __fastcall TESTopicInfo_SetPrompt(void* thisPtr, const char* apPrompt)
{
    BSReadWriteLock_LockForWrite(DAT_1459db510);

    if (apPrompt != nullptr && *apPrompt != 0)
    {
        BGSLocalizedString value;
        const void* key = thisPtr;
        BGSLocalizedString* storedValue = BGSLocalizedString_ctor(&value, apPrompt);
        unsigned int crc;
        BSCRC32_GenerateCRC(&crc, (unsigned __int64)thisPtr, 0);
        unsigned int hashedCrc = crc;

        NoOpPreviousValueFunctor previous;
        while (!BSTScatterTableKernel_SetAt_2(DAT_143717aa0, (void*)DAT_143717ac0, hashedCrc,
                              &key, storedValue, &previous))
        {
            BSTScatterTableBase_Rehash_2(DAT_143717aa0);
        }

        BSFixedStringCS_dtor(&value.StringData);
    }
    else
    {
        const void* key = thisPtr;
        unsigned int crc;
        BSCRC32_GenerateCRC(&crc, (unsigned __int64)thisPtr, 0);

        AlwaysMatchFunctor match;
        BSTScatterTableKernel_ConditionalRemoveAt(DAT_143717aa0, (void*)DAT_143717ac0, crc, &key, &match);
    }

    BSReadWriteLock_UnlockWrite(DAT_1459db510);
}
}   // namespace f4m_140621ff0

// @f4 0x140622110
// TESTopicInfo::HasPrompt   testopicinfo.cpp:305
namespace f4m_140622120 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint8_t padc[0x4];
    Entry* next;
};

extern unsigned char DAT_1459db510[];
extern Entry* DAT_143717ac0;
extern uint32_t DAT_143717aa4;
extern Entry* DAT_143717ab0;

extern "C" void BSReadWriteLock_LockForRead(void*);
extern "C" void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);
extern "C" void BSReadWriteLock_UnlockRead(void*);
extern "C" uint64_t TESTopicInfo_GetParentInfoGroup(uint64_t);
extern "C" bool TESTopicInfo_HasPrompt(uint64_t);

struct Owner {
    bool Lookup() const;
};

bool Owner::Lookup() const
{
    uint64_t key = (uint64_t)this;
    BSReadWriteLock_LockForRead(DAT_1459db510);

    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);

    Entry* found = 0;
    Entry* table = DAT_143717ac0;
    if (table) {
        Entry* e = table + (uint64_t)((DAT_143717aa4 - 1) & hash);
        if (e && e->next) {
            Entry* sentinel = DAT_143717ab0;
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }

    bool result = found != 0;
    if (!result) {
        uint64_t parent = TESTopicInfo_GetParentInfoGroup(key);
        if (parent) {
            result = TESTopicInfo_HasPrompt(parent);
        }
    }

    BSReadWriteLock_UnlockRead(DAT_1459db510);
    return result;
}
}   // namespace f4m_140622120

// @f4 0x140622270
// TESTopicInfo::SetSpeaker   testopicinfo.cpp:339
namespace f4m_140622280 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

class TESActorBase;


// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, TESActorBase*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, TESActorBase*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db510;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<OverrideTraits> DAT_143717ad0;        // TESTopicInfo -> speaker

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetSpeaker(TESActorBase* apActor);
};

// src: PC_PDB_2019 0x140622280
void TESTopicInfo::SetSpeaker(TESActorBase* apActor)
{
    DAT_1459db510.LockForWrite();
    if (!apActor)
        DAT_143717ad0.Remove(this);
    else
        DAT_143717ad0.SetAt(this, apActor);
    DAT_1459db510.UnlockWrite();
}
}   // namespace f4m_140622280

// @f4 0x140622490
// TESTopicInfo::SetGreetDistance   testopicinfo.cpp:368
namespace f4m_1406224a0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};



// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db510;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<OverrideTraits> DAT_143717b30;        // TESTopicInfo -> greet distance

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetGreetDistance(uint32_t auiDistance);
};

// src: PC_PDB_2019 0x1406224a0
void TESTopicInfo::SetGreetDistance(uint32_t auiDistance)
{
    DAT_1459db510.LockForWrite();
    if (auiDistance == 0)
        DAT_143717b30.Remove(this);
    else
        DAT_143717b30.SetAt(this, auiDistance);
    DAT_1459db510.UnlockWrite();
}
}   // namespace f4m_1406224a0

// @f4 0x140622610
// TESTopicInfo::GetScene   testopicinfo.cpp:383
namespace f4m_140622620 {
class BGSScene;
class TESTopicInfo;

struct BSReadWriteLock {
    uint64_t pad;
};

extern void BSCRC32_GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

extern BSReadWriteLock DAT_1459db510;

struct SceneData {
    BGSScene* scene;
    uint64_t phaseInfo;
};

struct SceneMapEntry {
    const TESTopicInfo* key;
    SceneData value;
    SceneMapEntry* next;
};

struct SceneMap {
    uint32_t pad0;
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    SceneMapEntry* sentinel;
    void* allocator;
    SceneMapEntry* entries;

    SceneMapEntry* FindEntry(const TESTopicInfo* const& key) const {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) return nullptr;
        SceneMapEntry* entry = &entries[hash & (size - 1)];
        if (!entry || !entry->next) return nullptr;
        SceneMapEntry* found = nullptr;
        do {
            if (entry->key == key) { found = entry; break; }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return found;
    }

    bool FindAt(const TESTopicInfo* const& key, SceneData& outValue) const {
        SceneMapEntry* found = FindEntry(key);
        if (found) { outValue = found->value; return true; }
        return false;
    }
};

extern SceneMap DAT_143717b00;

class TESTopicInfo {
public:
    uint8_t pad[80];
    // src: PC_PDB_2019 0x140622620
    BGSScene* GetScene() const;
};

BGSScene* TESTopicInfo::GetScene() const {
    BSReadWriteLock_LockForRead(&DAT_1459db510);
    SceneData scenedata;
    scenedata.scene = nullptr;
    const TESTopicInfo* self = this;
    DAT_143717b00.FindAt(self, scenedata);
    BSReadWriteLock_UnlockRead(&DAT_1459db510);
    return scenedata.scene;
}
}   // namespace f4m_140622620

// @f4 0x1406226c0
// TESTopicInfo::GetSceneStartPhaseIndex   testopicinfo.cpp:397
namespace f4m_1406226d0 {
class BGSScene;

class TESTopicInfo {
public:
    unsigned int GetSceneStartPhaseIndex() const;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int initial);
}

struct TOPIC_INFO_SCENEDATA {
    BGSScene* scene;
    unsigned int phaseIndex;
};

template <class Key, class Value> class BSTScatterTableBase {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* FindEntry(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindEntry(entries, hash, key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    unsigned int bookkeeping;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* terminator;
    Entry* endEntry;
    Entry* entries;
};

extern BSReadWriteLock DAT_1459db510;
extern BSTScatterTableBase<const TESTopicInfo*, TOPIC_INFO_SCENEDATA> DAT_143717b00;

// src: PC_PDB_2019 0x1406226d0
unsigned int TESTopicInfo::GetSceneStartPhaseIndex() const
{
    DAT_1459db510.LockForRead();
    TOPIC_INFO_SCENEDATA scenedata;
    scenedata.phaseIndex = 0;
    DAT_143717b00.GetAt(this, scenedata);
    DAT_1459db510.UnlockRead();
    return scenedata.phaseIndex;
}
}   // namespace f4m_1406226d0

// @f4 0x140622770
// TESTopicInfo::SetScene   testopicinfo.cpp:411
namespace f4m_140622780 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};



// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;
class BGSScene;

// src: PC_PDB_2019 (layout from the code)
struct TOPIC_INFO_SCENEDATA
{
    BGSScene* pScene;           // 00
    uint32_t uiPhaseIndex;      // 08
};

typedef BSTScatterTableTraits<const TESTopicInfo*, TOPIC_INFO_SCENEDATA, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, TOPIC_INFO_SCENEDATA,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    SceneDataTraits;

extern BSReadWriteLock DAT_1459db510;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<SceneDataTraits> DAT_143717b00;       // TESTopicInfo -> scene data

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetScene(BGSScene* apScene);
};

// src: PC_PDB_2019 0x140622780
void TESTopicInfo::SetScene(BGSScene* apScene)
{
    DAT_1459db510.LockForWrite();
    if (!apScene) {
        DAT_143717b00.Remove(this);
    } else {
        TOPIC_INFO_SCENEDATA scenedata;
        scenedata.uiPhaseIndex = 0;
        DAT_143717b00.GetAt(this, scenedata);
        scenedata.pScene = apScene;
        DAT_143717b00.SetAt(this, scenedata);
    }
    DAT_1459db510.UnlockWrite();
}
}   // namespace f4m_140622780

// @f4 0x140622960
// TESTopicInfo::SetSceneStartPhase   testopicinfo.cpp:433
namespace f4m_140622970 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};



// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;
class BGSScene;

// src: PC_PDB_2019 (layout from the code)
struct TOPIC_INFO_SCENEDATA
{
    BGSScene* pScene;           // 00
    uint32_t uiPhaseIndex;      // 08
};

typedef BSTScatterTableTraits<const TESTopicInfo*, TOPIC_INFO_SCENEDATA, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, TOPIC_INFO_SCENEDATA,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    SceneDataTraits;

extern BSReadWriteLock DAT_1459db510;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<SceneDataTraits> DAT_143717b00;       // TESTopicInfo -> scene data

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetSceneStartPhase(BGSScene* apScene, const char* acName, uint32_t auiIndex);
};

// src: PC_PDB_2019 0x140622970
void TESTopicInfo::SetSceneStartPhase(BGSScene* apScene, const char* acName, uint32_t auiIndex)
{
    DAT_1459db510.LockForWrite();
    TOPIC_INFO_SCENEDATA scenedata;
    DAT_143717b00.GetAt(this, scenedata);
    scenedata.pScene = apScene;
    scenedata.uiPhaseIndex = auiIndex;
    DAT_143717b00.SetAt(this, scenedata);
    DAT_1459db510.UnlockWrite();
}
}   // namespace f4m_140622970

// @f4 0x140622aa0
// TESTopicInfo::SetScenePhaseIndex   testopicinfo.cpp:452
namespace f4m_140622ab0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};



// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;
class BGSScene;

// src: PC_PDB_2019 (layout from the code)
struct TOPIC_INFO_SCENEDATA
{
    TOPIC_INFO_SCENEDATA() : pScene(0) {}

    BGSScene* pScene;           // 00
    uint32_t uiPhaseIndex;      // 08
};

typedef BSTScatterTableTraits<const TESTopicInfo*, TOPIC_INFO_SCENEDATA, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, TOPIC_INFO_SCENEDATA,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    SceneDataTraits;

extern BSReadWriteLock DAT_1459db510;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<SceneDataTraits> DAT_143717b00;       // TESTopicInfo -> scene data

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetScenePhaseIndex(uint32_t auiIndex);
};

// src: PC_PDB_2019 0x140622ab0
void TESTopicInfo::SetScenePhaseIndex(uint32_t auiIndex)
{
    DAT_1459db510.LockForWrite();
    TOPIC_INFO_SCENEDATA scenedata;
    DAT_143717b00.GetAt(this, scenedata);
    scenedata.uiPhaseIndex = auiIndex;
    DAT_143717b00.SetAt(this, scenedata);
    DAT_1459db510.UnlockWrite();
}
}   // namespace f4m_140622ab0

// @f4 0x140622be0
// TESTopicInfo::GetSoundOutputModel   testopicinfo.cpp:1609
namespace f4m_140622bf0 {
struct G2BF0Form;

// One entry of the global form map (24 bytes): its form, value and chain link.
struct G2BF0Entry {
    const G2BF0Form* key;   // 00
    void* value;            // 08
    G2BF0Entry* next;       // 10
};

// A form as this lookup reads it: its base form at +0x30 and flags at +0x44.
struct G2BF0Form {
    char unk00[0x30];       // 00
    G2BF0Form* base;        // 30
    char unk38[0x0C];       // 38
    uint16_t flags;         // 44 (bit 13: has an entry)
};

extern uint32_t DAT_143717c84;    // the map's capacity
extern G2BF0Entry* DAT_143717c90; // the map's sentinel
extern G2BF0Entry* DAT_143717ca0; // the map's entries

void BSCRC32_GenerateCRC(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

inline bool G2BF0Bit(uint16_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// The entry filed under a form, or NULL.
__forceinline G2BF0Entry* G2BF0Find(G2BF0Form* const& key)
{
    G2BF0Entry* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    G2BF0Entry* entries = DAT_143717ca0;
    if (entries) {
        G2BF0Entry* entry = &entries[hash & (DAT_143717c84 - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != DAT_143717c90);
        }
    }
    return found;
}

// src: reasoned name (a form's filed value; the real name is not known yet).
// The value filed for the form when it has one, else the one filed for its base form, else NULL.
void* TESTopicInfo_GetSoundOutputModel(G2BF0Form* form)
{
    void* value = NULL;
    if (G2BF0Bit(form->flags, 13)) {
        G2BF0Entry* entry = G2BF0Find(form);
        if (entry) {
            value = entry->value;
        }
    } else if (form->base && G2BF0Bit(form->base->flags, 13)) {
        G2BF0Entry* entry = G2BF0Find(form->base);
        if (entry) {
            value = entry->value;
        }
    }
    return value;
}
}   // namespace f4m_140622bf0

// @f4 0x140622d20
// TESTopicInfo::SetSoundOutputModel   testopicinfo.cpp:1632
namespace f4m_140622d30 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

class BGSSoundOutput;


// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, BGSSoundOutput*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, BGSSoundOutput*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> DAT_143717c80;        // topic info -> sound output model

// src: PC_PDB_2019 (TOPIC_INFO_DATA; the flag word at +0)
struct TOPIC_INFO_DATA
{
    uint16_t usFlags;           // 00
};

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetSoundOutputModel(BGSSoundOutput* apOutputModel);

    uint8_t pad00[0x44];
    TOPIC_INFO_DATA m_Data;     // 44
};

// src: PC_PDB_2019 0x140622d30
void TESTopicInfo::SetSoundOutputModel(BGSSoundOutput* apOutputModel)
{
    const bool bhasModel = apOutputModel != 0;
    if (bhasModel)
        DAT_143717c80.SetAt(this, apOutputModel);
    else
        DAT_143717c80.Remove(this);
    if (bhasModel)
        m_Data.usFlags |= 0x2000;
    else
        m_Data.usFlags &= ~0x2000;
}
}   // namespace f4m_140622d30

// @f4 0x140622eb0
// TESTopicInfo::GetQuestStages   testopicinfo.cpp:1656
namespace f4m_140622ec0 {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern const unsigned short TESQuestStage_usInvalidStageIndexC; // the "no stage" value (0xffff)

// Scatter-table hash map keyed by pointer (24-byte entries: key, value, next; a sentinel marks the chain end).
template <class Key, class Value> class BSTHashMap
{
public:
	struct Entry
	{
		Key key;
		Value value;
		Entry* pNext;
	};

	Entry* Find(const Key& arKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
		if (!pEntries)
			return 0;
		Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
		if (!pEntry || !pEntry->pNext)
			return 0;
		Entry* pResult = 0;
		do
		{
			if (pEntry->key == arKey)
			{
				pResult = pEntry;
				break;
			}
			pEntry = pEntry->pNext;
		} while (pEntry && pEntry != pSentinel);
		return pResult;
	}

	bool GetAt(const Key& arKey, Value& arValue) const
	{
		Entry* pEntry = Find(arKey);
		if (!pEntry)
			return false;
		arValue = pEntry->value;
		return true;
	}

	char pad00[0xc];
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	Entry* pSentinel;
	char pad20[0x8];
	Entry* pEntries;
};

class TESTopicInfo
{
public:
	struct QuestStageData
	{
		unsigned short usBeginStage;
		unsigned short usEndStage;
	};

	void GetQuestStages(unsigned short& arusBeginStage, unsigned short& arusEndStage) const;
};

extern BSTHashMap<const TESTopicInfo*, TESTopicInfo::QuestStageData> DAT_143717b58; // scene -> quest stage range

// src: PC_PDB_2019 0x140622ec0
void TESTopicInfo::GetQuestStages(unsigned short& arusBeginStage, unsigned short& arusEndStage) const
{
	QuestStageData kstageData;
	kstageData.usBeginStage = TESQuestStage_usInvalidStageIndexC;
	kstageData.usEndStage = TESQuestStage_usInvalidStageIndexC;
	DAT_143717b58.GetAt(this, kstageData);
	arusBeginStage = kstageData.usBeginStage;
	arusEndStage = kstageData.usEndStage;
}
}   // namespace f4m_140622ec0

// @f4 0x140622f70
// TESTopicInfo::SetQuestStages   testopicinfo.cpp:1672
namespace f4m_140622f80 {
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
    uint64_t gap;
    HashEntry* entries;
};

struct KeyPair
{
    uint16_t first;
    uint16_t second;
};

extern HashTable DAT_143717b60;
extern uint16_t TESQuestStage_usInvalidStageIndexC;

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_3(HashTable* table, HashEntry* entries, uint32_t hash, uint64_t* key, KeyPair* pair, uint8_t* result);
extern void BSTScatterTableBase_Rehash_3(HashTable* table);

// Removes the entry for a key from a chained hash table when both values equal the default, otherwise inserts it.
void TESTopicInfo_SetQuestStages(uint64_t key, uint16_t first, uint16_t second)
{
    if (first == TESQuestStage_usInvalidStageIndexC && second == TESQuestStage_usInvalidStageIndexC) {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        HashEntry* entries = DAT_143717b60.entries;
        if (entries) {
            HashEntry* entry = &entries[hash & (DAT_143717b60.capacity - 1)];
            if (entry->next) {
                HashEntry* previous = 0;
                do {
                    if (entry->key == key) {
                        HashEntry* next = entry->next;
                        if (next == DAT_143717b60.chainEnd) {
                            if (previous)
                                previous->next = DAT_143717b60.chainEnd;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = 0;
                        }
                        ++DAT_143717b60.freeCount;
                        return;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != DAT_143717b60.chainEnd);
            }
        }
    } else {
        uint64_t keyCopy = key;
        KeyPair pair;
        pair.first = first;
        pair.second = second;
        uint32_t hash;
        uint8_t result;
        BSCRC32_GenerateCRC(&hash, key, 0);
        uint32_t hashCopy = hash;
        if (!BSTScatterTableKernel_SetAt_3(&DAT_143717b60, DAT_143717b60.entries, hashCopy, &keyCopy, &pair, &result)) {
            do {
                BSTScatterTableBase_Rehash_3(&DAT_143717b60);
            } while (!BSTScatterTableKernel_SetAt_3(&DAT_143717b60, DAT_143717b60.entries, hashCopy, &keyCopy, &pair, &result));
        }
    }
}
}   // namespace f4m_140622f80

// @f4 0x1406230f0
// TESTopicInfo::CloneResponseList   testopicinfo.cpp:1758
namespace f4m_140623100 {
uint64_t ResponseListWrapper_CopyResponseList(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t TESTopicInfo_GetResponseList(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t TESTopicInfo_CloneResponseList(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value1 == 0)) {
        return TESTopicInfo_GetResponseList(value1, arg2, arg3, arg4);
    }
    if (!(arg2 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
        return ResponseListWrapper_CopyResponseList(arg2, value2, arg3, arg4);
    }
    return arg2;
}
}   // namespace f4m_140623100

// @f4 0x140623120
// TESTopicInfo::CheckCondition   testopicinfo.cpp:1574
namespace f4m_140623130 {
// Reasoned: TESTopicInfo_CheckCondition with a scratch output it does not use.
struct FUN_140623130_Object
{
    void* TESTopicInfo_CheckCondition(uint32_t* scratch, void* a, void* b);
    void* TESTopicInfo_CheckCondition_2(void* a, void* b);
};

void* FUN_140623130_Object::TESTopicInfo_CheckCondition_2(void* a, void* b)
{
    uint32_t scratch;
    return TESTopicInfo_CheckCondition(&scratch, a, b);
}
}   // namespace f4m_140623130

// @f4 0x140623140
// TESTopicInfo::CheckCondition   testopicinfo.cpp:1581
namespace f4m_140623150 {
class TESForm
{
public:
    void* vtbl;
    char pad08[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    char pad1b[5];

    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};

class Actor : public TESObjectREFR
{
public:
    bool GetPlayerActivated();
};

class TESCondition
{
public:
    void* pHead;
    bool IsTrue(struct ConditionCheckParams& arParams) const;
};

class TESQuest : public TESForm
{
public:
    char pad20[0x190 - 0x20];
    TESCondition objDialogueConditions;
};

class TESTopic : public TESForm
{
public:
    char pad20[0x32 - 0x20];
    unsigned short usSubtype;
    char pad34[0x40 - 0x34];
    TESQuest* pOwnerQuest;
};

struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apQuest);

    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    TESQuest* pQuest;
    char pad18[0x64 - 0x18];
    bool bDispositionFailure;
    char pad65[0x70 - 0x65];
};

struct TOPIC_INFO_DATA
{
    unsigned short sFlags;
    unsigned short sResetHours;
    bool SayOnce() const { return ((sFlags >> 2) & 1) != 0; }
    bool PlayerActivated() const { return ((sFlags >> 3) & 1) != 0; }
};

class TESTopicInfo : public TESForm
{
public:
    TESTopic* pParentTopic;
    void* pResetGlobal;
    TESTopicInfo* pDataInfo;
    TESCondition objConditions;
    unsigned short iInfoIndex;
    unsigned char ucSubtitlePriority;
    bool bSaidOnce;
    TOPIC_INFO_DATA m_Data;

    bool CheckCondition(bool& abDispositionFailure, TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef);
};

// src: PC_PDB_2019 0x140623150
bool TESTopicInfo::CheckCondition(bool& abDispositionFailure, TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef)
{
    if (IsDeleted())
        return false;
    TOPIC_INFO_DATA& data = m_Data;
    if (data.SayOnce() && bSaidOnce)
        return false;
    Actor* pActor = apActionRef->cFormType == 0x41 ? static_cast<Actor*>(apActionRef) : 0;
    if (pActor && data.PlayerActivated() && !pActor->GetPlayerActivated())
        return false;

    bool bResult = false;
    ConditionCheckParams paramdata(apActionRef, apTargetRef, pParentTopic->pOwnerQuest);
    if (!paramdata.pQuest || pParentTopic->usSubtype == 0x11 || paramdata.pQuest->objDialogueConditions.IsTrue(paramdata))
        bResult = objConditions.IsTrue(paramdata);
    abDispositionFailure = paramdata.bDispositionFailure;
    return bResult;
}
}   // namespace f4m_140623150

// @f4 0x140623650
// TESTopicInfo::ResetSaidOnceFlags   testopicinfo.cpp:1998
namespace f4m_140623660 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned int);
	char pad08[0x3b];
	unsigned char u43;
};



void TESTopicInfo_ResetSaidOnceFlags(Object* apThis)
{
	apThis->u43 = 0;
	apThis->V14(0x80000000);
}
}   // namespace f4m_140623660

// @f4 0x140623950
// TESTopicInfo::SaveGameStaticData   testopicinfo.cpp:1185
namespace f4m_140623960 {
extern "C" void BGSSaveGameBuffer_SaveVariableSizedValue(void* self, uint32_t count);
extern "C" void BSTScatterTableBase_ForEachImpl(void* a, void* b);
extern "C" uint32_t DAT_143717b94;
extern "C" uint32_t DAT_143717b98;
extern "C" char DAT_143717b90;

extern "C" void TESTopicInfo_SaveGameStaticData(void* self)
{
    uint32_t count = DAT_143717b94 - DAT_143717b98;
    BGSSaveGameBuffer_SaveVariableSizedValue(self, count);
    void* p = &self;
    BSTScatterTableBase_ForEachImpl(&DAT_143717b90, &p);
}
}   // namespace f4m_140623960

// @f4 0x140623990
// TESTopicInfo::LoadGameStaticData   testopicinfo.cpp:1196
namespace f4m_1406239a0 {
// src: PC_PDB_2019 0x1406239a0

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

enum CHARISMA_CHALLENGE_SUCCESS {
    CHARISMA_CHALLENGE_SUCCESS_NONE = -1
};

class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSLoadGameBuffer {
public:
    unsigned int LoadVariableSizedValue();
    bool LoadFormID(unsigned int& arFormID);
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiEndianSize);
};

class TESTopicInfo : public TESForm {
public:
    static void LoadGameStaticData(BGSLoadGameBuffer* apLoadGameBuffer);
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) { return table + (hash & (size - 1)); }

    Entry* Find(Entry* table, unsigned int hash, const Key& key)
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    Entry* GetNewEntry(Entry* table)
    {
Entry* found = 0;
 if (freeCount) {
 do {
 --lastFree;
 lastFree &= size - 1;
 Entry* entry = &table[lastFree];
 if (entry->IsEmpty())
 found = entry;
 } while (!found);
 --freeCount;
 }
 return found;
    }

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry(table);
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAt(const typename Kernel::Key& key, typename Kernel::Value& value)
    {
        typename Kernel::Entry* entry = this->Find(this->entries, Traits::Hasher::Hash(key), key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V>
class BSTHashMap {
public:
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

extern BSTHashMap<const TESTopicInfo*, CHARISMA_CHALLENGE_SUCCESS> DAT_143717b88;

void TESTopicInfo::LoadGameStaticData(BGSLoadGameBuffer* apLoadGameBuffer)
{
    unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned int i = 0; i < uiCount; ++i) {
        unsigned int uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        const TESTopicInfo* pTopicInfo = dynamic_cast<TESTopicInfo*>(TESForm::GetFormByNumericID(uiFormID));
        CHARISMA_CHALLENGE_SUCCESS esuccess;
        apLoadGameBuffer->LoadDataEndian(&esuccess, 4, 4);
        DAT_143717b88.table.SetAt(pTopicInfo, esuccess);
    }
}
}   // namespace f4m_1406239a0

// @f4 0x140623bf0
// TESTopicInfo::RevertStaticData   testopicinfo.cpp:1206
namespace f4m_140623c00 {
// TESTopicInfo::RevertStaticData: on revert, empties the per-info charisma challenge results and frees the
// per-info lists of child infos said.

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

class TESTopicInfo;
enum CHARISMA_CHALLENGE_SUCCESS
{
};

namespace BSContainer
{
    template <class Key, class Value>
    class HashMapDeleter
    {
    public:
        void operator()(Key& arKey, Value& arValue) const { delete arValue; }
    };
}

// BSTScatterTableKernel<...CHARISMA_CHALLENGE_SUCCESS...>::NoOpFunctor (empty; no decorated name in the symbols).
void BSTScatterTableKernel_NoOpFunctor_6(const TESTopicInfo* const& arKey, const CHARISMA_CHALLENGE_SUCCESS& arValue);

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    friend class TESTopicInfo;

    // Destroy every entry and keep the storage.
    void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel_NoOpFunctor_6(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

private:
    template <class D>
    void KillTable(D& arDeleter, bool abFree);

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
template <class D>
void BSTScatterTableBase<Traits>::KillTable(D& arDeleter, bool abFree)
{
    if (pEntries)
    {
        entry_type* pEntry = pEntries;
        entry_type* pEnd = pEntries + uiCapacity;
        for (; pEntry < pEnd; ++pEntry)
        {
            if (pEntry->pNext)
            {
                arDeleter(pEntry->kKey, pEntry->kValue);
                pEntry->pNext = 0;
            }
        }
        if (abFree)
        {
            MemoryManager::Instance().Deallocate(pEntries, false);
            pEntries = 0;
            uiCapacity = 0;
        }
    }
    uiFree = uiCapacity;
    uiGood = uiCapacity;
}


typedef BSTScatterTableTraits<const TESTopicInfo*, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage> >, 8>
    ChildInfoSaidTraits;
typedef BSTScatterTableTraits<const TESTopicInfo*, CHARISMA_CHALLENGE_SUCCESS, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, CHARISMA_CHALLENGE_SUCCESS, BSTScatterTableDefaultKVStorage> >, 8>
    CharismaChallengeTraits;

extern BSTScatterTableBase<ChildInfoSaidTraits> DAT_143717a70;          // the child form IDs said, per info
extern BSTScatterTableBase<CharismaChallengeTraits> DAT_143717b90;      // the charisma challenge results, per info

class BGSLoadGameBuffer;

class TESTopicInfo
{
public:
    static void RevertStaticData(BGSLoadGameBuffer* apBuffer);
};

// src: PC_PDB_2019 0x140623c00
void TESTopicInfo::RevertStaticData(BGSLoadGameBuffer*)
{
    DAT_143717b90.Clear();
    BSContainer::HashMapDeleter<const TESTopicInfo*, BSTArray<unsigned int, BSTArrayHeapAllocator>*> kDeleter;
    DAT_143717a70.KillTable(kDeleter, true);
}
}   // namespace f4m_140623c00

// @f4 0x140623c90
// TESTopicInfo::LoadGame   testopicinfo.cpp:1160
namespace f4m_140623ca0 {
struct SaveReader
{
    const void* vtable;
    const void* data;
    uint64_t readState10;
    uint64_t readState18;
    uint32_t formatFlags;
    uint32_t position;
    uint32_t formId;
    uint32_t formType;
    uint64_t formState30;
    uint64_t formState38;
    uint32_t changeFlags;
};

struct TESTopicInfo
{
    typedef void (*VirtualFunction)();
    const VirtualFunction* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formRuntimeData;
    void* parentTopic;
    void* responses;
    void* conditions;
    void* responseData;
    uint16_t responseCount;
    uint8_t responseState;
    bool hasBeenSaid;
    uint16_t topicFlags;

    void AddChange(uint32_t change)
    {
        typedef void (*MarkChanged)(TESTopicInfo*, uint32_t);
        reinterpret_cast<MarkChanged>(vtable[13])(this, change);
    }

    void TESTopicInfo_LoadGame(SaveReader* reader);
};

void TESForm_LoadGame(TESTopicInfo* form, SaveReader* reader);

void TESTopicInfo::TESTopicInfo_LoadGame(SaveReader* reader)
{
    TESForm_LoadGame(this, reader);
    const uint32_t saidChange = 0x80000000u;
    const uint32_t flagsChange = 0x40000000u;
    if (reader->changeFlags & saidChange)
        hasBeenSaid = true;
    if ((static_cast<uint8_t>(reader->changeFlags >> 30) & uint8_t(1)) != 0)
    {
        AddChange(flagsChange);
        topicFlags |= uint16_t(0x4000);
    }
}
}   // namespace f4m_140623ca0

// @f4 0x140623cf0
// TESTopicInfo::Revert   testopicinfo.cpp:1172
namespace f4m_140623d00 {
struct Arg1;
class Object;

struct Arg1
{
	char pad00[0x44];
	unsigned int u44;
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned int);
	char pad08[0x3b];
	unsigned char u43;
	unsigned short u44;
};

void TESForm_Revert();

void TESTopicInfo_Revert(Object* apThis, Arg1* apArg1)
{
	TESForm_Revert();
	if ((apArg1->u44 & 0x80000000))
	{
	apThis->u43 = 0;
	}
	if (((unsigned char)(apArg1->u44 >> 0x1e) & 1))
	{
	apThis->V14(0x40000000);
	apThis->u44 = apThis->u44 & 0xbfff;
	}
}
}   // namespace f4m_140623d00

// @f4 0x140623d50
// TESTopicInfo::GetPlayerAddressDataForName   testopicinfo.cpp:2277
namespace f4m_140623d60 {
uint64_t FindPlayerAddressData();
uint64_t Actor_GetSex(uint64_t);
uint64_t BSFixedStringCS_op_shift_left(uint64_t, uint64_t);
uint64_t BSFixedString_op_shift_left(uint64_t, uint64_t);

extern uint64_t pPlayer;
extern uint64_t DAT_143717a40;
extern uint64_t DAT_143717a58;
extern uint64_t DAT_143717a10;
extern uint64_t DAT_143717a28;

uint8_t TESTopicInfo_GetPlayerAddressDataForName(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = FindPlayerAddressData();
    if (!(static_cast<uint8_t>(callResult1) != 0)) {
        const uint64_t value2 = pPlayer;
        const uint64_t callResult2 = Actor_GetSex(value2);
        if (!(static_cast<uint32_t>(callResult2) != 0)) {
            const uint64_t value4 = DAT_143717a10;
            const uint64_t callResult3 = BSFixedStringCS_op_shift_left(arg2, value4);
            const uint64_t value6 = DAT_143717a28;
            const uint64_t callResult4 = BSFixedString_op_shift_left(arg3, value6);
            return 0;
        }
        const uint64_t value4 = DAT_143717a40;
        const uint64_t callResult3 = BSFixedStringCS_op_shift_left(arg2, value4);
        const uint64_t value6 = DAT_143717a58;
        const uint64_t callResult4 = BSFixedString_op_shift_left(arg3, value6);
        return 0;
    }
    return 1;
}
}   // namespace f4m_140623d60

// @f4 0x140623de0
// TESTopicInfo::GetResponseList   testopicinfo.cpp:1772
namespace f4m_140623df0 {
struct Node
{
    uint8_t unknown000[0x30];
    Node* unknown030;
    uint8_t unknown038[0x10];
    void* unknown048;
};

void ResponseListWrapper_CopyResponseList(void*, void*);

void* TESTopicInfo_GetResponseList(Node* object, void* value)
{
    Node* next = object->unknown030;
    while (next != NULL)
    {
        object = next;
        next = next->unknown030;
    }
    if (value != NULL)
    {
        ResponseListWrapper_CopyResponseList(value, object->unknown048);
        return value;
    }
    return &object->unknown048;
}
}   // namespace f4m_140623df0

// @f4 0x140623e70
// <lambda_0d339d89b375194bc76d10e6973aa25a>::operator()   bgsbasealias.h:166
namespace f4m_140623e80 {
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
int lambda_0d339d89_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140623e80

// @f4 0x140623ea0
// <lambda_0d339d89b375194bc76d10e6973aa25a>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140623eb0 {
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
int lambda_0d339d89(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140623eb0

// @f4 0x140623ee0
// <lambda_fa85ed97625a1d3f668d599f648f1786>::operator()   testopicinfo.cpp:1190
namespace f4m_140623ef0 {
// The object that is configured by the two calls.  src: reasoned name
struct ConfigObject;

// An owner that holds the object pointer by pointer.  src: reasoned name
struct ConfigOwner {
    ConfigObject** object;  // +0x00
};

// The argument that supplies the first value.  src: reasoned name
struct ConfigArg {
    void* value;  // +0x00
};

// Stores a value on the object.  src: reasoned name
extern "C" void BGSSaveGameBuffer_SaveFormID(ConfigObject* object, void* value, uint32_t flags);

// Applies the second batch of settings to the object.  src: reasoned name
extern "C" void BGSSaveGameBuffer_SaveDataEndian(ConfigObject* object, void* value, uint32_t first, uint32_t second, uint32_t third);

// Configures the object owned by the slot.  src: reasoned name
int ConfigureObject(ConfigOwner* self, ConfigArg* arg, void* value)
{
    BGSSaveGameBuffer_SaveFormID(*self->object, arg->value, 0);
    BGSSaveGameBuffer_SaveDataEndian(*self->object, value, 4, 4, 0);
    return 1;
}
}   // namespace f4m_140623ef0

// @f4 0x140623fe0
// <lambda_ffc574ff1d714a038da7620627a01685>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140623ff0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ffc574ff_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140623ff0

// @f4 0x140624060
// <lambda_cbf5f4518fe6ee95155a863b831af0d0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140624070 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_cbf5f451_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140624070

// @f4 0x1406240f0
// <lambda_088e6daaf470c6cd64a817836609b9f6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140624100 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_088e6daa_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140624100

// @f4 0x140624110
// <lambda_088e6daaf470c6cd64a817836609b9f6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140624120 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_088e6daa(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140624120

// @f4 0x140624160
// <lambda_85a41eeeff7a417584ce020785100d39>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140624170 {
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

bool lambda_85a41eee_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140624170

// @f4 0x1406241b0
// <lambda_85a41eeeff7a417584ce020785100d39>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406241c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_85a41eee(ManagedObject* const& object)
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
}   // namespace f4m_1406241c0

// @f4 0x140624230
// BSCRC32::CRC<TESTopicInfo const *>   bscrc32.h:107
namespace f4m_140624240 {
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
}   // namespace f4m_140624240

// @f4 0x140624250
// BSCRC32::CRC<TESTopicInfo const *>   bscrc32.h:96
namespace f4m_140624260 {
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
}   // namespace f4m_140624260

// @f4 0x1406242b0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:606
namespace f4m_1406242c0 {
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
bool ScatterTable64_Remove_1406242c0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_1406242c0

// @f4 0x140624380
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:606
namespace f4m_140624390 {
// One slot of a scatter table whose key and value are 8 bytes each.
struct ScatterTableEntry
{
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next; // NULL when the slot is free, the table's sentinel at the end of a chain
};

// The part of the engine's scatter table (hash map) that does not depend on the allocator.
// Layout src: modding community (BSTScatterTable).
struct ScatterTableBase
{
    bool BSTScatterTableKernel_ConditionalRemoveAt_3(ScatterTableEntry* entries, uint32_t hash, const uint64_t& key);

    uint32_t                 pad00;
    uint32_t                 capacity; // a power of two
    uint32_t                 free;
    uint32_t                 good;
    const ScatterTableEntry* sentinel;
};

// Removes the entry with the given key from its chain; returns whether it was there.
bool ScatterTableBase::BSTScatterTableKernel_ConditionalRemoveAt_3(ScatterTableEntry* entries, uint32_t hash, const uint64_t& key)
{
    bool removed = false;
    if (entries)
    {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (entry->next)
        {
            ScatterTableEntry* previous = NULL;
            do
            {
                if (entry->key == key)
                {
                    ScatterTableEntry* next = entry->next;
                    removed = true;
                    if (next == sentinel)
                    {
                        if (previous)
                            previous->next = const_cast<ScatterTableEntry*>(sentinel);
                        entry->next = NULL;
                    }
                    else
                    {
                        entry->next = NULL;
                        memcpy_s(entry, sizeof(ScatterTableEntry), next, sizeof(ScatterTableEntry));
                        next->next = NULL;
                    }
                    ++free;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140624390

// @f4 0x140624450
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,B   bstscattertable.h:606
namespace f4m_140624460 {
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
bool ScatterTable64_Remove_140624460(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_140624460

// @f4 0x140624520
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:606
namespace f4m_140624530 {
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
bool ScatterTable64_Remove_140624530(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_140624530

// @f4 0x1406245f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:606
namespace f4m_140624600 {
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
bool ScatterTable64_Remove_140624600(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_140624600

// @f4 0x1406246c0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAll   bstscattertable.h:606
namespace f4m_1406246d0 {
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
bool ScatterTable64_Remove_1406246d0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_1406246d0

// @f4 0x140624790
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocato   bstscattertable.h:606
namespace f4m_1406247a0 {
struct ScatterTableEntry1406247a0
{
    uint64_t key;
    uint64_t value[2];
    ScatterTableEntry1406247a0* next;
};

struct ScatterTable1406247a0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1406247a0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_1406247a0(ScatterTable1406247a0* table, ScatterTableEntry1406247a0* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1406247a0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1406247a0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1406247a0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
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
}   // namespace f4m_1406247a0

// @f4 0x140624850
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:606
namespace f4m_140624860 {
// Entry value with an out-of-line destructor.  src: reasoned (layout from use)
struct ScatterTableValue140624860 { void* data; };
extern void BSFixedStringCS_dtor(ScatterTableValue140624860* value);

struct ScatterTableEntry140624860
{
    uint64_t key;
    ScatterTableValue140624860 value;
    ScatterTableEntry140624860* next;
};

struct ScatterTable140624860
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140624860* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_140624860(ScatterTable140624860* table, ScatterTableEntry140624860* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140624860* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140624860* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140624860* next = entry->next;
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
}   // namespace f4m_140624860

// @f4 0x140624950
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:606
namespace f4m_140624960 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry140624960
{
    uint64_t key;
    BSFixedString value;
    ScatterTableEntry140624960* next;
};

struct ScatterTable140624960
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140624960* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_140624960(ScatterTable140624960* table, ScatterTableEntry140624960* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140624960* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140624960* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140624960* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->value.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->value.~BSFixedString();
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
}   // namespace f4m_140624960

// @f4 0x140624a50
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTab   bstscattertable.h:606
namespace f4m_140624a60 {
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
bool ScatterTable64_Remove_140624a60(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_140624a60

// @f4 0x140624b20
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableH   bstscattertable.h:606
namespace f4m_140624b30 {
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
bool ScatterTable64_Remove_140624b30(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_140624b30

// @f4 0x140624c00
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHea   bstscattertable.h:1505
namespace f4m_140624c10 {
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

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveFormID_2(uint32_t formID, uint32_t flags);
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveFormID(TESForm* form, uint32_t flags);
    // BGSSaveGameBuffer::SaveDataEndian  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveDataEndian(void* data, uint32_t size, uint32_t elementSize, uint32_t flags);
};

// A dialogue line.  src: RTTI
class TESTopicInfo : public TESForm {
};

// The result of a speech challenge.  src: modding community (Buffout 4 PDB, name)
enum CHARISMA_CHALLENGE_SUCCESS {
    kCHARISMA_CHALLENGE_SUCCESS_NONE
};

// A hash table: topic infos to charisma challenge results.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ChallengeTable {
public:
    struct Entry {
        TESTopicInfo* key;
        CHARISMA_CHALLENGE_SUCCESS value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_fa85ed97625a1d3f668d599f648f1786_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_fa85ed97625a1d3f668d599f648f1786_: saves each topic info with its result (its type has no name in C++).
struct SaveChallenges {
    BSContainer::ForEachResult operator()(TESTopicInfo*& info, CHARISMA_CHALLENGE_SUCCESS& success)
    {
        buffer->BGSSaveGameBuffer_SaveFormID(info, 0);
        buffer->BGSSaveGameBuffer_SaveDataEndian(&success, 4, 4, 0);
        return BSContainer::kContinue;
    }

    BGSSaveGameBuffer*& buffer;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ChallengeTable::BSTScatterTableBase_ForEachImpl<SaveChallenges>(SaveChallenges& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140624c10

// @f4 0x140624cd0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:342
namespace f4m_140624ce0 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_140624ce0

// @f4 0x140624d40
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,B   bstscattertable.h:342
namespace f4m_140624d50 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_2(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_140624d50

// @f4 0x140624db0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:342
namespace f4m_140624dc0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_3(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_140624dc0

// @f4 0x140624e20
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:342
namespace f4m_140624e30 {
struct ScatterEntry
{
    const void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    uint32_t flags;
    const ScatterEntry* endOfChain;

    ScatterEntry* Find(ScatterEntry* entries, uint32_t hash, const void* const& key) const
    {
        ScatterEntry* result = 0;
        if (entries)
        {
            size_t slot = size_t(capacity - 1) & size_t(hash);
            ScatterEntry* entry = entries + slot;
            if (entry && entry->next)
            {
                const void* sought = key;
                do
                {
                    if (entry->key == sought)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return result;
    }
};

bool BSTScatterTableKernel_GetAt_4(const ScatterTable* table, ScatterEntry* entries, uint32_t hash,
                   const void* const& key, void*& value)
{
    ScatterEntry* entry = table->Find(entries, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_140624e30

// @f4 0x140624e90
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:342
namespace f4m_140624ea0 {
struct FUN_140624ea0_Entry {
    uint64_t key;
    uint64_t value;
    FUN_140624ea0_Entry* next;
};

struct FUN_140624ea0_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    FUN_140624ea0_Entry* sentinel;
};

// Looks the key up in its hash chain and copies the found value to the output; false when absent.
bool BSTScatterTableKernel_GetAt_5(FUN_140624ea0_Table* table, FUN_140624ea0_Entry* entries, uint32_t hash, const uint64_t* key, uint64_t* value)
{
    FUN_140624ea0_Entry* result = 0;
    if (entries) {
        FUN_140624ea0_Entry* entry = &entries[(table->capacity - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        *value = result->value;
    }
    return found;
}
}   // namespace f4m_140624ea0

// @f4 0x140624f00
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:342
namespace f4m_140624f10 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_140624f10
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_6(HashTableHeader_140624f10* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_140624f10

// @f4 0x140624f70
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAll   bstscattertable.h:342
namespace f4m_140624f80 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_7(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_140624f80

// @f4 0x140625050
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:342
namespace f4m_140625060 {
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
bool BSTScatterTableKernel_GetAt_8(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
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
}   // namespace f4m_140625060

// @f4 0x1406250c0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:342
namespace f4m_1406250d0 {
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

void BSFixedString_op_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_9(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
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
        BSFixedString_op_assign(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1406250d0

// @f4 0x140625130
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTab   bstscattertable.h:342
namespace f4m_140625140 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_10(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_140625140

// @f4 0x1406251a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableH   bstscattertable.h:342
namespace f4m_1406251b0 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* entries;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint64_t& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableKernel_GetAt_11(HashEntry* buckets, uint32_t hash, const uint64_t& key, uint32_t& value) const;
};

bool HashTable::BSTScatterTableKernel_GetAt_11(HashEntry* buckets, uint32_t hash, const uint64_t& key, uint32_t& value) const
{
    HashEntry* entry;
    Find(entry, buckets, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1406251b0

// @f4 0x1406252a0
// TESForm::InitItemTT<TESActorBase,TESForm::DefaultFormIDResolver<TESActorBase> >   tesform.h:1165
namespace f4m_1406252b0 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class TESActorBase : public TESForm
{
public:
    virtual ~TESActorBase();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT(TESActorBase** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(aFormID);
        *apSlot = dynamic_cast<TESActorBase*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_1406252b0

// @f4 0x140625320
// TESForm::InitItemTT<TESTopicInfo,TESForm::DefaultFormIDResolver<TESTopicInfo> >   tesform.h:1165
namespace f4m_140625330 {
class TESTopicInfo : public TESForm
{
};

struct TESFile;

TESFile* TESForm_GetFile(const TESForm* form, int32_t fileIndex);
void TESForm_AddCompileIndex(uint32_t* formID, TESFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

struct TopicInfoReference
{
    union
    {
        uint32_t formID;
        TESTopicInfo* topic;
    };

    bool TESForm_InitItemTT_2(uint32_t* resolvedID, const TESForm* source);
};

bool TopicInfoReference::TESForm_InitItemTT_2(uint32_t* resolvedID, const TESForm* source)
{
    const uint32_t id = formID;
    *resolvedID = id;
    if (!id || !source)
        return true;

    TESFile* file = TESForm_GetFile(source, -1);
    TESForm_AddCompileIndex(resolvedID, file);
    TESTopicInfo* resolvedTopic = dynamic_cast<TESTopicInfo*>(TESForm_GetFormByNumericID(*resolvedID));
    const bool resolved = resolvedTopic ? true : false;
    topic = resolvedTopic;
    return resolved;
}
}   // namespace f4m_140625330

// @f4 0x1406253a0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:962
namespace f4m_1406253b0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1406253b0

// @f4 0x140625460
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:962
namespace f4m_140625470 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_3(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140625470

// @f4 0x140625520
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BST   bstscattertable.h:962
namespace f4m_140625530 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_4(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140625530

// @f4 0x1406255e0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:962
namespace f4m_1406255f0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_5(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1406255f0

// @f4 0x1406256a0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:962
namespace f4m_1406256b0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_6(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1406256b0

// @f4 0x140625760
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAlloc   bstscattertable.h:962
namespace f4m_140625770 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_7(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140625770

// @f4 0x140625820
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:962
namespace f4m_140625830 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_KillTable_8(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_140625830

// @f4 0x1406258e0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:962
namespace f4m_1406258f0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct HashMapValue_1406258f0 {
    uint64_t data;
};

void BSFixedStringCS_dtor(HashMapValue_1406258f0* value);

struct HashMapEntry_1406258f0 {
    uint64_t key;
    HashMapValue_1406258f0 value;
    HashMapEntry_1406258f0* next;
};

struct HashMap_1406258f0 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t unk10;
    HashMapEntry_1406258f0* sentinel;
    HashMapEntry_1406258f0* entries;
};

typedef void (*HashMapEntryVisitor)(HashMapEntry_1406258f0* entry, HashMapValue_1406258f0* value);

void BSTScatterTableBase_KillTable_9(HashMap_1406258f0* map, HashMapEntryVisitor visitor, bool freeEntries)
{
    HashMapEntry_1406258f0* entries = map->entries;
    if (entries) {
        uint32_t count = map->capacity;
        while (count != 0) {
            --count;
            if (entries->next) {
                visitor(entries, &entries->value);
                entries->next = 0;
                BSFixedStringCS_dtor(&entries->value);
            }
            ++entries;
        }
        if (freeEntries) {
            HashMapEntry_1406258f0* block = map->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(block, false);
            map->capacity = 0;
            map->entries = 0;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeOffset = map->capacity;
}
}   // namespace f4m_1406258f0

// @f4 0x1406259c0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:962
namespace f4m_1406259d0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

struct Entry {
    uint64_t unk00;
    BSFixedString name;
    void* value;
};

typedef void (*EntryCallback)(Entry* entry, BSFixedString* name);

class EntryTable {
public:
    void Clear(EntryCallback callback, bool freeMemory);
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

void EntryTable::Clear(EntryCallback callback, bool freeMemory)
{
    Entry* e = entries;
    if (e) {
        uint32_t n = count;
        if (n) {
                    do {
                --n;
                if (e->value) {
                    callback(e, &e->name);
                    e->value = 0;
                    e->name.~BSFixedString();
                }
                ++e;
            } while (n);
        }
        if (freeMemory) {
            HeapFree(entries);
            count = 0;
            entries = 0;
        }
    } else {
        count = 0;
    }
    unk08 = count;
    unk0c = count;
}
}   // namespace f4m_1406259d0

// @f4 0x140625aa0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTable   bstscattertable.h:962
namespace f4m_140625ab0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_10(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140625ab0

// @f4 0x140625b60
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHea   bstscattertable.h:962
namespace f4m_140625b70 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_11(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140625b70

// @f4 0x140625c20
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BST   bstscattertable.h:962
namespace f4m_140625c30 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TableEntry {
    uint64_t field_00;
    ArrayHolder* holder;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void BSTScatterTableBase_KillTable(Table* table, int unused, bool freeEntries) {
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            TableEntry* entry = entries;
            do {
                --remaining;
                if (entry->field_10) {
                    ArrayHolder* holder = entry->holder;
                    if (holder) {
                        if (holder->allocator.data) {
                            holder->allocator.Deallocate();
                            holder->base.size = 0;
                        }
                        BSTArrayBase_dtor(&holder->base);
                        BSTArrayHeapAllocator_dtor(&holder->allocator);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, holder, false);
                    }
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeEntries) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140625c30

// @f4 0x140625d40
// BGSLoadGameBuffer::LoadFormID<TESTopicInfo const >   bgsloadgamebuffer.h:123
namespace f4m_140625d50 {
// src: RTTI
class TESTopicInfo : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESTopicInfo; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, TESTopicInfo** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESTopicInfo*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140625d50

// @f4 0x140625da0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:438
namespace f4m_140625db0 {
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
bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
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
}   // namespace f4m_140625db0

// @f4 0x140625f10
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:438
namespace f4m_140625f20 {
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

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_5(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_5(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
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
}   // namespace f4m_140625f20

// @f4 0x140626080
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,B   bstscattertable.h:438
namespace f4m_140626090 {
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

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_3(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_6(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_6(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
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
}   // namespace f4m_140626090

// @f4 0x1406261f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:438
namespace f4m_140626200 {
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

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_4(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_7(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_7(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(this, entries);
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
}   // namespace f4m_140626200

// @f4 0x140626360
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:438
namespace f4m_140626370 {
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

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_5(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_8(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_8(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(this, entries);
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
}   // namespace f4m_140626370

// @f4 0x1406264d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAll   bstscattertable.h:438
namespace f4m_1406264e0 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_6(HashTable* table, HashEntry* entries);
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
bool BSTScatterTableKernel_SetAt_3(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_6(table, entries);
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
}   // namespace f4m_1406264e0

// @f4 0x140626640
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocato   bstscattertable.h:438
namespace f4m_140626650 {
typedef const char* _Key_140626650;
struct _Val_140626650 { uint64_t a; uint64_t b; };
struct _Entry_140626650 { _Key_140626650 key; _Val_140626650 val; _Entry_140626650* next; };

extern "C" {
    _Entry_140626650* BSTScatterTableKernel_GetNewEntry_7(void* table, _Entry_140626650* entries);
    void BSCRC32_GenerateCRC(uint32_t* outHash, _Key_140626650 key, uint32_t seed);
}

static inline void FillEntry_140626650(_Entry_140626650* dst, _Key_140626650 key, const _Val_140626650& val, _Entry_140626650* nxt) {
    dst->key = key;
    dst->val = val;
    dst->next = nxt;
}

struct _Table_140626650 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _Entry_140626650* sentinel;

    // Inserts key-value entry into scatter table, resolving bucket collisions via free-list.
    // src: reasoned name
    bool Insert_140626650(_Entry_140626650* entries, uint32_t hash, const _Key_140626650& key, const _Val_140626650& val);
};

bool _Table_140626650::Insert_140626650(_Entry_140626650* entries, uint32_t hash, const _Key_140626650& key, const _Val_140626650& val) {
    bool inserted = false;
    if (entries) {
        _Entry_140626650* slot = &entries[(capacity - 1) & hash];
        _Key_140626650 k = key;
        if (!slot->next) {
            FillEntry_140626650(slot, k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            _Entry_140626650* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                _Entry_140626650* spare = BSTScatterTableKernel_GetNewEntry_7(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, slot->key, 0);
                    _Entry_140626650* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FillEntry_140626650(spare, key, val, slot->next);
                        slot->next = spare;
                    } else {
                        _Entry_140626650* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(_Entry_140626650), slot, sizeof(_Entry_140626650));
                        prev->next = spare;
                        FillEntry_140626650(slot, key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140626650

// @f4 0x1406267e0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:438
namespace f4m_1406267f0 {
struct ValObj_1406267f0 {
    uint64_t data;
};

extern "C" {
void BSFixedStringCS_ctor(ValObj_1406267f0* dst, const ValObj_1406267f0* src);
void BSFixedStringCS_op_assign(ValObj_1406267f0* dst, const ValObj_1406267f0* src);
}

struct ScatterEntry_1406267f0;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1406267f0* dst, ScatterEntry_1406267f0* next, const uint64_t* key, const ValObj_1406267f0* value);

struct ScatterEntry_1406267f0 {
    uint64_t key;
    ValObj_1406267f0 value;
    ScatterEntry_1406267f0* next;

    ScatterEntry_1406267f0(ScatterEntry_1406267f0* nextEntry, const uint64_t& newKey, const ValObj_1406267f0& newValue) {
        key = newKey;
        BSFixedStringCS_ctor(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_1406267f0;
extern ScatterEntry_1406267f0* BSTScatterTableKernel_GetNewEntry_8(ScatterTable_1406267f0* table, ScatterEntry_1406267f0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1406267f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1406267f0* sentinel;
    bool SetAt(ScatterEntry_1406267f0* entries, uint32_t hash, const uint64_t* key, const ValObj_1406267f0* value);
};

// src: PC_PDB_2019 0x1406267f0
bool ScatterTable_1406267f0::SetAt(ScatterEntry_1406267f0* entries, uint32_t hash, const uint64_t* key, const ValObj_1406267f0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1406267f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1406267f0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1406267f0* cur = entry;
            do {
                if (cur->key == *key) {
                    BSFixedStringCS_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1406267f0* freeEntry = BSTScatterTableKernel_GetNewEntry_8(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1406267f0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1406267f0), entry, sizeof(ScatterEntry_1406267f0));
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
}   // namespace f4m_1406267f0

// @f4 0x140626950
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:438
namespace f4m_140626960 {
struct ValObj_140626960 {
    uint64_t data;
};

extern "C" {
void BSFixedString_ctor_3(ValObj_140626960* dst, const ValObj_140626960* src);
void BSFixedString_op_assign(ValObj_140626960* dst, const ValObj_140626960* src);
}

struct ScatterEntry_140626960;
extern "C" void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_140626960* dst, ScatterEntry_140626960* next, const uint64_t* key, const ValObj_140626960* value);

struct ScatterEntry_140626960 {
    uint64_t key;
    ValObj_140626960 value;
    ScatterEntry_140626960* next;

    ScatterEntry_140626960(ScatterEntry_140626960* nextEntry, const uint64_t& newKey, const ValObj_140626960& newValue) {
        key = newKey;
        BSFixedString_ctor_3(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_140626960;
extern ScatterEntry_140626960* BSTScatterTableKernel_GetNewEntry_9(ScatterTable_140626960* table, ScatterEntry_140626960* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140626960 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140626960* sentinel;
    bool SetAt(ScatterEntry_140626960* entries, uint32_t hash, const uint64_t* key, const ValObj_140626960* value);
};

// src: PC_PDB_2019 0x140626960
bool ScatterTable_140626960::SetAt(ScatterEntry_140626960* entries, uint32_t hash, const uint64_t* key, const ValObj_140626960* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140626960* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140626960(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140626960* cur = entry;
            do {
                if (cur->key == *key) {
                    BSFixedString_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140626960* freeEntry = BSTScatterTableKernel_GetNewEntry_9(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140626960* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140626960), entry, sizeof(ScatterEntry_140626960));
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
}   // namespace f4m_140626960

// @f4 0x140626ac0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTab   bstscattertable.h:438
namespace f4m_140626ad0 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_10(HashTable* table, HashEntry* entries);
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
bool BSTScatterTableKernel_SetAt_9(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_10(table, entries);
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
}   // namespace f4m_140626ad0

// @f4 0x140626c30
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableH   bstscattertable.h:438
namespace f4m_140626c40 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_11(HashTable* table, HashEntry* entries);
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
bool BSTScatterTableKernel_SetAt_10(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_11(table, entries);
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
}   // namespace f4m_140626c40

// @f4 0x140626da0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1058
namespace f4m_140626db0 {
struct MapEntry;
struct MapValue;

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);

// CRC of a pointer key.
inline uint32_t HashKey(void* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// Hash map keyed by pointer; entries at 0x20.
struct PointerMap
{
    uint8_t headerData[0x20];
    MapEntry* entries;  // 0x20

    void BSTScatterTableBase_SetAtImpl(void* const* key, MapValue* const* value, bool* inserted);
};

bool BSTScatterTableKernel_SetAt_4(PointerMap* map, MapEntry* entries, uint32_t hash, void* const* key, MapValue* const* value, bool* inserted);
void BSTScatterTableBase_Rehash_4(PointerMap* map);

// Inserts the pair, growing the table until there is room.
void PointerMap::BSTScatterTableBase_SetAtImpl(void* const* key, MapValue* const* value, bool* inserted)
{
    uint32_t hash = HashKey(*key);
    while (!BSTScatterTableKernel_SetAt_4(this, entries, hash, key, value, inserted))
        BSTScatterTableBase_Rehash_4(this);
}
}   // namespace f4m_140626db0

// @f4 0x140626e30
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1058
namespace f4m_140626e40 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_5(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_5(table);
    }
}
}   // namespace f4m_140626e40

// @f4 0x140626ec0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BST   bstscattertable.h:1058
namespace f4m_140626ed0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_6(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_6(table);
    }
}
}   // namespace f4m_140626ed0

// @f4 0x140626f50
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1058
namespace f4m_140626f60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_7(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_7(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_4(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_7(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_7(table);
    }
}
}   // namespace f4m_140626f60

// @f4 0x140626fe0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1058
namespace f4m_140626ff0 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds; the caller's out flag is passed on to each attempt.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt_8(Entry* table, uint32_t hash, const uint64_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash_8();  // grows the table
    void BSTScatterTableBase_SetAtImpl_5(const uint64_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_5(const uint64_t& key, const TableValue& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_8(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_8();
}
}   // namespace f4m_140626ff0

// @f4 0x140627070
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAlloc   bstscattertable.h:1058
namespace f4m_140627080 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_3(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_3(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_6(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, hash, key, arg1, arg2)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_140627080

// @f4 0x140627100
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:1058
namespace f4m_140627110 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_11(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_9(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_7(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!BSTScatterTableKernel_SetAt_11(table, table->entries, hash, key, arg1, arg2)) {
        BSTScatterTableBase_Rehash_9(table);
    }
}
}   // namespace f4m_140627110

// @f4 0x140627190
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1058
namespace f4m_1406271a0 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_2(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_2(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_8(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, hash, key, arg1, arg2)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1406271a0

// @f4 0x140627220
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1058
namespace f4m_140627230 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_9(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, arg1, arg2)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140627230

// @f4 0x1406272b0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTable   bstscattertable.h:1058
namespace f4m_1406272c0 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_9(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_10(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_10(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!BSTScatterTableKernel_SetAt_9(table, table->entries, hash, key, arg1, arg2)) {
        BSTScatterTableBase_Rehash_10(table);
    }
}
}   // namespace f4m_1406272c0

// @f4 0x140627340
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHea   bstscattertable.h:1058
namespace f4m_140627350 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_10(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_11(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_11(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!BSTScatterTableKernel_SetAt_10(table, table->entries, hash, key, arg1, arg2)) {
        BSTScatterTableBase_Rehash_11(table);
    }
}
}   // namespace f4m_140627350

// @f4 0x140627680
// BSScrapArray<BSFixedStringCS>::BSScrapArray<BSFixedStringCS>   bsscraparray.inl:35
namespace f4m_140627690 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSFixedStringCS>: a BSTArray<BSFixedStringCS, BSScrapArrayAllocator>.
class BSFixedStringCSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFixedStringCSScrapArray* BSFixedStringCSScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(BSFixedStringCS) */);
    return this;
}
}   // namespace f4m_140627690

// @f4 0x1406276f0
// BSTArray<BSFixedStringCS,BSScrapArrayAllocator>::BSTArray<BSFixedStringCS,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140627700 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSFixedStringCS, BSScrapArrayAllocator>
class BSFixedStringCSScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFixedStringCSScrapBSTArray* BSFixedStringCSScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(BSFixedStringCS) */);
    return this;
}
}   // namespace f4m_140627700

// @f4 0x140627f10
// BSTScatterTableDefaultKVStorage<TESTopicInfo const *,BGSLocalizedString>::BSTScatterTableDefaultKVStorage<TESTopicInfo const *,BGSLocalizedString>   bstscattertable.h:1611
namespace f4m_140627f20 {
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
}   // namespace f4m_140627f20

// @f4 0x140627f40
// BSTScatterTableDefaultKVStorage<TESTopicInfo const *,BSFixedString>::BSTScatterTableDefaultKVStorage<TESTopicInfo const *,BSFixedString>   bstscattertable.h:1611
namespace f4m_140627f50 {
struct RefPtr_140627f50 {
    void* pointee;
};

void BSFixedString_ctor_3(RefPtr_140627f50* self, const RefPtr_140627f50* rhs);

struct RefCountedHolder_140627f50 {
    int64_t unk00;
    RefPtr_140627f50 unk08;
};

RefCountedHolder_140627f50* BSTScatterTableDefaultKVStorage_ctor_2(RefCountedHolder_140627f50* self, const RefCountedHolder_140627f50* rhs, const RefPtr_140627f50* extra)
{
    self->unk00 = rhs->unk00;
    BSFixedString_ctor_3(&self->unk08, extra);
    return self;
}
}   // namespace f4m_140627f50

// @f4 0x140628070
// BSTScatterTableEntry<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_140628080 {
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
}   // namespace f4m_140628080

// @f4 0x1406280b0
// BSTScatterTableEntry<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_1406280c0 {
extern "C" void BSFixedString_ctor_3(void* self, void* src);

struct Cls_1406280c0 {
    void* unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" Cls_1406280c0* BSTScatterTableEntry_ctor_2(Cls_1406280c0* self, void* a2, void** a3, void* a4)
{
    self->unk00 = *a3;
    BSFixedString_ctor_3(&self->unk08, a4);
    self->unk10 = a2;
    return self;
}
}   // namespace f4m_1406280c0

// @f4 0x140628340
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::TopicResultCallBack>::ConcreteEventCallbackFactory<`anonymous namespace'::TopicResultCallBack>   tesobjectrefr_events.h:92
namespace f4m_140628350 {
// The callback factory object starts with its dispatch table, then a fixed-size
// name buffer, then a single owner link.
struct TopicCallbackFactory {
    void* dispatch;          // +0x00
    char name[0x50];         // +0x08
    void* owner;             // +0x58
};

extern "C" char DAT_142cbe128[];
extern "C" void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void*);

TopicCallbackFactory* REFREventCallbacks_ConcreteEventCallbackFactory_ctor(TopicCallbackFactory* self, const char* source) {
    self->owner = 0;
    self->dispatch = DAT_142cbe128;
    strncpy_s((char*)self->name, sizeof(self->name), source, sizeof(self->name) - 1);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(self);
    return self;
}
}   // namespace f4m_140628350

// @f4 0x140628390
// ConcreteFormFactory<TESTopicInfo,79>::ConcreteFormFactory<TESTopicInfo,79>   tesform.h:206
namespace f4m_1406283a0 {
class TESForm;
class TESTopicInfo;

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
ConcreteFormFactory<TESTopicInfo, 79>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(79, this);
}
}   // namespace f4m_1406283a0

// @f4 0x1406283e0
// `anonymous namespace'::PAFinder::PAFinder   testopicinfo.cpp:2164
namespace f4m_1406283f0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_1406283f0;
struct Object2_1406283f0;

struct Object_1406283f0
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    unsigned int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    void* m30; // +0x30
    unsigned int m38; // +0x38
    unsigned char m3c; // +0x3c
};

struct Object2_1406283f0
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct StackObj20_1406283f0
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_142cbe188[];
void* BSTArray_Add(Object2_1406283f0*, void*);
void* BSStringUtilities_Split(void*, const char*, Object2_1406283f0*, int);
void* BSTArrayBase_ctor(void*, void*, void*, void*);
void* BSTArrayBase_InitialReserve(void*, void*, int, int);
void* BSFixedString_QString(void*);

// `anonymous namespace'::PAFinder::PAFinder in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): `anonymous namespace'::PAFinder::PAFinder)
Object_1406283f0* PAFinder_ctor(Object_1406283f0* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    StackObj20_1406283f0 tmp;
    apArg1->m0 = DAT_142cbe188;
    Object2_1406283f0* sub = (Object2_1406283f0*)&apArg1->m8;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    BSTArrayBase_ctor(&sub->m18, apArg2, apArg3, apArg4);
    tmp.m0 = DAT_142c49db8;
    tmp.m8 = sub;
    BSTArrayBase_InitialReserve(&sub->m18, &tmp, 8, 8);
    apArg1->m28 = apArg3;
    apArg1->m30 = apArg4;
    apArg1->m38 = 0xffffffff;
    apArg1->m3c = 0;
    void* result3 = BSFixedString_QString(apArg2);
    BSStringUtilities_Split(result3, " ", sub, 0);
    if (apArg1->m20 > 1)
    {
        BSTArray_Add(sub, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1406283f0

// @f4 0x1406284f0
// BSScrapArray<BSFixedStringCS>::~BSScrapArray<BSFixedStringCS>
namespace f4m_140628500 {
extern void BSFixedStringCS_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSScrapArray_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedStringCS_dtor(data);
                data += 0x8;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace f4m_140628500

// @f4 0x140628550
// BSTArray<BSFixedStringCS,BSScrapArrayAllocator>::~BSTArray<BSFixedStringCS,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140628560 {
extern void BSFixedStringCS_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSTArray_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedStringCS_dtor(data);
                data += 0x8;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace f4m_140628560

// @f4 0x140628870
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1024
namespace f4m_140628880 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_5(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_5(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140628880

// @f4 0x140628930
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1024
namespace f4m_140628940 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_7(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_7(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140628940

// @f4 0x1406289f0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BST   bstscattertable.h:1024
namespace f4m_140628a00 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_8(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_3(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_8(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140628a00

// @f4 0x140628ab0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1024
namespace f4m_140628ac0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_9(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_4(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_9(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140628ac0

// @f4 0x140628b70
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1024
namespace f4m_140628b80 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_5(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140628b80

// @f4 0x140628c30
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAlloc   bstscattertable.h:1024
namespace f4m_140628c40 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_4(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_6(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_4(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140628c40

// @f4 0x140628cf0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:1024
namespace f4m_140628d00 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_3(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor_7(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor_3(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_140628d00

// @f4 0x140628db0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1024
namespace f4m_140628dc0 {
struct OwnedObject;

struct PoolEntry2;
struct PoolTable2;

void BSTScatterTableKernel_NoOpFunctor(void*, void*);
void BSFixedStringCS_dtor(void*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);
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

void BSTScatterTableBase_dtor_8(void* tablePtr)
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
        MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)released, 0);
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
}   // namespace f4m_140628dc0

// @f4 0x140628e90
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1024
namespace f4m_140628ea0 {
// BSTScatterTableBase_dtor_9: empties a scatter table whose values are fixed strings: hands each entry in use (its key and value)
// to BSTScatterTableKernel_NoOpFunctor_10, marks it free and destroys its value, then gives the entry block back to the heap; the table is
// left with no entries and no capacity. The table is a private stand-in of BSTScatterTable (field names after
// CommonLibF4 BSTHashMap.h); BSFixedString's destructor and MemoryManager::Deallocate are bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

extern MemoryManager DAT_1438cc980;   // the main heap
extern int32_t DAT_1438cce00;         // its initialization state
void MemoryManager_UpdateInitState(MemoryManager* heap, int32_t* state);   // initializes the heap

inline void FreeMemory(void* pointer)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(pointer, false);
}

class ScatterTable
{
public:
    struct Pair
    {
        void* key;
        BSFixedString value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    void BSTScatterTableBase_dtor_9();

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x10];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_10(void** key, BSFixedString* value);   // takes leave of an entry's key and value

void ScatterTable::BSTScatterTableBase_dtor_9()
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_10(&entry->pair.key, &entry->pair.value);
                entry->next = 0;
                entry->pair.~Pair();
            }
            ++entry;
        }
        FreeMemory(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
    }
    freeIndex = 0;
}
}   // namespace f4m_140628ea0

// @f4 0x140628f70
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTable   bstscattertable.h:1024
namespace f4m_140628f80 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_11(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_10(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_11(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140628f80

// @f4 0x140629030
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHea   bstscattertable.h:1024
namespace f4m_140629040 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_6(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_11(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_6(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140629040

// @f4 0x140629350
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::TopicResultCallBack>::~ConcreteEventCallbackFactory<`anonymous namespace'::TopicResultCallBack>   tesobjectrefr_events.h:96
namespace f4m_140629360 {
extern void* DAT_142cbe128[];
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* apThis);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* apThis);

void REFREventCallbacks_ConcreteEventCallbackFactory_dtor(void** apThis)
{
	*apThis = DAT_142cbe128;
	REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(apThis);
	REFREventCallbacks_IEventCallbackFactory_dtor(apThis);
}
}   // namespace f4m_140629360

// @f4 0x140629380
// ConcreteFormFactory<TESTopicInfo,79>::~ConcreteFormFactory<TESTopicInfo,79>   tesform.h:207
namespace f4m_140629390 {
class TESForm;
class TESTopicInfo;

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
ConcreteFormFactory<TESTopicInfo, 79>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(79);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140629390

// @f4 0x1406293c0
// `anonymous namespace'::PAFinder::~PAFinder
namespace f4m_1406293d0 {
class BSFixedString
{
public:
    ~BSFixedString();
    const char* pData;
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();
    void* pAllocator;
    BSFixedString* pData;
    uint32_t uiCapacity;
};

struct ArrayBaseSize { uint32_t uiSize; };
void BSTArrayBase_dtor(ArrayBaseSize* apBase);

struct ScrapStringArray
{
    BSScrapArrayAllocator kAllocator;
    ArrayBaseSize kBase;

    ~ScrapStringArray()
    {
        BSFixedString* pEntry = kAllocator.pData;
        if (pEntry)
        {
            uint32_t uiCount = kBase.uiSize;
            if (uiCount)
            {
                uint64_t uiRemaining = uiCount;
                do
                {
                    pEntry->~BSFixedString();
                    ++pEntry;
                } while (--uiRemaining);
            }
            kAllocator.Deallocate();
            kBase.uiSize = 0;
        }
        BSTArrayBase_dtor(&kBase);
    }
};

struct PAFinder
{
    void* vtable;
    ScrapStringArray kArray;

    void PAFinder_dtor();
};

void PAFinder::PAFinder_dtor()
{
    kArray.~ScrapStringArray();
}
}   // namespace f4m_1406293d0

// @f4 0x140629530
// TESForm::DefaultFormIDResolver<TESActorBase>::operator()   tesform.h:1147
namespace f4m_140629540 {
// src: RTTI
class TESActorBase : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESActorBase.
TESActorBase* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESActorBase*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140629540

// @f4 0x140629560
// TESForm::DefaultFormIDResolver<TESTopicInfo>::operator()   tesform.h:1147
namespace f4m_140629570 {
// src: RTTI
class TESTopicInfo : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESTopicInfo.
TESTopicInfo* TESForm_DefaultFormIDResolver_op_call_2(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESTopicInfo*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140629570

// @f4 0x140629590
// BSContainer::HashMapDeleter<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *>::operator()   bsthashmaputils.h:36
namespace f4m_1406295a0 {
// The freed object: its heap allocator sits at offset 0 and the array base
// (element count) follows it.  src: RTTI / shared BSTArray headers
struct ArrayObj {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980[];

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

int BSContainer_HashMapDeleter_op_call(void*, void*, ArrayObj* p) {
    if (p) {
        if (p->allocator.data) {
            p->allocator.Deallocate();
            p->base.size = 0;
        }
        BSTArrayBase_dtor(&p->base);
        BSTArrayHeapAllocator_dtor(p);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return 1;
}
}   // namespace f4m_1406295a0

// @f4 0x1406296b0
// `anonymous namespace'::TopicResultCallBack::operator()   testopicinfo.cpp:1800
namespace f4m_1406296c0 {
void TESObjectREFR_AdvanceDialogueMenu();

void TopicResultCallBack_op_call(void)
{
    TESObjectREFR_AdvanceDialogueMenu();
    return;
}
}   // namespace f4m_1406296c0

// @f4 0x1406296c0
// BSTScatterTableEntry<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1406296d0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406296d0

// @f4 0x140629710
// BSTScatterTableEntry<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140629720 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object140629720 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object140629720* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object140629720* Object140629720::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140629720

// @f4 0x140629760
// BSTScatterTableEntry<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140629770 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140629770

// @f4 0x1406297b0
// BSTScatterTableEntry<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1406297c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1406297c0

// @f4 0x140629800
// BSTScatterTableEntry<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140629810 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140629810

// @f4 0x140629850
// BSTScatterTableEntry<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140629860 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_6(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140629860

// @f4 0x1406298a0
// BSTScatterTableEntry<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1406298b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_destructor_7(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_1406298b0

// @f4 0x1406298f0
// BSTScatterTableEntry<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140629900 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_8(void* apArg1, int apArg2)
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
}   // namespace f4m_140629900

// @f4 0x140629960
// BSTScatterTableEntry<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140629970 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_9(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_140629970

// @f4 0x1406299d0
// BSTScatterTableEntry<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1406299e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_10(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1406299e0

// @f4 0x140629a20
// BSTScatterTableEntry<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140629a30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_11(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140629a30

// @f4 0x140629a70
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::TopicResultCallBack>::`scalar deleting destructor'
namespace f4m_140629a80 {
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
extern const void* const DAT_142cbe128[];
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfTopicResultCallBack; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfTopicResultCallBack(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cbe128;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(object);
    REFREventCallbacks_IEventCallbackFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140629a80

// @f4 0x140629ae0
// ConcreteFormFactory<TESTopicInfo,79>::`scalar deleting destructor'
namespace f4m_140629af0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESTopicInfo (form type 0x4f).
struct TESTopicInfoFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cbe048; // ConcreteFormFactory<TESTopicInfo, 79> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESTopicInfoFormFactory* factory);

// src: RTTI ConcreteFormFactory<TESTopicInfo,79> (scalar deleting destructor)
TESTopicInfoFormFactory* TESTopicInfoFormFactory_DeletingDestructor(TESTopicInfoFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cbe048;
    IFormFactory_UnregisterFormFactory(0x4f);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_140629af0

// @f4 0x140629b50
// TESResponse::`scalar deleting destructor'
namespace f4m_140629b60 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
void TESResponse_dtor(void* object);

// Scalar deleting destructor: runs the destructor, then returns the block to the memory pool when asked to.
void* TESResponse_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESResponse_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140629b60

// @f4 0x140629bb0
// TESTopicInfo::`scalar deleting destructor'
namespace f4m_140629bc0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESTopicInfo_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESTopicInfo_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESTopicInfo_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140629bc0

// @f4 0x140629c10
// `anonymous namespace'::TopicResultCallBack::`scalar deleting destructor'
namespace f4m_140629c20 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void REFREventCallbacks_IEventCallback_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TopicResultCallBack_scalar_deleting_destructor(void* object, uint32_t flags)
{
    REFREventCallbacks_IEventCallback_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140629c20

// @f4 0x140629cf0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140629d00 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140629d00

// @f4 0x140629d40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140629d50 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140629d50

// @f4 0x140629d90
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140629da0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140629da0

// @f4 0x140629de0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140629df0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_4(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140629df0

// @f4 0x140629e30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140629e40 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_5(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140629e40

// @f4 0x140629e80
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140629e90 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_6(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140629e90

// @f4 0x140629ed0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140629ee0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_7(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140629ee0

// @f4 0x140629f20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140629f30 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_8(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140629f30

// @f4 0x140629f70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140629f80 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_9(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140629f80

// @f4 0x140629fc0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140629fd0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_10(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140629fd0

// @f4 0x14062a010
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14062a020 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_11(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14062a020

// @f4 0x14062a2a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:209
namespace f4m_14062a2b0 {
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
}   // namespace f4m_14062a2b0

// @f4 0x14062a2e0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:209
namespace f4m_14062a2f0 {
struct DataNode
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSFixedString_ctor_3(uint64_t* field, uint64_t value, const uint64_t* source);

void BSTScatterTableKernel_ConstructEntry_2(DataNode* object, uint64_t data, const uint64_t* source, uint64_t value)
{
    if (object)
    {
        object->unknown000 = *source;
        BSFixedString_ctor_3(&object->unknown008, value, source);
        object->unknown010 = data;
    }
}
}   // namespace f4m_14062a2f0

// @f4 0x14062a360
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::TopicResultCallBack>::Create   tesobjectrefr_events.h:100
namespace f4m_14062a370 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern const void* const DAT_142cbe0e8[];
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool aligned);
}

struct FunctorRefBase {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct FunctorSmartPtr {
    FunctorRefBase* ptr;

    FunctorSmartPtr(FunctorRefBase* p) : ptr(p) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~FunctorSmartPtr() {
        FunctorRefBase* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct FunctorObj {
    const void* vftable;
    uint32_t f_8;
    uint8_t pad_end[0x4];
};

// Allocates and initializes a script functor object and swaps it into the output smart pointer.
// src: PC_PDB_2019 0x14062a370
void REFREventCallbacks_ConcreteEventCallbackFactory_Create(void* self, FunctorSmartPtr* outPtr)
{
    (void)self;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    FunctorObj* obj = static_cast<FunctorObj*>(MemoryManager_Allocate(DAT_1438cc980, 0x10, 0, false));
    if (obj) {
        obj->f_8 = 0;
        obj->vftable = DAT_142cbe0e8;
    } else {
        obj = 0;
    }
    FunctorSmartPtr tmp(reinterpret_cast<FunctorRefBase*>(obj));
    if (outPtr->ptr != tmp.ptr) {
        FunctorRefBase* old = outPtr->ptr;
        outPtr->ptr = tmp.ptr;
        tmp.ptr = old;
    }
}
}   // namespace f4m_14062a370

// @f4 0x14062a3f0
// ConcreteFormFactory<TESTopicInfo,79>::Create   tesform.h:210
namespace f4m_14062a400 {
struct Result1;

struct Member38_Result1
{
	char data[0x10];
};

struct Result1
{
	void** pVtable;
	char pad08[0x30];
	Member38_Result1 k38;
	unsigned __int64 u48;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cbdc98[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);
void TESCondition_ctor(void*);
void TESTopicInfo_InitializeData(Result1*);

Result1* ConcreteFormFactory_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x50, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->pVtable = DAT_142cbdc98;
	TESCondition_ctor(&r1->k38);
	r1->u48 = 0;
	TESTopicInfo_InitializeData(r1);
	return r1;
	}
	return r1;
}
}   // namespace f4m_14062a400

// @f4 0x14062a470
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14062a480 {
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
}   // namespace f4m_14062a480

// @f4 0x14062a4b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14062a4c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14062a4c0

// @f4 0x14062a4f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14062a500 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14062a500

// @f4 0x14062a530
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14062a540 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14062a540

// @f4 0x14062a570
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14062a580 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14062a580

// @f4 0x14062a5b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14062a5c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14062a5c0

// @f4 0x14062a5f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14062a600 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_7(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14062a600

// @f4 0x14062a630
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14062a640 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_8(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14062a640

// @f4 0x14062a670
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14062a680 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_9(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14062a680

// @f4 0x14062a6b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14062a6c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14062a6c0

// @f4 0x14062a6f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14062a700 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_11(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14062a700

// @f4 0x14062a8e0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:301
namespace f4m_14062a8f0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_12(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14062a8f0

// @f4 0x14062a940
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:301
namespace f4m_14062a950 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_13(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14062a950

// @f4 0x14062a9a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,B   bstscattertable.h:301
namespace f4m_14062a9b0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_14(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14062a9b0

// @f4 0x14062aa00
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:301
namespace f4m_14062aa10 {
struct FUN_14062aa10_Entry {
    uint64_t key;
    uint64_t value;
    FUN_14062aa10_Entry* next;
};

struct FUN_14062aa10_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    FUN_14062aa10_Entry* sentinel;
};

// Finds the entry holding the key in the hash chain selected by the hash, or null.
FUN_14062aa10_Entry* BSTScatterTableKernel_GetAt_15(FUN_14062aa10_Table* table, FUN_14062aa10_Entry* entries, uint32_t hash, const uint64_t* key)
{
    FUN_14062aa10_Entry* result = 0;
    if (entries) {
        FUN_14062aa10_Entry* entry = &entries[(table->capacity - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14062aa10

// @f4 0x14062aa60
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:301
namespace f4m_14062aa70 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_16(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14062aa70

// @f4 0x14062aac0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAll   bstscattertable.h:301
namespace f4m_14062aad0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_17(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14062aad0

// @f4 0x14062ab70
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:301
namespace f4m_14062ab80 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_18(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14062ab80

// @f4 0x14062abd0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:301
namespace f4m_14062abe0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_19(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14062abe0

// @f4 0x14062ac30
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTab   bstscattertable.h:301
namespace f4m_14062ac40 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_20(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14062ac40

// @f4 0x14062ac90
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableH   bstscattertable.h:301
namespace f4m_14062aca0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_21(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14062aca0

// @f4 0x14062acf0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1133
namespace f4m_14062ad00 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_14062ad00

// @f4 0x14062ad90
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1133
namespace f4m_14062ada0 {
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

bool BSTScatterTableBase_GetAtImpl_2(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_14062ada0

// @f4 0x14062ae30
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BST   bstscattertable.h:1133
namespace f4m_14062ae40 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14062ae40
{
    uint64_t key;
    uint64_t value;
    HashEntry_14062ae40* next;
};

struct HashMap_14062ae40
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14062ae40* sentinel;
    uint64_t unk18;
    HashEntry_14062ae40* entries;
};

bool BSTScatterTableBase_GetAtImpl_3(HashMap_14062ae40* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_14062ae40* found = nullptr;
    if (map->entries) {
        HashEntry_14062ae40* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_14062ae40

// @f4 0x14062aed0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1133
namespace f4m_14062aee0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14062aee0
{
    uint64_t key;
    uint64_t value;
    HashEntry_14062aee0* next;
};

struct HashMap_14062aee0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14062aee0* sentinel;
    uint64_t unk18;
    HashEntry_14062aee0* entries;
};

bool BSTScatterTableBase_GetAtImpl_4(HashMap_14062aee0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_14062aee0* found = nullptr;
    if (map->entries) {
        HashEntry_14062aee0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_14062aee0

// @f4 0x14062af70
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1133
namespace f4m_14062af80 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14062af80
{
    uint64_t key;
    uint64_t value;
    HashEntry_14062af80* next;
};

struct HashMap_14062af80
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14062af80* sentinel;
    uint64_t unk18;
    HashEntry_14062af80* entries;
};

bool BSTScatterTableBase_GetAtImpl_5(HashMap_14062af80* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_14062af80* found = nullptr;
    if (map->entries) {
        HashEntry_14062af80* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_14062af80

// @f4 0x14062b010
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAlloc   bstscattertable.h:1133
namespace f4m_14062b020 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_6(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_14062b020

// @f4 0x14062b0b0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:1133
namespace f4m_14062b0c0 {
struct FUN_14062b0c0_Entry {
    uint64_t key;
    uint64_t first;
    uint64_t second;
    FUN_14062b0c0_Entry* next;
};

struct FUN_14062b0c0_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    FUN_14062b0c0_Entry* sentinel;
    uint64_t reserved2;
    FUN_14062b0c0_Entry* entries;
};

struct FUN_14062b0c0_Value {
    uint64_t first;
    uint64_t second;
};

struct FUN_14062b0c0_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC(FUN_14062b0c0_Hash* result, uint64_t key, int seed);

// Hashes the key, finds its entry in the table and copies the stored pair to the output; false when absent.
bool BSTScatterTableBase_GetAtImpl_7(FUN_14062b0c0_Table* table, const uint64_t* key, FUN_14062b0c0_Value* value)
{
    FUN_14062b0c0_Hash hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    FUN_14062b0c0_Entry* result = 0;
    if (table->entries) {
        FUN_14062b0c0_Entry* entry = &table->entries[(table->capacity - 1) & hash.value];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        value->first = result->first;
        value->second = result->second;
    }
    return found;
}
}   // namespace f4m_14062b0c0

// @f4 0x14062b150
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1133
namespace f4m_14062b160 {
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
bool BSTScatterTableBase_GetAtImpl_8(HashTable* table, uint64_t* key, void* destination)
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
}   // namespace f4m_14062b160

// @f4 0x14062b1f0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1133
namespace f4m_14062b200 {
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
void BSFixedString_op_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_9(HashTable* table, uint64_t* key, void* destination)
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
        BSFixedString_op_assign(destination, &found->value);
    return result;
}
}   // namespace f4m_14062b200

// @f4 0x14062b290
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTable   bstscattertable.h:1133
namespace f4m_14062b2a0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_10(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_14062b2a0

// @f4 0x14062b330
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHea   bstscattertable.h:1133
namespace f4m_14062b340 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_11(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_14062b340

// @f4 0x14062b3d0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::TopicResultCallBack>::GetCallbackType   tesobjectrefr_events.h:104
namespace f4m_14062b3e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14062b3e0

// @f4 0x14062b3e0
// ConcreteFormFactory<TESTopicInfo,79>::GetFormID   tesform.h:219
namespace f4m_14062b3f0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESTopicInfo;

const ENUM_FORM_ID kINFO = static_cast<ENUM_FORM_ID>(0x4F);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESTopicInfo, kINFO>*)
{
    return kINFO;
}
}   // namespace f4m_14062b3f0

// @f4 0x14062b3f0
// ConcreteFormFactory<TESTopicInfo,79>::GetFormName   tesform.h:215
namespace f4m_14062b400 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14062b400

// @f4 0x14062b400
// TESTopicInfo::GetInfoConditions   testopicinfo.h:290
namespace f4m_14062b410 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* TESTopicInfo_GetInfoConditions(UnkObject* self) {
    return &self->unk38;
}
}   // namespace f4m_14062b410

// @f4 0x14062b410
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:236
namespace f4m_14062b420 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14062b420

// @f4 0x14062b470
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:236
namespace f4m_14062b480 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_2(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14062b480

// @f4 0x14062b4d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,B   bstscattertable.h:236
namespace f4m_14062b4e0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_3(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14062b4e0

// @f4 0x14062b530
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:236
namespace f4m_14062b540 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_4(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14062b540

// @f4 0x14062b590
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:236
namespace f4m_14062b5a0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_5(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14062b5a0

// @f4 0x14062b5f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAll   bstscattertable.h:236
namespace f4m_14062b600 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_6(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14062b600

// @f4 0x14062b650
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocato   bstscattertable.h:236
namespace f4m_14062b660 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry_7(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_14062b660

// @f4 0x14062b6a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:236
namespace f4m_14062b6b0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_8(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14062b6b0

// @f4 0x14062b700
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:236
namespace f4m_14062b710 {
// A slot in the probe table: two reserved words followed by a key pointer.
// A NULL key marks the slot as free.  src: reasoned name from the field layout
struct ProbeEntry {
    void* slot0;
    void* slot8;
    void* key;  // +0x10, NULL marks a free slot
};

// The probe table header.  src: reasoned name from the field layout
struct ProbeTable {
    uint32_t unk00;
    uint32_t mask;    // +4, index wrap mask
    uint32_t count;   // +8, live entry count
    uint32_t cursor;  // +0xc, last probed slot
};

// Finds the next free slot, records it as the cursor and decrements the count.
// BSTScatterTableKernel_GetNewEntry_9 (name unknown)
ProbeEntry* BSTScatterTableKernel_GetNewEntry_9(ProbeTable* table, ProbeEntry* entries)
{
    ProbeEntry* found = nullptr;
    uint32_t count = table->count;
    if (count != 0) {
        uint32_t mask = table->mask - 1;
        uint64_t index = table->cursor;
        do {
            // Wrap backwards through the table until a slot with a NULL key is found.
            uint32_t next = ((uint32_t)index - 1) & mask;
            index = next;
            table->cursor = (uint32_t)index;
            ProbeEntry* entry = &entries[next];
            if (entry->key == nullptr) {
                found = entry;
            }
        } while (found == nullptr);
        table->count = count - 1;
    }
    return found;
}
}   // namespace f4m_14062b710

// @f4 0x14062b760
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTab   bstscattertable.h:236
namespace f4m_14062b770 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_10(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14062b770

// @f4 0x14062b7c0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableH   bstscattertable.h:236
namespace f4m_14062b7d0 {
struct ScatterEntry
{
    void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTableState
{
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry_11(ScatterEntry* entries);
};

ScatterEntry* ScatterTableState::BSTScatterTableKernel_GetNewEntry_11(ScatterEntry* entries)
{
    const uint32_t available = freeCount;
    ScatterEntry* result = 0;
    if (available != 0)
    {
        const uint32_t mask = capacity - 1;
        size_t hint = freeSlotHint;
        do
        {
            const uint32_t index = static_cast<uint32_t>(hint - 1) & mask;
            hint = index;
            ScatterEntry* candidate = &entries[index];
            freeSlotHint = static_cast<uint32_t>(hint);
            if (!candidate->next)
                result = candidate;
        } while (!result);
        freeCount = available - 1;
    }
    return result;
}
}   // namespace f4m_14062b7d0

// @f4 0x14062b820
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::TopicResultCallBack>::GetNext   tesobjectrefr_events.h:108
namespace f4m_14062b830 {
struct UnkObject {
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
    void* unk58;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetNext(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_14062b830

// @f4 0x14062b830
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableH   bstscattertable.h:171
namespace f4m_14062b840 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_14062b840

// @f4 0x14062b850
// `anonymous namespace'::TopicResultCallBack::GetType   testopicinfo.cpp:1811
namespace f4m_14062b860 {
extern void* DAT_1459db518;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459db518.
void* TopicResultCallBack_GetType()
{
    return &DAT_1459db518;
}
}   // namespace f4m_14062b860

// @f4 0x14062b860
// BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>::Hash   bstscattertable.h:1634
namespace f4m_14062b870 {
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
}   // namespace f4m_14062b870

// @f4 0x14062bbf0
// BSTArray<BSFixedStringCS,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14062bc00 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14062bc00 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14062bc00::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14062bc00

// @f4 0x14062bda0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:148
namespace f4m_14062bdb0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_14062bdb0

// @f4 0x14062bdb0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:148
namespace f4m_14062bdc0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_7()
{
}
}   // namespace f4m_14062bdc0

// @f4 0x14062bdc0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,B   bstscattertable.h:148
namespace f4m_14062bdd0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_8()
{
}
}   // namespace f4m_14062bdd0

// @f4 0x14062bdd0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:148
namespace f4m_14062bde0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_9()
{
}
}   // namespace f4m_14062bde0

// @f4 0x14062bde0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:148
namespace f4m_14062bdf0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_14062bdf0

// @f4 0x14062bdf0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAll   bstscattertable.h:148
namespace f4m_14062be00 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_14062be00

// @f4 0x14062be00
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocato   bstscattertable.h:148
namespace f4m_14062be10 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_14062be10

// @f4 0x14062be10
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:148
namespace f4m_14062be20 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14062be20

// @f4 0x14062be20
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:148
namespace f4m_14062be30 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_10()
{
}
}   // namespace f4m_14062be30

// @f4 0x14062be30
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTab   bstscattertable.h:148
namespace f4m_14062be40 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_11()
{
}
}   // namespace f4m_14062be40

// @f4 0x14062be40
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableH   bstscattertable.h:148
namespace f4m_14062be50 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_14062be50

// @f4 0x14062be50
// TESQuest::QConditionsConst   tesquest.h:366
namespace f4m_14062be60 {
struct Obj { char m_pad[1]; };
Obj* TESQuest_QConditionsConst(Obj* self) { return (Obj*)((char*)self + 0x190); }
}   // namespace f4m_14062be60

// @f4 0x14062be60
// BSTHashMapBase<BSTHashMapTraits<TESTopicInfo const *,BGSLocalizedString,BSTDefaultScatterTable<TESTopicInfo const *,BGSLocalizedString> > >::QContainsKey   bsthashmap.h:216
namespace f4m_14062be70 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_14062be70

// @f4 0x14062be70
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:360
namespace f4m_14062be80 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14062be80
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_14062be80* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_14062be80

// @f4 0x14062bee0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1138
namespace f4m_14062bef0 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct ScatterEntry_14062bef0
{
	unsigned __int64 m_key;           // 00
	unsigned __int64 m_value;         // 08
	ScatterEntry_14062bef0* m_next;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct ScatterTable_14062bef0
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_14062bef0* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_14062bef0* m_entries;     // 20

	bool BSTScatterTableBase_QContainsKeyImpl(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool ScatterTable_14062bef0::BSTScatterTableBase_QContainsKeyImpl(const unsigned __int64& a_key) const
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	ScatterEntry_14062bef0* found = 0;
	if (m_entries)
	{
		ScatterEntry_14062bef0* entry = &m_entries[hash & (m_capacity - 1)];
		if (entry && entry->m_next)
		{
			do
			{
				if (entry->m_key == a_key)
				{
					found = entry;
					break;
				}
				entry = entry->m_next;
				if (!entry)
					break;
			} while (entry != m_sentinel);
		}
	}
	return found ? true : false;
}
}   // namespace f4m_14062bef0

// @f4 0x14062c390
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:916
namespace f4m_14062c3a0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_12(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_4();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_4() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_12(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14062c3a0

// @f4 0x14062c4a0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:916
namespace f4m_14062c4b0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_13(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_5();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_5() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_13(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14062c4b0

// @f4 0x14062c5b0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BST   bstscattertable.h:916
namespace f4m_14062c5c0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_14(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_6();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_6() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_14(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14062c5c0

// @f4 0x14062c6c0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:916
namespace f4m_14062c6d0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_15(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_7();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_7() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_15(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14062c6d0

// @f4 0x14062c7d0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:916
namespace f4m_14062c7e0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_16(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_8();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_8() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_16(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14062c7e0

// @f4 0x14062c8e0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAlloc   bstscattertable.h:916
namespace f4m_14062c8f0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_17(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_3() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_17(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14062c8f0

// @f4 0x14062c9f0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:916
namespace f4m_14062ca00 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_14062ca00
{
    unsigned __int64 key;
    void* value;
    void* value2;
    Entry_FUN_14062ca00* next;
};

struct Table_FUN_14062ca00
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_14062ca00* entries;
};

void BSTScatterTableKernel_SetAt_18(Table_FUN_14062ca00* table, Entry_FUN_14062ca00* entries, unsigned int hash, Entry_FUN_14062ca00* source);

void BSTScatterTableBase_Rehash_9(Table_FUN_14062ca00* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_14062ca00* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_14062ca00* entries = (Entry_FUN_14062ca00*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_14062ca00), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_14062ca00* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_18(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14062ca00

// @f4 0x14062cb00
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:916
namespace f4m_14062cb10 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_19(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_2() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_19(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14062cb10

// @f4 0x14062cc10
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:916
namespace f4m_14062cc20 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_20(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_20(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14062cc20

// @f4 0x14062cd20
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTable   bstscattertable.h:916
namespace f4m_14062cd30 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_21(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_10();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_10() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_21(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14062cd30

// @f4 0x14062ce30
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHea   bstscattertable.h:916
namespace f4m_14062ce40 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_22(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_11();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_11() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_22(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14062ce40

// @f4 0x14062cf40
// BSTHashMapBase<BSTHashMapTraits<TESTopicInfo const *,unsigned int,BSTDefaultScatterTable<TESTopicInfo const *,unsigned int> > >::Remove   bsthashmap.h:238
namespace f4m_14062cf50 {
struct UnkTable_14062cf50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062cf50
{
    uint64_t unk00;
    UnkTable_14062cf50 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_4(UnkTable_14062cf50* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_14062cf50* owner, uint64_t* key)
{
    UnkTable_14062cf50* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_4(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062cf50

// @f4 0x14062cf90
// BSTHashMapBase<BSTHashMapTraits<TESTopicInfo const *,TESTopicInfo *,BSTDefaultScatterTable<TESTopicInfo const *,TESTopicInfo *> > >::Remove   bsthashmap.h:238
namespace f4m_14062cfa0 {
struct UnkTable_14062cfa0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062cfa0
{
    uint64_t unk00;
    UnkTable_14062cfa0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_3(UnkTable_14062cfa0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_2(UnkOwner_14062cfa0* owner, uint64_t* key)
{
    UnkTable_14062cfa0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_3(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062cfa0

// @f4 0x14062cfe0
// BSTHashMapBase<BSTHashMapTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *> > >::Rem   bsthashmap.h:238
namespace f4m_14062cff0 {
struct UnkTable_14062cff0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062cff0
{
    uint64_t unk00;
    UnkTable_14062cff0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_5(UnkTable_14062cff0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_3(UnkOwner_14062cff0* owner, uint64_t* key)
{
    UnkTable_14062cff0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_5(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062cff0

// @f4 0x14062d030
// BSTHashMapBase<BSTHashMapTraits<TESTopicInfo const *,BGSSoundOutput *,BSTDefaultScatterTable<TESTopicInfo const *,BGSSoundOutput *> > >::Remove   bsthashmap.h:238
namespace f4m_14062d040 {
struct UnkTable_14062d040
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062d040
{
    uint64_t unk00;
    UnkTable_14062d040 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_6(UnkTable_14062d040* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_4(UnkOwner_14062d040* owner, uint64_t* key)
{
    UnkTable_14062d040* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_6(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062d040

// @f4 0x14062d080
// BSTHashMapBase<BSTHashMapTraits<TESTopicInfo const *,TESActorBase *,BSTDefaultScatterTable<TESTopicInfo const *,TESActorBase *> > >::Remove   bsthashmap.h:238
namespace f4m_14062d090 {
struct UnkTable_14062d090
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062d090
{
    uint64_t unk00;
    UnkTable_14062d090 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_7(UnkTable_14062d090* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_5(UnkOwner_14062d090* owner, uint64_t* key)
{
    UnkTable_14062d090* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_7(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062d090

// @f4 0x14062d0d0
// BSTHashMapBase<BSTHashMapTraits<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTDefaultScatterTable<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA> > >::Remove   bsthashmap.h:238
namespace f4m_14062d0e0 {
struct UnkTable_14062d0e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062d0e0
{
    uint64_t unk00;
    UnkTable_14062d0e0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_8(UnkTable_14062d0e0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_6(UnkOwner_14062d0e0* owner, uint64_t* key)
{
    UnkTable_14062d0e0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_8(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062d0e0

// @f4 0x14062d120
// BSTHashMapBase<BSTHashMapTraits<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTDefaultScatterTable<TESTopicInfo const *,TOPIC_INFO_SCENEDATA> > >::Remove   bsthashmap.h:238
namespace f4m_14062d130 {
struct UnkTable_14062d130
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062d130
{
    uint64_t unk00;
    UnkTable_14062d130 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_9(UnkTable_14062d130* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_7(UnkOwner_14062d130* owner, uint64_t* key)
{
    UnkTable_14062d130* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_9(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062d130

// @f4 0x14062d170
// BSTHashMapBase<BSTHashMapTraits<TESTopicInfo const *,BGSLocalizedString,BSTDefaultScatterTable<TESTopicInfo const *,BGSLocalizedString> > >::Remove   bsthashmap.h:238
namespace f4m_14062d180 {
struct UnkTable_14062d180
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062d180
{
    uint64_t unk00;
    UnkTable_14062d180 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_14062d180* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_8(UnkOwner_14062d180* owner, uint64_t* key)
{
    UnkTable_14062d180* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062d180

// @f4 0x14062d1c0
// BSTHashMapBase<BSTHashMapTraits<TESTopicInfo const *,BSFixedString,BSTDefaultScatterTable<TESTopicInfo const *,BSFixedString> > >::Remove   bsthashmap.h:238
namespace f4m_14062d1d0 {
struct UnkTable_14062d1d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062d1d0
{
    uint64_t unk00;
    UnkTable_14062d1d0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_2(UnkTable_14062d1d0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_9(UnkOwner_14062d1d0* owner, uint64_t* key)
{
    UnkTable_14062d1d0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062d1d0

// @f4 0x14062d210
// BSTHashMapBase<BSTHashMapTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTDefaultScatterTable<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY> > >::Remove   bsthashmap.h:238
namespace f4m_14062d220 {
struct UnkTable_14062d220
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062d220
{
    uint64_t unk00;
    UnkTable_14062d220 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_10(UnkTable_14062d220* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_10(UnkOwner_14062d220* owner, uint64_t* key)
{
    UnkTable_14062d220* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_10(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062d220

// @f4 0x14062d260
// BSTHashMapBase<BSTHashMapTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTDefaultScatterTable<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS> > >::Remove   bsthashmap.h:238
namespace f4m_14062d270 {
struct UnkTable_14062d270
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062d270
{
    uint64_t unk00;
    UnkTable_14062d270 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_11(UnkTable_14062d270* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_11(UnkOwner_14062d270* owner, uint64_t* key)
{
    UnkTable_14062d270* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_11(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062d270

// @f4 0x14062d2b0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:691
namespace f4m_14062d2c0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_4(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_4(self, a, b, c, scratch);
}
}   // namespace f4m_14062d2c0

// @f4 0x14062d2d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:691
namespace f4m_14062d2e0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_3(self, a, b, c, scratch);
}
}   // namespace f4m_14062d2e0

// @f4 0x14062d2f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,B   bstscattertable.h:691
namespace f4m_14062d300 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_5(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_3(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_5(self, a, b, c, scratch);
}
}   // namespace f4m_14062d300

// @f4 0x14062d310
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:691
namespace f4m_14062d320 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_6(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_4(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_6(self, a, b, c, scratch);
}
}   // namespace f4m_14062d320

// @f4 0x14062d330
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:691
namespace f4m_14062d340 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_7(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_5(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_7(self, a, b, c, scratch);
}
}   // namespace f4m_14062d340

// @f4 0x14062d350
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAll   bstscattertable.h:691
namespace f4m_14062d360 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_8(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_6(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_8(self, a, b, c, scratch);
}
}   // namespace f4m_14062d360

// @f4 0x14062d370
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocato   bstscattertable.h:691
namespace f4m_14062d380 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_9(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_7(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_9(self, a, b, c, scratch);
}
}   // namespace f4m_14062d380

// @f4 0x14062d390
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:691
namespace f4m_14062d3a0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_8(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_14062d3a0

// @f4 0x14062d3b0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:691
namespace f4m_14062d3c0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_9(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_14062d3c0

// @f4 0x14062d3d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTab   bstscattertable.h:691
namespace f4m_14062d3e0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_10(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_10(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_10(self, a, b, c, scratch);
}
}   // namespace f4m_14062d3e0

// @f4 0x14062d3f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableH   bstscattertable.h:691
namespace f4m_14062d400 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_11(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_11(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_11(self, a, b, c, scratch);
}
}   // namespace f4m_14062d400

// @f4 0x14062d410
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1159
namespace f4m_14062d420 {
struct HashMap_14062d420
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_4(HashMap_14062d420* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_14062d420* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_4(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d420

// @f4 0x14062d460
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1159
namespace f4m_14062d470 {
struct HashMap_14062d470
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(HashMap_14062d470* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_2(HashMap_14062d470* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_3(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d470

// @f4 0x14062d4b0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BST   bstscattertable.h:1159
namespace f4m_14062d4c0 {
struct HashMap_14062d4c0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_5(HashMap_14062d4c0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_3(HashMap_14062d4c0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_5(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d4c0

// @f4 0x14062d500
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1159
namespace f4m_14062d510 {
struct HashMap_14062d510
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_6(HashMap_14062d510* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_4(HashMap_14062d510* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_6(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d510

// @f4 0x14062d550
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1159
namespace f4m_14062d560 {
struct HashMap_14062d560
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_7(HashMap_14062d560* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_5(HashMap_14062d560* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_7(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d560

// @f4 0x14062d5a0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAlloc   bstscattertable.h:1159
namespace f4m_14062d5b0 {
struct HashMap_14062d5b0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_8(HashMap_14062d5b0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_6(HashMap_14062d5b0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_8(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d5b0

// @f4 0x14062d5f0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:1159
namespace f4m_14062d600 {
struct HashMap_14062d600
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_9(HashMap_14062d600* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_7(HashMap_14062d600* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_9(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d600

// @f4 0x14062d640
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1159
namespace f4m_14062d650 {
struct HashMap_14062d650
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_14062d650* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_8(HashMap_14062d650* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d650

// @f4 0x14062d690
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1159
namespace f4m_14062d6a0 {
struct HashMap_14062d6a0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(HashMap_14062d6a0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_9(HashMap_14062d6a0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d6a0

// @f4 0x14062d6e0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTable   bstscattertable.h:1159
namespace f4m_14062d6f0 {
struct HashMap_14062d6f0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_10(HashMap_14062d6f0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_10(HashMap_14062d6f0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_10(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d6f0

// @f4 0x14062d730
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHea   bstscattertable.h:1159
namespace f4m_14062d740 {
struct HashMap_14062d740
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_11(HashMap_14062d740* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_11(HashMap_14062d740* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_11(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d740

// @f4 0x14062d830
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:370
namespace f4m_14062d840 {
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

bool BSTScatterTableKernel_SetAt_12(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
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
}   // namespace f4m_14062d840

// @f4 0x14062d980
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:370
namespace f4m_14062d990 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_13(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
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
}   // namespace f4m_14062d990

// @f4 0x14062dad0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,B   bstscattertable.h:370
namespace f4m_14062dae0 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_14(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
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
}   // namespace f4m_14062dae0

// @f4 0x14062dc20
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:370
namespace f4m_14062dc30 {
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
    bool BSTScatterTableKernel_SetAt_15(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_4(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_15(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_4(this, entries);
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
}   // namespace f4m_14062dc30

// @f4 0x14062dd70
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:370
namespace f4m_14062dd80 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_5(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_16(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(table, entries);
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
}   // namespace f4m_14062dd80

// @f4 0x14062dec0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAll   bstscattertable.h:370
namespace f4m_14062ded0 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_6(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_17(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_6(table, entries);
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
}   // namespace f4m_14062ded0

// @f4 0x14062e010
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocato   bstscattertable.h:370
namespace f4m_14062e020 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_18(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_14062e020

// @f4 0x14062e1b0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:370
namespace f4m_14062e1c0 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_8(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_19(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_8(table, entries);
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
}   // namespace f4m_14062e1c0

// @f4 0x14062e300
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:370
namespace f4m_14062e310 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_9(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_20(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_9(table, entries);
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
}   // namespace f4m_14062e310

// @f4 0x14062e450
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTab   bstscattertable.h:370
namespace f4m_14062e460 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_10(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_21(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_10(table, entries);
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
}   // namespace f4m_14062e460

// @f4 0x14062e5a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableH   bstscattertable.h:370
namespace f4m_14062e5b0 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_11(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_22(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_11(table, entries);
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
}   // namespace f4m_14062e5b0

// @f4 0x14062e6f0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1077
namespace f4m_14062e700 {
struct HashMap_14062e700
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_14062e700* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_4(HashMap_14062e700* map);

void BSTScatterTableBase_SetAtImpl_12(HashMap_14062e700* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_4(map);
}
}   // namespace f4m_14062e700

// @f4 0x14062e780
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TESTopicInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1077
namespace f4m_14062e790 {
struct HashMap_14062e790
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(HashMap_14062e790* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_5(HashMap_14062e790* map);

void BSTScatterTableBase_SetAtImpl_13(HashMap_14062e790* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_5(map);
}
}   // namespace f4m_14062e790

// @f4 0x14062e810
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BST   bstscattertable.h:1077
namespace f4m_14062e820 {
struct HashMap_14062e820
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_6(HashMap_14062e820* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_6(HashMap_14062e820* map);

void BSTScatterTableBase_SetAtImpl_14(HashMap_14062e820* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_6(map);
}
}   // namespace f4m_14062e820

// @f4 0x14062e8a0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BGSSoundOutput *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1077
namespace f4m_14062e8b0 {
struct HashMap_14062e8b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_7(HashMap_14062e8b0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_7(HashMap_14062e8b0* map);

void BSTScatterTableBase_SetAtImpl_15(HashMap_14062e8b0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_7(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_7(map);
}
}   // namespace f4m_14062e8b0

// @f4 0x14062e930
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TESActorBase *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1077
namespace f4m_14062e940 {
struct HashMap_14062e940
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_8(HashMap_14062e940* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_8(HashMap_14062e940* map);

void BSTScatterTableBase_SetAtImpl_16(HashMap_14062e940* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_8(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_8(map);
}
}   // namespace f4m_14062e940

// @f4 0x14062e9c0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAlloc   bstscattertable.h:1077
namespace f4m_14062e9d0 {
struct HashMap_14062e9d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_14062e9d0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_14062e9d0* map);

void BSTScatterTableBase_SetAtImpl_17(HashMap_14062e9d0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_14062e9d0

// @f4 0x14062ea50
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,TOPIC_INFO_SCENEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<   bstscattertable.h:1077
namespace f4m_14062ea60 {
struct ScatterEntry;
struct ScatterTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;
};

struct ValuePair
{
    void* first;
    void* second;
};

struct PointerKeyPolicy {};

void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_11(ScatterTable* table, ScatterEntry* entries, uint32_t hash,
                  const void* const& key, const ValuePair& value, PointerKeyPolicy& policy);
void BSTScatterTableBase_Rehash_9(ScatterTable* table);

void BSTScatterTableBase_SetAtImpl_18(ScatterTable* table, const void* const& key, const ValuePair& value)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, key, 0);
    const uint32_t hash = computedHash;
    PointerKeyPolicy policy;
    while (!BSTScatterTableKernel_SetAt_11(table, table->entries, hash, key, value, policy))
        BSTScatterTableBase_Rehash_9(table);
}
}   // namespace f4m_14062ea60

// @f4 0x14062eae0
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1077
namespace f4m_14062eaf0 {
struct HashMap_14062eaf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_14062eaf0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_14062eaf0* map);

void BSTScatterTableBase_SetAtImpl_19(HashMap_14062eaf0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_14062eaf0

// @f4 0x14062eb70
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1077
namespace f4m_14062eb80 {
struct HashMap_14062eb80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14062eb80* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14062eb80* map);

void BSTScatterTableBase_SetAtImpl_20(HashMap_14062eb80* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14062eb80

// @f4 0x14062ec00
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_DIFFICULTY,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTable   bstscattertable.h:1077
namespace f4m_14062ec10 {
struct HashMap_14062ec10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_9(HashMap_14062ec10* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_10(HashMap_14062ec10* map);

void BSTScatterTableBase_SetAtImpl_21(HashMap_14062ec10* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_9(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_10(map);
}
}   // namespace f4m_14062ec10

// @f4 0x14062ec90
// BSTScatterTableBase<BSTScatterTableTraits<TESTopicInfo const *,enum CHARISMA_CHALLENGE_SUCCESS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESTopicInfo const *>,BSTScatterTableHea   bstscattertable.h:1077
namespace f4m_14062eca0 {
// Scatter table base: m_pTable is the entry array used by SetAt. // src: PDB 1.10.155
struct ScatterTableBase
{
	char m_pad0[0x20];
	void* m_pTable; // +0x20
};

struct NoOpPreviousValueFunctor
{
};

extern "C" void BSCRC32_GenerateCRC(unsigned int* aiCRC, unsigned __int64 value, int initial);
extern "C" bool BSTScatterTableKernel_SetAt_10(ScatterTableBase* pTableBase, void* pTable, unsigned int aiCRC, const void** aKey, int* aValue, NoOpPreviousValueFunctor* pPreviousValue);
extern "C" void BSTScatterTableBase_Rehash_11(ScatterTableBase* pTableBase);

// BSTScatterTableBase<TESTopicInfo const*, CHARISMA_CHALLENGE_SUCCESS>::SetAtImpl:
// hashes the key and inserts the entry, rehashing until the insert succeeds. // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtImpl_22(ScatterTableBase* pThis, const void** aKey, int* aValue)
{
	unsigned int aiCRC;
	BSCRC32_GenerateCRC(&aiCRC, (unsigned __int64)*aKey, 0);
	unsigned int crc = aiCRC;
	NoOpPreviousValueFunctor previousValue;
	bool result = BSTScatterTableKernel_SetAt_10(pThis, pThis->m_pTable, crc, aKey, aValue, &previousValue);
	while (!result)
	{
		BSTScatterTableBase_Rehash_11(pThis);
		result = BSTScatterTableKernel_SetAt_10(pThis, pThis->m_pTable, crc, aKey, aValue, &previousValue);
	}
	return result;
}
}   // namespace f4m_14062eca0

// @f4 0x14062ed50
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::TopicResultCallBack>::SetNext   tesobjectrefr_events.h:115
namespace f4m_14062ed60 {
// Replaces the handler stored at +0x58, handing the previous one to the new handler first.

struct Handler58_14062ed60
{
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void TakeOver(Handler58_14062ed60* a_previous);
};

struct Owner58_14062ed60
{
	void*      field00;
	void*      field08;
	void*      field10;
	void*      field18;
	void*      field20;
	void*      field28;
	void*      field30;
	void*      field38;
	void*      field40;
	void*      field48;
	void*      field50;
	Handler58_14062ed60* current;
};

void REFREventCallbacks_ConcreteEventCallbackFactory_SetNext(Owner58_14062ed60* a_this, Handler58_14062ed60* a_new)
{
	if (a_this->current) {
		a_new->TakeOver(a_this->current);
	}
	a_this->current = a_new;
}
}   // namespace f4m_14062ed60

// @f4 0x14062f5d0
// `anonymous namespace'::PAFinder::VisitStringsImpl   testopicinfo.cpp:2184
namespace f4m_14062f5e0 {
struct Finder_14062f5e0
{
    char pad0[0x10];
    uint64_t* entries;
    char pad18[8];
    uint32_t count;
    char pad24[4];
    void* sinkA;
    void* sinkB;
    int32_t lastIndex;
    uint8_t dirty;

    int PAFinder_VisitStringsImpl(const uint64_t* key, void* a, void* b);
};

void BSFixedStringCS_op_assign(void* sink, void* value);
void BSFixedString_op_assign(void* sink, void* value);

int Finder_14062f5e0::PAFinder_VisitStringsImpl(const uint64_t* key, void* a, void* b)
{
    for (int32_t i = count - 1; i > lastIndex; --i)
    {
        if (entries[(uint32_t)i] == *key)
        {
            BSFixedStringCS_op_assign(sinkA, a);
            BSFixedString_op_assign(sinkB, b);
            dirty = 1;
            lastIndex = i;
        }
    }
    return 1;
}
}   // namespace f4m_14062f5e0

// @f4 0x1429d8850
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d8860 {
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
}   // namespace f4m_1429d8860

// @f4 0x1429d8880
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d8890 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d8890

// @f4 0x1429d8890
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_1429d88a0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429d88a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_1429d88a0

// @f4 0x1429d88e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d88f0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d88f0

// @f4 0x1429d88f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d8900 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d8900

// @f4 0x1429d8900
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d8910 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d8910

// @f4 0x1429d8910
// `dynamic initializer for '`anonymous namespace'::TopicResultCallBack::sCallbackTypeC''   testopicinfo.cpp:1816
namespace f4m_1429d8920 {
class BSFixedString;

extern BSFixedString DAT_1459db518;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void destroy_sCallbackTypeC();
extern int atexit_f(void (*cleanup)());

void init_sCallbackTypeC()
{
    BSFixedString_ctor_2(&DAT_1459db518, "TopicInfo");
    atexit_f(destroy_sCallbackTypeC);
}
}   // namespace f4m_1429d8920

// @f4 0x1429d8940
// `anonymous namespace'::`dynamic initializer for 'AllForcedREFAliasMap''   testopicinfo.cpp:77
namespace f4m_1429d8950 {
extern uint8_t destroy_AllForcedREFAliasMap;
void* atexit_f(void*);

void* init_AllForcedREFAliasMap(void) {
    return atexit_f(&destroy_AllForcedREFAliasMap);
}
}   // namespace f4m_1429d8950

// @f4 0x1429d8950
// `anonymous namespace'::`dynamic initializer for 'AllGreetDistanceMap''   testopicinfo.cpp:71
namespace f4m_1429d8960 {
extern uint8_t destroy_AllGreetDistanceMap;
void* atexit_f(void*);

void* init_AllGreetDistanceMap(void) {
    return atexit_f(&destroy_AllGreetDistanceMap);
}
}   // namespace f4m_1429d8960

// @f4 0x1429d8960
// `anonymous namespace'::`dynamic initializer for 'AllGroupSaidMap''   testopicinfo.cpp:67
namespace f4m_1429d8970 {
extern uint8_t destroy_AllGroupSaidMap;
void* atexit_f(void*);

void* init_AllGroupSaidMap(void) {
    return atexit_f(&destroy_AllGroupSaidMap);
}
}   // namespace f4m_1429d8970

// @f4 0x1429d8970
// `anonymous namespace'::`dynamic initializer for 'AllOverrideFilenameMap''   testopicinfo.cpp:76
namespace f4m_1429d8980 {
extern uint8_t destroy_AllOverrideFilenameMap;
void* atexit_f(void*);

void* init_AllOverrideFilenameMap(void) {
    return atexit_f(&destroy_AllOverrideFilenameMap);
}
}   // namespace f4m_1429d8980

// @f4 0x1429d8980
// `anonymous namespace'::`dynamic initializer for 'AllParentInfoGroupMap''   testopicinfo.cpp:75
namespace f4m_1429d8990 {
extern uint8_t destroy_AllParentInfoGroupMap;
void* atexit_f(void*);

void* init_AllParentInfoGroupMap(void) {
    return atexit_f(&destroy_AllParentInfoGroupMap);
}
}   // namespace f4m_1429d8990

// @f4 0x1429d8990
// `anonymous namespace'::`dynamic initializer for 'AllPromptMap''   testopicinfo.cpp:68
namespace f4m_1429d89a0 {
extern uint8_t destroy_AllPromptMap;
void* atexit_f(void*);

void* init_AllPromptMap(void) {
    return atexit_f(&destroy_AllPromptMap);
}
}   // namespace f4m_1429d89a0

// @f4 0x1429d89a0
// `anonymous namespace'::`dynamic initializer for 'AllQuestStageMap''   testopicinfo.cpp:72
namespace f4m_1429d89b0 {
extern uint8_t destroy_AllQuestStageMap;
void* atexit_f(void*);

void* init_AllQuestStageMap(void) {
    return atexit_f(&destroy_AllQuestStageMap);
}
}   // namespace f4m_1429d89b0

// @f4 0x1429d89b0
// `anonymous namespace'::`dynamic initializer for 'AllSceneListMap''   testopicinfo.cpp:70
namespace f4m_1429d89c0 {
extern uint8_t destroy_AllSceneListMap;
void* atexit_f(void*);

void* init_AllSceneListMap(void) {
    return atexit_f(&destroy_AllSceneListMap);
}
}   // namespace f4m_1429d89c0

// @f4 0x1429d89c0
// `anonymous namespace'::`dynamic initializer for 'AllSoundOutput''   testopicinfo.cpp:84
namespace f4m_1429d89d0 {
extern uint8_t destroy_AllSoundOutput;
void* atexit_f(void*);

void* init_AllSoundOutput(void) {
    return atexit_f(&destroy_AllSoundOutput);
}
}   // namespace f4m_1429d89d0

// @f4 0x1429d89d0
// `anonymous namespace'::`dynamic initializer for 'AllSpeakerMap''   testopicinfo.cpp:69
namespace f4m_1429d89e0 {
extern uint8_t destroy_AllSpeakerMap;
void* atexit_f(void*);

void* init_AllSpeakerMap(void) {
    return atexit_f(&destroy_AllSpeakerMap);
}
}   // namespace f4m_1429d89e0

// @f4 0x1429d89e0
// `anonymous namespace'::`dynamic initializer for 'AllSpeechChallengeMap''   testopicinfo.cpp:78
namespace f4m_1429d89f0 {
extern uint8_t destroy_AllSpeechChallengeMap;
void* atexit_f(void*);

void* init_AllSpeechChallengeMap(void) {
    return atexit_f(&destroy_AllSpeechChallengeMap);
}
}   // namespace f4m_1429d89f0

// @f4 0x1429d89f0
// `anonymous namespace'::`dynamic initializer for 'AllSuccessChallengeMap''   testopicinfo.cpp:73
namespace f4m_1429d8a00 {
extern uint8_t destroy_AllSuccessChallengeMap;
void* atexit_f(void*);

void* init_AllSuccessChallengeMap(void) {
    return atexit_f(&destroy_AllSuccessChallengeMap);
}
}   // namespace f4m_1429d8a00

// @f4 0x1429d8a00
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d8a10 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
    DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d8a10

// @f4 0x1429d8a20
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d8a30 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d8a30

// @f4 0x1429d8a40
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d8a50 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d8a50

// @f4 0x1429d8a50
// `anonymous namespace'::`dynamic initializer for 'InfoMapLock''   testopicinfo.cpp:80
namespace f4m_1429d8a60 {
extern uint8_t DAT_1459db510;
void* BSReadWriteLock_ctor(void*);

void* init_InfoMapLock(void) {
    return BSReadWriteLock_ctor(&DAT_1459db510);
}
}   // namespace f4m_1429d8a60

// @f4 0x1429d8a60
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d8a70 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d8a70

// @f4 0x1429d8a80
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d8a90 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d8a90

// @f4 0x1429d8aa0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d8ab0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d8ab0

// @f4 0x1429d8ac0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d8ad0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d8ad0

// @f4 0x1429d8e40
// `anonymous namespace'::`dynamic initializer for 'sTopicInfoCallbackFactory''   testopicinfo.cpp:1817
namespace f4m_1429d8e50 {
const char* BSFixedString_QString(void* name);
void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* factory);
int atexit_f(void (*handler)());
void destroy_sTopicInfoCallbackFactory();

extern char DAT_1459db518;
extern void* sTopicInfoCallbackFactory_f;
extern char DAT_1459db528[0x50];
extern void* DAT_1459db578;
extern void* DAT_142cbe128[];

// Static initializer: sets up the terminal-run-results callback factory with its event name and registers an exit handler.
void init_sTopicInfoCallbackFactory()
{
    const char* name = BSFixedString_QString(&DAT_1459db518);
    sTopicInfoCallbackFactory_f = DAT_142cbe128;
    DAT_1459db578 = 0;
    strncpy_s(DAT_1459db528, 0x50, name, 0x4f);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(&sTopicInfoCallbackFactory_f);
    atexit_f(destroy_sTopicInfoCallbackFactory);
}
}   // namespace f4m_1429d8e50

// @f4 0x1429d8ea0
// `anonymous namespace'::`dynamic initializer for 'sTopicInfoFactory''   testopicinfo.cpp:87
namespace f4m_1429d8eb0 {
extern unsigned char sTopicInfoFactory_f;   // shared table entry passed by address

void IFormFactory_RegisterFormFactory(unsigned char marker, const void* entry);
void atexit_f(void* handler);
void destroy_sTopicInfoFactory();

// Reports the tagged marker with the table entry, then registers the local
// handler with the companion block.
void init_sTopicInfoFactory()
{
    IFormFactory_RegisterFormFactory(0x4F, &sTopicInfoFactory_f);
    atexit_f(destroy_sTopicInfoFactory);
}
}   // namespace f4m_1429d8eb0

// @f4 0x1429d8ed0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d8ee0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459db594;
extern float DAT_1459db598;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459db594 = fBS2HkScaleSC_f;
	DAT_1459db598 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d8ee0

// @f4 0x1429d8f00
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d8f10 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459db584;
extern float DAT_1459db588;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459db584 = fHk2BSScaleSC;
	DAT_1459db588 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d8f10

// @f4 0x142b6fc90
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6fca0 {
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
}   // namespace f4m_142b6fca0

// @f4 0x142b6fcf0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6fd00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b6fd00

// @f4 0x142b6fd00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6fd10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b6fd10

// @f4 0x142b6fd10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6fd20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b6fd20

// @f4 0x142b6fd20
// `dynamic atexit destructor for '`anonymous namespace'::TopicResultCallBack::sCallbackTypeC''
namespace f4m_142b6fd30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459db518;
void BSFixedString_dtor(void *object);

void destroy_sCallbackTypeC() { BSFixedString_dtor(&DAT_1459db518); }
}   // namespace f4m_142b6fd30

// @f4 0x142b6fd30
// `anonymous namespace'::`dynamic atexit destructor for 'AllForcedREFAliasMap''
namespace f4m_142b6fd40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717c20;
void BSTScatterTableBase_dtor(void *object);

void destroy_AllForcedREFAliasMap_2() { BSTScatterTableBase_dtor(&DAT_143717c20); }
}   // namespace f4m_142b6fd40

// @f4 0x142b6fd40
// `anonymous namespace'::`dynamic atexit destructor for 'AllGreetDistanceMap''
namespace f4m_142b6fd50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717b30;
void BSTScatterTableBase_dtor(void *object);

void destroy_AllGreetDistanceMap_2() { BSTScatterTableBase_dtor(&DAT_143717b30); }
}   // namespace f4m_142b6fd50

// @f4 0x142b6fd50
// `anonymous namespace'::`dynamic atexit destructor for 'AllGroupSaidMap''
namespace f4m_142b6fd60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717a70;
void BSTScatterTableBase_dtor_3(void *object);

void destroy_AllGroupSaidMap_2() { BSTScatterTableBase_dtor_3(&DAT_143717a70); }
}   // namespace f4m_142b6fd60

// @f4 0x142b6fd60
// `anonymous namespace'::`dynamic atexit destructor for 'AllOverrideFilenameMap''
namespace f4m_142b6fd70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717bf0;
void BSTScatterTableBase_dtor_9(void *object);

void destroy_AllOverrideFilenameMap_2() { BSTScatterTableBase_dtor_9(&DAT_143717bf0); }
}   // namespace f4m_142b6fd70

// @f4 0x142b6fd70
// `anonymous namespace'::`dynamic atexit destructor for 'AllParentInfoGroupMap''
namespace f4m_142b6fd80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717bc0;
void BSTScatterTableBase_dtor_2(void *object);

void destroy_AllParentInfoGroupMap_2() { BSTScatterTableBase_dtor_2(&DAT_143717bc0); }
}   // namespace f4m_142b6fd80

// @f4 0x142b6fd80
// `anonymous namespace'::`dynamic atexit destructor for 'AllPromptMap''
namespace f4m_142b6fd90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717aa0;
void BSTScatterTableBase_dtor_8(void *object);

void destroy_AllPromptMap_2() { BSTScatterTableBase_dtor_8(&DAT_143717aa0); }
}   // namespace f4m_142b6fd90

// @f4 0x142b6fd90
// `anonymous namespace'::`dynamic atexit destructor for 'AllQuestStageMap''
namespace f4m_142b6fda0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717b60;
void BSTScatterTableBase_dtor_6(void *object);

void destroy_AllQuestStageMap_2() { BSTScatterTableBase_dtor_6(&DAT_143717b60); }
}   // namespace f4m_142b6fda0

// @f4 0x142b6fda0
// `anonymous namespace'::`dynamic atexit destructor for 'AllSceneListMap''
namespace f4m_142b6fdb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717b00;
void BSTScatterTableBase_dtor_7(void *object);

void destroy_AllSceneListMap_2() { BSTScatterTableBase_dtor_7(&DAT_143717b00); }
}   // namespace f4m_142b6fdb0

// @f4 0x142b6fdb0
// `anonymous namespace'::`dynamic atexit destructor for 'AllSoundOutput''
namespace f4m_142b6fdc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717c80;
void BSTScatterTableBase_dtor_4(void *object);

void destroy_AllSoundOutput_2() { BSTScatterTableBase_dtor_4(&DAT_143717c80); }
}   // namespace f4m_142b6fdc0

// @f4 0x142b6fdc0
// `anonymous namespace'::`dynamic atexit destructor for 'AllSpeakerMap''
namespace f4m_142b6fdd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717ad0;
void BSTScatterTableBase_dtor_5(void *object);

void destroy_AllSpeakerMap_2() { BSTScatterTableBase_dtor_5(&DAT_143717ad0); }
}   // namespace f4m_142b6fdd0

// @f4 0x142b6fdd0
// `anonymous namespace'::`dynamic atexit destructor for 'AllSpeechChallengeMap''
namespace f4m_142b6fde0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717c50;
void BSTScatterTableBase_dtor_10(void *object);

void destroy_AllSpeechChallengeMap_2() { BSTScatterTableBase_dtor_10(&DAT_143717c50); }
}   // namespace f4m_142b6fde0

// @f4 0x142b6fde0
// `anonymous namespace'::`dynamic atexit destructor for 'AllSuccessChallengeMap''
namespace f4m_142b6fdf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143717b90;
void BSTScatterTableBase_dtor_11(void *object);

void destroy_AllSuccessChallengeMap_2() { BSTScatterTableBase_dtor_11(&DAT_143717b90); }
}   // namespace f4m_142b6fdf0

// @f4 0x142b70030
// `anonymous namespace'::`dynamic atexit destructor for 'sTopicInfoCallbackFactory''
namespace f4m_142b70040 {
extern unsigned char DAT_142cbe128[];
extern void* sTopicInfoCallbackFactory_f;

void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);

void destroy_sTopicInfoCallbackFactory()
{
    sTopicInfoCallbackFactory_f = DAT_142cbe128;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(&sTopicInfoCallbackFactory_f);
    REFREventCallbacks_IEventCallbackFactory_dtor(&sTopicInfoCallbackFactory_f);
}
}   // namespace f4m_142b70040
