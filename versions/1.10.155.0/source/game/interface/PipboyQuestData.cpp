#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include <type_traits>
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x140c34ff0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c35000 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c35000

// @f4 0x140c35040
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c35050 {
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
}   // namespace f4m_140c35050

// @f4 0x140c35090
// PipboyQuestData::PipboyQuestData   pipboyquestdata.cpp:126
namespace f4m_140c350a0 {
// addr: 0x140c350a0
// src: reasoned constructor of the pipboy quest data group (class layout and vtables from the symbol map)

extern void PipboyDataGroup_ctor(void* self, void* arThrottleManager, void* arValue);
extern void* DAT_142d2bec8[];
extern void* DAT_142d2bef0[];
extern void* DAT_142d2bf08[];
extern char DAT_143785ae0[];

struct PipboyDataGroup_140c350a0
{
    PipboyDataGroup_140c350a0(void* arThrottleManager, void* arValue, void** apVtable)
    {
        PipboyDataGroup_ctor(this, arThrottleManager, arValue);
        vftable = apVtable;
    }
    void* vftable;
    uint8_t pad08[0x90];
};

struct ObjectiveMap_140c350a0
{
    ObjectiveMap_140c350a0() : uiSize(0), uiFree(0), uiAvail(0), pSentinel(DAT_143785ae0), pEntries(0) {}

    uint8_t pad00[0xc];
    uint32_t uiSize;     // 0C
    uint32_t uiFree;     // 10
    uint32_t uiAvail;    // 14
    void* pSentinel;     // 18
    uint8_t pad20[0x8];
    void* pEntries;      // 28
};

struct PipboyQuestData_140c350a0 : public PipboyDataGroup_140c350a0
{
    PipboyQuestData_140c350a0(void* arThrottleManager, void* arQuestArray);

    void* vftablePlayerQuestEventSink;        // 98
    void* vftableQuestEventSink;              // A0
    unsigned int uiSortIndex;                 // A8
    void* pQuestArray;                        // B0
    ObjectiveMap_140c350a0 ObjectivesByQuest; // B8
};

PipboyQuestData_140c350a0::PipboyQuestData_140c350a0(void* arThrottleManager, void* arQuestArray)
    : PipboyDataGroup_140c350a0(arThrottleManager, arQuestArray, DAT_142d2bec8), vftablePlayerQuestEventSink(DAT_142d2bef0), vftableQuestEventSink(DAT_142d2bf08), uiSortIndex(0), pQuestArray(arQuestArray)
{
}
}   // namespace f4m_140c350a0

// @f4 0x140c352f0
// PipboyQuestData::DoClearData   pipboyquestdata.cpp:133
namespace f4m_140c35300 {
extern "C" void PipboyArray_Clear(void* self);
extern "C" void BSTScatterTableBase_ForEachImpl(void* self, void* out);
extern "C" void BSTScatterTableKernel_NoOpFunctor(void* self, void* out);

struct Cls_140c35300 {
    uint8_t unk00[0xa8];
    uint32_t unk_a8;
    uint8_t unk_ac[4];
    void* unk_b0;
    uint8_t unk_b8[8];
    uint8_t unk_c0[0x20];
    void* unk_e0;
};

struct Sub_140c35300 {
    uint8_t unk00[4];
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Node_140c35300 {
    uint8_t unk00[0x10];
    uint8_t unk10[8];
    void* unk18;
};

extern "C" void PipboyQuestData_DoClearData(Cls_140c35300* self)
{
    PipboyArray_Clear(self->unk_b0);
    Sub_140c35300* sub = reinterpret_cast<Sub_140c35300*>(reinterpret_cast<uint8_t*>(self) + 0xc0);
    self->unk_a8 = 0xfffffffeU;
    uint8_t out[8];
    BSTScatterTableBase_ForEachImpl(sub, out);
    Node_140c35300* node = static_cast<Node_140c35300*>(sub->unk20);
    if (node != nullptr) {
        uint32_t count = sub->unk04;
        if (count != 0) {
            void* zero = nullptr;
            do {
                --count;
                if (node->unk18 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor(node, &node->unk10);
                    node->unk18 = zero;
                }
                node = reinterpret_cast<Node_140c35300*>(reinterpret_cast<uint8_t*>(node) + 0x20);
            } while (count != 0);
        }
    } else {
        sub->unk04 = 0;
    }
    uint32_t n = sub->unk04;
    sub->unk08 = n;
    sub->unk0c = n;
}
}   // namespace f4m_140c35300

// @f4 0x140c35390
// PipboyQuestData::DoClearSink   pipboyquestdata.cpp:150
namespace f4m_140c353a0 {
extern "C" void PlayerCharacterQuestEvent_UnregisterSink(void* self);
extern "C" void TESQuestEvent_UnregisterSink(void* self);

extern "C" void PipboyQuestData_DoClearSink(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* first = (p != nullptr) ? p + 0x98 : (uint8_t*)nullptr;
    PlayerCharacterQuestEvent_UnregisterSink(first);
    void* second = (p != nullptr) ? p + 0xA0 : (uint8_t*)nullptr;
    TESQuestEvent_UnregisterSink(second);
}
}   // namespace f4m_140c353a0

// @f4 0x140c353e0
// PipboyQuestData::GetQuestFromInfo   pipboyquestdata.cpp:581
namespace f4m_140c353f0 {
struct FUN_140c353f0_Form
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

FUN_140c353f0_Form* TESForm_GetFormByNumericID(uint32_t id); // looks a form up by id

// Reasoned: the form with the id when it is of type 0x50, else NULL.
FUN_140c353f0_Form* PipboyQuestData_GetQuestFromInfo(uint32_t id)
{
    FUN_140c353f0_Form* form = TESForm_GetFormByNumericID(id);
    if (form && form->formType == 0x50)
        return form;
    return NULL;
}
}   // namespace f4m_140c353f0

// @f4 0x140c35410
// PipboyQuestData::ProcessEvent   pipboyquestdata.cpp:733
namespace f4m_140c35420 {
class TESQuest : public TESForm {
public:
  unsigned char questState[0xd7];
  unsigned char ucQuestType;
};
class BGSQuestObjective {
public:
  BSFixedString displayText;
  TESQuest *pOwningQuest;
};
class BGSInstancedQuestObjective {
public:
  BGSQuestObjective *pObjective;
  unsigned uiInstanceID;
  bool IsMisc() const {
    TESQuest *quest = pObjective->pOwningQuest;
    return quest && quest->ucQuestType == 6;
  }
};
namespace PlayerCharacterQuestEvent {
struct Event {
  enum Type { Added, Updated, Removed, TargetAdded, TargetRemoved } ChangeType;
  BGSInstancedQuestObjective *pQuestObjective;
};
} // namespace PlayerCharacterQuestEvent
namespace TESQuestEvent {
struct Event;
}
enum BSEventNotifyControl { Continue };
template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class PipboyDataGroup {
public:
  virtual ~PipboyDataGroup();
  unsigned char groupData[0x90];
};
class PipboyObject;
class PipboyArray;
template <class T, class U> struct BSTTuple {
  T first;
  U second;
  BSTTuple(T a, U b) : first(a), second(b) {}
  BSTTuple(const BSTTuple &rhs) : first(rhs.first), second(rhs.second) {}
};
typedef BSTTuple<TESQuest *, uint64_t> QuestKey;
extern QuestKey PipboyQuestData_MiscQuestKeySC;
extern BSFixedString PipboyQuestData_ObjectiveArrayKeySC;
extern void PipboyDataGroup_LockDataGroup(PipboyDataGroup *);
extern void PipboyDataGroup_UnlockDataGroup(PipboyDataGroup *);
extern PipboyArray *PipboyObject_GetMember(PipboyObject *, const BSFixedString &);
class QuestMenuUtils {
public:
  static bool IsValidForJournal(const BGSInstancedQuestObjective &);
};
class PipboyQuestData : public PipboyDataGroup,
                        public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                        public BSTEventSink<TESQuestEvent::Event> {
  PipboyObject *GetQuest(const QuestKey &);
  PipboyObject *GetObjective(const BGSInstancedQuestObjective *,
                             PipboyObject *);
  void UpdateObjective(const BGSInstancedQuestObjective &, PipboyObject &);
  void RemoveQuestObjective(const BGSInstancedQuestObjective *, PipboyObject *);
  void AddObjectiveToQuest(const BGSInstancedQuestObjective &, PipboyArray *);
  PipboyObject *GenerateMiscQuest();
  PipboyObject *GenerateStandardQuest(const BGSInstancedQuestObjective *);
  void RemoveQuest(const BGSInstancedQuestObjective *);
  void UpdateQuestTarget(const BGSInstancedQuestObjective *);
  QuestKey GetKey(const BGSInstancedQuestObjective *obj) {
    return obj && obj->IsMisc()
               ? PipboyQuestData_MiscQuestKeySC
               : QuestKey(obj->pObjective->pOwningQuest, obj->uiInstanceID);
  }

protected:
  virtual BSEventNotifyControl
  ProcessEvent(const PlayerCharacterQuestEvent::Event &,
               BSTEventSource<PlayerCharacterQuestEvent::Event> *);
};

// src: PC_PDB_2019 0x140c35420
BSEventNotifyControl PipboyQuestData::ProcessEvent(
    const PlayerCharacterQuestEvent::Event &arEvent,
    BSTEventSource<PlayerCharacterQuestEvent::Event> *) {
  typedef PlayerCharacterQuestEvent::Event Event;
  PipboyDataGroup_LockDataGroup(this);
  switch (arEvent.ChangeType) {
  case Event::Added:
    if (QuestMenuUtils::IsValidForJournal(*arEvent.pQuestObjective)) {
      QuestKey key = GetKey(arEvent.pQuestObjective);
      PipboyObject *quest = GetQuest(key);
      if (!quest) {
        if (arEvent.pQuestObjective->IsMisc())
          GenerateMiscQuest();
        else
          GenerateStandardQuest(arEvent.pQuestObjective);
      } else
        AddObjectiveToQuest(*arEvent.pQuestObjective,
                            PipboyObject_GetMember(quest, PipboyQuestData_ObjectiveArrayKeySC));
    }
    break;
  case Event::Updated: {
    QuestKey key = GetKey(arEvent.pQuestObjective);
    PipboyObject *quest = GetQuest(key);
    if (QuestMenuUtils::IsValidForJournal(*arEvent.pQuestObjective)) {
      if (quest) {
        PipboyObject *obj = GetObjective(arEvent.pQuestObjective, quest);
        if (!obj)
          AddObjectiveToQuest(*arEvent.pQuestObjective,
                              PipboyObject_GetMember(quest, PipboyQuestData_ObjectiveArrayKeySC));
        else
          UpdateObjective(*arEvent.pQuestObjective, *obj);
      } else if (arEvent.pQuestObjective->IsMisc())
        GenerateMiscQuest();
      else
        GenerateStandardQuest(arEvent.pQuestObjective);
    } else if (quest)
      RemoveQuestObjective(arEvent.pQuestObjective, quest);
    break;
  }
  case Event::Removed:
    RemoveQuest(arEvent.pQuestObjective);
    break;
  case Event::TargetAdded:
  case Event::TargetRemoved:
    UpdateQuestTarget(arEvent.pQuestObjective);
    break;
  }
  PipboyDataGroup_UnlockDataGroup(this);
  return Continue;
}
}   // namespace f4m_140c35420

// @f4 0x140c36470
// PipboyQuestData::PopulateObjectivesData   pipboyquestdata.cpp:390
namespace f4m_140c36480 {
extern uint64_t pPlayer;
extern uint64_t TESForm_GetFormByNumericID(uint32_t);
extern void PipboyQuestData_AddObjectiveToQuest(uint64_t, uint64_t, uint64_t);
extern uint64_t QuestMenuUtils_IsValidForJournal(uint64_t);

void PipboyQuestData_PopulateObjectivesData(uint64_t argument1,int argument2,int argument3,uint64_t argument4)
{
  bool value1;
  char value2;
  int64_t value3;
  int64_t *value4;
  int64_t *value5;
  int64_t frame28[2];

  value3 = 0;
  if ((argument2 == 0) && (argument3 == 0)) {
    value1 = true;
  }
  else {
    value1 = false;
    value3 = TESForm_GetFormByNumericID((uint32_t)(argument2));
    if (value3 == 0) {
      return;
    }
    if (*(char *)(value3 + 0x1a) != 'P') {
      return;
    }
  }
  if (*(int *)(pPlayer + 0x7e8) == 0) {
    value5 = (int64_t *)0x0;
  }
  else {
    value5 = *(int64_t **)(pPlayer + 0x7d8);
  }
  while( true ) {
    if (*(uint32_t *)(pPlayer + 0x7e8) == 0) {
      value4 = (int64_t *)0x0;
    }
    else {
      value4 = (int64_t *)
               ((uint64_t)*(uint32_t *)(pPlayer + 0x7e8) * 0x10 +
               *(int64_t *)(pPlayer + 0x7d8));
    }
    if (value5 == value4) break;
    frame28[0] = *value5;
    frame28[1] = value5[1];
    value2 = (char)QuestMenuUtils_IsValidForJournal((uint64_t)(frame28));
    if ((value2 != '\0') &&
       (((*(int64_t *)(frame28[0] + 8) == value3 && ((int)frame28[1] == argument3)) ||
        ((value1 && (*(char *)(*(int64_t *)(frame28[0] + 8) + 0xf7) == '\x06')))))) {
      PipboyQuestData_AddObjectiveToQuest((uint64_t)(argument1), (uint64_t)(frame28), (uint64_t)(argument4));
    }
    value5 = value5 + 2;
  }
  return;
}
}   // namespace f4m_140c36480

// @f4 0x140c36580
// PipboyQuestData::GetQuest   pipboyquestdata.cpp:270
namespace f4m_140c36590 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

class TESQuest {
public:
    unsigned int GetFormID() const { return formID; }

private:
    char formState[0x14];
    unsigned int formID;
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;

    bool operator==(const BSTTuple& other) const {
        return first == other.first && second == other.second;
    }
};

class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    unsigned int uiId;
    bool dirtyToGame;
    bool dirtyToCompanion;
    PipboyValue* parent;
};

class PipboyMemberMap {
    struct MemberEntry {
        BSFixedString name;
        PipboyValue* value;
        MemberEntry* next;
    };

    MemberEntry* FindMember(const BSFixedString& name) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(name.pData), 0);
        MemberEntry* match = nullptr;
        if (entries) {
            MemberEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->name.pData == name.pData) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return match;
    }

public:
    template <class T>
    bool GetAt(const BSFixedString& name, T*& value) const {
        if (MemberEntry* entry = FindMember(name)) {
            value = static_cast<T*>(entry->value);
            return true;
        }
        return false;
    }

private:
    unsigned int tableState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    MemberEntry* endOfChain;
    uint64_t allocatorState;
    MemberEntry* entries;
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    T* GetMember(const BSFixedString& name) const {
        T* value = nullptr;
        members.GetAt(name, value);
        return value;
    }

private:
    uint64_t objectState;
    PipboyMemberMap members;
};

class PipboyUInt : public PipboyValue {
public:
    unsigned int GetValue() const { return value; }

private:
    unsigned int value;
};

class PipboyArray : public PipboyValue {
public:
    unsigned int GetSize() const;
    PipboyValue* operator[](unsigned int index) const { return values[index]; }

private:
    PipboyValue** values;
    unsigned int capacity;
    unsigned int size;
};

typedef BSTTuple<TESQuest*, uint64_t> QuestKey;
extern const QuestKey PipboyQuestData_MiscQuestKeySC;
extern const BSFixedString PipboyQuestData_FormIDKeySC;
extern const BSFixedString PipboyQuestData_InstanceKeySC;

class PipboyQuestData {
    PipboyObject* GetQuest(const QuestKey& quest);

    char dataGroup[0xb0];
    PipboyArray* quests;
};

// src: PC_PDB_2019 0x140c36590
PipboyObject* PipboyQuestData::GetQuest(const QuestKey& quest) {
    const unsigned int formID = quest == PipboyQuestData_MiscQuestKeySC ? 0 : quest.first->GetFormID();
    for (unsigned int index = 0; index < quests->GetSize(); ++index) {
        const PipboyObject* entry = static_cast<PipboyObject*>((*quests)[index]);
        const unsigned int entryFormID = entry->GetMember<PipboyUInt>(PipboyQuestData_FormIDKeySC)->GetValue();
        const PipboyUInt* entryInstance = entry->GetMember<PipboyUInt>(PipboyQuestData_InstanceKeySC);
        if (formID == entryFormID && quest.second == entryInstance->GetValue())
            return static_cast<PipboyObject*>((*quests)[index]);
    }
    return nullptr;
}
}   // namespace f4m_140c36590

// @f4 0x140c36720
// PipboyQuestData::GetObjective   pipboyquestdata.cpp:292
namespace f4m_140c36730 {
class TESQuest {
public:
    unsigned char unknown[0xf7];
    unsigned char questType;
};

class BGSQuestObjective {
public:
    void* unknown;
    TESQuest* quest;
};

class BGSInstancedQuestObjective {
public:
    bool operator==(const BGSInstancedQuestObjective& other) const;

    BGSQuestObjective* objective;
    uint32_t instanceID;
    uint32_t state;
};

class BGSInstancedQuestObjectiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const BGSInstancedQuestObjective& operator[](uint32_t index) const {
        return static_cast<const BGSInstancedQuestObjective*>(data)[index];
    }
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& crc, const void* __restrict bytes, uint32_t count, uint32_t seed);
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

struct QuestInstanceKey {
    QuestInstanceKey(TESQuest* quest, uint64_t instanceID) : quest(quest), instanceID(instanceID) {}
    QuestInstanceKey(const QuestInstanceKey& other) : quest(other.quest), instanceID(other.instanceID) {}

    bool operator==(const QuestInstanceKey& other) const {
        return quest == other.quest && instanceID == other.instanceID;
    }

    TESQuest* quest;
    uint64_t instanceID;
};

extern const QuestInstanceKey PipboyQuestData_MiscQuestKeySC;
extern uint64_t PipboyQuestData_ObjectiveArrayKeySC;

inline QuestInstanceKey GetQuestInstanceKey(const BGSInstancedQuestObjective* objective) {
    return objective && objective->objective->quest && objective->objective->quest->questType == 6
        ? PipboyQuestData_MiscQuestKeySC
        : QuestInstanceKey(objective->objective->quest, objective->instanceID);
}

inline void HashKey(uint32_t& crc, const QuestInstanceKey& key) {
    BSCRC32::GenerateCRC(crc, &key, sizeof(key), 0);
}

inline void HashKey(uint32_t& crc, uint64_t key) {
    BSCRC32::GenerateCRC(crc, key, 0);
}

template <class Key, class Value>
class QuestScatterTable {
public:
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

    const Entry* Find(const Key& key) const {
        uint32_t hash;
        HashKey(hash, key);
        const Entry* entry = entries ? entries + ((capacity - 1) & hash) : nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    break;
                }
                entry = entry->next;
                if (entry && entry == sentinel) {
                    return nullptr;
                }
            } while (entry);
            return entry;
        }
        return nullptr;
    }

    bool GetAt(const Key& key, Value& value) const {
        const Entry* entry = Find(key);
        if (!entry) {
            return false;
        }
        value = entry->value;
        return true;
    }

    char unknown00[0xc];
    uint32_t capacity;
    char unknown10[8];
    const Entry* sentinel;
    char unknown20[8];
    Entry* entries;
};

class PipboyObject {
public:
    char unknown00[0x18];
    QuestScatterTable<uint64_t, class PipboyArray*> members;
};

class PipboyArray {
public:
    char unknown00[0x18];
    PipboyObject** values;
};

class PipboyQuestData {
    PipboyObject* GetObjective(const BGSInstancedQuestObjective* objective, PipboyObject* quest);

    char unknown00[0xb8];
    QuestScatterTable<QuestInstanceKey, BGSInstancedQuestObjectiveArray*> objectives;
};

// src: PC_PDB_2019 0x140c36730
PipboyObject* PipboyQuestData::GetObjective(const BGSInstancedQuestObjective* objective, PipboyObject* quest) {
    const QuestInstanceKey key = GetQuestInstanceKey(objective);
    BGSInstancedQuestObjectiveArray* instances = nullptr;
    objectives.GetAt(key, instances);
    if (instances) {
        for (uint32_t index = 0; index < instances->size; ++index) {
            if (*objective == (*instances)[index]) {
                PipboyArray* children = nullptr;
                quest->members.GetAt(PipboyQuestData_ObjectiveArrayKeySC, children);
                return children->values[index];
            }
        }
    }
    return nullptr;
}
}   // namespace f4m_140c36730

// @f4 0x140c368e0
// PipboyQuestData::GetQuestTargetInfo   pipboyquestdata.cpp:592
namespace f4m_140c368f0 {
// The lookup table the object is resolved in.  src: reasoned name
extern "C" void* pPlayer;

// Resolves the looked-up object.  src: traced callee
extern "C" void PlayerCharacter_GetQuestTargetArray(void* table, void* key, void** out);

// Reads the query result for the object.  src: traced callee
extern "C" void BGSQuestObjective_VisitTargets(void* object, void* result);

// The lookup key resolved for the object.  src: reasoned name
struct LookupKey {
    void* value;  // 0x00
};

// The query result: the object and the reported value.  src: reasoned name
struct QueryResult {
    void* object;    // 0x00
    uint8_t found;   // 0x08
    uint8_t pad09[0x03];
    uint32_t value;  // 0x0c
};

// The owner holding a state word at 0x0c.  src: reasoned name
struct QueryOwner {
    void* object;       // 0x00
    uint8_t pad08[0x04];
    int32_t state;      // 0x0c
};

// Queries the object's value when it is in a queryable state.
// src: reasoned name
bool QueryOwner_GetValue(QueryOwner* self, uint32_t* out)
{
    bool result = false;

    if ((uint32_t)(self->state - 2) > 3) {
        void* target = NULL;
        LookupKey key;
        key.value = *(void**)((char*)self->object + 8);

        PlayerCharacter_GetQuestTargetArray(pPlayer, &key, &target);
        if (target != NULL) {
            QueryResult query;
            query.object = target;
            query.found = 0;
            query.value = 0;
            BGSQuestObjective_VisitTargets(self->object, &query);

            if (query.found != 0) {
                *out = query.value;
                result = true;
            }
        }
    }

    return result;
}
}   // namespace f4m_140c368f0

// @f4 0x140c36980
// PipboyQuestData::UpdateQuestTarget   pipboyquestdata.cpp:618
namespace f4m_140c36990 {
// PipboyQuestData_UpdateQuestTarget: finds the Pipboy entry for a reference, then for every child value either
// stores a new integer value (when the reference's count is known) or clears it.

struct PipboyKey
{
    PipboyKey() {}
    PipboyKey(void* o, uint64_t i) : object(o), index(i) {}
    PipboyKey(const PipboyKey& other) : object(other.object), index(other.index) {}
    void* object;                // 00
    uint64_t index;              // 08
};

struct RefForm
{
    uint8_t pad00[0xf7];
    uint8_t formType;            // F7
};

struct RefHolder
{
    uint8_t pad00[0x08];
    RefForm* form;               // 08
};

struct RefEntry
{
    RefHolder* holder;           // 00
    uint32_t index;              // 08
    uint32_t kind;               // 0C
};

struct CountQuery
{
    void* item;                  // 00
    bool found;                  // 08
    int32_t count;               // 0C
};

struct PipboyChildList
{
    uint8_t pad00[0x18];
    void** children;             // 18
};

struct PipboyIntValue
{
    void* vtable;                // 00
    uint8_t pad08[0x10];
    int32_t value;               // 18
};

extern PipboyKey PipboyQuestData_MiscQuestKeySC;
extern uint8_t PipboyQuestData_ObjectiveArrayKeySC;
extern uint8_t PipboyQuestData_TargetIDKeySC;
extern void* pPlayer;
extern void* DAT_142d2a650;
extern void* DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void* PipboyQuestData_GetQuest(void* self, PipboyKey key);
PipboyChildList* PipboyObject_GetMember(void* entry, void* name);
void PlayerCharacter_GetQuestTargetArray(void* map, RefForm** key, void** item);
void BGSQuestObjective_VisitTargets(RefHolder* holder, CountQuery* query);
uint32_t PipboyArray_GetSize(PipboyChildList* list);
void PipboyValue_ctor(PipboyIntValue* value, void* parent);
void PipboyObject_AddMember(void* child, void* name, PipboyIntValue* value);
void PipboyObject_RemoveMember(void* child, void* name);

inline void* Allocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

inline bool GetCount(RefEntry* entry, int32_t& value)
{
    if (entry->kind - 2 > 3)
    {
        void* item = 0;
        RefForm* form = entry->holder->form;
        PlayerCharacter_GetQuestTargetArray(pPlayer, &form, &item);
        if (item)
        {
            CountQuery query;
            query.item = item;
            query.found = false;
            query.count = 0;
            BGSQuestObjective_VisitTargets(entry->holder, &query);
            if (query.found)
            {
                value = query.count;
                return true;
            }
        }
    }
    return false;
}

void PipboyQuestData_UpdateQuestTarget(void* self, RefEntry* entry)
{
    void* found = PipboyQuestData_GetQuest(self, entry && entry->holder->form && entry->holder->form->formType == 6 ? PipboyQuestData_MiscQuestKeySC : PipboyKey(entry->holder->form, entry->index));
    if (!found)
        return;
    PipboyChildList* list = PipboyObject_GetMember(found, &PipboyQuestData_ObjectiveArrayKeySC);
    int32_t count;
    bool hasCount = GetCount(entry, count);
    for (uint32_t i = 0; i < PipboyArray_GetSize(list); ++i)
    {
        void* child = list->children[i];
        if (hasCount)
        {
            PipboyIntValue* value = (PipboyIntValue*)Allocate(0x20);
            if (value)
            {
                PipboyValue_ctor(value, child);
                value->vtable = &DAT_142d2a650;
                value->value = count;
            }
            else
            {
                value = 0;
            }
            PipboyObject_AddMember(child, &PipboyQuestData_TargetIDKeySC, value);
        }
        else
        {
            PipboyObject_RemoveMember(child, &PipboyQuestData_TargetIDKeySC);
        }
    }
}
}   // namespace f4m_140c36990

// @f4 0x140c36b90
// PipboyQuestData::RemoveQuestObjective   pipboyquestdata.cpp:236
namespace f4m_140c36ba0 {
class TESQuest {
public:
  char questState[0xf7];
  unsigned char type;
};
class BGSQuestObjective {
public:
  void *displayText;
  TESQuest *pOwningQuest;
};
class BGSInstancedQuestObjective {
public:
  BGSQuestObjective *pObjective;
  unsigned uiInstanceID;
  unsigned state;
};
extern bool BGSInstancedQuestObjective_op_equals(const BGSInstancedQuestObjective *,
                          const BGSInstancedQuestObjective &);
struct QuestKey {
  TESQuest *quest;
  unsigned __int64 instance;
  QuestKey(TESQuest *q, unsigned i) : quest(q), instance(i) {}
  QuestKey(const QuestKey &k) : quest(k.quest), instance(k.instance) {}
  bool operator==(const QuestKey &k) const {
    return quest == k.quest && instance == k.instance;
  }
};
extern const QuestKey PipboyQuestData_MiscQuestKeySC;
extern const unsigned __int64 PipboyQuestData_ObjectiveArrayKeySC;
extern void BSCRC32_GenerateCRC(unsigned &, const void *, unsigned, unsigned);
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned __int64, unsigned);
static inline void Hash(unsigned &h, const QuestKey &k) {
  BSCRC32_GenerateCRC(h, &k, sizeof(k), 0);
}
static inline void Hash(unsigned &h, const unsigned __int64 &k) {
  BSCRC32_GenerateCRC_2(h, k, 0);
}
template <class K, class V> class ScatterMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  void *allocatorPolicy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool Get(const K &key, V &out) const {
    Entry *found = 0;
    unsigned hash;
    Hash(hash, key);
    if (entries) {
      Entry *entry = entries + (size_t(capacity - 1) & hash);
      if (entry && entry->next) {
        while (entry && !(entry->key == key)) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == sentinel) {
            entry = 0;
            break;
          }
        }
        found = entry;
      }
    }
    if (found) {
      out = found->value;
      return true;
    }
    return false;
  }
};
class ObjectiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  const BGSInstancedQuestObjective &operator[](unsigned i) const {
    return static_cast<BGSInstancedQuestObjective *>(data)[i];
  }
  void Erase(unsigned i) {
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, i, i + 1, size - i - 1,
                sizeof(BGSInstancedQuestObjective));
      --size;
    }
  }
};
class PipboyArray;
extern void PipboyArray_RemoveElement(PipboyArray *, unsigned);
class PipboyObject {
public:
  char valueState[0x18];
  ScatterMap<unsigned __int64, PipboyArray *> members;
};
class PipboyQuestData {
  char dataGroup[0xb8];
  ScatterMap<QuestKey, ObjectiveArray *> ObjectivesByQuest;
  void RemoveQuest(const BGSInstancedQuestObjective *);
  void RemoveQuestObjective(const BGSInstancedQuestObjective *, PipboyObject *);
  static QuestKey Key(const BGSInstancedQuestObjective *objective) {
    return objective && objective->pObjective->pOwningQuest &&
                   objective->pObjective->pOwningQuest->type == 6
               ? PipboyQuestData_MiscQuestKeySC
               : QuestKey(objective->pObjective->pOwningQuest,
                          objective->uiInstanceID);
  }
};
// src: PC_PDB_2019 0x140c36ba0
void PipboyQuestData::RemoveQuestObjective(
    const BGSInstancedQuestObjective *apQuestObjective,
    PipboyObject *apQuestData) {
  QuestKey key(Key(apQuestObjective));
  ObjectiveArray *objectives = 0;
  if (!ObjectivesByQuest.Get(key, objectives) || !objectives)
    return;
  if (objectives->size == 1) {
    if (BGSInstancedQuestObjective_op_equals(apQuestObjective, (*objectives)[0]))
      RemoveQuest(apQuestObjective);
  } else {
    for (unsigned i = 0; i < objectives->size; ++i) {
      if (BGSInstancedQuestObjective_op_equals(apQuestObjective, (*objectives)[i])) {
        PipboyArray *array = 0;
        apQuestData->members.Get(PipboyQuestData_ObjectiveArrayKeySC, array);
        PipboyArray_RemoveElement(array, i);
        objectives->Erase(i);
        break;
      }
    }
  }
}
}   // namespace f4m_140c36ba0

// @f4 0x140c38170
// PipboyQuestData::GetQuestKey   pipboyquestdata.cpp:838
namespace f4m_140c38180 {
// addr: 0x140c38180
// src: PC_PDB_2019 0x140c38180
// src: public symbol name, PC_PDB_2019 0x140c38180

class TESQuest_140c38180
{
public:
    char pad[0xf7];
    unsigned char eType; // 0xf7
};

class BGSQuestObjective_140c38180
{
public:
    void* pad0;
    TESQuest_140c38180* pOwnerQuest; // 0x08
};

class BGSInstancedQuestObjective_140c38180
{
public:
    BGSQuestObjective_140c38180* pObjective;
    unsigned int uiInstanceID;
    unsigned int eInstanceState;
};

struct BSTTuple_140c38180
{
    BSTTuple_140c38180() {}
    BSTTuple_140c38180(const BSTTuple_140c38180& o) : first(o.first), second(o.second) {}
    BSTTuple_140c38180(TESQuest_140c38180* a, unsigned __int64 b) : first(a), second(b) {}
    TESQuest_140c38180* first;
    unsigned __int64 second;
};

extern BSTTuple_140c38180 PipboyQuestData_MiscQuestKeySC;

class PipboyQuestData_140c38180
{
public:
    static BSTTuple_140c38180 PipboyQuestData_GetQuestKey(const BGSInstancedQuestObjective_140c38180* apQuestObjective);
};

BSTTuple_140c38180 PipboyQuestData_140c38180::PipboyQuestData_GetQuestKey(const BGSInstancedQuestObjective_140c38180* apQuestObjective)
{
    return (apQuestObjective && apQuestObjective->pObjective->pOwnerQuest && apQuestObjective->pObjective->pOwnerQuest->eType == 6)
        ? PipboyQuestData_MiscQuestKeySC
        : BSTTuple_140c38180(apQuestObjective->pObjective->pOwnerQuest, apQuestObjective->uiInstanceID);
}
}   // namespace f4m_140c38180

// @f4 0x140c381e0
// <lambda_66d059c1f0d31595436847c64d6ad0e3>::operator()   bgsbasealias.h:166
namespace f4m_140c381f0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_66d059c1_op_call: notify the optional object, then report success.
int lambda_66d059c1_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140c381f0

// @f4 0x140c38210
// <lambda_66d059c1f0d31595436847c64d6ad0e3>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140c38220 {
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
int lambda_66d059c1(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140c38220

// @f4 0x140c38240
// <lambda_4a972ebab5d3df15f485cd483addb2df>::operator()   pipboyquestdata.cpp:138
namespace f4m_140c38250 {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Alloc_1403774c0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int lambda_4a972eba_op_call(Alloc_1403774c0* self, void* unused, Alloc_1403774c0* obj)
{
    if (obj != nullptr) {
        if (obj->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(obj));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x10) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
        BSTArrayHeapAllocator_dtor(obj);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
    }
    return 1;
}
}   // namespace f4m_140c38250

// @f4 0x140c382c0
// <lambda_4a972ebab5d3df15f485cd483addb2df>::<helper_func_cdecl>   pipboyquestdata.cpp:141
namespace f4m_140c382d0 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTArrayHeapAllocator_Deallocate(char*);
void BSTArrayBase_dtor(char*);
void BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_4a972eba(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        if (value1 != 0) {
            BSTArrayHeapAllocator_Deallocate(arg1);
            *reinterpret_cast<uint32_t*>((arg1 + 0x10)) = 0;
        }
        BSTArrayBase_dtor((arg1 + 0x10));
        BSTArrayHeapAllocator_dtor(arg1);
        int value5 = DAT_1438cce00;
        if (value5 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.MemoryManager_Deallocate(arg1, false);
    }
    return 1;
}
}   // namespace f4m_140c382d0

// @f4 0x140c384e0
// <lambda_8e574ebf95b43ab256796d867434c40a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c384f0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8e574ebf_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c384f0

// @f4 0x140c38560
// <lambda_6b2b20524445dbf778d12e3541117edb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c38570 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6b2b2052_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c38570

// @f4 0x140c385f0
// <lambda_5520b1041b6b97a50b32073bf620bee0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c38600 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5520b104_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c38600

// @f4 0x140c38610
// <lambda_5520b1041b6b97a50b32073bf620bee0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c38620 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_5520b104(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c38620

// @f4 0x140c38660
// <lambda_f4960b5008413e9d72ccca150c9452b3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c38670 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c38670 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c38670 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c38670* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c38670* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_f4960b50_op_call(void* context, Entry140c38670** item)
{
    EntryManager140c38670* manager = DAT_1438ccfd0;
    Entry140c38670* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c38670

// @f4 0x140c386b0
// <lambda_f4960b5008413e9d72ccca150c9452b3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c386c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f4960b50(ManagedObject* const& object)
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
}   // namespace f4m_140c386c0

// @f4 0x140c38750
// BSCRC32::CRC<BSTTuple<TESQuest *,unsigned __int64> >   bscrc32.h:107
namespace f4m_140c38760 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-16 handle for the object and value.
uint32_t BSCRC32_CRC(Object* object, uint32_t value)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, object, 16, value);
    return handle.value;
}
}   // namespace f4m_140c38760

// @f4 0x140c38780
// BSCRC32::CRC<BSTTuple<TESQuest *,unsigned __int64>,BSIntToType<16> >   bscrc32.h:71
namespace f4m_140c38790 {
// src: modding community (Buffout 4 PDB)
template <uint32_t N>
struct BSIntToType {
};

// BSTTuple<TESQuest*,unsigned___int64> (stand-in)
struct BSTTupleTESQuestUInt64;

// CRC-32 checksums of objects.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, void*, uint, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& result, void* data, uint32_t size, uint32_t seed);

    template <class T, uint32_t N>
    static uint32_t CRC(T& data, uint32_t seed, BSIntToType<N>);
};

// The checksum of the 16 bytes of data, continuing from seed.  src: modding community (Buffout 4 PDB)
template <>
uint32_t BSCRC32::CRC<BSTTupleTESQuestUInt64, 16>(BSTTupleTESQuestUInt64& data, uint32_t seed, BSIntToType<16>)
{
    uint32_t result;
    BSCRC32_GenerateCRC(result, &data, 16, seed);
    return result;
}
}   // namespace f4m_140c38790

// @f4 0x140c387b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:606
namespace f4m_140c387c0 {
struct EntryKey
{
    const void* owner;
    const void* name;
};

struct Entry
{
    EntryKey key;
    void* value;
    Entry* next;
};

struct LookupTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
};

uint32_t BSTScatterTableKernel_ConditionalRemoveAt(LookupTable* table, Entry* entries, uint32_t hash,
    const EntryKey& key, void** const& removedValue)
{
    bool removed = false;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next)
        {
            const void* owner = key.owner;
            Entry* previous = 0;
            do
            {
                if (entry->key.owner == owner && entry->key.name == key.name)
                {
                    removed = true;
                    *removedValue = entry->value;
                    Entry* next = entry->next;
                    Entry* chainEnd = table->chainEnd;
                    if (next == chainEnd)
                    {
                        if (previous)
                            previous->next = chainEnd;
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                        next->next = 0;
                    }
                    ++table->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_140c387c0

// @f4 0x140c388f0
// PipboyArray::CreateElementAt<PipboyObject>   pipboyarray.h:138
namespace f4m_140c38900 {
class PipboyArray;
class PipboyObject;
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* heap, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* heap, size_t size, uint32_t alignment, bool aligned);
PipboyObject* PipboyObject_ctor(void* storage, PipboyArray* parent);
void PipboyArray_SetElement(PipboyArray* parent, uint32_t index, PipboyObject* object);
void PipboyArray_InsertElement(PipboyArray* parent, PipboyObject* object, uint32_t index);

// src: reasoned name from the PipboyObject vtable installed by the constructor and the two array update paths.
PipboyObject* CreatePipboyArrayObject(PipboyArray* parent, uint32_t index, bool replaceExisting)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x98;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    PipboyObject* object = storage ? PipboyObject_ctor(storage, parent) : nullptr;
    if (replaceExisting) {
        PipboyArray_SetElement(parent, index, object);
    } else {
        PipboyArray_InsertElement(parent, object, index);
    }

    return object;
}
}   // namespace f4m_140c38900

// @f4 0x140c389a0
// PipboyObject::CreateMember<BSFixedString>   pipboyobject.h:163
namespace f4m_140c389b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d2be90[];
extern unsigned char DAT_1438cc980[];
void* PipboyObject_AddMember(void*, void*, Object*);
void* PipboyValue_ctor(Object*, void*);
Object* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*, void*);
void* BSFixedString_ctor(void*, void*);
void* BSFixedString_dtor(void*);

Object* PipboyObject_CreateMember(void* arName, void* aValue, void* apArg1)
{
    int tmp;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00, apArg1);
    }
    Object* result2 = (Object*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x20, 0, 0));
    Object* value8;
    if (result2 != 0)
    {
        void* result3 = BSFixedString_ctor(&tmp, apArg1);
        PipboyValue_ctor(result2, arName);
        result2->m0 = DAT_142d2be90;
        BSFixedString_ctor(&result2->m18, result3);
        BSFixedString_dtor(result3);
        value8 = result2;
    }
    else
    {
        value8 = 0;
    }
    PipboyObject_AddMember(arName, aValue, value8);
    return value8;
}
}   // namespace f4m_140c389b0

// @f4 0x140c38a60
// Find<BSTTuple<TESQuest *,unsigned int>,ArrayEqualFunctor<BSTTuple<TESQuest *,unsigned int>,BSTTuple<TESQuest *,unsigned int> >,BSScrapArrayAllocator,BSTTuple<TESQuest *,unsigned int> >   bstarrayalg.h:197
namespace f4m_140c38a70 {
struct SearchEntry
{
    void* value;
    uint32_t key;
    uint8_t unknown00c[0x4];
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    SearchEntry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
    uint32_t key;
};

int Find_f(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value &&
            object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_140c38a70

// @f4 0x140c38ac0
// Find<BSTTuple<TESQuest *,unsigned int>,BSScrapArrayAllocator,BSTTuple<TESQuest *,unsigned int> >   bstarrayalg.h:220
namespace f4m_140c38ad0 {
struct HandleKey {
    void* object;
    uint32_t id;
};

struct HandleEntry {
    void* object;
    uint32_t id;
    uint32_t pad0c;
};

struct HandleTable {
    int32_t Find_2(const HandleKey& key);

    uint64_t unk00;
    HandleEntry* entries;
    uint64_t unk10;
    uint32_t count;
};

// Index of the matching entry, or -1.
int32_t HandleTable::Find_2(const HandleKey& key) {
    int32_t result = -1;
    for (uint32_t i = 0; i < count; ++i) {
        if (result != -1) {
            break;
        }
        if (entries[i].object == key.object && entries[i].id == key.id) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140c38ad0

// @f4 0x140c38e30
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1505
namespace f4m_140c38e40 {
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern void MemoryManager_Deallocate(void* manager, void* allocation, bool isArray);
extern void MemoryManager_UpdateInitState(void* initialized, unsigned int* initFence);
extern void BSTArrayBase_dtor(BSTArrayBase* arrayBase);
extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A dynamically allocated array of instanced quest objectives.  src: PDB 1.10.155
struct QuestObjectiveArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

// A scatter-table entry: key, value and the next entry in the chain.  src: PDB 1.10.155
struct QuestScatterEntry {
    void* quest;
    unsigned __int64 objectiveId;
    QuestObjectiveArray* value;
    QuestScatterEntry* next;
};

//  src: PDB 1.10.155
struct BSTScatterTableBase {
    unsigned char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    QuestScatterEntry* pTerminator;
    unsigned char gap18[8];
    QuestScatterEntry* pTable;
};

static bool IsEmpty(const QuestScatterEntry* cur, const QuestScatterEntry* end)
{
    return cur < end && cur->next == 0;
}

void BSTScatterTableBase_ForEachImpl(BSTScatterTableBase* self, const void* functor)
{
    (void)functor;

    QuestScatterEntry* end;
    QuestScatterEntry* it = nullptr;
    QuestScatterEntry* pEnd = nullptr;
    if (self->pTable) {
        it = self->pTable;
        pEnd = self->pTable + self->uiSize;
        while (IsEmpty(it, pEnd))
            ++it;
    }
    if (self->pTable)
        end = self->pTable + self->uiSize;
    else
        end = nullptr;

    while (it != end) {
        QuestObjectiveArray* value = it->value;
        if (value != nullptr) {
            if (value->allocator.data != nullptr) {
                BSTArrayHeapAllocator_Deallocate(&value->allocator);
                value->elements.size = 0;
            }
            BSTArrayBase_dtor(&value->elements);
            BSTArrayHeapAllocator_dtor(&value->allocator);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, value, false);
        }
        do {
            ++it;
        } while (it < pEnd && !it->next);
    }
}
}   // namespace f4m_140c38e40

// @f4 0x140c38f90
// IsInObjectArena<BGSQuestObjective *,ArrayEqualFunctor<BGSQuestObjective *,BGSQuestObjective *>,BSTObjectArenaScrapAlloc,BGSQuestObjective *,32>   bstarrayalg.h:315
namespace f4m_140c38fa0 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock140c38fa0 {
    void* items[32];
    PointerBlock140c38fa0* next;
};

struct SegmentIterator140c38fa0 {
    void** current;
    PointerBlock140c38fa0* block;

    SegmentIterator140c38fa0(void** position, PointerBlock140c38fa0* owner) : current(position), block(owner) {}
    SegmentIterator140c38fa0(const SegmentIterator140c38fa0& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray140c38fa0 {
    void* unk00;
    PointerBlock140c38fa0* readBlock;
    void* unk10;
    PointerBlock140c38fa0* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock140c38fa0* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator140c38fa0 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140c38fa0(Normalize(writeCursor), 0)
                                         : SegmentIterator140c38fa0(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (true when an element equal to *value is in the array)
bool SegmentedPointerArray_Contains_140c38fa0(SegmentedPointerArray140c38fa0* array, void* const* value)
{
    SegmentIterator140c38fa0 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock140c38fa0* block = it.block;
    while (current != end) {
        if (*current == *value)
            return true;
        ++current;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return false;
}
}   // namespace f4m_140c38fa0

// @f4 0x140c39210
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1058
namespace f4m_140c39220 {
// BSTScatterTableBase_SetAtImpl: inserts a 16-byte key and its value into a scatter table, growing the table until the insertion
// succeeds. The key is hashed over its bytes (BSCRC32_GenerateCRC).

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

struct TableKey
{
    unsigned char unknown000[0x10];
};

void BSCRC32_GenerateCRC(uint32_t* hash, const void* data, uint32_t size, uint32_t seed);  // the engine's hash of a block

inline uint32_t HashKey(const TableKey& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, &key, sizeof(TableKey), 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        TableKey key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt(Entry* table, uint32_t hash, const TableKey& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash();  // grows the table
    void BSTScatterTableBase_SetAtImpl(const TableKey& key, const uint64_t& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl(const TableKey& key, const uint64_t& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_140c39220

// @f4 0x140c39480
// BSScrapArray<BSTTuple<TESQuest *,unsigned int> >::BSScrapArray<BSTTuple<TESQuest *,unsigned int> >   bsscraparray.inl:23
namespace f4m_140c39490 {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140c39490 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140c39490* BSScrapArray_ctor(Rec140c39490* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace f4m_140c39490

// @f4 0x140c394b0
// BSTArray<BSTTuple<TESQuest *,unsigned int>,BSScrapArrayAllocator>::BSTArray<BSTTuple<TESQuest *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140c394c0 {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140c394c0 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140c394c0* BSTArray_ctor(Rec140c394c0* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace f4m_140c394c0

// @f4 0x140c394e0
// BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator>::BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140c394f0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140c394f0

// @f4 0x140c39570
// BSTObjectArena<PipboyObject *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<PipboyObject *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140c39580 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140c39580

// @f4 0x140c396f0
// PipboyPrimitiveValue<BSFixedString>::PipboyPrimitiveValue<BSFixedString>   pipboyprimitivevalue.h:72
namespace f4m_140c39700 {
void PipboyValue_ctor(char*, void*);
void BSFixedString_ctor(char*, void*);
void BSFixedString_dtor(void*);
extern char DAT_142d2be90[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_ctor(char* arg0, void* arg1, void* arg2)
{
    PipboyValue_ctor(arg0, arg2);
    *reinterpret_cast<char**>(arg0) = DAT_142d2be90;
    BSFixedString_ctor((arg0 + 0x18), arg1);
    BSFixedString_dtor(arg1);
    return arg0;
}
}   // namespace f4m_140c39700

// @f4 0x140c397a0
// BSScrapArray<BSTTuple<TESQuest *,unsigned int> >::~BSScrapArray<BSTTuple<TESQuest *,unsigned int> >
namespace f4m_140c397b0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140c397b0

// @f4 0x140c397d0
// BSTArray<BSTTuple<TESQuest *,unsigned int>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<TESQuest *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140c397e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140c397e0

// @f4 0x140c39800
// BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator>::~BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140c39810 {
struct BGSInstancedQuestObjective;  // BGSInstancedQuestObjective
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>
struct BGSInstancedQuestObjectiveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSInstancedQuestObjectiveArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140c39810

// @f4 0x140c39840
// BSTObjectArena<PipboyObject *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<PipboyObject *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_140c39850 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_140c39850

// @f4 0x140c39960
// PipboyPrimitiveValue<BSFixedString>::~PipboyPrimitiveValue<BSFixedString>   pipboyprimitivevalue.h:78
namespace f4m_140c39970 {
void PipboyValue_dtor(char*);
void BSFixedString_dtor(void*);
extern char DAT_142d2be90[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyPrimitiveValue_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x18)) = DAT_142d2be90;
    BSFixedString_dtor((arg0 + 0x18));
    PipboyValue_dtor(arg0);
}
}   // namespace f4m_140c39970

// @f4 0x140c39bd4
// ??_EPipboyQuestData@@WJI@EAAPEAXI@Z
namespace f4m_140c39be4 {
struct PipboyQuestDataPrimaryBase_140c39be4 {
    virtual ~PipboyQuestDataPrimaryBase_140c39be4();
    char pad[0x90];
};

struct PipboyQuestDataSecondaryBase_140c39be4 {
    virtual ~PipboyQuestDataSecondaryBase_140c39be4();
};

class PipboyQuestData : public PipboyQuestDataPrimaryBase_140c39be4, public PipboyQuestDataSecondaryBase_140c39be4 {
public:
    // src: RTTI 0x140c39be4
    virtual ~PipboyQuestData();
};


template <class T>
void InstantiateVtable_140c39be4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c39be4<PipboyQuestData>();
}   // namespace f4m_140c39be4

// @f4 0x140c39be0
// ??_EPipboyQuestData@@WKA@EAAPEAXI@Z
namespace f4m_140c39bf0 {
// src: RTTI PipboyQuestData and its event sink bases
namespace PlayerCharacterQuestEvent
{
    struct Event;
}

class PipboyThrottleManager;
class PipboyArray;

// src: RTTI PipboyDataGroup
class PipboyDataGroup
{
public:
    PipboyDataGroup(PipboyThrottleManager&, PipboyArray&);
    virtual ~PipboyDataGroup();

private:
    // Only the extent of the group's state is known here.
    std::aligned_storage<0x98, 8>::type groupState;
};

// src: PC_PDB_2019 0x140c39d40
class PipboyQuestData :
    public PipboyDataGroup,
    public BSTEventSink<PlayerCharacterQuestEvent::Event>
{
public:
    template <class Root>
    PipboyQuestData(PipboyThrottleManager& manager, Root& root) :
        PipboyDataGroup(manager, root)
    {}
    virtual ~PipboyQuestData();
};

// Instantiate the virtual destructor adjustment for the quest event sink.
template PipboyQuestData::PipboyQuestData(PipboyThrottleManager&, PipboyArray&);
}   // namespace f4m_140c39bf0

// @f4 0x140c39bf0
// BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_140c39c00 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140c39c00

// @f4 0x140c39c70
// PipboyPrimitiveValue<BSFixedString>::`scalar deleting destructor'
namespace f4m_140c39c80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2be90[];
void BSFixedString_dtor(void* ptr);
void PipboyValue_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* PipboyPrimitiveValue_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142d2be90;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 24);
    PipboyValue_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c39c80

// @f4 0x140c39ce0
// BGSInstancedQuestObjective::`scalar deleting destructor'
namespace f4m_140c39cf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSInstancedQuestObjective_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_140c39cf0

// @f4 0x140c39d30
// PipboyQuestData::`scalar deleting destructor'
namespace f4m_140c39d40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x57];
    unsigned char m60; // +0x60
    uint8_t pad61[0x37];
    void* m98; // +0x98
    void* ma0; // +0xa0
    uint8_t pada8[0x18];
    unsigned char mc0; // +0xc0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d2a038[];
extern unsigned char DAT_142d2a2c0[];
extern unsigned char DAT_142d2a2d8[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* BSTEventSource_dtor(void*);
void* BSTScatterTableBase_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PipboyQuestData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor(&apArg1->mc0, apArg2);
    apArg1->ma0 = DAT_142d2a2c0;
    apArg1->m98 = DAT_142d2a2d8;
    apArg1->m0 = DAT_142d2a038;
    DeleteCriticalSection(&apArg1->m60);
    BSTEventSource_dtor(&apArg1->m8);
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
}   // namespace f4m_140c39d40

// @f4 0x140c39dd0
// BSTArray<BSTTuple<TESQuest *,unsigned int>,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140c39de0 {
struct Entry_140c39de0
{
    Entry_140c39de0(const Entry_140c39de0& o) : first(o.first), second(o.second) {}
    void* first;                // 0x00
    uint32_t second;            // 0x08
};
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Entry_140c39de0* data;      // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_140c39de0 : public BSScrapArrayAllocator
{
public:
    uint32_t BSTArray_Add(const Entry_140c39de0& value);

    BSTArrayBase base;          // 0x18
};

uint32_t ScrapArray_140c39de0::BSTArray_Add(const Entry_140c39de0& value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(Entry_140c39de0));
    if (index != 0xffffffff)
        new (&data[index]) Entry_140c39de0(value);
    return index;
}
}   // namespace f4m_140c39de0

// @f4 0x140c39e40
// BSTObjectArena<PipboyObject *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_140c39e50 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140c39e50

// @f4 0x140c39e70
// BSTArray<BSTTuple<TESQuest *,unsigned int>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c39e80 {
class BGSKeyword;
class ScrapHeap;

// BSTTuple<BGSKeyword*, uint>
struct BSTTupleBGSKeywordUint {
    BGSKeyword* first;   // 0x00
    uint32_t second;     // 0x08
};

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
};

// Makes room for one more item at the end, growing the block when needed;
// returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BSTTupleBGSKeywordUintArrayScrap* array)
{
    uint32_t currentCapacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    return array->AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordUint));
}
}   // namespace f4m_140c39e80

// @f4 0x140c39eb0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c39ec0 {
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

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c39ec0

// @f4 0x140c39f40
// BSTArray<BSTTuple<TESQuest *,unsigned int>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c39f50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140c39f50

// @f4 0x140c39f70
// BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c39f80 {
struct BGSInstancedQuestObjective;  // BGSInstancedQuestObjective

// BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>
struct BGSInstancedQuestObjectiveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSInstancedQuestObjectiveArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c39f80

// @f4 0x140c39fc0
// BSTObjectArena<PipboyObject *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140c39fd0 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140c39fd0

// @f4 0x140c3a110
// BSTObjectArena<PipboyObject *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140c3a120 {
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
}   // namespace f4m_140c3a120

// @f4 0x140c3a280
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1133
namespace f4m_140c3a290 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiSeed);
}  // namespace BSCRC32

class TESQuest;
class BGSInstancedQuestObjective;

template <class T, class Allocator>
class BSTArray;

template <class T1, class T2>
struct BSTTuple {
    bool operator==(const BSTTuple& arOther) const { return first == arOther.first && second == arOther.second; }

    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage {
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

// Hashes the key's bytes with BSCRC32.
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const Key& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &aKey, sizeof(Key), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    void* pUnknown00;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MinSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hasher;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& aKey, mapped_type& aValue) const;

    __forceinline entry_type* Find(const key_type& aKey) const
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        entry_type* pFound = nullptr;
        if (Allocator.pEntries) {
            entry_type* pEntry = &Allocator.pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == aKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    unsigned int uiUnknown00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pSentinel;
    typename Traits::allocator_type Allocator;
};

typedef BSTTuple<TESQuest*, unsigned __int64> QuestKey;
typedef BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>* QuestObjectives;
typedef BSTScatterTableTraits<QuestKey, QuestObjectives, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<QuestKey>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<QuestKey, QuestObjectives, BSTScatterTableDefaultKVStorage> >,
                              8>
    QuestObjectiveTraits;

// src: PC_PDB_2019 0x140c3a290
template <>
bool BSTScatterTableBase<QuestObjectiveTraits>::GetAtImpl(const key_type& aKey, mapped_type& aValue) const
{
    entry_type* pFound = Find(aKey);
    const bool bFound = pFound != nullptr;
    if (bFound)
        aValue = pFound->value;
    return bFound;
}
}   // namespace f4m_140c3a290

// @f4 0x140c3a330
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:236
namespace f4m_140c3a340 {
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
Entry* BSTScatterTableKernel_GetNewEntry(Table* t, Entry* entries) {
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
}   // namespace f4m_140c3a340

// @f4 0x140c3a380
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:171
namespace f4m_140c3a390 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140c3a390 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140c3a390(const Entry_140c3a390* a_it, const Entry_140c3a390* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140c3a390* BSTScatterTableKernel_GetOccupied(Entry_140c3a390* a_begin, Entry_140c3a390* a_end)
{
    while (IsEmpty_140c3a390(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140c3a390

// @f4 0x140c3a3a0
// PipboyPrimitiveValue<BSFixedString>::GetType   pipboyprimitivevalue.h:237
namespace f4m_140c3a3b0 {
// Type code reported by the fixed-string pipboy primitive value: the string
// kind is 6. The value is a compile-time constant, so no state is read.
unsigned char PipboyPrimitiveValue_GetType()
{
    return 6;
}
}   // namespace f4m_140c3a3b0

// @f4 0x140c3a3b0
// nsQuestMenuUtils::GetQuestTargetInfoFunctor::HasFoundFormId   pipboyquestdata.cpp:100
namespace f4m_140c3a3c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int nsQuestMenuUtils_GetQuestTargetInfoFunctor_HasFoundFormId(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140c3a3c0

// @f4 0x140c3a3c0
// BSTScatterTableDefaultHashPolicy<BSTTuple<TESQuest *,unsigned __int64> >::Hash   bstscattertable.h:1634
namespace f4m_140c3a3d0 {
uint64_t BSCRC32_GenerateCRC(uint64_t, uint64_t, uint32_t, uint32_t);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    BSCRC32_GenerateCRC(reinterpret_cast<uintptr_t>(&outputValue1), arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10), 0);
    const uint32_t value2 = outputValue1;
    return value2;
}
}   // namespace f4m_140c3a3d0

// @f4 0x140c3a450
// BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140c3a460 {
// BSTArray_Insert: inserts a 16-byte element at a given index of an engine array.
// src: RTTI (?$BSTArrayAllocatorFunctor@VBSTArrayHeapAllocator@@@@6B@)

struct ArrayElement {
    void* first;
    void* second;
};

class ElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(ElementArray* array, uint32_t index, const ArrayElement& value)
{
    void* data = array->allocator.data;
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, &functor, data, capacity, index, sizeof(ArrayElement));
    if (inserted) {
        ArrayElement* slot = static_cast<ArrayElement*>(array->allocator.data) + index;
        if (slot)
            *slot = value;
    }
    return inserted;
}
}   // namespace f4m_140c3a460

// @f4 0x140c3a4d0
// BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140c3a4e0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 16);
}
}   // namespace f4m_140c3a4e0

// @f4 0x140c3a510
// BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140c3a520 {
struct BGSInstancedQuestObjective;  // BGSInstancedQuestObjective

// BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>
struct BGSInstancedQuestObjectiveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSInstancedQuestObjectiveArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BGSInstancedQuestObjective) */);
}
}   // namespace f4m_140c3a520

// @f4 0x140c3a540
// PipboyPrimitiveValue<BSFixedString>::OnValueChanged   pipboyprimitivevalue.h:102
namespace f4m_140c3a550 {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace f4m_140c3a550

// @f4 0x140c3a550
// BSTObjectArena<PipboyObject *,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_140c3a560 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_140c3a560

// @f4 0x140c3a560
// BSTObjectArena<PipboyObject *,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_140c3a570 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_140c3a570

// @f4 0x140c3a570
// BSTObjectArena<PipboyObject *,BSTObjectArenaScrapAlloc,32>::QEmpty   bstobjectarena.h:157
namespace f4m_140c3a580 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty()
{
    return flags == 0;
}
}   // namespace f4m_140c3a580

// @f4 0x140c3a580
// BGSInstancedQuestObjective::QFailed   bgsinstancedquestobjective.h:60
namespace f4m_140c3a590 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool BGSInstancedQuestObjective_QFailed(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0xC));
    uint32_t value2 = value1 - 4;
    bool value3 = value2 <= 1;
    return value3;
}
}   // namespace f4m_140c3a590

// @f4 0x140c3a590
// BGSInstancedQuestObjective::QObjective   bgsinstancedquestobjective.h:36
namespace f4m_140c3a5a0 {
// Stand-in for the object this accessor reads its first field from.
struct PointerObject
{
    void *unk00;
};

void *BGSInstancedQuestObjective_QObjective(PointerObject *self)
{
    return self->unk00;
}
}   // namespace f4m_140c3a5a0

// @f4 0x140c3a5a0
// BSTObjectArena<PipboyObject *,BSTObjectArenaScrapAlloc,32>::QSize   bstobjectarena.h:154
namespace f4m_140c3a5b0 {
// Stand-in for the object this accessor reads a counter from.
struct SizedObject
{
    void *unk00;
    void *unk08;
    void *unk10;
    void *unk18;
    void *unk20;
    void *unk28;
    void *unk30;
    int unk38;
};

int BSTObjectArena_QSize(SizedObject *self)
{
    return self->unk38;
}
}   // namespace f4m_140c3a5b0

// @f4 0x140c3a5b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:163
namespace f4m_140c3a5c0 {
extern char DAT_143785ae0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_143785ae0;
}
}   // namespace f4m_140c3a5c0

// @f4 0x140c3a5c0
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:916
namespace f4m_140c3a5d0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_FUN_140c3a5d0
{
    unsigned int key[4];
    void* value[1];
    Entry_FUN_140c3a5d0* next;
};

struct Table_FUN_140c3a5d0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140c3a5d0* entries;
};

void BSTScatterTableKernel_SetAt_2(Table_FUN_140c3a5d0* table, Entry_FUN_140c3a5d0* entries, unsigned int hash, Entry_FUN_140c3a5d0* source);

void BSTScatterTableBase_Rehash(Table_FUN_140c3a5d0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140c3a5d0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140c3a5d0* entries = (Entry_FUN_140c3a5d0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140c3a5d0), 0, false);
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
        Entry_FUN_140c3a5d0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, sizeof(e->key), 0);
                BSTScatterTableKernel_SetAt_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140c3a5d0

// @f4 0x140c3a6e0
// BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140c3a6f0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

void BSTArray_Remove(ArrayStorage* array, uint32_t first, uint32_t count)
{
    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140c3a6f0

// @f4 0x140c3a740
// BSTHashMapBase<BSTHashMapTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<BSTTuple<TESQuest *,unsigned __int64>,BSTArray   bsthashmap.h:228
namespace f4m_140c3a750 {
void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t size, uint32_t seed);

struct Table {
    void BSTScatterTableKernel_ConditionalRemoveAt(void* buckets, uint32_t hash, const void* key, void** value);

    uint8_t unk00[0x20];
    void* buckets;
};

struct Registry {
    void BSTHashMapBase_RemoveAt(const void* key, void* value);

    uint64_t unk00;
    Table table;
};

// Inserts value under the 16-byte key.
void Registry::BSTHashMapBase_RemoveAt(const void* key, void* value) {
    Table* target = &table;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0x10, 0);
    void* stored = value;
    target->BSTScatterTableKernel_ConditionalRemoveAt(target->buckets, hash, key, &stored);
}
}   // namespace f4m_140c3a750

// @f4 0x140c3a7a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:681
namespace f4m_140c3a7b0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_140c3a7b0

// @f4 0x140c3a7d0
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1150
namespace f4m_140c3a7e0 {
uint64_t BSCRC32_GenerateCRC(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BSTScatterTableKernel_ConditionalRemoveAt(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t BSTScatterTableBase_RemoveAtImpl(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    uint64_t outputValue2;
    BSCRC32_GenerateCRC(reinterpret_cast<uintptr_t>(&outputValue1), arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10), 0);
    const uint32_t value2 = outputValue1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    outputValue2 = arg3;
    const uint64_t callResult2 = BSTScatterTableKernel_ConditionalRemoveAt(arg1, value3, value2, arg2, reinterpret_cast<uintptr_t>(&outputValue2));
    return callResult2;
}
}   // namespace f4m_140c3a7e0

// @f4 0x140c3a830
// BSTObjectArena<PipboyObject *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140c3a840 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140c3a840

// @f4 0x140c3a8b0
// BSTObjectArena<PipboyObject *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140c3a8c0 {
struct PoolBlock_140c3a8c0
{
    void* items[32];
    PoolBlock_140c3a8c0* next;
};

struct BlockPool_140c3a8c0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140c3a8c0** tailLink;
    PoolBlock_140c3a8c0* current;
    PoolBlock_140c3a8c0* freeList;
    void** cursor;
    PoolBlock_140c3a8c0* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_140c3a8c0* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_140c3a8c0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140c3a8c0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140c3a8c0*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_140c3a8c0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140c3a8c0

// @f4 0x140c3a940
// PipboyPrimitiveValue<BSFixedString>::SerialiseString   pipboyprimitivevalue.h:216
namespace f4m_140c3a950 {
struct ObjectData {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

uint32_t BSFixedString_QLength(void* data);
void* BSFixedString_QString(void* data);
void BSBinarySerializer_Serialize(void* source, void* data, uint32_t count);

void PipboyPrimitiveValue_SerialiseString(ObjectData* object, void* source)
{
    uint32_t count = BSFixedString_QLength(&object->unknown018);
    void* data = BSFixedString_QString(&object->unknown018);
    BSBinarySerializer_Serialize(source, data, count);
}
}   // namespace f4m_140c3a950

// @f4 0x140c3a990
// PipboyPrimitiveValue<BSFixedString>::SerialiseString   pipboyprimitivevalue.h:159
namespace f4m_140c3a9a0 {
// Resolves the owner's sub-object value.  src: reasoned name
extern "C" void* BSFixedString_QString(void* aSub);

// Builds the value record from the pointer.  src: reasoned name
extern "C" void* Json_Value_ctor(void* aOut, void** aValue);

// Moves the record into the destination.  src: reasoned name
extern "C" void Json_Value_op_assign(void* aDest, void* aValue);

// The value record.  src: reasoned name
struct Value
{
    char m_auData[0x30];
};

// Builds a value from the owner's sub-object and moves it to the destination.
// src: reasoned name
void PipboyPrimitiveValue_SerialiseString_2(void* self, void* a2)
{
    void* value = BSFixedString_QString((char*)self + 0x18);
    Value local;
    Value* record = (Value*)Json_Value_ctor(&local, &value);
    Json_Value_op_assign(a2, record);
}
}   // namespace f4m_140c3a9a0

// @f4 0x140c3a9d0
// PipboyPrimitiveValue<BSFixedString>::Serialize   pipboyprimitivevalue.h:192
namespace f4m_140c3a9e0 {
struct ObjectData {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

uint32_t BSFixedString_QLength(void* data);
void* BSFixedString_QString(void* data);
void BSBinarySerializer_Serialize(void* source, void* data, uint32_t count);

void PipboyPrimitiveValue_Serialize(ObjectData* object, void* source)
{
    uint32_t count = BSFixedString_QLength(&object->unknown018);
    void* data = BSFixedString_QString(&object->unknown018);
    BSBinarySerializer_Serialize(source, data, count);
}
}   // namespace f4m_140c3a9e0

// @f4 0x140c3aa20
// PipboyPrimitiveValue<BSFixedString>::Serialize   pipboyprimitivevalue.h:135
namespace f4m_140c3aa30 {
// Resolves the owner's sub-object value.  src: reasoned name
extern "C" void* BSFixedString_QString(void* aSub);

// Builds the value record from the pointer.  src: reasoned name
extern "C" void* Json_Value_ctor(void* aOut, void** aValue);

// Moves the record into the destination.  src: reasoned name
extern "C" void Json_Value_op_assign(void* aDest, void* aValue);

// The value record.  src: reasoned name
struct Value
{
    char m_auData[0x30];
};

// Builds a value from the owner's sub-object and moves it to the destination.
// src: reasoned name
void PipboyPrimitiveValue_Serialize_2(void* self, void* a2)
{
    void* value = BSFixedString_QString((char*)self + 0x18);
    Value local;
    Value* record = (Value*)Json_Value_ctor(&local, &value);
    Json_Value_op_assign(a2, record);
}
}   // namespace f4m_140c3aa30

// @f4 0x140c3aa60
// PipboyPrimitiveValue<BSFixedString>::SerializeChanges   pipboyprimitivevalue.h:167
namespace f4m_140c3aa70 {
extern "C" void PipboyValue_SerializeChanges(void* self);
extern "C" uint32_t BSFixedString_QLength(void* self);
extern "C" void* BSFixedString_QString(void* self);
extern "C" void BSBinarySerializer_Serialize(void* dst, void* src, uint32_t size);

struct Obj_140c1c370 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void PipboyPrimitiveValue_SerializeChanges(Obj_140c1c370* self, void* dst)
{
    PipboyValue_SerializeChanges(self);
    uint32_t size = BSFixedString_QLength(&self->unk18);
    void* src = BSFixedString_QString(&self->unk18);
    BSBinarySerializer_Serialize(dst, src, size);
}
}   // namespace f4m_140c3aa70

// @f4 0x140c3aac0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:370
namespace f4m_140c3aad0 {
struct HashEntry
{
    uint32_t key;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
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

extern void BSCRC32_GenerateCRC(uint32_t* result, const HashEntry* key, uint32_t size, uint32_t seed);

// Inserts an entry into a chained scatter table that uses a free-slot cursor.
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    if (entries) {
        uint32_t mask = table->capacity - 1;
        HashEntry* bucket = &entries[size_t(hash) & mask];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            return true;
        }
        HashEntry* freeEntry = 0;
        uint32_t count = table->freeCount;
        if (count) {
            do {
                table->freeCursor = (table->freeCursor - 1) & mask;
                HashEntry* candidate = &entries[table->freeCursor];
                if (!candidate->next)
                    freeEntry = candidate;
            } while (!freeEntry);
            table->freeCount = count - 1;
        }
        uint32_t residentHash;
        BSCRC32_GenerateCRC(&residentHash, bucket, 0x10, 0);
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
        return true;
    }
    return false;
}
}   // namespace f4m_140c3aad0

// @f4 0x140c3ac60
// BSTScatterTableBase<BSTScatterTableTraits<BSTTuple<TESQuest *,unsigned __int64>,BSTArray<BGSInstancedQuestObjective,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1077
namespace f4m_140c3ac70 {
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, void* key, uint32_t size, void* extra);
extern void BSTScatterTableBase_Rehash(Owner* owner);
extern bool BSTScatterTableKernel_SetAt(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// The transform fills a local checksum; the discarded out-value is a byte.
bool BSTScatterTableBase_SetAtImpl_2(Owner* owner, void* key, void* buffer) {
    uint32_t checksum;
    BSCRC32_GenerateCRC(&checksum, key, 16, 0);
    const uint32_t value = checksum;
    uint8_t result;
    bool done = BSTScatterTableKernel_SetAt(owner, owner->field_20, value, key, buffer, &result);
    while (!done) {
        BSTScatterTableBase_Rehash(owner);
        done = BSTScatterTableKernel_SetAt(owner, owner->field_20, value, key, buffer, &result);
    }
    return done;
}
}   // namespace f4m_140c3ac70

// @f4 0x142a920a0
// `dynamic initializer for 'PipboyQuestData::ActiveKeySC''   pipboyquestdata.cpp:41
namespace f4m_142a920b0 {
class BSFixedString;

extern BSFixedString PipboyQuestData_ActiveKeySC;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void destroy_ActiveKeySC();
extern int atexit_f(void (*cleanup)());

void init_ActiveKeySC()
{
    BSFixedString_ctor_2(&PipboyQuestData_ActiveKeySC, "active");
    atexit_f(destroy_ActiveKeySC);
}
}   // namespace f4m_142a920b0

// @f4 0x142a920d0
// `dynamic initializer for 'PipboyQuestData::CompleteKeySC''   pipboyquestdata.cpp:43
namespace f4m_142a920e0 {
class BSFixedString;

extern BSFixedString PipboyQuestData_CompleteKeySC;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_CompleteKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCompletedFixedString()
{
    BSFixedString_ctor_2(&PipboyQuestData_CompleteKeySC, "completed");
    atexit_f(destroy_CompleteKeySC);
}
}   // namespace f4m_142a920e0

// @f4 0x142a92100
// `dynamic initializer for 'PipboyQuestData::DescriptionKeySC''   pipboyquestdata.cpp:48
namespace f4m_142a92110 {
class BSFixedString;

extern BSFixedString PipboyQuestData_DescriptionKeySC;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_DescriptionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDescFixedString()
{
    BSFixedString_ctor_2(&PipboyQuestData_DescriptionKeySC, "desc");
    atexit_f(destroy_DescriptionKeySC);
}
}   // namespace f4m_142a92110

// @f4 0x142a92130
// `dynamic initializer for 'PipboyQuestData::EnableKeySC''   pipboyquestdata.cpp:42
namespace f4m_142a92140 {
class BSFixedString;

extern BSFixedString PipboyQuestData_EnableKeySC;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_EnableKeySC();

// src: The initializer's string literal supplies the name.
void InitializeEnabledFixedString()
{
    BSFixedString_ctor_2(&PipboyQuestData_EnableKeySC, "enabled");
    atexit_f(destroy_EnableKeySC);
}
}   // namespace f4m_142a92140

// @f4 0x142a92160
// `dynamic initializer for 'PipboyQuestData::FailedKeySC''   pipboyquestdata.cpp:49
namespace f4m_142a92170 {
class BSFixedString;

extern BSFixedString PipboyQuestData_FailedKeySC;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_FailedKeySC();

// src: The initializer's string literal supplies the name.
void InitializeFailedFixedString()
{
    BSFixedString_ctor_2(&PipboyQuestData_FailedKeySC, "failed");
    atexit_f(destroy_FailedKeySC);
}
}   // namespace f4m_142a92170

// @f4 0x142a92190
// `dynamic initializer for 'PipboyQuestData::FormIDKeySC''   pipboyquestdata.cpp:39
namespace f4m_142a921a0 {
class BSFixedString;

extern BSFixedString PipboyQuestData_FormIDKeySC;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void destroy_FormIDKeySC();
extern int atexit_f(void (*cleanup)());

void init_FormIDKeySC()
{
    BSFixedString_ctor_2(&PipboyQuestData_FormIDKeySC, "formID");
    atexit_f(destroy_FormIDKeySC);
}
}   // namespace f4m_142a921a0

// @f4 0x142a92200
// `dynamic initializer for 'PipboyQuestData::InstanceKeySC''   pipboyquestdata.cpp:40
namespace f4m_142a92210 {
class BSFixedString;

extern BSFixedString PipboyQuestData_InstanceKeySC;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_InstanceKeySC();

// src: The initializer's string literal supplies the name.
void InitializeInstanceFixedString()
{
    BSFixedString_ctor_2(&PipboyQuestData_InstanceKeySC, "instance");
    atexit_f(destroy_InstanceKeySC);
}
}   // namespace f4m_142a92210

// @f4 0x142a92260
// `dynamic initializer for 'PipboyQuestData::ObjectiveArrayKeySC''   pipboyquestdata.cpp:45
namespace f4m_142a92270 {
class BSFixedString;

extern BSFixedString PipboyQuestData_ObjectiveArrayKeySC;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ObjectiveArrayKeySC();

// src: The initializer's string literal supplies the name.
void InitializeObjectivesFixedString()
{
    BSFixedString_ctor_2(&PipboyQuestData_ObjectiveArrayKeySC, "objectives");
    atexit_f(destroy_ObjectiveArrayKeySC);
}
}   // namespace f4m_142a92270

// @f4 0x142a92290
// `dynamic initializer for 'PipboyQuestData::ObjectiveOrKeySC''   pipboyquestdata.cpp:50
namespace f4m_142a922a0 {
class BSFixedString;

extern BSFixedString PipboyQuestData_ObjectiveOrKeySC;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ObjectiveOrKeySC();

// src: The initializer's string literal supplies the name.
void InitializeOrFixedString()
{
    BSFixedString_ctor_2(&PipboyQuestData_ObjectiveOrKeySC, "or");
    atexit_f(destroy_ObjectiveOrKeySC);
}
}   // namespace f4m_142a922a0

// @f4 0x142a922c0
// `dynamic initializer for 'PipboyQuestData::SWFFileKeySC''   pipboyquestdata.cpp:38
namespace f4m_142a922d0 {
class BSFixedString;

extern BSFixedString PipboyQuestData_SWFFileKeySC;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void destroy_SWFFileKeySC();
extern int atexit_f(void (*cleanup)());

void init_SWFFileKeySC()
{
    BSFixedString_ctor_2(&PipboyQuestData_SWFFileKeySC, "SWFFile");
    atexit_f(destroy_SWFFileKeySC);
}
}   // namespace f4m_142a922d0

// @f4 0x142a922f0
// `dynamic initializer for 'PipboyQuestData::SortValKeySC''   pipboyquestdata.cpp:47
namespace f4m_142a92300 {
class BSFixedString;

extern BSFixedString PipboyQuestData_SortValKeySC;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_SortValKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSortvalFixedString()
{
    BSFixedString_ctor_2(&PipboyQuestData_SortValKeySC, "sortval");
    atexit_f(destroy_SortValKeySC);
}
}   // namespace f4m_142a92300

// @f4 0x142a92320
// `dynamic initializer for 'PipboyQuestData::TargetIDKeySC''   pipboyquestdata.cpp:46
namespace f4m_142a92330 {
class BSFixedString;

extern BSFixedString PipboyQuestData_TargetIDKeySC;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TargetIDKeySC();

// src: The initializer's string literal supplies the name.
void InitializeQuestTargetIDFixedString()
{
    BSFixedString_ctor_2(&PipboyQuestData_TargetIDKeySC, "questTargetID");
    atexit_f(destroy_TargetIDKeySC);
}
}   // namespace f4m_142a92330

// @f4 0x142a92350
// `dynamic initializer for 'PipboyQuestData::TextKeySC''   pipboyquestdata.cpp:37
namespace f4m_142a92360 {
class BSFixedString;

extern BSFixedString PipboyQuestData_TextKeySC;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void destroy_TextKeySC();
extern int atexit_f(void (*cleanup)());

void init_TextKeySC()
{
    BSFixedString_ctor_2(&PipboyQuestData_TextKeySC, "text");
    atexit_f(destroy_TextKeySC);
}
}   // namespace f4m_142a92360

// @f4 0x142a92380
// `dynamic initializer for 'PipboyQuestData::TypeKeySC''   pipboyquestdata.cpp:44
namespace f4m_142a92390 {
class BSFixedString;

extern BSFixedString PipboyQuestData_TypeKeySC;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void destroy_TypeKeySC();
extern int atexit_f(void (*cleanup)());

void init_TypeKeySC()
{
    BSFixedString_ctor_2(&PipboyQuestData_TypeKeySC, "type");
    atexit_f(destroy_TypeKeySC);
}
}   // namespace f4m_142a92390

// @f4 0x142a923b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a923c0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a923c0

// @f4 0x142a923d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a923e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a923e0

// @f4 0x142a923f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a92400 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a92400

// @f4 0x142a92400
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a92410 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a92410

// @f4 0x142a92420
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a92430 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a92430

// @f4 0x142a92440
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a92450 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a92450

// @f4 0x142a92460
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a92470 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a92470

// @f4 0x142a92480
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a92490 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69964;
extern float DAT_145a69968;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a69964 = fBS2HkScaleSC_f;
	DAT_145a69968 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a92490

// @f4 0x142a924b0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a924c0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69954;
extern float DAT_145a69958;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a69954 = fHk2BSScaleSC;
	DAT_145a69958 = fHk2BSScaleSC;
}
}   // namespace f4m_142a924c0

// @f4 0x142bd3c20
// `dynamic atexit destructor for 'PipboyQuestData::ActiveKeySC''
namespace f4m_142bd3c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_ActiveKeySC;
void BSFixedString_dtor(void *object);

void destroy_ActiveKeySC() { BSFixedString_dtor(&PipboyQuestData_ActiveKeySC); }
}   // namespace f4m_142bd3c30

// @f4 0x142bd3c30
// `dynamic atexit destructor for 'PipboyQuestData::CompleteKeySC''
namespace f4m_142bd3c40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_CompleteKeySC;
void BSFixedString_dtor(void *object);

void destroy_CompleteKeySC() { BSFixedString_dtor(&PipboyQuestData_CompleteKeySC); }
}   // namespace f4m_142bd3c40

// @f4 0x142bd3c40
// `dynamic atexit destructor for 'PipboyQuestData::DescriptionKeySC''
namespace f4m_142bd3c50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_DescriptionKeySC;
void BSFixedString_dtor(void *object);

void destroy_DescriptionKeySC() { BSFixedString_dtor(&PipboyQuestData_DescriptionKeySC); }
}   // namespace f4m_142bd3c50

// @f4 0x142bd3c50
// `dynamic atexit destructor for 'PipboyQuestData::EnableKeySC''
namespace f4m_142bd3c60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_EnableKeySC;
void BSFixedString_dtor(void *object);

void destroy_EnableKeySC() { BSFixedString_dtor(&PipboyQuestData_EnableKeySC); }
}   // namespace f4m_142bd3c60

// @f4 0x142bd3c60
// `dynamic atexit destructor for 'PipboyQuestData::FailedKeySC''
namespace f4m_142bd3c70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_FailedKeySC;
void BSFixedString_dtor(void *object);

void destroy_FailedKeySC() { BSFixedString_dtor(&PipboyQuestData_FailedKeySC); }
}   // namespace f4m_142bd3c70

// @f4 0x142bd3c70
// `dynamic atexit destructor for 'PipboyQuestData::FormIDKeySC''
namespace f4m_142bd3c80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_FormIDKeySC;
void BSFixedString_dtor(void *object);

void destroy_FormIDKeySC() { BSFixedString_dtor(&PipboyQuestData_FormIDKeySC); }
}   // namespace f4m_142bd3c80

// @f4 0x142bd3c80
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd3c90 {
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
}   // namespace f4m_142bd3c90

// @f4 0x142bd3ce0
// `dynamic atexit destructor for 'PipboyQuestData::InstanceKeySC''
namespace f4m_142bd3cf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_InstanceKeySC;
void BSFixedString_dtor(void *object);

void destroy_InstanceKeySC() { BSFixedString_dtor(&PipboyQuestData_InstanceKeySC); }
}   // namespace f4m_142bd3cf0

// @f4 0x142bd3d20
// `dynamic atexit destructor for 'PipboyQuestData::ObjectiveArrayKeySC''
namespace f4m_142bd3d30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_ObjectiveArrayKeySC;
void BSFixedString_dtor(void *object);

void destroy_ObjectiveArrayKeySC() { BSFixedString_dtor(&PipboyQuestData_ObjectiveArrayKeySC); }
}   // namespace f4m_142bd3d30

// @f4 0x142bd3d30
// `dynamic atexit destructor for 'PipboyQuestData::ObjectiveOrKeySC''
namespace f4m_142bd3d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_ObjectiveOrKeySC;
void BSFixedString_dtor(void *object);

void destroy_ObjectiveOrKeySC() { BSFixedString_dtor(&PipboyQuestData_ObjectiveOrKeySC); }
}   // namespace f4m_142bd3d40

// @f4 0x142bd3d40
// `dynamic atexit destructor for 'PipboyQuestData::SWFFileKeySC''
namespace f4m_142bd3d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_SWFFileKeySC;
void BSFixedString_dtor(void *object);

void destroy_SWFFileKeySC() { BSFixedString_dtor(&PipboyQuestData_SWFFileKeySC); }
}   // namespace f4m_142bd3d50

// @f4 0x142bd3d50
// `dynamic atexit destructor for 'PipboyQuestData::SortValKeySC''
namespace f4m_142bd3d60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_SortValKeySC;
void BSFixedString_dtor(void *object);

void destroy_SortValKeySC() { BSFixedString_dtor(&PipboyQuestData_SortValKeySC); }
}   // namespace f4m_142bd3d60

// @f4 0x142bd3d60
// `dynamic atexit destructor for 'PipboyQuestData::TargetIDKeySC''
namespace f4m_142bd3d70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_TargetIDKeySC;
void BSFixedString_dtor(void *object);

void destroy_TargetIDKeySC() { BSFixedString_dtor(&PipboyQuestData_TargetIDKeySC); }
}   // namespace f4m_142bd3d70

// @f4 0x142bd3d70
// `dynamic atexit destructor for 'PipboyQuestData::TextKeySC''
namespace f4m_142bd3d80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_TextKeySC;
void BSFixedString_dtor(void *object);

void destroy_TextKeySC() { BSFixedString_dtor(&PipboyQuestData_TextKeySC); }
}   // namespace f4m_142bd3d80

// @f4 0x142bd3d80
// `dynamic atexit destructor for 'PipboyQuestData::TypeKeySC''
namespace f4m_142bd3d90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_TypeKeySC;
void BSFixedString_dtor(void *object);

void destroy_TypeKeySC() { BSFixedString_dtor(&PipboyQuestData_TypeKeySC); }
}   // namespace f4m_142bd3d90
