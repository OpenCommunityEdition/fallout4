#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stddef.h>
#include "MemoryManager.h"
#include <windows.h>
#include <atomic>

// @f4 0x140c3fc30
// PipboySpecialData::DoClearSink   pipboyspecialdata.cpp:112
namespace f4m_140c3fc40 {
// src: PC_PDB_2019 0x140c3fc40 (declaration types; members are read and written at byte offsets)

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* sink);

    uint8_t unk00[0x58];
};

class PlayerCharacter140c3fc40 {
public:
    uint8_t unk000[0x60];
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> actorValueChangedSource;  // 60
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern NiPointer<PlayerCharacter140c3fc40> pPlayer;  // the player

class PipboyDataGroup140c3fc40 {
public:
    virtual ~PipboyDataGroup140c3fc40();
    uint8_t unk008[0x98 - 0x8];
};

// src: RTTI
class PipboySpecialData : public PipboyDataGroup140c3fc40, public BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual void DoClearSink();
};

void PipboySpecialData::DoClearSink()
{
    if (pPlayer) {
        pPlayer->actorValueChangedSource.UnregisterSink(this);
    }
}
}   // namespace f4m_140c3fc40

// @f4 0x140c3fc70
// PipboySpecialData::ProcessEvent   pipboyspecialdata.cpp:155
namespace f4m_140c3fc80 {
struct BSFixedString {
  const char *text;
};

extern void BSCRC32_GenerateCRC(unsigned *result, const char *key, unsigned seed);
extern void BSFixedStringCS_ctor(BSFixedString *owned, const BSFixedString *source);
extern void BSFixedStringCS_dtor(BSFixedString *owned);

template <class Value> struct PropertyIndex {
  struct Entry {
    BSFixedString key;
    Value value;
    Entry *next;
  };
  unsigned long long tableStorage;
  unsigned allocation;
  unsigned capacity;
  unsigned freeCount;
  unsigned freePosition;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  Entry *locate(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key.text, 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key.text == key.text) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  bool find(const BSFixedString &key, Value &result) const {
    Entry *found = locate(key);
    bool present = found != 0;
    if (present)
      result = found->value;
    return present;
  }
};

struct JsonValue;
struct BinarySerializer;
struct PipboyValue {
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame() = 0;
  virtual void Serialize(JsonValue *) = 0;
  virtual void SerializeChanges(BinarySerializer *, bool) = 0;
  virtual unsigned char GetType() = 0;
  virtual void changed() = 0;
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};

template <class T> struct PipboyScalar : PipboyValue {
  T value;
  void set(T replacement) {
    if (value != replacement) {
      value = replacement;
      changed();
    }
  }
};

struct PipboyObject : PipboyValue {
  PropertyIndex<PipboyValue *> fields;
  template <class T> T *get(const BSFixedString &name) const {
    PipboyValue *property = 0;
    fields.find(name, property);
    return static_cast<T *>(property);
  }
};
struct PipboyArray : PipboyValue {
  PipboyObject **items;
};

struct ActorValue;
struct ValueOwner {
  virtual ~ValueOwner();
  virtual float current(const ActorValue *);
  virtual float permanent(const ActorValue *);
  virtual float base(const ActorValue *);
  virtual void setBase(const ActorValue *, float);
  virtual void modify(const ActorValue *, float);
  virtual void restore(const ActorValue *, float);
  virtual float modifier(unsigned, const ActorValue *);
  float totalModifier(const ActorValue *attribute) {
    float total = modifier(1, attribute);
    total += modifier(0, attribute);
    total = modifier(2, attribute) + total;
    return total;
  }
};
struct PlayerValues {
  char actorState[0x58];
  ValueOwner values;
};
struct StatsEventSink {
  void *vtable;
  PipboyArray *special;
};
struct StatsGroup {
  char dataGroup[0x98];
  StatsEventSink sink;
};
extern PlayerValues *pPlayer;
extern ActorValue *PipboySpecialData_SpecialStatTypesSC[7];
extern BSFixedString PipboySpecialData_SpecialValueKeySC, PipboySpecialData_SpecialModifierKeySC;
extern void PipboyDataGroup_LockDataGroup(StatsGroup *);
extern void PipboyDataGroup_UnlockDataGroup(StatsGroup *);

unsigned PipboySpecialData_ProcessEvent(StatsEventSink *sink, ActorValue *const *event,
                       void *source) {
  for (unsigned i = 0; i < 7; ++i) {
    if (*event == PipboySpecialData_SpecialStatTypesSC[i]) {
      StatsGroup *group = reinterpret_cast<StatsGroup *>(
          reinterpret_cast<char *>(sink) - offsetof(StatsGroup, sink));
      PipboyDataGroup_LockDataGroup(group);
      PipboyObject *item = sink->special->items[i];
      ActorValue *attribute = *event;
      float current = pPlayer->values.current(attribute);
      item->get<PipboyScalar<int>>(PipboySpecialData_SpecialValueKeySC)
          ->set(static_cast<int>(current));
      ValueOwner &owner = pPlayer->values;
      float total = owner.totalModifier(attribute);
      item->get<PipboyScalar<int>>(PipboySpecialData_SpecialModifierKeySC)->set(static_cast<int>(total));
      PipboyDataGroup_UnlockDataGroup(group);
    }
  }
  return 0;
}
}   // namespace f4m_140c3fc80

// @f4 0x140c3fe90
// PipboySpecialData::UpdateSpecial   pipboyspecialdata.cpp:146
namespace f4m_140c3fea0 {
class ActorValueInfo;
enum ACTOR_VALUE_MODIFIER { kPermanent, kTemporary, kDamage };
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float);
    virtual float GetActorValueModifier(ACTOR_VALUE_MODIFIER, const ActorValueInfo&) const;
};

class TESObjectREFRPrimary {
protected:
    virtual ~TESObjectREFRPrimary();
    unsigned char referenceState[0x50];
};
class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {};
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {};
extern "C" PlayerCharacter* pPlayer;

class BSFixedString {
public:
    const char* data() const { return pData; }
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

private:
    const char* pData;
};
extern "C" const BSFixedString PipboySpecialData_SpecialValueKeySC;
extern "C" const BSFixedString PipboySpecialData_SpecialModifierKeySC;
namespace BSCRC32 { void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed); }

namespace Json { class Value; }
class BSBinarySerializer;
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual bool IsContainer() const;
    virtual void MarkDirty();

private:
    unsigned int id;
    bool dirtyToGame;
    bool dirtyToCompanion;
    PipboyValue* parent;
};

template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(const T& newValue)
    {
        if (value != newValue) {
            value = newValue;
            MarkDirty();
        }
    }

private:
    T value;
};

class PipboyMemberTable {
    struct Entry {
        BSFixedString key;
        PipboyValue* value;
        Entry* next;
    };

    const Entry* Find(const BSFixedString& key) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.data()), 0);
        const Entry* result = nullptr;
        if (entries) {
            const Entry* entry = entries + (crc & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    unsigned char tableState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* sentinel;
    unsigned char allocatorState[8];
    Entry* entries;

public:
    template <class T> bool GetAt(const BSFixedString& key, T*& value) const
    {
        if (const Entry* entry = Find(key)) {
            value = static_cast<T*>(entry->value);
            return true;
        }
        return false;
    }
};

class PipboyObject : public PipboyValue {
public:
    template <class T> PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key)
    {
        PipboyPrimitiveValue<T>* value = nullptr;
        members.GetAt(key, value);
        return value;
    }

private:
    PipboyMemberTable members;
};

class PipboySpecialData {
    void UpdateSpecial(PipboyObject& entry, const ActorValueInfo& actorValue);
};

// src: PC_PDB_2019 0x140c3fea0
void PipboySpecialData::UpdateSpecial(PipboyObject& entry, const ActorValueInfo& actorValue)
{
    const float current = pPlayer->GetActorValue(actorValue);
    PipboyPrimitiveValue<int>* currentEntry = entry.GetPrimitiveMember<int>(PipboySpecialData_SpecialValueKeySC);
    currentEntry->SetValue(static_cast<int>(current));

    const PlayerCharacter* player = pPlayer;
    float modifier = player->GetActorValueModifier(kTemporary, actorValue);
    modifier += player->GetActorValueModifier(kPermanent, actorValue);
    float damage = player->GetActorValueModifier(kDamage, actorValue);
    damage += modifier;
    PipboyPrimitiveValue<int>* modifierEntry = entry.GetPrimitiveMember<int>(PipboySpecialData_SpecialModifierKeySC);
    modifierEntry->SetValue(static_cast<int>(damage));
}
}   // namespace f4m_140c3fea0

// @f4 0x140c40030
// `anonymous namespace'::InitSpecialActorValuePointers   pipboyspecialdata.cpp:47
namespace f4m_140c40040 {
extern void* PipboySpecialData_SpecialStatTypesSC;
extern void* DAT_145a69b78;
extern void* DAT_145a69b80;
extern void* DAT_145a69b88;
extern void* DAT_145a69b90;
extern void* DAT_145a69b98;
extern void* DAT_145a69ba0;
void* BSTSingletonImplicit_QInstance();

void InitSpecialActorValuePointers_f()
{
    void* ptr1 = BSTSingletonImplicit_QInstance();
    PipboySpecialData_SpecialStatTypesSC = *(void**)((uint8_t*)ptr1 + 0x248);
    void* ptr2 = BSTSingletonImplicit_QInstance();
    DAT_145a69b78 = *(void**)((uint8_t*)ptr2 + 0x170);
    void* ptr3 = BSTSingletonImplicit_QInstance();
    DAT_145a69b80 = *(void**)((uint8_t*)ptr3 + 0xc0);
    void* ptr4 = BSTSingletonImplicit_QInstance();
    DAT_145a69b88 = *(void**)((uint8_t*)ptr4 + 0x88);
    void* ptr5 = BSTSingletonImplicit_QInstance();
    DAT_145a69b90 = *(void**)((uint8_t*)ptr5 + 0x100);
    void* ptr6 = BSTSingletonImplicit_QInstance();
    DAT_145a69b98 = *(void**)((uint8_t*)ptr6 + 0x18);
    void* ptr7 = BSTSingletonImplicit_QInstance();
    DAT_145a69ba0 = *(void**)((uint8_t*)ptr7 + 0x140);
}
}   // namespace f4m_140c40040

// @f4 0x140c40310
// `anonymous namespace'::MainStatusHandler::MainStatusHandler   pipboyspecialdata.cpp:60
namespace f4m_140c40320 {
extern void* DAT_142d2c508[];
void MainStatus_RegisterForStageEvents(void* apThis);

void** MainStatusHandler_ctor(void** apThis)
{
	*apThis = DAT_142d2c508;
	MainStatus_RegisterForStageEvents(apThis);
	return apThis;
}
}   // namespace f4m_140c40320

// @f4 0x140c40340
// `anonymous namespace'::MainStatusHandler::~MainStatusHandler   pipboyspecialdata.cpp:66
namespace f4m_140c40350 {
extern void* DAT_142d2c508[];
extern void* DAT_142c4df38[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void MainStatusHandler_dtor(void** apThis)
{
	*apThis = DAT_142d2c508;
	MainStatus_UnregisterForStageEvents(apThis);
	*apThis = DAT_142c4df38;
}
}   // namespace f4m_140c40350

// @f4 0x140c40380
// `anonymous namespace'::MainStatusHandler::`scalar deleting destructor'
namespace f4m_140c40390 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142d2c508[];
    extern char DAT_142c4df38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void MainStatus_UnregisterForStageEvents(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct MainStatusHandler_scalar_deleting_destructor {
    void* vptr;

    MainStatusHandler_scalar_deleting_destructor(int flag);
};

MainStatusHandler_scalar_deleting_destructor::MainStatusHandler_scalar_deleting_destructor(int flag)
{
    vptr = DAT_142d2c508;
    MainStatus_UnregisterForStageEvents(this);
    vptr = DAT_142c4df38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_140c40390

// @f4 0x140c40470
// `anonymous namespace'::MainStatusHandler::ProcessEvent   pipboyspecialdata.cpp:75
namespace f4m_140c40480 {
void InitSpecialActorValuePointers_f(void* object, const uint32_t& value);

int MainStatusHandler_ProcessEvent(void* object, const uint32_t& value)
{
    if (value == 2)
        InitSpecialActorValuePointers_f(object, value);
    return 0;
}
}   // namespace f4m_140c40480

// @f4 0x142a92d90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a92da0 {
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
}   // namespace f4m_142a92da0

// @f4 0x142a92dc0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a92dd0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a92dd0

// @f4 0x142a92e00
// `dynamic initializer for 'PipboySpecialData::SpecialDescriptionKeySC''   pipboyspecialdata.cpp:89
namespace f4m_142a92e10 {
class BSFixedString;

extern BSFixedString PipboySpecialData_SpecialDescriptionKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_SpecialDescriptionKeySC();
extern int atexit_f(void (*cleanup)());

void init_SpecialDescriptionKeySC()
{
    BSFixedString_ctor(&PipboySpecialData_SpecialDescriptionKeySC, "Description");
    atexit_f(destroy_SpecialDescriptionKeySC);
}
}   // namespace f4m_142a92e10

// @f4 0x142a92e30
// `dynamic initializer for 'PipboySpecialData::SpecialModifierKeySC''   pipboyspecialdata.cpp:88
namespace f4m_142a92e40 {
class BSFixedString;

extern BSFixedString PipboySpecialData_SpecialModifierKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_SpecialModifierKeySC();

// src: The initializer's string literal supplies the name.
void InitializeModifierFixedString()
{
    BSFixedString_ctor(&PipboySpecialData_SpecialModifierKeySC, "Modifier");
    atexit_f(destroy_SpecialModifierKeySC);
}
}   // namespace f4m_142a92e40

// @f4 0x142a92e60
// `dynamic initializer for 'PipboySpecialData::SpecialNameKeySC''   pipboyspecialdata.cpp:86
namespace f4m_142a92e70 {
class BSFixedString;

extern BSFixedString PipboySpecialData_SpecialNameKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_SpecialNameKeySC();
extern int atexit_f(void (*cleanup)());

void init_SpecialNameKeySC()
{
    BSFixedString_ctor(&PipboySpecialData_SpecialNameKeySC, "Name");
    atexit_f(destroy_SpecialNameKeySC);
}
}   // namespace f4m_142a92e70

// @f4 0x142a92e90
// `dynamic initializer for 'PipboySpecialData::SpecialStatTypesSC''   pipboyspecialdata.cpp:34
namespace f4m_142a92ea0 {
extern void* PipboySpecialData_SpecialStatTypesSC;
extern void* DAT_145a69b78;
extern void* DAT_145a69b80;
extern void* DAT_145a69b88;
extern void* DAT_145a69b90;
extern void* DAT_145a69b98;
extern void* DAT_145a69ba0;
void* BSTSingletonImplicit_QInstance();

void init_SpecialStatTypesSC()
{
    void* ptr1 = BSTSingletonImplicit_QInstance();
    PipboySpecialData_SpecialStatTypesSC = *(void**)((uint8_t*)ptr1 + 0x248);
    void* ptr2 = BSTSingletonImplicit_QInstance();
    DAT_145a69b78 = *(void**)((uint8_t*)ptr2 + 0x170);
    void* ptr3 = BSTSingletonImplicit_QInstance();
    DAT_145a69b80 = *(void**)((uint8_t*)ptr3 + 0xc0);
    void* ptr4 = BSTSingletonImplicit_QInstance();
    DAT_145a69b88 = *(void**)((uint8_t*)ptr4 + 0x88);
    void* ptr5 = BSTSingletonImplicit_QInstance();
    DAT_145a69b90 = *(void**)((uint8_t*)ptr5 + 0x100);
    void* ptr6 = BSTSingletonImplicit_QInstance();
    DAT_145a69b98 = *(void**)((uint8_t*)ptr6 + 0x18);
    void* ptr7 = BSTSingletonImplicit_QInstance();
    DAT_145a69ba0 = *(void**)((uint8_t*)ptr7 + 0x140);
}
}   // namespace f4m_142a92ea0

// @f4 0x142a92f20
// `dynamic initializer for 'PipboySpecialData::SpecialValueKeySC''   pipboyspecialdata.cpp:87
namespace f4m_142a92f30 {
class BSFixedString;

extern BSFixedString PipboySpecialData_SpecialValueKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_SpecialValueKeySC();
extern int atexit_f(void (*cleanup)());

void init_SpecialValueKeySC()
{
    BSFixedString_ctor(&PipboySpecialData_SpecialValueKeySC, "Value");
    atexit_f(destroy_SpecialValueKeySC);
}
}   // namespace f4m_142a92f30

// @f4 0x142a92fa0
// `anonymous namespace'::`dynamic initializer for 'StatusHandler''   pipboyspecialdata.cpp:83
namespace f4m_142a92fb0 {
extern unsigned char DAT_143785ff0[];
void MainStatus_RegisterForStageEvents(void*);
void atexit_f(void (*)());
void destroy_StatusHandler();

void init_StatusHandler()
{
    MainStatus_RegisterForStageEvents(DAT_143785ff0);
    atexit_f(destroy_StatusHandler);
}
}   // namespace f4m_142a92fb0

// @f4 0x142bd4090
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd40a0 {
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
}   // namespace f4m_142bd40a0

// @f4 0x142bd4120
// `dynamic atexit destructor for 'PipboySpecialData::SpecialDescriptionKeySC''
namespace f4m_142bd4130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboySpecialData_SpecialDescriptionKeySC;
void BSFixedString_dtor(void *object);

void destroy_SpecialDescriptionKeySC() { BSFixedString_dtor(&PipboySpecialData_SpecialDescriptionKeySC); }
}   // namespace f4m_142bd4130

// @f4 0x142bd4130
// `dynamic atexit destructor for 'PipboySpecialData::SpecialModifierKeySC''
namespace f4m_142bd4140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboySpecialData_SpecialModifierKeySC;
void BSFixedString_dtor(void *object);

void destroy_SpecialModifierKeySC() { BSFixedString_dtor(&PipboySpecialData_SpecialModifierKeySC); }
}   // namespace f4m_142bd4140

// @f4 0x142bd4140
// `dynamic atexit destructor for 'PipboySpecialData::SpecialNameKeySC''
namespace f4m_142bd4150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboySpecialData_SpecialNameKeySC;
void BSFixedString_dtor(void *object);

void destroy_SpecialNameKeySC() { BSFixedString_dtor(&PipboySpecialData_SpecialNameKeySC); }
}   // namespace f4m_142bd4150

// @f4 0x142bd4150
// `dynamic atexit destructor for 'PipboySpecialData::SpecialValueKeySC''
namespace f4m_142bd4160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboySpecialData_SpecialValueKeySC;
void BSFixedString_dtor(void *object);

void destroy_SpecialValueKeySC() { BSFixedString_dtor(&PipboySpecialData_SpecialValueKeySC); }
}   // namespace f4m_142bd4160

// @f4 0x142bd4160
// `anonymous namespace'::`dynamic atexit destructor for 'StatusHandler''
namespace f4m_142bd4170 {
extern void* DAT_143785ff0;
extern void* DAT_142d2c508[];
extern void* DAT_142c4df38[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void destroy_StatusHandler()
{
	DAT_143785ff0 = DAT_142d2c508;
	MainStatus_UnregisterForStageEvents(&DAT_143785ff0);
	DAT_143785ff0 = DAT_142c4df38;
}
}   // namespace f4m_142bd4170
