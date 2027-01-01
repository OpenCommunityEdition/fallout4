#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <utility>
#include <memory>
#include "BSFixedString.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <emmintrin.h>

// @f4 0x140a3dc00
// HUDMessages::~HUDMessages   hudmessages.cpp:34
namespace f4m_140a3dc10 {
class BSFixedString {
public:
  void *data;
  ~BSFixedString() throw();
};

namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectRelease(Value *, void *) throw();
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *mValue;
  unsigned __int64 DataAux;
  bool IsManagedValue() const throw() { return ((Type >> 6) & 1) != 0; }
  ~Value() throw() {
    if (IsManagedValue()) {
      pObjectInterface->ObjectRelease(this, mValue);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray {
public:
  T *data;
  unsigned capacity;
  unsigned size;
  unsigned pad14;
  ~BSTArray() throw();
};

class BSGFxFunctionBase;
class BSGFxObject : public Scaleform::GFx::Value {
public:
  BSTArray<std::unique_ptr<BSGFxFunctionBase> > FunctionHandlers;
};
class BSGFxDisplayObject {
public:
  virtual ~BSGFxDisplayObject() throw();
  char state[0x48];
};

template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() throw() {}
};
template <class T> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<T> *apSink) throw();
  char state[0x58];
};
// BSTGlobalEvent::EventSource<T> (layout before the source not modelled)
template <class T> class BSTGlobalEventSource {
public:
  char header[0x10];
  BSTEventSource<T> source;
};
template <class T> BSTGlobalEventSource<T> *GetGlobalEventSource() throw();

template <class T> class BSTOptional {
public:
  __declspec(align(8)) char value[sizeof(T)];
  bool bHasValue;
  __forceinline ~BSTOptional() throw() {
    if (bHasValue) {
      reinterpret_cast<T *>(value)->~T();
      bHasValue = false;
    }
  }
};
template <> __forceinline BSTOptional<bool>::~BSTOptional() throw() {
  if (bHasValue)
    bHasValue = false;
}

template <class T> class BSTValueEventSink : public BSTEventSink<T> {
public:
  BSTOptional<typename T::value_type> optionalValue;
  bool eventReceived;
  unsigned dataLock[2];
  __forceinline ~BSTValueEventSink() throw() {
    if (BSTGlobalEventSource<T> *psource = GetGlobalEventSource<T>())
      psource->source.UnregisterSink(this);
  }
};
template <class T> class BSTValueEventSource {
public:
  virtual ~BSTValueEventSource() throw();
  char state[0x10];
};

struct ApplyColorUpdateEvent;
struct ClearHUDMessagesEvent;
class HasHUDMessagesEvent;
class CanDisplayNextHUDMessage;
class HUDQuestVaultBoySwfName {
public:
  typedef BSFixedString value_type;
};
struct HUDMessageDisplayData {
  BSFixedString text;
  BSFixedString sound;
  unsigned __int64 flags;
};
class HUDMessageDisplayDataEvent {
public:
  typedef HUDMessageDisplayData value_type;
};
class ShowingFeaturedItemVaultBoyEvent {
public:
  typedef bool value_type;
};

extern BSTGlobalEventSource<ClearHUDMessagesEvent> *DAT_145a61b68;
extern BSTGlobalEventSource<ShowingFeaturedItemVaultBoyEvent> *DAT_145a61ba0;
extern BSTGlobalEventSource<HUDMessageDisplayDataEvent> *DAT_145a61b90;
extern BSTGlobalEventSource<HUDQuestVaultBoySwfName> *DAT_145a61b80;
template <> inline BSTGlobalEventSource<ClearHUDMessagesEvent> *GetGlobalEventSource() throw() { return DAT_145a61b68; }
template <> inline BSTGlobalEventSource<ShowingFeaturedItemVaultBoyEvent> *GetGlobalEventSource() throw() { return DAT_145a61ba0; }
template <> inline BSTGlobalEventSource<HUDMessageDisplayDataEvent> *GetGlobalEventSource() throw() { return DAT_145a61b90; }
template <> inline BSTGlobalEventSource<HUDQuestVaultBoySwfName> *GetGlobalEventSource() throw() { return DAT_145a61b80; }

class HUDComponentBase : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
  virtual ~HUDComponentBase() throw();
  char state[0xa0];
};

class HUDMessages : public HUDComponentBase, public BSTEventSink<ClearHUDMessagesEvent> {
public:
  virtual ~HUDMessages() throw();
  BSGFxObject MessageArray;                                                 // 100
  BSTValueEventSource<HasHUDMessagesEvent> HasHUDMessages;                  // 138
  BSTValueEventSource<CanDisplayNextHUDMessage> CanShowNextMessage;         // 150
  BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;          // 168
  BSTValueEventSink<HUDMessageDisplayDataEvent> NextMessageData;            // 190
  BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy; // 1c8
};

// src: PC_PDB_2019 0x140a3dc10
HUDMessages::~HUDMessages() throw() {
  if (BSTGlobalEventSource<ClearHUDMessagesEvent> *psource = GetGlobalEventSource<ClearHUDMessagesEvent>())
    psource->source.UnregisterSink(this);
}
}   // namespace f4m_140a3dc10

// @f4 0x140a3ddb0
// HUDMessages::UpdateDisplayObject   hudmessages.cpp:58
namespace f4m_140a3ddc0 {
extern void BSFixedString_ctor(BSFixedString *, const BSFixedString &) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
struct HUDString : BSFixedString {
  HUDString(const HUDString &other) throw() { BSFixedString_ctor(this, other); }
  ~HUDString() throw() { BSFixedString_dtor(this); }
};

template <class T> struct BSTOptional {
  union {
    T *alignment;
    unsigned char storage[sizeof(T)];
  };
  bool hasValue;
  BSTOptional(const BSTOptional &rhs) throw() : hasValue(false) {
    if (rhs.hasValue) {
      new (storage) T(*reinterpret_cast<const T *>(rhs.storage));
      hasValue = true;
    }
  }
  ~BSTOptional() throw() {
    if (hasValue)
      reinterpret_cast<T *>(storage)->~T();
  }
};
template <class T> struct EventData {
  BSTOptional<T> optionalValue;
  bool eventReceived;
};
struct StringSink {
  void *vtable;
  EventData<HUDString> data;
  BSSpinLock lock;
};
struct OptionalBool {
  bool value, hasValue;
  bool operator==(bool other) const { return hasValue && value == other; }
  void operator=(bool other) {
    if (hasValue)
      value = other;
    else {
      new (&value) bool(other);
      hasValue = true;
    }
  }
};
struct BoolSink {
  void *vtable;
  OptionalBool optional;
  bool eventReceived;
  BSSpinLock lock;
  __forceinline bool Is(bool expected) throw() {
    BSAutoLock<BSSpinLock> guard(lock);
    bool matches = false;
    if (optional.hasValue)
      matches = optional.value == expected;
    return matches;
  }
};
class HasHUDMessagesEvent;
class CanDisplayNextHUDMessage;
template <class E> class BSTValueEventSource {
public:
  void *vtable;
  OptionalBool optional;
  BSSpinLock lock;
  void BroadcastEvent() throw();
  __forceinline void SetValue(bool value) throw() {
    BSAutoLock<BSSpinLock> guard(lock);
    const bool changed = !(optional == value);
    if (changed & changed) {
      optional = value;
      BroadcastEvent();
    }
  }
};
namespace Scaleform {
namespace GFx {
class Value;
}
} // namespace Scaleform
class BSGFxObject {
public:
  char state[0x38];
  bool Invoke(const char *, Scaleform::GFx::Value *) throw();
  int GetMemberInt(const char *) const throw();
  bool GetMemberBool(const char *) const throw();
  unsigned GetArraySize() const throw();
};
class HUDComponentBase {
public:
  virtual void UpdateDisplayObject() throw();
  struct Methods {
    void *componentMethods[8];
    bool (*CanDisplay)(HUDComponentBase *);
  };
  bool CanDisplay() {
    return (*reinterpret_cast<Methods **>(this))->CanDisplay(this);
  }
  BSGFxObject widget;
  char componentData[0xf8 - 0x40];
  void SetWidgetDisplayEnabled(bool) throw();
};
class UI {
public:
  bool GetMenuOpen(const BSFixedString &) throw();
};
namespace InterfaceStrings {
const BSFixedString &QConsole() throw();
}
extern UI *DAT_1458d0898;
class HUDMessages : public HUDComponentBase {
  void *clearMessagesSink;
  BSGFxObject MessageArray;
  BSTValueEventSource<HasHUDMessagesEvent> HasHUDMessages;
  BSTValueEventSource<CanDisplayNextHUDMessage> CanShowNextMessage;
  StringSink QuestVaultBoySwfName;
  char NextMessageData[0x38];
  BoolSink ShowingFeaturedItemVaultBoy;
  void AddQueuedMessage() throw();
  virtual void UpdateDisplayObject() throw();
};
// src: PC_PDB_2019 0x140a3ddc0
void HUDMessages::UpdateDisplayObject() throw() {
  bool quest;
  {
    BSSpinLock *dataLock = &QuestVaultBoySwfName.lock;
    dataLock->Lock();
    EventData<HUDString> copy(QuestVaultBoySwfName.data);
    QuestVaultBoySwfName.data.eventReceived = false;
    if (dataLock)
      dataLock->Unlock();
    quest = copy.optionalValue.hasValue;
  }
  bool featured = ShowingFeaturedItemVaultBoy.Is(true);
  if (!quest && !featured && CanDisplay()) {
    UI *ui = DAT_1458d0898;
    if (!ui->GetMenuOpen(InterfaceStrings::QConsole())) {
      AddQueuedMessage();
      widget.Invoke("Update", 0);
    }
  }
  bool shown = widget.GetMemberInt("ShownCount") > 0;
  HasHUDMessages.SetValue(shown);
  SetWidgetDisplayEnabled(shown && !quest && !featured);
  CanShowNextMessage.SetValue(widget.GetMemberBool("CanAddMessage") &&
                              !MessageArray.GetArraySize());
  HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140a3ddc0

// @f4 0x140a3e310
// <lambda_e7b759588431d6fe03c08c07a3f66f0a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a3e320 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e7b75958_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a3e320

// @f4 0x140a3e390
// <lambda_eafad4e979de6ea1d81e32036df4c025>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a3e3a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_eafad4e9_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a3e3a0

// @f4 0x140a3e420
// <lambda_7bb7a0d95bbe02102084f7244d3e766d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a3e430 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7bb7a0d9_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a3e430

// @f4 0x140a3e470
// <lambda_7bb7a0d95bbe02102084f7244d3e766d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a3e480 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7bb7a0d9(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a3e480

// @f4 0x140a3e4f0
// <lambda_e2c520e63c08a605542a447404cc284e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a3e500 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e2c520e6_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a3e500

// @f4 0x140a3e510
// <lambda_e2c520e63c08a605542a447404cc284e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a3e520 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_e2c520e6(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a3e520

// @f4 0x140a3e800
// Find<BSTEventSink<ClearHUDMessagesEvent> *,ArrayEqualFunctor<BSTEventSink<ClearHUDMessagesEvent> *,BSTEventSink<ClearHUDMessagesEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ClearHUDMessagesEvent> *>   bstarrayalg.h:197
namespace f4m_140a3e810 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3e810

// @f4 0x140a3e850
// Find<BSTEventSink<ClearHUDMessagesEvent> *,BSTArrayHeapAllocator,BSTEventSink<ClearHUDMessagesEvent> *>   bstarrayalg.h:220
namespace f4m_140a3e860 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3e860

// @f4 0x140a3e8a0
// Find<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *,BSTEventSink<BSTValueRequestEvent<CanDisplayNextH   bstarrayalg.h:197
namespace f4m_140a3e8b0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3e8b0

// @f4 0x140a3e8f0
// Find<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *>   bstarrayalg.h:220
namespace f4m_140a3e900 {
struct Element;

// A BSTArray of element pointers.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase
{
    int Find_4(Element* const& item) const;
};

// Returns the index of the first entry equal to item, or -1 when the array does not hold it.
int ElementArray::Find_4(Element* const& item) const
{
    int index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<Element**>(data)[i] == item) {
            index = static_cast<int>(i);
        }
    }
    return index;
}
}   // namespace f4m_140a3e900

// @f4 0x140a3e940
// Find<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *,BSTEventSink<BSTValueRequestEvent<HUDMessageD   bstarrayalg.h:197
namespace f4m_140a3e950 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3e950

// @f4 0x140a3e990
// Find<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *>   bstarrayalg.h:220
namespace f4m_140a3e9a0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_6(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3e9a0

// @f4 0x140a3e9e0
// Find<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *,BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoyS   bstarrayalg.h:197
namespace f4m_140a3e9f0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_7(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3e9f0

// @f4 0x140a3ea30
// Find<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *>   bstarrayalg.h:220
namespace f4m_140a3ea40 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_8(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ea40

// @f4 0x140a3ea80
// Find<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *,BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *>   bstarrayalg.h:197
namespace f4m_140a3ea90 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_9(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ea90

// @f4 0x140a3ead0
// Find<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *>   bstarrayalg.h:220
namespace f4m_140a3eae0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_10(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3eae0

// @f4 0x140a3eb20
// Find<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *,BSTEventSink<BSTValueRequestEvent   bstarrayalg.h:197
namespace f4m_140a3eb30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_11(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3eb30

// @f4 0x140a3eb70
// Find<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *>   bstarrayalg.h:220
namespace f4m_140a3eb80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_12(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3eb80

// @f4 0x140a3ebc0
// Find<BSTEventSink<CanDisplayNextHUDMessage> *,ArrayEqualFunctor<BSTEventSink<CanDisplayNextHUDMessage> *,BSTEventSink<CanDisplayNextHUDMessage> *>,BSTArrayHeapAllocator,BSTEventSink<CanDisplayNextHUDM   bstarrayalg.h:197
namespace f4m_140a3ebd0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_13(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ebd0

// @f4 0x140a3ec10
// Find<BSTEventSink<CanDisplayNextHUDMessage> *,BSTArrayHeapAllocator,BSTEventSink<CanDisplayNextHUDMessage> *>   bstarrayalg.h:220
namespace f4m_140a3ec20 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_14(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ec20

// @f4 0x140a3ec60
// Find<BSTEventSink<HUDMessageDisplayDataEvent> *,ArrayEqualFunctor<BSTEventSink<HUDMessageDisplayDataEvent> *,BSTEventSink<HUDMessageDisplayDataEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDMessageDi   bstarrayalg.h:197
namespace f4m_140a3ec70 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_15(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ec70

// @f4 0x140a3ecb0
// Find<BSTEventSink<HUDMessageDisplayDataEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDMessageDisplayDataEvent> *>   bstarrayalg.h:220
namespace f4m_140a3ecc0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_16(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ecc0

// @f4 0x140a3ed00
// Find<BSTEventSink<HUDQuestVaultBoySwfName> *,ArrayEqualFunctor<BSTEventSink<HUDQuestVaultBoySwfName> *,BSTEventSink<HUDQuestVaultBoySwfName> *>,BSTArrayHeapAllocator,BSTEventSink<HUDQuestVaultBoySwfNa   bstarrayalg.h:197
namespace f4m_140a3ed10 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_17(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ed10

// @f4 0x140a3ed50
// Find<BSTEventSink<HUDQuestVaultBoySwfName> *,BSTArrayHeapAllocator,BSTEventSink<HUDQuestVaultBoySwfName> *>   bstarrayalg.h:220
namespace f4m_140a3ed60 {
struct ArrayItem;

// BSTArray<ArrayItem*>: the shared heap block followed by the element count.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ArrayItem** items() const { return static_cast<ArrayItem**>(data); }
};

// Index of the first element equal to item, or -1.
int Find_18(const ItemArray* array, ArrayItem* const* item)
{
    int index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i)
    {
        if (array->items()[i] == *item)
            index = i;
    }
    return index;
}
}   // namespace f4m_140a3ed60

// @f4 0x140a3eda0
// Find<BSTEventSink<HasHUDMessagesEvent> *,ArrayEqualFunctor<BSTEventSink<HasHUDMessagesEvent> *,BSTEventSink<HasHUDMessagesEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HasHUDMessagesEvent> *>   bstarrayalg.h:197
namespace f4m_140a3edb0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_19(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3edb0

// @f4 0x140a3edf0
// Find<BSTEventSink<HasHUDMessagesEvent> *,BSTArrayHeapAllocator,BSTEventSink<HasHUDMessagesEvent> *>   bstarrayalg.h:220
namespace f4m_140a3ee00 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_20(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ee00

// @f4 0x140a3ee40
// Find<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *,ArrayEqualFunctor<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *,BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>,BSTArrayHeapAllocator,BSTEven   bstarrayalg.h:197
namespace f4m_140a3ee50 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_21(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3ee50

// @f4 0x140a3ee90
// Find<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *,BSTArrayHeapAllocator,BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>   bstarrayalg.h:220
namespace f4m_140a3eea0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_22(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a3eea0

// @f4 0x140a3eee0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a3eef0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61bc0;   // the static object
extern LazyResult* DAT_145a61b68;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a61b68) {
        DAT_145a61b68 = BSTGlobalEvent_EventSource_ctor(&DAT_145a61bc0, argument);
    }
}
}   // namespace f4m_140a3eef0

// @f4 0x140a3ef10
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a3ef20 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61ca0;   // the static object
extern LazyResult* DAT_145a61b78;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a61b78) {
        DAT_145a61b78 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a61ca0, argument);
    }
}
}   // namespace f4m_140a3ef20

// @f4 0x140a3ef40
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a3ef50 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_3(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61e60;   // the static object
extern LazyResult* DAT_145a61b98;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_3(LazyArgument* argument)
{
    if (!DAT_145a61b98) {
        DAT_145a61b98 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a61e60, argument);
    }
}
}   // namespace f4m_140a3ef50

// @f4 0x140a3ef70
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a3ef80 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_4(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61d80;   // the static object
extern LazyResult* DAT_145a61b88;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_4(LazyArgument* argument)
{
    if (!DAT_145a61b88) {
        DAT_145a61b88 = BSTGlobalEvent_EventSource_ctor_4(&DAT_145a61d80, argument);
    }
}
}   // namespace f4m_140a3ef80

// @f4 0x140a3efa0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a3efb0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_5(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61c30;   // the static object
extern LazyResult* DAT_145a61b70;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_5(LazyArgument* argument)
{
    if (!DAT_145a61b70) {
        DAT_145a61b70 = BSTGlobalEvent_EventSource_ctor_5(&DAT_145a61c30, argument);
    }
}
}   // namespace f4m_140a3efb0

// @f4 0x140a3efd0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a3efe0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_6(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61f40;   // the static object
extern LazyResult* DAT_145a61ba8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_6(LazyArgument* argument)
{
    if (!DAT_145a61ba8) {
        DAT_145a61ba8 = BSTGlobalEvent_EventSource_ctor_6(&DAT_145a61f40, argument);
    }
}
}   // namespace f4m_140a3efe0

// @f4 0x140a3f000
// BSTSingletonSDM<BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a3f010 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_7(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61fb0;   // the static object
extern LazyResult* DAT_145a61bb0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_7(LazyArgument* argument)
{
    if (!DAT_145a61bb0) {
        DAT_145a61bb0 = BSTGlobalEvent_EventSource_ctor_7(&DAT_145a61fb0, argument);
    }
}
}   // namespace f4m_140a3f010

// @f4 0x140a3f030
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a3f040 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_8(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61df0;   // the static object
extern LazyResult* DAT_145a61b90;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_8(LazyArgument* argument)
{
    if (!DAT_145a61b90) {
        DAT_145a61b90 = BSTGlobalEvent_EventSource_ctor_8(&DAT_145a61df0, argument);
    }
}
}   // namespace f4m_140a3f040

// @f4 0x140a3f060
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a3f070 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_9(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61d10;   // the static object
extern LazyResult* DAT_145a61b80;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_9(LazyArgument* argument)
{
    if (!DAT_145a61b80) {
        DAT_145a61b80 = BSTGlobalEvent_EventSource_ctor_9(&DAT_145a61d10, argument);
    }
}
}   // namespace f4m_140a3f070

// @f4 0x140a3f090
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HasHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a3f0a0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_10(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a62020;   // the static object
extern LazyResult* DAT_145a61bb8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_10(LazyArgument* argument)
{
    if (!DAT_145a61bb8) {
        DAT_145a61bb8 = BSTGlobalEvent_EventSource_ctor_10(&DAT_145a62020, argument);
    }
}
}   // namespace f4m_140a3f0a0

// @f4 0x140a3f0c0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a3f0d0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_11(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61ed0;   // the static object
extern LazyResult* DAT_145a61ba0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_11(LazyArgument* argument)
{
    if (!DAT_145a61ba0) {
        DAT_145a61ba0 = BSTGlobalEvent_EventSource_ctor_11(&DAT_145a61ed0, argument);
    }
}
}   // namespace f4m_140a3f0d0

// @f4 0x140a3f0f0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent> > > >::InitSDM<BSTGlobalEvent::Kill   bstsingleton.h:111
namespace f4m_140a3f100 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61bc0;   // the static object
extern LazyResult* DAT_145a61b68;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a61b68) {
        DAT_145a61b68 = BSTGlobalEvent_EventSource_ctor(&DAT_145a61bc0, argument);
    }
}
}   // namespace f4m_140a3f100

// @f4 0x140a3f120
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayN   bstsingleton.h:111
namespace f4m_140a3f130 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61ca0;   // the static object
extern LazyResult* DAT_145a61b78;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a61b78) {
        DAT_145a61b78 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a61ca0, argument);
    }
}
}   // namespace f4m_140a3f130

// @f4 0x140a3f150
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessag   bstsingleton.h:111
namespace f4m_140a3f160 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_3(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61e60;   // the static object
extern LazyResult* DAT_145a61b98;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_3(LazyArgument* argument)
{
    if (!DAT_145a61b98) {
        DAT_145a61b98 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a61e60, argument);
    }
}
}   // namespace f4m_140a3f160

// @f4 0x140a3f180
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaul   bstsingleton.h:111
namespace f4m_140a3f190 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_4(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61d80;   // the static object
extern LazyResult* DAT_145a61b88;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_4(LazyArgument* argument)
{
    if (!DAT_145a61b88) {
        DAT_145a61b88 = BSTGlobalEvent_EventSource_ctor_4(&DAT_145a61d80, argument);
    }
}
}   // namespace f4m_140a3f190

// @f4 0x140a3f1b0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEv   bstsingleton.h:111
namespace f4m_140a3f1c0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_5(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61c30;   // the static object
extern LazyResult* DAT_145a61b70;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_5(LazyArgument* argument)
{
    if (!DAT_145a61b70) {
        DAT_145a61b70 = BSTGlobalEvent_EventSource_ctor_5(&DAT_145a61c30, argument);
    }
}
}   // namespace f4m_140a3f1c0

// @f4 0x140a3f1e0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<Sho   bstsingleton.h:111
namespace f4m_140a3f1f0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_6(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61f40;   // the static object
extern LazyResult* DAT_145a61ba8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_6(LazyArgument* argument)
{
    if (!DAT_145a61ba8) {
        DAT_145a61ba8 = BSTGlobalEvent_EventSource_ctor_6(&DAT_145a61f40, argument);
    }
}
}   // namespace f4m_140a3f1f0

// @f4 0x140a3f210
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage> > > >::InitSDM<BSTGlobalEvent   bstsingleton.h:111
namespace f4m_140a3f220 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_7(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61fb0;   // the static object
extern LazyResult* DAT_145a61bb0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_7(LazyArgument* argument)
{
    if (!DAT_145a61bb0) {
        DAT_145a61bb0 = BSTGlobalEvent_EventSource_ctor_7(&DAT_145a61fb0, argument);
    }
}
}   // namespace f4m_140a3f220

// @f4 0x140a3f240
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent> > > >::InitSDM<BSTGlobalE   bstsingleton.h:111
namespace f4m_140a3f250 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_8(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61df0;   // the static object
extern LazyResult* DAT_145a61b90;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_8(LazyArgument* argument)
{
    if (!DAT_145a61b90) {
        DAT_145a61b90 = BSTGlobalEvent_EventSource_ctor_8(&DAT_145a61df0, argument);
    }
}
}   // namespace f4m_140a3f250

// @f4 0x140a3f270
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName> > > >::InitSDM<BSTGlobalEvent::   bstsingleton.h:111
namespace f4m_140a3f280 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_9(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61d10;   // the static object
extern LazyResult* DAT_145a61b80;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_9(LazyArgument* argument)
{
    if (!DAT_145a61b80) {
        DAT_145a61b80 = BSTGlobalEvent_EventSource_ctor_9(&DAT_145a61d10, argument);
    }
}
}   // namespace f4m_140a3f280

// @f4 0x140a3f2a0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HasHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HasHUDMessagesEvent> > > >::InitSDM<BSTGlobalEvent::KillSDME   bstsingleton.h:111
namespace f4m_140a3f2b0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_10(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a62020;   // the static object
extern LazyResult* DAT_145a61bb8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_10(LazyArgument* argument)
{
    if (!DAT_145a61bb8) {
        DAT_145a61bb8 = BSTGlobalEvent_EventSource_ctor_10(&DAT_145a62020, argument);
    }
}
}   // namespace f4m_140a3f2b0

// @f4 0x140a3f2d0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent> > > >::InitSD   bstsingleton.h:111
namespace f4m_140a3f2e0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_11(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61ed0;   // the static object
extern LazyResult* DAT_145a61ba0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_11(LazyArgument* argument)
{
    if (!DAT_145a61ba0) {
        DAT_145a61ba0 = BSTGlobalEvent_EventSource_ctor_11(&DAT_145a61ed0, argument);
    }
}
}   // namespace f4m_140a3f2e0

// @f4 0x140a3f360
// IsInArray<BSTEventSink<ClearHUDMessagesEvent> *,ArrayEqualFunctor<BSTEventSink<ClearHUDMessagesEvent> *,BSTEventSink<ClearHUDMessagesEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ClearHUDMessagesEvent>   bstarrayalg.h:305
namespace f4m_140a3f370 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_f(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f370

// @f4 0x140a3f3c0
// IsInArray<BSTEventSink<ClearHUDMessagesEvent> *,BSTArrayHeapAllocator,BSTEventSink<ClearHUDMessagesEvent> *>   bstarrayalg.h:310
namespace f4m_140a3f3d0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_2(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f3d0

// @f4 0x140a3f420
// IsInArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *,BSTEventSink<BSTValueRequestEvent<CanDisplay   bstarrayalg.h:305
namespace f4m_140a3f430 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_3(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f430

// @f4 0x140a3f480
// IsInArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *>   bstarrayalg.h:310
namespace f4m_140a3f490 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_4(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f490

// @f4 0x140a3f4e0
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *,BSTEventSink<BSTValueRequestEvent<HUDMes   bstarrayalg.h:305
namespace f4m_140a3f4f0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_5(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f4f0

// @f4 0x140a3f540
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *>   bstarrayalg.h:310
namespace f4m_140a3f550 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_6(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f550

// @f4 0x140a3f5a0
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *,BSTEventSink<BSTValueRequestEvent<HUDQuestVaul   bstarrayalg.h:305
namespace f4m_140a3f5b0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_7(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f5b0

// @f4 0x140a3f600
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *>   bstarrayalg.h:310
namespace f4m_140a3f610 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_8(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f610

// @f4 0x140a3f660
// IsInArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *,BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>   bstarrayalg.h:305
namespace f4m_140a3f670 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_9(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f670

// @f4 0x140a3f6c0
// IsInArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *>   bstarrayalg.h:310
namespace f4m_140a3f6d0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool IsInArray_10(void* const& item) const;
};

bool PointerArray::IsInArray_10(void* const& item) const
{
    int index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i)
    {
        if (static_cast<void* const*>(data)[i] == item)
            index = i;
    }
    return index != -1;
}
}   // namespace f4m_140a3f6d0

// @f4 0x140a3f720
// IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *,BSTEventSink<BSTValueRequest   bstarrayalg.h:305
namespace f4m_140a3f730 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_11(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f730

// @f4 0x140a3f780
// IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *>   bstarrayalg.h:310
namespace f4m_140a3f790 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_12(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f790

// @f4 0x140a3f7e0
// IsInArray<BSTEventSink<CanDisplayNextHUDMessage> *,ArrayEqualFunctor<BSTEventSink<CanDisplayNextHUDMessage> *,BSTEventSink<CanDisplayNextHUDMessage> *>,BSTArrayHeapAllocator,BSTEventSink<CanDisplayNex   bstarrayalg.h:305
namespace f4m_140a3f7f0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_13(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f7f0

// @f4 0x140a3f840
// IsInArray<BSTEventSink<CanDisplayNextHUDMessage> *,BSTArrayHeapAllocator,BSTEventSink<CanDisplayNextHUDMessage> *>   bstarrayalg.h:310
namespace f4m_140a3f850 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_14(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f850

// @f4 0x140a3f8a0
// IsInArray<BSTEventSink<HUDMessageDisplayDataEvent> *,ArrayEqualFunctor<BSTEventSink<HUDMessageDisplayDataEvent> *,BSTEventSink<HUDMessageDisplayDataEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDMess   bstarrayalg.h:305
namespace f4m_140a3f8b0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_15(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f8b0

// @f4 0x140a3f900
// IsInArray<BSTEventSink<HUDMessageDisplayDataEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDMessageDisplayDataEvent> *>   bstarrayalg.h:310
namespace f4m_140a3f910 {
struct Element;

// A BSTArray of element pointers.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool IsInArray_16(Element* const& item) const;
};

// Returns whether the array holds the given pointer.
bool ElementArray::IsInArray_16(Element* const& item) const
{
    int index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i)
    {
        if (static_cast<Element**>(data)[i] == item)
        {
            index = static_cast<int>(i);
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f910

// @f4 0x140a3f960
// IsInArray<BSTEventSink<HUDQuestVaultBoySwfName> *,ArrayEqualFunctor<BSTEventSink<HUDQuestVaultBoySwfName> *,BSTEventSink<HUDQuestVaultBoySwfName> *>,BSTArrayHeapAllocator,BSTEventSink<HUDQuestVaultBoy   bstarrayalg.h:305
namespace f4m_140a3f970 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_17(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f970

// @f4 0x140a3f9c0
// IsInArray<BSTEventSink<HUDQuestVaultBoySwfName> *,BSTArrayHeapAllocator,BSTEventSink<HUDQuestVaultBoySwfName> *>   bstarrayalg.h:310
namespace f4m_140a3f9d0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_18(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3f9d0

// @f4 0x140a3fa20
// IsInArray<BSTEventSink<HasHUDMessagesEvent> *,ArrayEqualFunctor<BSTEventSink<HasHUDMessagesEvent> *,BSTEventSink<HasHUDMessagesEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HasHUDMessagesEvent> *>   bstarrayalg.h:305
namespace f4m_140a3fa30 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_19(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3fa30

// @f4 0x140a3fa80
// IsInArray<BSTEventSink<HasHUDMessagesEvent> *,BSTArrayHeapAllocator,BSTEventSink<HasHUDMessagesEvent> *>   bstarrayalg.h:310
namespace f4m_140a3fa90 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_20(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3fa90

// @f4 0x140a3fae0
// IsInArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *,ArrayEqualFunctor<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *,BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>,BSTArrayHeapAllocator,BS   bstarrayalg.h:305
namespace f4m_140a3faf0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_21(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3faf0

// @f4 0x140a3fb40
// IsInArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *,BSTArrayHeapAllocator,BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *>   bstarrayalg.h:310
namespace f4m_140a3fb50 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_22(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a3fb50

// @f4 0x140a3fba0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >   bstglobalevent.h:86
namespace f4m_140a3fbb0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a61b98;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a61e60;
Owner* BSTGlobalEvent_EventSource_ctor_3(Pool* pool, Part* part);
void BSTEventSource_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify(Item* item)
{
    if (!DAT_145a61b98)
        DAT_145a61b98 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a61e60, &DAT_1458cec18->part);
    BSTEventSource_Notify(&DAT_145a61b98->part, item);
}
}   // namespace f4m_140a3fbb0

// @f4 0x140a3fbf0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >   bstglobalevent.h:86
namespace f4m_140a3fc00 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a61b88;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a61d80;
Owner* BSTGlobalEvent_EventSource_ctor_4(Pool* pool, Part* part);
void BSTEventSource_Notify_2(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_2(Item* item)
{
    if (!DAT_145a61b88)
        DAT_145a61b88 = BSTGlobalEvent_EventSource_ctor_4(&DAT_145a61d80, &DAT_1458cec18->part);
    BSTEventSource_Notify_2(&DAT_145a61b88->part, item);
}
}   // namespace f4m_140a3fc00

// @f4 0x140a3fc40
// BSTGlobalEvent::Notify<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >   bstglobalevent.h:86
namespace f4m_140a3fc50 {
struct Manager140a3fc50 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a3fc50 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a3fc50* DAT_145a61ba8;
extern Source140a3fc50* DAT_1458cec18;
extern char DAT_145a61f40[];
Manager140a3fc50* BSTGlobalEvent_EventSource_ctor_6(void* storage, void* source);
void BSTEventSource_Notify_3(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_3(void* item)
{
    Manager140a3fc50* manager = DAT_145a61ba8;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_6(DAT_145a61f40, DAT_1458cec18->data);
        DAT_145a61ba8 = manager;
    }
    BSTEventSource_Notify_3(manager->items, item);
}
}   // namespace f4m_140a3fc50

// @f4 0x140a3fc90
// BSTGlobalEvent::Notify<CanDisplayNextHUDMessage>   bstglobalevent.h:86
namespace f4m_140a3fca0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a61bb0;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a61fb0;
Owner* BSTGlobalEvent_EventSource_ctor_7(Pool* pool, Part* part);
void BSTEventSource_Notify_4(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_4(Item* item)
{
    if (!DAT_145a61bb0)
        DAT_145a61bb0 = BSTGlobalEvent_EventSource_ctor_7(&DAT_145a61fb0, &DAT_1458cec18->part);
    BSTEventSource_Notify_4(&DAT_145a61bb0->part, item);
}
}   // namespace f4m_140a3fca0

// @f4 0x140a3fce0
// BSTGlobalEvent::Notify<HasHUDMessagesEvent>   bstglobalevent.h:86
namespace f4m_140a3fcf0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a61bb8;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a62020;
Owner* BSTGlobalEvent_EventSource_ctor_10(Pool* pool, Part* part);
void BSTEventSource_Notify_5(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_5(Item* item)
{
    if (!DAT_145a61bb8)
        DAT_145a61bb8 = BSTGlobalEvent_EventSource_ctor_10(&DAT_145a62020, &DAT_1458cec18->part);
    BSTEventSource_Notify_5(&DAT_145a61bb8->part, item);
}
}   // namespace f4m_140a3fcf0

// @f4 0x140a3fd30
// BSTGlobalEvent::RegisterSink<ClearHUDMessagesEvent>   bstglobalevent.h:58
namespace f4m_140a3fd40 {
struct Manager140a3fd40 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a3fd40 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a3fd40* DAT_145a61b68;
extern Source140a3fd40* DAT_1458cec18;
extern char DAT_145a61bc0[];
Manager140a3fd40* BSTGlobalEvent_EventSource_ctor(void* storage, void* source);
void BSTEventSource_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink(void* item)
{
    Manager140a3fd40* manager = DAT_145a61b68;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor(DAT_145a61bc0, DAT_1458cec18->data);
        DAT_145a61b68 = manager;
    }
    BSTEventSource_RegisterSink(manager->items, item);
}
}   // namespace f4m_140a3fd40

// @f4 0x140a3fd80
// BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> >   bstglobalevent.h:58
namespace f4m_140a3fd90 {
struct Manager140a3fd90 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a3fd90 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a3fd90* DAT_145a61b78;
extern Source140a3fd90* DAT_1458cec18;
extern char DAT_145a61ca0[];
Manager140a3fd90* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* source);
void BSTEventSource_RegisterSink_2(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_2(void* item)
{
    Manager140a3fd90* manager = DAT_145a61b78;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_2(DAT_145a61ca0, DAT_1458cec18->data);
        DAT_145a61b78 = manager;
    }
    BSTEventSource_RegisterSink_2(manager->items, item);
}
}   // namespace f4m_140a3fd90

// @f4 0x140a3fe20
// BSTGlobalEvent::RegisterSink<HUDMessageDisplayDataEvent>   bstglobalevent.h:58
namespace f4m_140a3fe30 {
extern unsigned __int64 DAT_1458cec18;
extern unsigned __int64 DAT_145a61b90;
extern unsigned char DAT_145a61df0[];

__int64 BSTGlobalEvent_EventSource_ctor_8(__int64, __int64);  // BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>::EventSource<HUDMessageDisplayDataEvent>
void BSTEventSource_RegisterSink_3(__int64, __int64);  // BSTEventSource<HUDMessageDisplayDataEvent>::RegisterSink

// BSTGlobalEvent::RegisterSink<HUDMessageDisplayDataEvent>  // src: PDB 1.10.155
void BSTGlobalEvent_RegisterSink_3(void* apSink)
{
    __int64 v1 = DAT_145a61b90;
    if ( !v1 )
    {
        v1 = BSTGlobalEvent_EventSource_ctor_8((__int64)DAT_145a61df0, DAT_1458cec18 + 16);
        DAT_145a61b90 = v1;
    }
    BSTEventSource_RegisterSink_3(v1 + 16, (__int64)apSink);
}
}   // namespace f4m_140a3fe30

// @f4 0x140a3fec0
// BSTGlobalEvent::RegisterSink<ShowingFeaturedItemVaultBoyEvent>   bstglobalevent.h:58
namespace f4m_140a3fed0 {
struct EventSink;

struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct EventRegistry
{
    void* dispatch;
    void* owner;
    EventSource source;
};

extern EventRegistry* DAT_145a61ba0;
extern EventRegistry* DAT_1458cec18;
extern EventRegistry DAT_145a61ed0;

EventRegistry* BSTGlobalEvent_EventSource_ctor_11(EventRegistry* storage, EventSource* parent);
void BSTEventSource_RegisterSink_4(EventSource* source, EventSink* sink);

void BSTGlobalEvent_RegisterSink_4(EventSink* sink)
{
    EventRegistry* registry = DAT_145a61ba0;
    if (!registry)
    {
        registry = BSTGlobalEvent_EventSource_ctor_11(&DAT_145a61ed0, &DAT_1458cec18->source);
        DAT_145a61ba0 = registry;
    }

    return BSTEventSource_RegisterSink_4(&registry->source, sink);
}
}   // namespace f4m_140a3fed0

// @f4 0x140a3ffd0
// BSTArray<BSTEventSink<ClearHUDMessagesEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ClearHUDMessagesEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a3ffe0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a3ffe0

// @f4 0x140a3fff0
// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a40000 {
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
}   // namespace f4m_140a40000

// @f4 0x140a40010
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a40020 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a40020

// @f4 0x140a40030
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a40040 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* array);

// Heap-allocated array: allocator block, then the element count.
struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    HeapArray* BSTArray_ctor_4();
};

HeapArray* HeapArray::BSTArray_ctor_4() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace f4m_140a40040

// @f4 0x140a40050
// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a40060 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a40060

// @f4 0x140a40070
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *,BSTArrayHeapAl   bstarray.inl:43
namespace f4m_140a40080 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a40080

// @f4 0x140a40090
// BSTArray<BSTEventSink<CanDisplayNextHUDMessage> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<CanDisplayNextHUDMessage> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a400a0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_7(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a400a0

// @f4 0x140a400b0
// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDMessageDisplayDataEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a400c0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_8(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a400c0

// @f4 0x140a400d0
// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDQuestVaultBoySwfName> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a400e0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_9(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a400e0

// @f4 0x140a400f0
// BSTArray<BSTEventSink<HasHUDMessagesEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HasHUDMessagesEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a40100 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_10(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a40100

// @f4 0x140a40110
// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a40120 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_11(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a40120

// @f4 0x140a40230
// BSTEventSource<ClearHUDMessagesEvent>::BSTEventSource<ClearHUDMessagesEvent>   bstevent.h:126
namespace f4m_140a40240 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A40240 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A40240();
};

// Starts unlocked with empty lists.
LockedLists140A40240::LockedLists140A40240() : flag(false)
{
}
}   // namespace f4m_140a40240

// @f4 0x140a402a0
// BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >::BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >   bstevent.h:126
namespace f4m_140a402b0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A402B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A402B0();
};

// Starts unlocked with empty lists.
LockedLists140A402B0::LockedLists140A402B0() : flag(false)
{
}
}   // namespace f4m_140a402b0

// @f4 0x140a40310
// BSTEventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >::BSTEventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >   bstevent.h:126
namespace f4m_140a40320 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a40320 {
public:
    BSTEventSource_140a40320();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a40320::BSTEventSource_140a40320() : notifying(false)
{
}
}   // namespace f4m_140a40320

// @f4 0x140a40380
// BSTEventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >::BSTEventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >   bstevent.h:126
namespace f4m_140a40390 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A40390 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A40390();
};

// Starts unlocked with empty lists.
LockedLists140A40390::LockedLists140A40390() : flag(false)
{
}
}   // namespace f4m_140a40390

// @f4 0x140a403f0
// BSTEventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >::BSTEventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >   bstevent.h:126
namespace f4m_140a40400 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a40400 {
public:
    BSTEventSource_140a40400();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a40400::BSTEventSource_140a40400() : notifying(false)
{
}
}   // namespace f4m_140a40400

// @f4 0x140a40460
// BSTEventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >::BSTEventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >   bstevent.h:126
namespace f4m_140a40470 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A40470 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A40470();
};

// Starts unlocked with empty lists.
LockedLists140A40470::LockedLists140A40470() : flag(false)
{
}
}   // namespace f4m_140a40470

// @f4 0x140a404d0
// BSTEventSource<CanDisplayNextHUDMessage>::BSTEventSource<CanDisplayNextHUDMessage>   bstevent.h:126
namespace f4m_140a404e0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A404E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A404E0();
};

// Starts unlocked with empty lists.
LockedLists140A404E0::LockedLists140A404E0() : flag(false)
{
}
}   // namespace f4m_140a404e0

// @f4 0x140a40540
// BSTEventSource<HUDMessageDisplayDataEvent>::BSTEventSource<HUDMessageDisplayDataEvent>   bstevent.h:126
namespace f4m_140a40550 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A40550 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A40550();
};

// Starts unlocked with empty lists.
LockedLists140A40550::LockedLists140A40550() : flag(false)
{
}
}   // namespace f4m_140a40550

// @f4 0x140a405b0
// BSTEventSource<HUDQuestVaultBoySwfName>::BSTEventSource<HUDQuestVaultBoySwfName>   bstevent.h:126
namespace f4m_140a405c0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a405c0 {
public:
    BSTEventSource_140a405c0();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a405c0::BSTEventSource_140a405c0() : notifying(false)
{
}
}   // namespace f4m_140a405c0

// @f4 0x140a40620
// BSTEventSource<HasHUDMessagesEvent>::BSTEventSource<HasHUDMessagesEvent>   bstevent.h:126
namespace f4m_140a40630 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A40630 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A40630();
};

// Starts unlocked with empty lists.
LockedLists140A40630::LockedLists140A40630() : flag(false)
{
}
}   // namespace f4m_140a40630

// @f4 0x140a40690
// BSTEventSource<ShowingFeaturedItemVaultBoyEvent>::BSTEventSource<ShowingFeaturedItemVaultBoyEvent>   bstevent.h:126
namespace f4m_140a406a0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A406A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A406A0();
};

// Starts unlocked with empty lists.
LockedLists140A406A0::LockedLists140A406A0() : flag(false)
{
}
}   // namespace f4m_140a406a0

// @f4 0x140a40770
// BSTOptional<BSFixedString>::BSTOptional<BSFixedString>   bstoptional.h:142
namespace f4m_140a40780 {
// src: reasoned name. An optional value with its flag at +0x8.
struct OptionalCopiedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedString_ctor(OptionalCopiedF8* optional, const OptionalCopiedF8* other);  // copy-constructs the value

// src: reasoned name (one instance of an optional copy constructor template). Starts empty and copies the other
// value when it holds one.
OptionalCopiedF8* BSTOptional_ctor(OptionalCopiedF8* optional, const OptionalCopiedF8* other)
{
    optional->present = false;
    if (other->present) {
        BSFixedString_ctor(optional, other);
        optional->present = true;
    }
    return optional;
}
}   // namespace f4m_140a40780

// @f4 0x140a40c80
// BSTValueEventSink<HUDMessageDisplayDataEvent>::BSTValueEventSink<HUDMessageDisplayDataEvent>   bstvalueevent.h:192
namespace f4m_140a40c90 {
// vtable of BSTValueEventSink<HUDMessageDisplayDataEvent> (src: RTTI)
extern const void* const DAT_142d16778[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a40c90 {
    const void* const* vtable;
    SinkVtableSlot140a40c90() : vtable(DAT_142d16778) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a40c90 {
    bool value;
    SinkFlag140a40c90() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a40c90 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a40c90() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDMessageDisplayDataEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDMessageDisplayDataEvent {
public: // members
    BSTValueEventSink_HUDMessageDisplayDataEvent();

    SinkVtableSlot140a40c90 vtable;
    uint8_t value[24];
    SinkFlag140a40c90 hasValue;
    uint8_t pad21[7];
    SinkFlag140a40c90 pending;
    uint8_t pad29[7];
    SinkLock140a40c90 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a61b90;
extern char* DAT_145a61b98;
extern uint8_t DAT_145a61df0[];
extern uint8_t DAT_145a61e60[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_8(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_3(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink_3(void* source, BSTValueEventSink_HUDMessageDisplayDataEvent* sink);
void BSTEventSource_Notify(void* source, BSTValueEventSink_HUDMessageDisplayDataEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDMessageDisplayDataEvent> (registers with the value event source)
BSTValueEventSink_HUDMessageDisplayDataEvent::BSTValueEventSink_HUDMessageDisplayDataEvent()
{
    char* source = DAT_145a61b90;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_8(DAT_145a61df0, DAT_1458cec18 + 0x10);
        DAT_145a61b90 = source;
    }
    BSTEventSource_RegisterSink_3(source + 0x10, this);
    BSTValueEventSink_HUDMessageDisplayDataEvent* self = this;
    char* requests = DAT_145a61b98;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_3(DAT_145a61e60, DAT_1458cec18 + 0x10);
        DAT_145a61b98 = requests;
    }
    BSTEventSource_Notify(requests + 0x10, &self);
}
}   // namespace f4m_140a40c90

// @f4 0x140a40d30
// BSTValueEventSink<HUDQuestVaultBoySwfName>::BSTValueEventSink<HUDQuestVaultBoySwfName>   bstvalueevent.h:192
namespace f4m_140a40d40 {
// vtable of BSTValueEventSink<HUDQuestVaultBoySwfName> (src: RTTI)
extern const void* const DAT_142d16748[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a40d40 {
    const void* const* vtable;
    SinkVtableSlot140a40d40() : vtable(DAT_142d16748) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a40d40 {
    bool value;
    SinkFlag140a40d40() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a40d40 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a40d40() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDQuestVaultBoySwfName>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDQuestVaultBoySwfName {
public: // members
    BSTValueEventSink_HUDQuestVaultBoySwfName();

    SinkVtableSlot140a40d40 vtable;
    uint8_t value[8];
    SinkFlag140a40d40 hasValue;
    uint8_t pad11[7];
    SinkFlag140a40d40 pending;
    uint8_t pad19[7];
    SinkLock140a40d40 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a61b80;
extern char* DAT_145a61b88;
extern uint8_t DAT_145a61d10[];
extern uint8_t DAT_145a61d80[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_9(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_4(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink_5(void* source, BSTValueEventSink_HUDQuestVaultBoySwfName* sink);
void BSTEventSource_Notify_2(void* source, BSTValueEventSink_HUDQuestVaultBoySwfName** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDQuestVaultBoySwfName> (registers with the value event source)
BSTValueEventSink_HUDQuestVaultBoySwfName::BSTValueEventSink_HUDQuestVaultBoySwfName()
{
    char* source = DAT_145a61b80;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_9(DAT_145a61d10, DAT_1458cec18 + 0x10);
        DAT_145a61b80 = source;
    }
    BSTEventSource_RegisterSink_5(source + 0x10, this);
    BSTValueEventSink_HUDQuestVaultBoySwfName* self = this;
    char* requests = DAT_145a61b88;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_4(DAT_145a61d80, DAT_1458cec18 + 0x10);
        DAT_145a61b88 = requests;
    }
    BSTEventSource_Notify_2(requests + 0x10, &self);
}
}   // namespace f4m_140a40d40

// @f4 0x140a40de0
// BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>::BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>   bstvalueevent.h:192
namespace f4m_140a40df0 {
// Value event ShowingFeaturedItemVaultBoyEvent.  src: RTTI
class ShowingFeaturedItemVaultBoyEvent {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a61ba0;
extern GlobalEventSourceHolder* DAT_145a61ba8;
extern char DAT_145a61ed0[];
extern char DAT_145a61f40[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_11(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_6(void* buffer, void* manager);
void BSTEventSource_RegisterSink_4(void* source, BSTEventSink<ShowingFeaturedItemVaultBoyEvent>* sink);
void BSTEventSource_Notify_3(void* source, BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>* event);

template <>
BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a61ba0;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_11(DAT_145a61ed0, DAT_1458cec18 + 0x10);
        DAT_145a61ba0 = holder;
    }
    BSTEventSource_RegisterSink_4(holder->source, this);

    BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a61ba8;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_6(DAT_145a61f40, DAT_1458cec18 + 0x10);
        DAT_145a61ba8 = requestHolder;
    }
    BSTEventSource_Notify_3(requestHolder->source, &request);
}
}   // namespace f4m_140a40df0

// @f4 0x140a40e90
// BSTValueEventSource<CanDisplayNextHUDMessage>::BSTValueEventSource<CanDisplayNextHUDMessage>   bstvalueevent.h:323
namespace f4m_140a40ea0 {
// Payload of the "can display next HUD message" event.  Empty value type; its
// sole contribution to the source layout is a one-byte slot.
// src: RTTI (?$BSTValueEventSource@VCanDisplayNextHUDMessage@@)
class CanDisplayNextHUDMessage
{
};

// The spin lock's inline construction clears both state words with two stores
// and leaves the cleared value in the result register.  src: RTTI (vtable of
// the enclosing event source; every value event source shares this lock).
struct BSSpinLockInit
{
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    BSSpinLockInit() : owningThread(0), lockCount(0) {}
};

// The "has a value" flag, cleared when the source is constructed.
// src: reasoned name (the notification path tests it before dispatching).
struct ValueFlag
{
    bool value;
    ValueFlag() : value(false) {}
};

// Distributes the last value of an event to the sinks registered with it.
// src: RTTI (?$BSTValueEventSource@VCanDisplayNextHUDMessage@@)
template <class T>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();

    BSTValueEventSource();

    T value;              // 0x08
    ValueFlag hasValue;   // 0x09
    BSSpinLockInit lock;  // 0x0c
};

// The global source this source registers itself with and its lazy pointer.
extern char DAT_145a61ca0;
extern char* DAT_1458cec18;
extern void* DAT_145a61b78;

extern void* BSTGlobalEvent_EventSource_ctor_2(void* storage, char* owner);
extern void BSTEventSource_RegisterSink_2(char* source, void* sink);
extern void BSTValueEventSource_BroadcastEvent(void* source);

// Clears the flag and the lock, registers the source with the global event
// source (creating that source on first use), then publishes the value.
template <class T>
BSTValueEventSource<T>::BSTValueEventSource() : lock()
{
    void* source = DAT_145a61b78;
    if (!source)
    {
        source = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a61ca0, DAT_1458cec18 + 0x10);
        DAT_145a61b78 = source;
    }
    BSTEventSource_RegisterSink_2((char*)source + 0x10, this);
    BSTValueEventSource_BroadcastEvent(this);
}

template BSTValueEventSource<CanDisplayNextHUDMessage>::BSTValueEventSource();
}   // namespace f4m_140a40ea0

// @f4 0x140a417a0
// BSTValueEventSink<HUDQuestVaultBoySwfName>::BSTEventValueData::BSTEventValueData
namespace f4m_140a417b0 {
// src: reasoned name. An optional 0x8-byte value (flag at +0x8) followed by a byte at +0x10.
struct OptionalWithByte_8_10 {
    char value[0x8];      // 00
    bool present;           // 8
    char unk9[0x7];  // 9
    uint8_t trailing;       // 10
};

void BSFixedString_ctor(OptionalWithByte_8_10* optional, const OptionalWithByte_8_10* other);  // copy-constructs the value

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the optional
// value when the other has one, then the trailing byte; returns the copy.
OptionalWithByte_8_10* BSTValueEventSink_BSTEventValueData_ctor(OptionalWithByte_8_10* optional, const OptionalWithByte_8_10* other)
{
    optional->present = false;
    if (other->present) {
        BSFixedString_ctor(optional, other);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace f4m_140a417b0

// @f4 0x140a41840
// ShowHUDMessageEvent::ShowHUDMessageEvent
namespace f4m_140a41850 {
// src: reasoned name. Two strings followed by three bytes.
struct TwoNamesThreeBytes {
    void* first;     // 00  string
    void* second;    // 08  string
    uint8_t flag0;   // 10
    uint8_t flag1;   // 11
    uint8_t flag2;   // 12
};

void BSFixedString_ctor(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies both strings and
// the three bytes; returns the copy.
TwoNamesThreeBytes* ShowHUDMessageEvent_ctor(TwoNamesThreeBytes* record, const TwoNamesThreeBytes* other)
{
    BSFixedString_ctor(&record->first, &other->first);
    BSFixedString_ctor(&record->second, &other->second);
    record->flag0 = other->flag0;
    record->flag1 = other->flag1;
    record->flag2 = other->flag2;
    return record;
}
}   // namespace f4m_140a41850

// @f4 0x140a418b0
// BSTArray<BSTEventSink<ClearHUDMessagesEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ClearHUDMessagesEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a418c0 {
struct BSTEventSinkClearHUDMessagesEvent;  // BSTEventSink<ClearHUDMessagesEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ClearHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkClearHUDMessagesEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a418c0

// @f4 0x140a418f0
// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a41900 {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a41900

// @f4 0x140a41930
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a41940 {
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent;  // BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a41940

// @f4 0x140a41970
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a41980 {
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName;  // BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a41980

// @f4 0x140a419b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a419c0 {
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent;  // BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a419c0

// @f4 0x140a419f0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *,BSTArrayHeapA   bstarray.inl:155
namespace f4m_140a41a00 {
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray::BSTArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a41a00

// @f4 0x140a41a30
// BSTArray<BSTEventSink<CanDisplayNextHUDMessage> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<CanDisplayNextHUDMessage> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a41a40 {
struct BSTEventSinkCanDisplayNextHUDMessage;  // BSTEventSink<CanDisplayNextHUDMessage>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CanDisplayNextHUDMessage>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCanDisplayNextHUDMessagePtrArray::BSTArray_dtor_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a41a40

// @f4 0x140a41a70
// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDMessageDisplayDataEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a41a80 {
struct BSTEventSinkHUDMessageDisplayDataEvent;  // BSTEventSink<HUDMessageDisplayDataEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_8();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDMessageDisplayDataEventPtrArray::BSTArray_dtor_8()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a41a80

// @f4 0x140a41ab0
// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDQuestVaultBoySwfName> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a41ac0 {
struct BSTEventSinkHUDQuestVaultBoySwfName;  // BSTEventSink<HUDQuestVaultBoySwfName>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_9();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDQuestVaultBoySwfNamePtrArray::BSTArray_dtor_9()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a41ac0

// @f4 0x140a41af0
// BSTArray<BSTEventSink<HasHUDMessagesEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HasHUDMessagesEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a41b00 {
struct BSTEventSinkHasHUDMessagesEvent;  // BSTEventSink<HasHUDMessagesEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HasHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHasHUDMessagesEventPtrArray::BSTArray_dtor_10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a41b00

// @f4 0x140a41b30
// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a41b40 {
struct BSTEventSinkShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<ShowingFeaturedItemVaultBoyEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_11();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray::BSTArray_dtor_11()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a41b40

// @f4 0x140a41b70
// BSTArray<std::unique_ptr<BSGFxFunctionBase,std::default_delete<BSGFxFunctionBase> >,BSTArrayHeapAllocator>::~BSTArray<std::unique_ptr<BSGFxFunctionBase,std::default_delete<BSGFxFunctionBase> >,BSTArra   bstarray.inl:155
namespace f4m_140a41b80 {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class OwnedArrayItem {
public:
    virtual ~OwnedArrayItem();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_dtor(BSTArrayBase* base);                  // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (the destructor of a BSTArray that owns its items, one instance of the template, written out
// as a free function). Deletes every item, frees the block, then runs the base destructors.
void BSTArray_dtor_12(OwnedItemArray* array)
{
    OwnedArrayItem** items = static_cast<OwnedArrayItem**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        array->Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace f4m_140a41b80

// @f4 0x140a41ce0
// BSTEventSource<ClearHUDMessagesEvent>::~BSTEventSource<ClearHUDMessagesEvent>
namespace f4m_140a41cf0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a41cf0

// @f4 0x140a41d80
// BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >::~BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >
namespace f4m_140a41d90 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_2();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_2()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a41d90

// @f4 0x140a41e20
// BSTEventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >::~BSTEventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >
namespace f4m_140a41e30 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_3();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_3()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a41e30

// @f4 0x140a41ec0
// BSTEventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >::~BSTEventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >
namespace f4m_140a41ed0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_4();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_4()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a41ed0

// @f4 0x140a41f60
// BSTEventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >::~BSTEventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >
namespace f4m_140a41f70 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_5();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_5()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a41f70

// @f4 0x140a42000
// BSTEventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >::~BSTEventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >
namespace f4m_140a42010 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_6();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_6()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a42010

// @f4 0x140a420a0
// BSTEventSource<CanDisplayNextHUDMessage>::~BSTEventSource<CanDisplayNextHUDMessage>
namespace f4m_140a420b0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_7();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_7()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a420b0

// @f4 0x140a42140
// BSTEventSource<HUDMessageDisplayDataEvent>::~BSTEventSource<HUDMessageDisplayDataEvent>
namespace f4m_140a42150 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_8();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_8()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a42150

// @f4 0x140a421e0
// BSTEventSource<HUDQuestVaultBoySwfName>::~BSTEventSource<HUDQuestVaultBoySwfName>
namespace f4m_140a421f0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_9();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_9()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a421f0

// @f4 0x140a42280
// BSTEventSource<HasHUDMessagesEvent>::~BSTEventSource<HasHUDMessagesEvent>
namespace f4m_140a42290 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_10();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_10()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a42290

// @f4 0x140a42320
// BSTEventSource<ShowingFeaturedItemVaultBoyEvent>::~BSTEventSource<ShowingFeaturedItemVaultBoyEvent>
namespace f4m_140a42330 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_11();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_11()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a42330

// @f4 0x140a423c0
// BSTOptional<ShowHUDMessageEvent>::~BSTOptional<ShowHUDMessageEvent>   bstoptional.h:178
namespace f4m_140a423d0 {
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional pair of BSFixedStrings: the strings, then the flag at +0x18.
struct OptionalStringPairF18 {
    void* first;           // 00 (a BSFixedString)
    void* second;          // 08 (a BSFixedString)
    char unk10[0x8];
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Releases both strings (second first) and
// clears the flag.
void BSTOptional_dtor(OptionalStringPairF18* optional)
{
    if (optional->present) {
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140a423d0

// @f4 0x140a423f0
// BSTOptional<BSFixedString>::~BSTOptional<BSFixedString>   bstoptional.h:178
namespace f4m_140a42400 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTOptional_dtor_2(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a42400

// @f4 0x140a42620
// BSTValueEventSink<HUDMessageDisplayDataEvent>::~BSTValueEventSink<HUDMessageDisplayDataEvent>   bstvalueevent.h:201
namespace f4m_140a42630 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

class HUDMessageDisplayDataEvent {
public:
    BSFixedString text;
    BSFixedString icon;
    uint64_t extra;
};

void BSTEventSource_UnregisterSink(void* source, void* sink) throw();

struct ValueEventSourceSingleton {
    void* pad00[2];
    char source[1];     // BSTEventSource<...> at +0x10
};

extern ValueEventSourceSingleton* DAT_145a61b90;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
    virtual int ProcessEvent(const Event* event, void* source) { return 0; }
};

inline void UnregisterValueSink(BSTEventSink<HUDMessageDisplayDataEvent>* sink) {
    if (DAT_145a61b90)
        BSTEventSource_UnregisterSink(DAT_145a61b90->source, sink);
}

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    struct Optional {
        uint64_t storage[sizeof(Event) / 8];
        bool hasValue;
        Optional() throw() {}
        ~Optional() throw() {
            if (hasValue) {
                ((Event*)storage)->~Event();
                hasValue = false;
            }
        }
    };

    virtual ~BSTValueEventSink() throw() { UnregisterValueSink(this); }
    virtual int ProcessEvent(const Event* event, void* source) { return 0; }

    Optional value;
};

template class BSTValueEventSink<HUDMessageDisplayDataEvent>;
}   // namespace f4m_140a42630

// @f4 0x140a42680
// BSTValueEventSink<HUDQuestVaultBoySwfName>::~BSTValueEventSink<HUDQuestVaultBoySwfName>   bstvalueevent.h:201
namespace f4m_140a42690 {
template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (HUDQuestVaultBoySwfName): the event, seen only as its 0x8 bytes.
class HUDQuestVaultBoySwfName {
public:
    char unk[0x8];
};

extern BSTValueEventSourceSingleton<HUDQuestVaultBoySwfName>* DAT_145a61b80;  // the event's value source

void BSTEventSource_UnregisterSink_2(void* eventSource, void* sink) throw();  // removes the sink from the event source
void BSFixedString_dtor(HUDQuestVaultBoySwfName* value) throw();  // destroys the value

// src: reasoned name. Destroys a sink's kept value, when there is one, as it goes out of scope.
struct KeptValueRelease_HUDQuestVaultBoySwfName {
    ~KeptValueRelease_HUDQuestVaultBoySwfName()
    {
        if (*present) {
            BSFixedString_dtor(value);
            *present = false;
        }
    }

    HUDQuestVaultBoySwfName* value;
    bool* present;
};

// Takes the sink off the value source; the kept value is destroyed last.
template <>
inline BSTValueEventSink<HUDQuestVaultBoySwfName>::~BSTValueEventSink()
{
    KeptValueRelease_HUDQuestVaultBoySwfName release = { &value, &hasValue };
    if (DAT_145a61b80) {
        BSTEventSource_UnregisterSink_2(DAT_145a61b80->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<HUDQuestVaultBoySwfName>'s destructor, written out as a free function).
void BSTValueEventSink_dtor(BSTValueEventSink<HUDQuestVaultBoySwfName>* sink)
{
    sink->BSTValueEventSink<HUDQuestVaultBoySwfName>::~BSTValueEventSink();
}
}   // namespace f4m_140a42690

// @f4 0x140a426e0
// BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>::~BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>   bstvalueevent.h:201
namespace f4m_140a426f0 {
// BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> and of its base BSTEventSink<ShowingFeaturedItemVaultBoyEvent> (src: RTTI)
extern const void* const DAT_142d167a8[];
extern const void* const DAT_142d16790[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a61ba0;
// BSTEventSource<ShowingFeaturedItemVaultBoyEvent>::UnregisterSink
void BSTEventSource_UnregisterSink_3(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingFeaturedItemVaultBoyEvent(BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent* sink)
{
    sink->vtable = DAT_142d167a8;
    if (DAT_145a61ba0) {
        BSTEventSource_UnregisterSink_3(DAT_145a61ba0 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d16790;
}
}   // namespace f4m_140a426f0

// @f4 0x140a42730
// BSTValueEventSource<CanDisplayNextHUDMessage>::~BSTValueEventSource<CanDisplayNextHUDMessage>   bstvalueevent.h:343
namespace f4m_140a42740 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (CanDisplayNextHUDMessage): the event; its value is one byte.
class CanDisplayNextHUDMessage {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<CanDisplayNextHUDMessage>>* DAT_145a61b78;  // where requests come from

void BSTEventSource_UnregisterSink_4(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_BroadcastEvent(BSTValueEventSource<CanDisplayNextHUDMessage>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<CanDisplayNextHUDMessage>::~BSTValueEventSource()
{
    if (DAT_145a61b78) {
        BSTEventSource_UnregisterSink_4(DAT_145a61b78->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<CanDisplayNextHUDMessage>'s destructor, written out as a free function).
void BSTValueEventSource_dtor(BSTValueEventSource<CanDisplayNextHUDMessage>* source)
{
    source->BSTValueEventSource<CanDisplayNextHUDMessage>::~BSTValueEventSource();
}
}   // namespace f4m_140a42740

// @f4 0x140a427c0
// BSTValueEventSource<HasHUDMessagesEvent>::~BSTValueEventSource<HasHUDMessagesEvent>   bstvalueevent.h:343
namespace f4m_140a427d0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (HasHUDMessagesEvent): the event; its value is one byte.
class HasHUDMessagesEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<HasHUDMessagesEvent>>* DAT_145a61b70;  // where requests come from

void BSTEventSource_UnregisterSink_5(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_BroadcastEvent_2(BSTValueEventSource<HasHUDMessagesEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<HasHUDMessagesEvent>::~BSTValueEventSource()
{
    if (DAT_145a61b70) {
        BSTEventSource_UnregisterSink_5(DAT_145a61b70->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_BroadcastEvent_2(this);
    }
}

// src: RTTI (BSTValueEventSource<HasHUDMessagesEvent>'s destructor, written out as a free function).
void BSTValueEventSource_dtor_2(BSTValueEventSource<HasHUDMessagesEvent>* source)
{
    source->BSTValueEventSource<HasHUDMessagesEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140a427d0

// @f4 0x140a42850
// BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>::~EventSource<ClearHUDMessagesEvent>
namespace f4m_140a42860 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a61b68;

struct EventSource140a42860 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a42860::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a61b68 = NULL;
}
}   // namespace f4m_140a42860

// @f4 0x140a42880
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >::~EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >
namespace f4m_140a42890 {
struct RegisteredObject140a42890 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_2(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61b78;

void BSTGlobalEvent_EventSource_dtor_2(RegisteredObject140a42890* self)
{
    BSTEventSource_dtor_2(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61b78 = nullptr;
}
}   // namespace f4m_140a42890

// @f4 0x140a428b0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >::~EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >
namespace f4m_140a428c0 {
struct RegisteredObject140a428c0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_3(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61b98;

void BSTGlobalEvent_EventSource_dtor_3(RegisteredObject140a428c0* self)
{
    BSTEventSource_dtor_3(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61b98 = nullptr;
}
}   // namespace f4m_140a428c0

// @f4 0x140a428e0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >::~EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >
namespace f4m_140a428f0 {
struct RegisteredObject140a428f0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_4(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61b88;

void BSTGlobalEvent_EventSource_dtor_4(RegisteredObject140a428f0* self)
{
    BSTEventSource_dtor_4(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61b88 = nullptr;
}
}   // namespace f4m_140a428f0

// @f4 0x140a42910
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >::~EventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >
namespace f4m_140a42920 {
struct RegisteredObject140a42920 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_5(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61b70;

void BSTGlobalEvent_EventSource_dtor_5(RegisteredObject140a42920* self)
{
    BSTEventSource_dtor_5(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61b70 = nullptr;
}
}   // namespace f4m_140a42920

// @f4 0x140a42940
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >::~EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >
namespace f4m_140a42950 {
template <class Event>
class BSTEventSource;

// Receiver of events of one type.  src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Global engine events.  src: RTTI
struct BSTGlobalEvent
{
    struct KillSDMEvent;
};

// Singleton that listens for the global kill-singletons event; the instance pointer is cleared on destruction.
class KillSDMListener : public BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
public:
    void BSTGlobalEvent_EventSource_dtor_6();

    uint64_t unk08;
    uint8_t managed[0x10];  // 0x10
};

extern KillSDMListener* DAT_145a61ba8;

void BSTEventSource_dtor_6(void* managed);

// Destructor body: tears down the managed part, then the sink base, then clears the instance pointer.
void KillSDMListener::BSTGlobalEvent_EventSource_dtor_6()
{
    BSTEventSource_dtor_6(managed);
    this->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::~BSTEventSink();
    DAT_145a61ba8 = 0;
}
}   // namespace f4m_140a42950

// @f4 0x140a42970
// BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>::~EventSource<CanDisplayNextHUDMessage>
namespace f4m_140a42980 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a61bb0;

struct EventSource140a42980 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_7();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_7(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a42980::BSTGlobalEvent_EventSource_dtor_7()
{
    BSTEventSource_dtor_7(source);
    vftable = DAT_142c4b900;
    DAT_145a61bb0 = NULL;
}
}   // namespace f4m_140a42980

// @f4 0x140a429a0
// BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>::~EventSource<HUDMessageDisplayDataEvent>
namespace f4m_140a429b0 {
struct EventSinkDispatch;
struct ShutdownListener
{
    const EventSinkDispatch* dispatch;
    void* registry;
};

struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct EventRegistry
{
    ShutdownListener listener;
    EventSource source;

    void BSTGlobalEvent_EventSource_dtor_8();
};

extern const EventSinkDispatch DAT_142c4b900;
extern EventRegistry* DAT_145a61b90;

void BSTEventSource_dtor_8(EventSource* source);

void EventRegistry::BSTGlobalEvent_EventSource_dtor_8()
{
    BSTEventSource_dtor_8(&source);
    listener.dispatch = &DAT_142c4b900;
    DAT_145a61b90 = 0;
}
}   // namespace f4m_140a429b0

// @f4 0x140a429d0
// BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>::~EventSource<HUDQuestVaultBoySwfName>
namespace f4m_140a429e0 {
struct RegisteredObject140a429e0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_9(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61b80;

void BSTGlobalEvent_EventSource_dtor_9(RegisteredObject140a429e0* self)
{
    BSTEventSource_dtor_9(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61b80 = nullptr;
}
}   // namespace f4m_140a429e0

// @f4 0x140a42a00
// BSTGlobalEvent::EventSource<HasHUDMessagesEvent>::~EventSource<HasHUDMessagesEvent>
namespace f4m_140a42a10 {
struct RegisteredObject140a42a10 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_10(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61bb8;

void BSTGlobalEvent_EventSource_dtor_10(RegisteredObject140a42a10* self)
{
    BSTEventSource_dtor_10(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61bb8 = nullptr;
}
}   // namespace f4m_140a42a10

// @f4 0x140a42a30
// BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>::~EventSource<ShowingFeaturedItemVaultBoyEvent>
namespace f4m_140a42a40 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a61ba0;

struct EventSource140a42a40 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_11();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_11(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a42a40::BSTGlobalEvent_EventSource_dtor_11()
{
    BSTEventSource_dtor_11(source);
    vftable = DAT_142c4b900;
    DAT_145a61ba0 = NULL;
}
}   // namespace f4m_140a42a40

// @f4 0x140a42a80
// BSGFxObject::~BSGFxObject
namespace f4m_140a42a90 {
uint64_t BSTArray_dtor_12(uint64_t);
uint64_t Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

uint32_t BSGFxObject_dtor(uint64_t arg1)
{
    BSTArray_dtor_12((arg1 + 0x20));
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    if (!((static_cast<uint8_t>((value2 >> 6)) & 1) == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
        Value_ObjectInterface_ObjectRelease(value4, arg1, value3);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    return 0;
}
}   // namespace f4m_140a42a90

// @f4 0x140a42ae0
// BSTValueEventSink<HUDMessageDisplayDataEvent>::BSTEventValueData::~BSTEventValueData
namespace f4m_140a42af0 {
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional pair of BSFixedStrings: the strings, then the flag at +0x18.
struct OptionalStringPairF18 {
    void* first;           // 00 (a BSFixedString)
    void* second;          // 08 (a BSFixedString)
    char unk10[0x8];
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Releases both strings (second first) and
// clears the flag.
void BSTValueEventSink_BSTEventValueData_dtor(OptionalStringPairF18* optional)
{
    if (optional->present) {
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140a42af0

// @f4 0x140a42b10
// BSTValueEventSink<HUDQuestVaultBoySwfName>::BSTEventValueData::~BSTEventValueData
namespace f4m_140a42b20 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTValueEventSink_BSTEventValueData_dtor_2(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a42b20

// @f4 0x140a42b60
// ShowHUDMessageEvent::~ShowHUDMessageEvent
namespace f4m_140a42b70 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void ShowHUDMessageEvent_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_140a42b70

// @f4 0x140a42b90
// BSTOptional<ShowHUDMessageEvent>::operator=   bstoptional.h:200
namespace f4m_140a42ba0 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

struct Pair_140a42ba0
{
    BSFixedString_FUN_141b41e60 first;      // 0x00
    BSFixedString_FUN_141b41e60 second;     // 0x08
};

struct Optional_140a42ba0
{
    Optional_140a42ba0* BSTOptional_op_assign(const Optional_140a42ba0* other);
    void BSTOptional_SetValue(const Optional_140a42ba0* other);

    Pair_140a42ba0 pair;    // 0x00
    char pad10[8];
    bool engaged;           // 0x18
};

Optional_140a42ba0* Optional_140a42ba0::BSTOptional_op_assign(const Optional_140a42ba0* other)
{
    if (other != this)
    {
        if (other->engaged)
        {
            BSTOptional_SetValue(other);
            return this;
        }
        if (engaged)
        {
            pair.second.~BSFixedString_FUN_141b41e60();
            pair.first.~BSFixedString_FUN_141b41e60();
            engaged = false;
        }
    }
    return this;
}
}   // namespace f4m_140a42ba0

// @f4 0x140a42be0
// BSTOptional<BSFixedString>::operator=   bstoptional.h:200
namespace f4m_140a42bf0 {
extern "C" void BSFixedString_op_assign(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSFixedString_dtor(void* self);

struct Cls_140a42bf0 {
    uint8_t unk00[8];
    uint8_t flag08;
};

extern "C" Cls_140a42bf0* BSTOptional_op_assign_2(Cls_140a42bf0* self, Cls_140a42bf0* other)
{
    if (other != self) {
        if (other->flag08 != 0) {
            if (self->flag08 != 0) {
                BSFixedString_op_assign(self);
            } else {
                BSFixedString_ctor(self);
                self->flag08 = 1;
            }
        } else if (self->flag08 != 0) {
            BSFixedString_dtor(self);
            self->flag08 = 0;
        }
    }
    return self;
}
}   // namespace f4m_140a42bf0

// @f4 0x140a42c40
// ShowHUDMessageEvent::operator=
namespace f4m_140a42c50 {
// src: reasoned name. Two strings followed by three bytes.
struct TwoNamesThreeBytes {
    void* first;     // 00  string
    void* second;    // 08  string
    uint8_t flag0;   // 10
    uint8_t flag1;   // 11
    uint8_t flag2;   // 12
};

void BSFixedString_op_assign(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies both strings and
// the three bytes; returns the copy.
TwoNamesThreeBytes* ShowHUDMessageEvent_op_assign(TwoNamesThreeBytes* record, const TwoNamesThreeBytes* other)
{
    BSFixedString_op_assign(&record->first, &other->first);
    BSFixedString_op_assign(&record->second, &other->second);
    record->flag0 = other->flag0;
    record->flag1 = other->flag1;
    record->flag2 = other->flag2;
    return record;
}
}   // namespace f4m_140a42c50

// @f4 0x140a42f10
// BSTEventSink<ClearHUDMessagesEvent>::`scalar deleting destructor'
namespace f4m_140a42f20 {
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

struct ClearHUDMessagesEvent;

// Receiver of events of one type.
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}

    BSTEventSink* BSTEventSink_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor of the ClearHUDMessagesEvent sink: runs the destructor and frees the object when asked to.
template <>
BSTEventSink<ClearHUDMessagesEvent>* BSTEventSink<ClearHUDMessagesEvent>::BSTEventSink_scalar_deleting_destructor(uint32_t flags)
{
    this->BSTEventSink<ClearHUDMessagesEvent>::~BSTEventSink();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140a42f20

// @f4 0x140a42f60
// BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> >::`scalar deleting destructor'
namespace f4m_140a42f70 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d16700[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink140a42f70 {
    const void* const* vftable;

    EventSink140a42f70* BSTEventSink_scalar_deleting_destructor_2(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink140a42f70* EventSink140a42f70::BSTEventSink_scalar_deleting_destructor_2(uint32_t flags)
{
    vftable = DAT_142d16700;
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
}   // namespace f4m_140a42f70

// @f4 0x140a42fb0
// BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> >::`scalar deleting destructor'
namespace f4m_140a42fc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d166d0[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_142d166d0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a42fc0

// @f4 0x140a43000
// BSTEventSink<HUDMessageDisplayDataEvent>::`scalar deleting destructor'
namespace f4m_140a43010 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDMessageDisplayDataEvent;

// src: RTTI (BSTEventSink<HUDMessageDisplayDataEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* BSTEventSink<HUDMessageDisplayDataEvent>::BSTEventSink_scalar_deleting_destructor_4(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a43010

// @f4 0x140a43050
// BSTEventSink<HUDQuestVaultBoySwfName>::`scalar deleting destructor'
namespace f4m_140a43060 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDQuestVaultBoySwfName;

// src: RTTI (BSTEventSink<HUDQuestVaultBoySwfName>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_5(unsigned int flags);
};

template <>
void* BSTEventSink<HUDQuestVaultBoySwfName>::BSTEventSink_scalar_deleting_destructor_5(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a43060

// @f4 0x140a430a0
// BSTEventSink<ShowingFeaturedItemVaultBoyEvent>::`scalar deleting destructor'
namespace f4m_140a430b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ShowingFeaturedItemVaultBoyEvent;

// src: RTTI (BSTEventSink<ShowingFeaturedItemVaultBoyEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_6(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingFeaturedItemVaultBoyEvent>::BSTEventSink_scalar_deleting_destructor_6(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a430b0

// @f4 0x140a43240
// BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>::`scalar deleting destructor'
namespace f4m_140a43250 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (ShowingFeaturedItemVaultBoyEvent): the event; its value is one byte.
class ShowingFeaturedItemVaultBoyEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingFeaturedItemVaultBoyEvent>* DAT_145a61ba0;  // the event's value source

void BSTEventSource_UnregisterSink_3(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>::~BSTValueEventSink()
{
    if (DAT_145a61ba0) {
        BSTEventSource_UnregisterSink_3(DAT_145a61ba0->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a43250

// @f4 0x140a432d0
// BSTValueEventSource<CanDisplayNextHUDMessage>::`scalar deleting destructor'
namespace f4m_140a432e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a432e0

// @f4 0x140a43330
// BSTValueEventSource<HasHUDMessagesEvent>::`scalar deleting destructor'
namespace f4m_140a43340 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor_2(apArg1, apArg2);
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
}   // namespace f4m_140a43340

// @f4 0x140a43390
// BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>::`scalar deleting destructor'
namespace f4m_140a433a0 {
extern void* DAT_145a61b68;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfClearHUDMessagesEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfClearHUDMessagesEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61b68 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a433a0

// @f4 0x140a43400
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >::`scalar deleting destructor'
namespace f4m_140a43410 {
extern void* DAT_145a61b78;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventCanDisplayNextHUDMessage; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventCanDisplayNextHUDMessage(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61b78 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a43410

// @f4 0x140a43470
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >::`scalar deleting destructor'
namespace f4m_140a43480 {
extern void* DAT_145a61b98;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_3(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDMessageDisplayDataEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDMessageDisplayDataEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_3(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61b98 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a43480

// @f4 0x140a434e0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >::`scalar deleting destructor'
namespace f4m_140a434f0 {
extern void* DAT_145a61b88;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_4(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDQuestVaultBoySwfName; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDQuestVaultBoySwfName(void* object, uint32_t flags) {
    BSTEventSource_dtor_4(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61b88 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a434f0

// @f4 0x140a43550
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >::`scalar deleting destructor'
namespace f4m_140a43560 {
extern void* DAT_145a61b70;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_5(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHasHUDMessagesEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHasHUDMessagesEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_5(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61b70 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a43560

// @f4 0x140a435c0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >::`scalar deleting destructor'
namespace f4m_140a435d0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a61ba8;

struct EventSource140a435d0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a435d0* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_6(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a435d0* EventSource140a435d0::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor_6(source);
    vftable = DAT_142c4b900;
    DAT_145a61ba8 = NULL;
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
}   // namespace f4m_140a435d0

// @f4 0x140a43630
// BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>::`scalar deleting destructor'
namespace f4m_140a43640 {
extern void* DAT_145a61bb0;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_7(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfCanDisplayNextHUDMessage; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfCanDisplayNextHUDMessage(void* object, uint32_t flags) {
    BSTEventSource_dtor_7(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61bb0 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a43640

// @f4 0x140a436a0
// BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>::`scalar deleting destructor'
namespace f4m_140a436b0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a61b90;

struct EventSource140a436b0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a436b0* BSTGlobalEvent_EventSource_scalar_deleting_destructor_2(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_8(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a436b0* EventSource140a436b0::BSTGlobalEvent_EventSource_scalar_deleting_destructor_2(uint32_t flags)
{
    BSTEventSource_dtor_8(source);
    vftable = DAT_142c4b900;
    DAT_145a61b90 = NULL;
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
}   // namespace f4m_140a436b0

// @f4 0x140a43710
// BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>::`scalar deleting destructor'
namespace f4m_140a43720 {
extern void* DAT_145a61b80;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_9(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDQuestVaultBoySwfName; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDQuestVaultBoySwfName(void* object, uint32_t flags) {
    BSTEventSource_dtor_9(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61b80 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a43720

// @f4 0x140a43780
// BSTGlobalEvent::EventSource<HasHUDMessagesEvent>::`scalar deleting destructor'
namespace f4m_140a43790 {
extern void* DAT_145a61bb8;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_10(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHasHUDMessagesEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHasHUDMessagesEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_10(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61bb8 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a43790

// @f4 0x140a437f0
// BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>::`scalar deleting destructor'
namespace f4m_140a43800 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a61ba0;

struct EventSource140a43800 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a43800* BSTGlobalEvent_EventSource_scalar_deleting_destructor_3(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_11(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a43800* EventSource140a43800::BSTGlobalEvent_EventSource_scalar_deleting_destructor_3(uint32_t flags)
{
    BSTEventSource_dtor_11(source);
    vftable = DAT_142c4b900;
    DAT_145a61ba0 = NULL;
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
}   // namespace f4m_140a43800

// @f4 0x140a43860
// std::unique_ptr<BSGFxFunctionBase,std::default_delete<BSGFxFunctionBase> >::`scalar deleting destructor'
namespace f4m_140a43870 {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class OwnedPolymorphicObject {
public:
    virtual ~OwnedPolymorphicObject();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    OwnedPolymorphicObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* std_unique_ptr_scalar_deleting_destructor(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140a43870

// @f4 0x140a438d0
// HUDMessages::`scalar deleting destructor'
namespace f4m_140a438e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDMessages_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDMessages_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDMessages_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a438e0

// @f4 0x140a43930
// ShowHUDMessageEvent::`scalar deleting destructor'
namespace f4m_140a43940 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* ShowHUDMessageEvent_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a43940

// @f4 0x140a439a0
// BSTArray<BSTEventSink<ClearHUDMessagesEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a439b0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a439b0

// @f4 0x140a43a00
// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a43a10 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a43a10

// @f4 0x140a43a60
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a43a70 {
struct Object;
typedef Object* ObjectPtr;

struct ObjectArray
{
    ObjectPtr* entries;
    uint32_t capacity;
    uint32_t count;
    uint32_t growth;
};

struct ArrayAllocatorFunctor
{
    const void* dispatch;
    ObjectArray* allocator;
};

extern const char DAT_142c4a948;
uint32_t BSTArrayBase_AddUninitialized(uint32_t* growth, ArrayAllocatorFunctor* functor,
                      uint32_t capacity, size_t elementSize);

uint32_t BSTArray_Add_3(ObjectArray* array, const ObjectPtr& object)
{
    ArrayAllocatorFunctor functor = { &DAT_142c4a948, array };
    const uint32_t index = BSTArrayBase_AddUninitialized(&array->growth, &functor, array->capacity,
                                        sizeof(ObjectPtr));
    if (index != uint32_t(-1))
        new (array->entries + index) ObjectPtr(object);
    return index;
}
}   // namespace f4m_140a43a70

// @f4 0x140a43ac0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a43ad0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a43ad0

// @f4 0x140a43b20
// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a43b30 {
struct Object;

struct PointerArray
{
    Object** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

extern const void* const DAT_142c4a948[];
struct ArrayAllocator
{
    const void* const* dispatch;
    PointerArray* array;
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayAllocator* allocator,
                     uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_Add_5(PointerArray* array, Object* const& object)
{
    const uint32_t capacity = array->capacity;
    ArrayAllocator allocator = { DAT_142c4a948, array };
    const uint32_t index = BSTArrayBase_AddUninitialized(&array->count, &allocator, capacity, sizeof(*array->entries));
    if (index != uint32_t(-1))
    {
        if (Object** entry = array->entries + index)
            *entry = object;
    }
    return index;
}
}   // namespace f4m_140a43b30

// @f4 0x140a43b80
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a43b90 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_6(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a43b90

// @f4 0x140a43be0
// BSTArray<BSTEventSink<CanDisplayNextHUDMessage> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a43bf0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_7(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a43bf0

// @f4 0x140a43c40
// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a43c50 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_8(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a43c50

// @f4 0x140a43ca0
// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a43cb0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_9(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a43cb0

// @f4 0x140a43d00
// BSTArray<BSTEventSink<HasHUDMessagesEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a43d10 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_10(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a43d10

// @f4 0x140a43d60
// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a43d70 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_11(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a43d70

// @f4 0x140a43dc0
// BSTArray<BSTEventSink<ClearHUDMessagesEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a43dd0 {
struct BSTEventSinkClearHUDMessagesEvent;  // BSTEventSink<ClearHUDMessagesEvent>

// BSTArray<BSTEventSink<ClearHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkClearHUDMessagesEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkClearHUDMessagesEvent*));
}
}   // namespace f4m_140a43dd0

// @f4 0x140a43e00
// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a43e10 {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage*));
}
}   // namespace f4m_140a43e10

// @f4 0x140a43e40
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a43e50 {
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent;  // BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent*));
}
}   // namespace f4m_140a43e50

// @f4 0x140a43e80
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a43e90 {
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName;  // BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName*));
}
}   // namespace f4m_140a43e90

// @f4 0x140a43ec0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a43ed0 {
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent;  // BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent*));
}
}   // namespace f4m_140a43ed0

// @f4 0x140a43f00
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a43f10 {
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent*));
}
}   // namespace f4m_140a43f10

// @f4 0x140a43f40
// BSTArray<BSTEventSink<CanDisplayNextHUDMessage> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a43f50 {
struct BSTEventSinkCanDisplayNextHUDMessage;  // BSTEventSink<CanDisplayNextHUDMessage>

// BSTArray<BSTEventSink<CanDisplayNextHUDMessage>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCanDisplayNextHUDMessagePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCanDisplayNextHUDMessage*));
}
}   // namespace f4m_140a43f50

// @f4 0x140a43f80
// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a43f90 {
struct BSTEventSinkHUDMessageDisplayDataEvent;  // BSTEventSink<HUDMessageDisplayDataEvent>

// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDMessageDisplayDataEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDMessageDisplayDataEvent*));
}
}   // namespace f4m_140a43f90

// @f4 0x140a43fc0
// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a43fd0 {
struct BSTEventSinkHUDQuestVaultBoySwfName;  // BSTEventSink<HUDQuestVaultBoySwfName>

// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDQuestVaultBoySwfNamePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDQuestVaultBoySwfName*));
}
}   // namespace f4m_140a43fd0

// @f4 0x140a44000
// BSTArray<BSTEventSink<HasHUDMessagesEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a44010 {
struct BSTEventSinkHasHUDMessagesEvent;  // BSTEventSink<HasHUDMessagesEvent>

// BSTArray<BSTEventSink<HasHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHasHUDMessagesEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHasHUDMessagesEvent*));
}
}   // namespace f4m_140a44010

// @f4 0x140a44040
// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a44050 {
struct BSTEventSinkShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<ShowingFeaturedItemVaultBoyEvent>

// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingFeaturedItemVaultBoyEvent*));
}
}   // namespace f4m_140a44050

// @f4 0x140a44150
// BSTValueEventSource<HasHUDMessagesEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140a44160 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a61bb8;
extern char DAT_145a62020;
extern char* DAT_1458cec18;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ctor_10(void* table, char* name);
void BSTEventSource_Notify_5(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_BroadcastEvent_2(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a61bb8)
            DAT_145a61bb8 = BSTGlobalEvent_EventSource_ctor_10(&DAT_145a62020, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_5(&DAT_145a61bb8->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a61bb8)
            DAT_145a61bb8 = BSTGlobalEvent_EventSource_ctor_10(&DAT_145a62020, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_5(&DAT_145a61bb8->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140a44160

// @f4 0x140a44220
// BSTArray<BSTEventSink<ClearHUDMessagesEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a44230 {
struct BSTEventSinkClearHUDMessagesEvent;  // BSTEventSink<ClearHUDMessagesEvent>

// BSTArray<BSTEventSink<ClearHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkClearHUDMessagesEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a44230

// @f4 0x140a44250
// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a44260 {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a44260

// @f4 0x140a44280
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a44290 {
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent;  // BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a44290

// @f4 0x140a442b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a442c0 {
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName;  // BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a442c0

// @f4 0x140a442e0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a442f0 {
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent;  // BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a442f0

// @f4 0x140a44310
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a44320 {
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a44320

// @f4 0x140a44340
// BSTArray<BSTEventSink<CanDisplayNextHUDMessage> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a44350 {
struct BSTEventSinkCanDisplayNextHUDMessage;  // BSTEventSink<CanDisplayNextHUDMessage>

// BSTArray<BSTEventSink<CanDisplayNextHUDMessage>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCanDisplayNextHUDMessagePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a44350

// @f4 0x140a44370
// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a44380 {
struct BSTEventSinkHUDMessageDisplayDataEvent;  // BSTEventSink<HUDMessageDisplayDataEvent>

// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDMessageDisplayDataEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a44380

// @f4 0x140a443a0
// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a443b0 {
struct BSTEventSinkHUDQuestVaultBoySwfName;  // BSTEventSink<HUDQuestVaultBoySwfName>

// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDQuestVaultBoySwfNamePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a443b0

// @f4 0x140a443d0
// BSTArray<BSTEventSink<HasHUDMessagesEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a443e0 {
struct BSTEventSinkHasHUDMessagesEvent;  // BSTEventSink<HasHUDMessagesEvent>

// BSTArray<BSTEventSink<HasHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHasHUDMessagesEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a443e0

// @f4 0x140a44400
// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a44410 {
struct BSTEventSinkShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<ShowingFeaturedItemVaultBoyEvent>

// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a44410

// @f4 0x140a44430
// BSTArray<std::unique_ptr<BSGFxFunctionBase,std::default_delete<BSGFxFunctionBase> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a44440 {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class OwnedArrayItem {
public:
    virtual ~OwnedArrayItem();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (the clear of a BSTArray that owns its items, one instance of the template). Deletes every
// item, frees the block when asked to, and empties the array.
void BSTArray_Clear(OwnedItemArray* array, bool freeMemory)
{
    OwnedArrayItem** items = static_cast<OwnedArrayItem**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_140a44440

// @f4 0x140a444b0
// BSTOptional<ShowHUDMessageEvent>::ClearValue   bstoptional.h:187
namespace f4m_140a444c0 {
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional pair of BSFixedStrings: the strings, then the flag at +0x18.
struct OptionalStringPairF18 {
    void* first;           // 00 (a BSFixedString)
    void* second;          // 08 (a BSFixedString)
    char unk10[0x8];
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Releases both strings (second first) and
// clears the flag.
void BSTOptional_ClearValue(OptionalStringPairF18* optional)
{
    if (optional->present) {
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140a444c0

// @f4 0x140a444e0
// BSTOptional<BSFixedString>::ClearValue   bstoptional.h:187
namespace f4m_140a444f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTOptional_ClearValue_2(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a444f0

// @f4 0x140a44500
// BSTValueEventSource<CanDisplayNextHUDMessage>::ClearValue   bstvalueevent.h:392
namespace f4m_140a44510 {
struct SpinLock
{
    long ownerThread;
    long lockCount;

    void Unlock()
    {
        long count = lockCount;
        long remaining = count - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&lockCount, remaining, count);
        }
        else
        {
            _InterlockedDecrement(&lockCount);
        }
    }
};

struct StateEventSource
{
    void* eventSourceVtable;
    uint8_t eventValue;
    bool hasEventValue;
    SpinLock eventLock;

    void BSTValueEventSource_ClearValue();
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinCount);
void BSTValueEventSource_BroadcastEvent(StateEventSource* source);

void StateEventSource::BSTValueEventSource_ClearValue()
{
    SpinLock* lock = &eventLock;
    BSSpinLock_Lock(lock, 0);
    if (hasEventValue)
        hasEventValue = false;
    BSTValueEventSource_BroadcastEvent(this);
    if (lock)
        lock->Unlock();
}
}   // namespace f4m_140a44510

// @f4 0x140a44560
// BSTValueEventSource<HasHUDMessagesEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140a44570 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_BroadcastEvent_2(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ClearValue_2(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_BroadcastEvent_2(source);
}
}   // namespace f4m_140a44570

// @f4 0x140a447d0
// BSTOptional<BSFixedString>::Create   bstoptional.h:348
namespace f4m_140a447e0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalPlacedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedString_ctor(OptionalPlacedF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_Create(OptionalPlacedF8* optional)
{
    if (optional) {
        BSFixedString_ctor(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140a447e0

// @f4 0x140a44960
// BSTArray<std::unique_ptr<BSGFxFunctionBase,std::default_delete<BSGFxFunctionBase> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140a44970 {
// src: reasoned name. An object owned through a pointer slot (virtual destructor in slot 0).
class OwnedSlotObject {
public:
    virtual ~OwnedSlotObject();
};

// src: reasoned name. An array of owning pointers whose block is at +0.
struct OwnedSlotArray {
    OwnedSlotObject** data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, here owning
// pointers, so each one deletes its object).
void BSTArray_DestructItems(OwnedSlotArray* array, uint32_t index, uint32_t count)
{
    OwnedSlotObject** slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            delete *slot;
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140a44970

// @f4 0x140a449b0
// BSTOptional<ShowHUDMessageEvent>::DestructValue   bstoptional.h:368
namespace f4m_140a449c0 {
// src: reasoned layout; mangled destructor symbol in the symbol map
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct FixedStringPairSlot {
    BSFixedString first;   // 00
    BSFixedString second;  // 08
    uint64_t extra;        // 10
    bool engaged;          // 18
};

// src: reasoned; no references found, so the placeholder name stays.
// Destroys the two strings in place and marks the slot empty.
void BSTOptional_DestructValue(FixedStringPairSlot* slot)
{
    slot->second.~BSFixedString();
    slot->first.~BSFixedString();
    slot->engaged = false;
}
}   // namespace f4m_140a449c0

// @f4 0x140a449e0
// BSTOptional<BSFixedString>::DestructValue   bstoptional.h:368
namespace f4m_140a449f0 {
// An object with a byte flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    uint8_t flag;

    void BSTOptional_DestructValue_2();
};

void BSFixedString_dtor(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::BSTOptional_DestructValue_2()
{
    BSFixedString_dtor(this);
    flag = 0;
}
}   // namespace f4m_140a449f0

// @f4 0x140a44a00
// BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>::HasValueAndValueIs   bstvalueevent.h:224
namespace f4m_140a44a10 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140a44a10

// @f4 0x140a44a80
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a44a90 {
// BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceClearHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceClearHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceClearHUDMessagesEvent* g_145a61b68;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceClearHUDMessagesEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceClearHUDMessagesEventSingleton::KillSDM()
{
    if (g_145a61b68) {
        g_145a61b68->~BSTGlobalEvent_EventSourceClearHUDMessagesEvent();
        g_145a61b68 = nullptr;
    }
}
}   // namespace f4m_140a44a90

// @f4 0x140a44ab0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a44ac0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage* g_145a61b78;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessageSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessageSingleton::KillSDM()
{
    if (g_145a61b78) {
        g_145a61b78->~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage();
        g_145a61b78 = nullptr;
    }
}
}   // namespace f4m_140a44ac0

// @f4 0x140a44ae0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a44af0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent* g_145a61b98;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEventSingleton::KillSDM()
{
    if (g_145a61b98) {
        g_145a61b98->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent();
        g_145a61b98 = nullptr;
    }
}
}   // namespace f4m_140a44af0

// @f4 0x140a44b10
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a44b20 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfName {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfName();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfName* g_145a61b88;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfNameSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfNameSingleton::KillSDM()
{
    if (g_145a61b88) {
        g_145a61b88->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfName();
        g_145a61b88 = nullptr;
    }
}
}   // namespace f4m_140a44b20

// @f4 0x140a44b40
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a44b50 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent* g_145a61b70;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEventSingleton::KillSDM()
{
    if (g_145a61b70) {
        g_145a61b70->~BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent();
        g_145a61b70 = nullptr;
    }
}
}   // namespace f4m_140a44b50

// @f4 0x140a44b70
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a44b80 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent* g_145a61ba8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEventSingleton::KillSDM()
{
    if (g_145a61ba8) {
        g_145a61ba8->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent();
        g_145a61ba8 = nullptr;
    }
}
}   // namespace f4m_140a44b80

// @f4 0x140a44ba0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a44bb0 {
// BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage {
public:
    virtual ~BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage();
};

extern BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage* g_145a61bb0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceCanDisplayNextHUDMessageSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCanDisplayNextHUDMessageSingleton::KillSDM()
{
    if (g_145a61bb0) {
        g_145a61bb0->~BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage();
        g_145a61bb0 = nullptr;
    }
}
}   // namespace f4m_140a44bb0

// @f4 0x140a44bd0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a44be0 {
// BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent();
};

extern BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent* g_145a61b90;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDMessageDisplayDataEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDMessageDisplayDataEventSingleton::KillSDM()
{
    if (g_145a61b90) {
        g_145a61b90->~BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent();
        g_145a61b90 = nullptr;
    }
}
}   // namespace f4m_140a44be0

// @f4 0x140a44c00
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a44c10 {
// BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName();
};

extern BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName* g_145a61b80;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfNameSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfNameSingleton::KillSDM()
{
    if (g_145a61b80) {
        g_145a61b80->~BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName();
        g_145a61b80 = nullptr;
    }
}
}   // namespace f4m_140a44c10

// @f4 0x140a44c30
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HasHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a44c40 {
// BSTGlobalEvent::EventSource<HasHUDMessagesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHasHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHasHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceHasHUDMessagesEvent* g_145a61bb8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HasHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHasHUDMessagesEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHasHUDMessagesEventSingleton::KillSDM()
{
    if (g_145a61bb8) {
        g_145a61bb8->~BSTGlobalEvent_EventSourceHasHUDMessagesEvent();
        g_145a61bb8 = nullptr;
    }
}
}   // namespace f4m_140a44c40

// @f4 0x140a44c60
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a44c70 {
// BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent();
};

extern BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent* g_145a61ba0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEventSingleton::KillSDM()
{
    if (g_145a61ba0) {
        g_145a61ba0->~BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent();
        g_145a61ba0 = nullptr;
    }
}
}   // namespace f4m_140a44c70

// @f4 0x140a44c90
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a44ca0 {
// BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceClearHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceClearHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceClearHUDMessagesEvent* g_145a61b68;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>>>>
struct BSTGlobalEvent_EventSourceClearHUDMessagesEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceClearHUDMessagesEventSDMBase::KillSDM()
{
    if (g_145a61b68) {
        g_145a61b68->~BSTGlobalEvent_EventSourceClearHUDMessagesEvent();
        g_145a61b68 = nullptr;
    }
}
}   // namespace f4m_140a44ca0

// @f4 0x140a44cc0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayN   bstsingleton.h:128
namespace f4m_140a44cd0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage* g_145a61b78;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessageSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessageSDMBase::KillSDM()
{
    if (g_145a61b78) {
        g_145a61b78->~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage();
        g_145a61b78 = nullptr;
    }
}
}   // namespace f4m_140a44cd0

// @f4 0x140a44cf0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessag   bstsingleton.h:128
namespace f4m_140a44d00 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent* g_145a61b98;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEventSDMBase::KillSDM()
{
    if (g_145a61b98) {
        g_145a61b98->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent();
        g_145a61b98 = nullptr;
    }
}
}   // namespace f4m_140a44d00

// @f4 0x140a44d20
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaul   bstsingleton.h:128
namespace f4m_140a44d30 {
struct SingletonObject {
    virtual void Destroy(uint32_t releaseMemory);
};

extern SingletonObject* DAT_145a61b88;

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_145a61b88) {
        DAT_145a61b88->Destroy(0);
        DAT_145a61b88 = 0;
    }
}
}   // namespace f4m_140a44d30

// @f4 0x140a44d50
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEv   bstsingleton.h:128
namespace f4m_140a44d60 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent* g_145a61b70;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEventSDMBase::KillSDM()
{
    if (g_145a61b70) {
        g_145a61b70->~BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent();
        g_145a61b70 = nullptr;
    }
}
}   // namespace f4m_140a44d60

// @f4 0x140a44d80
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<Sho   bstsingleton.h:128
namespace f4m_140a44d90 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent* g_145a61ba8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEventSDMBase::KillSDM()
{
    if (g_145a61ba8) {
        g_145a61ba8->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent();
        g_145a61ba8 = nullptr;
    }
}
}   // namespace f4m_140a44d90

// @f4 0x140a44db0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a44dc0 {
// BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage {
public:
    virtual ~BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage();
};

extern BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage* g_145a61bb0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>>>>
struct BSTGlobalEvent_EventSourceCanDisplayNextHUDMessageSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCanDisplayNextHUDMessageSDMBase::KillSDM()
{
    if (g_145a61bb0) {
        g_145a61bb0->~BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage();
        g_145a61bb0 = nullptr;
    }
}
}   // namespace f4m_140a44dc0

// @f4 0x140a44de0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a44df0 {
// BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent();
};

extern BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent* g_145a61b90;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>>>>
struct BSTGlobalEvent_EventSourceHUDMessageDisplayDataEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDMessageDisplayDataEventSDMBase::KillSDM()
{
    if (g_145a61b90) {
        g_145a61b90->~BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent();
        g_145a61b90 = nullptr;
    }
}
}   // namespace f4m_140a44df0

// @f4 0x140a44e10
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a44e20 {
// BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName();
};

extern BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName* g_145a61b80;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>>>>
struct BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfNameSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfNameSDMBase::KillSDM()
{
    if (g_145a61b80) {
        g_145a61b80->~BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName();
        g_145a61b80 = nullptr;
    }
}
}   // namespace f4m_140a44e20

// @f4 0x140a44e40
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HasHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HasHUDMessagesEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a44e50 {
// BSTGlobalEvent::EventSource<HasHUDMessagesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHasHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHasHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceHasHUDMessagesEvent* g_145a61bb8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HasHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HasHUDMessagesEvent>>>>
struct BSTGlobalEvent_EventSourceHasHUDMessagesEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHasHUDMessagesEventSDMBase::KillSDM()
{
    if (g_145a61bb8) {
        g_145a61bb8->~BSTGlobalEvent_EventSourceHasHUDMessagesEvent();
        g_145a61bb8 = nullptr;
    }
}
}   // namespace f4m_140a44e50

// @f4 0x140a44e70
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent> > > >::KillSD   bstsingleton.h:128
namespace f4m_140a44e80 {
// BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent();
};

extern BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent* g_145a61ba0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>>>>
struct BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEventSDMBase::KillSDM()
{
    if (g_145a61ba0) {
        g_145a61ba0->~BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent();
        g_145a61ba0 = nullptr;
    }
}
}   // namespace f4m_140a44e80

// @f4 0x140a44ea0
// BSTArray<BSTEventSink<ClearHUDMessagesEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a44eb0 {
struct BSTEventSinkClearHUDMessagesEvent;  // BSTEventSink<ClearHUDMessagesEvent>

// BSTArray<BSTEventSink<ClearHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkClearHUDMessagesEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkClearHUDMessagesEvent*));
}
}   // namespace f4m_140a44eb0

// @f4 0x140a44ed0
// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a44ee0 {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage*));
}
}   // namespace f4m_140a44ee0

// @f4 0x140a44f00
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a44f10 {
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent;  // BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent*));
}
}   // namespace f4m_140a44f10

// @f4 0x140a44f30
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a44f40 {
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName;  // BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName*));
}
}   // namespace f4m_140a44f40

// @f4 0x140a44f60
// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a44f70 {
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent;  // BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent*));
}
}   // namespace f4m_140a44f70

// @f4 0x140a44f90
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a44fa0 {
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent*));
}
}   // namespace f4m_140a44fa0

// @f4 0x140a44fc0
// BSTArray<BSTEventSink<CanDisplayNextHUDMessage> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a44fd0 {
struct BSTEventSinkCanDisplayNextHUDMessage;  // BSTEventSink<CanDisplayNextHUDMessage>

// BSTArray<BSTEventSink<CanDisplayNextHUDMessage>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCanDisplayNextHUDMessagePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkCanDisplayNextHUDMessage*));
}
}   // namespace f4m_140a44fd0

// @f4 0x140a44ff0
// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a45000 {
struct BSTEventSinkHUDMessageDisplayDataEvent;  // BSTEventSink<HUDMessageDisplayDataEvent>

// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDMessageDisplayDataEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDMessageDisplayDataEvent*));
}
}   // namespace f4m_140a45000

// @f4 0x140a45020
// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a45030 {
struct BSTEventSinkHUDQuestVaultBoySwfName;  // BSTEventSink<HUDQuestVaultBoySwfName>

// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDQuestVaultBoySwfNamePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDQuestVaultBoySwfName*));
}
}   // namespace f4m_140a45030

// @f4 0x140a45050
// BSTArray<BSTEventSink<HasHUDMessagesEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a45060 {
struct BSTEventSinkHasHUDMessagesEvent;  // BSTEventSink<HasHUDMessagesEvent>

// BSTArray<BSTEventSink<HasHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHasHUDMessagesEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHasHUDMessagesEvent*));
}
}   // namespace f4m_140a45060

// @f4 0x140a45080
// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a45090 {
struct BSTEventSinkShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<ShowingFeaturedItemVaultBoyEvent>

// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkShowingFeaturedItemVaultBoyEvent*));
}
}   // namespace f4m_140a45090

// @f4 0x140a450b0
// BSTEventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >::Notify   bstevent.h:207
namespace f4m_140a450c0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a450c0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a450c0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a450c0;
class Unknown140a450c0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a450c0 {
public:
    virtual ~UnknownSink140a450c0();
    virtual int ProcessEvent(const UnknownEvent140a450c0* event, Unknown140a450c0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a450c0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a450c0*> sinks;
    BSTArray<UnknownSink140a450c0*> pendingRegisters;
    BSTArray<UnknownSink140a450c0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a450c0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a450c0::BSTEventSource_Notify(const UnknownEvent140a450c0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a450c0

// @f4 0x140a453b0
// BSTEventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >::Notify   bstevent.h:207
namespace f4m_140a453c0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a453c0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a453c0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a453c0;
class Unknown140a453c0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a453c0 {
public:
    virtual ~UnknownSink140a453c0();
    virtual int ProcessEvent(const UnknownEvent140a453c0* event, Unknown140a453c0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a453c0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a453c0*> sinks;
    BSTArray<UnknownSink140a453c0*> pendingRegisters;
    BSTArray<UnknownSink140a453c0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140a453c0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a453c0::BSTEventSource_Notify_2(const UnknownEvent140a453c0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a453c0

// @f4 0x140a456b0
// BSTEventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >::Notify   bstevent.h:207
namespace f4m_140a456c0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a456c0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a456c0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a456c0;
class Unknown140a456c0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a456c0 {
public:
    virtual ~UnknownSink140a456c0();
    virtual int ProcessEvent(const UnknownEvent140a456c0* event, Unknown140a456c0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a456c0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a456c0*> sinks;
    BSTArray<UnknownSink140a456c0*> pendingRegisters;
    BSTArray<UnknownSink140a456c0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140a456c0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a456c0::BSTEventSource_Notify_3(const UnknownEvent140a456c0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a456c0

// @f4 0x140a459b0
// BSTEventSource<CanDisplayNextHUDMessage>::Notify   bstevent.h:207
namespace f4m_140a459c0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a459c0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a459c0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a459c0;
class Unknown140a459c0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a459c0 {
public:
    virtual ~UnknownSink140a459c0();
    virtual int ProcessEvent(const UnknownEvent140a459c0* event, Unknown140a459c0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a459c0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a459c0*> sinks;
    BSTArray<UnknownSink140a459c0*> pendingRegisters;
    BSTArray<UnknownSink140a459c0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_4(const UnknownEvent140a459c0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a459c0::BSTEventSource_Notify_4(const UnknownEvent140a459c0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a459c0

// @f4 0x140a45cb0
// BSTEventSource<HasHUDMessagesEvent>::Notify   bstevent.h:207
namespace f4m_140a45cc0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a45cc0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a45cc0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a45cc0;
class Unknown140a45cc0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a45cc0 {
public:
    virtual ~UnknownSink140a45cc0();
    virtual int ProcessEvent(const UnknownEvent140a45cc0* event, Unknown140a45cc0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a45cc0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a45cc0*> sinks;
    BSTArray<UnknownSink140a45cc0*> pendingRegisters;
    BSTArray<UnknownSink140a45cc0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_5(const UnknownEvent140a45cc0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a45cc0::BSTEventSource_Notify_5(const UnknownEvent140a45cc0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a45cc0

// @f4 0x140a45ff0
// BSTValueEventSink<HUDMessageDisplayDataEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a46000 {
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t a);
extern "C" void BSTOptional_SetValue(void* self, void* other);
extern "C" void BSFixedString_dtor(void* self);

struct Lock_140a46000 {
    uint32_t owningThread;
    volatile long lockCount;
};

struct Cls_140a46000 {
    uint8_t unk00[8];
    uint8_t unk08[0x10];
    uint8_t unk18;
    uint8_t unk19[0xf];
    uint8_t unk28;
    uint8_t unk29[7];
    Lock_140a46000 lock30;
};

extern "C" void BSTValueEventSink_OnEventReceived(Cls_140a46000* self, Cls_140a46000* other)
{
    Lock_140a46000* lock = &self->lock30;
    BSSpinLock_Lock(reinterpret_cast<BSSpinLock*>(lock), 0);
    uint8_t* dst = self->unk08;
    if (other != reinterpret_cast<Cls_140a46000*>(dst)) {
        if (other->unk18 != 0) {
            BSTOptional_SetValue(dst, other);
        } else if (dst[0x18] != 0) {
            BSFixedString_dtor(dst + 8);
            BSFixedString_dtor(dst);
            dst[0x18] = 0;
        }
    }
    self->unk28 = 1;
    if (lock != nullptr) {
        long count = lock->lockCount;
        long next = count - 1;
        if (next == 0) {
            lock->owningThread = static_cast<uint32_t>(next);
            _mm_mfence();
            _InterlockedCompareExchange(&lock->lockCount, next, count);
        } else {
            _InterlockedDecrement(&lock->lockCount);
        }
    }
}
}   // namespace f4m_140a46000

// @f4 0x140a46090
// BSTValueEventSink<HUDQuestVaultBoySwfName>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a460a0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional BSFixedString value: the string and whether there is one.
struct OptionalOneString {
    void* string;   // 00 (a BSFixedString)
    bool present;   // 08
    char pad09[7];  // 09
};

// src: reasoned name. A value-event sink holding one optional string, seen as its fields.
struct OneStringSinkFields {
    void* vtable;             // 00
    OptionalOneString value;  // 08
    bool changed;             // 18
    char pad19[7];            // 19
    BSSpinLock lock;          // 20
};

void BSFixedString_op_assign(void* string, const void* other) throw();  // the string's assignment
void BSFixedString_ctor(void* string, const void* other) throw();  // the string's copy constructor
void BSFixedString_dtor(void* string) throw();                     // the string's destructor

// src: reasoned name (one instance of the BSTValueEventSink<Event> template; which event is not recorded where it
// can be read). Under the lock, takes the value sent (or forgets the held one when the event has none) and marks
// it changed.
void BSTValueEventSink_OnEventReceived_2(OneStringSinkFields* sink, const OptionalOneString* event)
{
    BSAutoSpinLock locker(&sink->lock);
    OptionalOneString* held = &sink->value;
    if (event != held) {
        if (event->present) {
            if (held->present) {
                BSFixedString_op_assign(held, event);
            } else {
                BSFixedString_ctor(held, event);
                held->present = true;
            }
        } else if (held->present) {
            BSFixedString_dtor(held);
            held->present = false;
        }
    }
    sink->changed = true;
}
}   // namespace f4m_140a460a0

// @f4 0x140a46130
// BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a46140 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingFeaturedItemVaultBoyEvent): the event; its value is one byte.
class ShowingFeaturedItemVaultBoyEvent {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>, called from its ProcessEvent at 0x140a46200). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived_3(ValueEventSinkFields<ShowingFeaturedItemVaultBoyEvent>* sink, const OptionalEventValue<ShowingFeaturedItemVaultBoyEvent>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a46140

// @f4 0x140a461d0
// BSTValueEventSink<HUDMessageDisplayDataEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a461e0 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140a461e0

// @f4 0x140a461e0
// BSTValueEventSink<HUDQuestVaultBoySwfName>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a461f0 {
void BSTValueEventSink_OnEventReceived_2();

int BSTValueEventSink_ProcessEvent_2()
{
    BSTValueEventSink_OnEventReceived_2();
    return 0;
}
}   // namespace f4m_140a461f0

// @f4 0x140a461f0
// BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a46200 {
void BSTValueEventSink_OnEventReceived_3();

int BSTValueEventSink_ProcessEvent_3()
{
    BSTValueEventSink_OnEventReceived_3();
    return 0;
}
}   // namespace f4m_140a46200

// @f4 0x140a46200
// BSTValueEventSource<CanDisplayNextHUDMessage>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140a46210 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (CanDisplayNextHUDMessage): the event; its value is one byte.
class CanDisplayNextHUDMessage {
public:
    uint8_t value;
};

// src: RTTI (BSTValueEvent<Event>): a value event, carrying the value or saying there is none.
template <class Event>
class BSTValueEvent {
public:
    BSTValueEvent() : present(false) {}
    explicit BSTValueEvent(const Event& value) : value(value), present(true) {}

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<CanDisplayNextHUDMessage>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ProcessEvent(BSTValueEventSource<CanDisplayNextHUDMessage>* source, const BSTValueRequestEvent<CanDisplayNextHUDMessage>* request)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<CanDisplayNextHUDMessage>* requester = static_cast<ValueEventReceiver<CanDisplayNextHUDMessage>*>(request->requester);
    if (source->value.present) {
        ValueEventReceiver<CanDisplayNextHUDMessage>::Send(requester, BSTValueEvent<CanDisplayNextHUDMessage>(source->value.value), 0);
    } else {
        ValueEventReceiver<CanDisplayNextHUDMessage>::Send(requester, BSTValueEvent<CanDisplayNextHUDMessage>(), 0);
    }
    return 0;
}
}   // namespace f4m_140a46210

// @f4 0x140a462a0
// BSTValueEventSource<HasHUDMessagesEvent>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140a462b0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (HasHUDMessagesEvent): the event; its value is one byte.
class HasHUDMessagesEvent {
public:
    uint8_t value;
};

// src: RTTI (BSTValueEvent<Event>): a value event, carrying the value or saying there is none.
template <class Event>
class BSTValueEvent {
public:
    BSTValueEvent() : present(false) {}
    explicit BSTValueEvent(const Event& value) : value(value), present(true) {}

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<HasHUDMessagesEvent>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ProcessEvent_2(BSTValueEventSource<HasHUDMessagesEvent>* source, const BSTValueRequestEvent<HasHUDMessagesEvent>* request)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<HasHUDMessagesEvent>* requester = static_cast<ValueEventReceiver<HasHUDMessagesEvent>*>(request->requester);
    if (source->value.present) {
        ValueEventReceiver<HasHUDMessagesEvent>::Send(requester, BSTValueEvent<HasHUDMessagesEvent>(source->value.value), 0);
    } else {
        ValueEventReceiver<HasHUDMessagesEvent>::Send(requester, BSTValueEvent<HasHUDMessagesEvent>(), 0);
    }
    return 0;
}
}   // namespace f4m_140a462b0

// @f4 0x140a46340
// BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a46350 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct ClearHUDMessagesEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ClearHUDMessagesEvent >* g_145a61b68;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ClearHUDMessagesEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a61b68) {
        g_145a61b68->~EventSource();
        g_145a61b68 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a46350

// @f4 0x140a46380
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a46390 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class CanDisplayNextHUDMessage;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage > >* g_145a61b78;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a61b78) {
        g_145a61b78->~EventSource();
        g_145a61b78 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a46390

// @f4 0x140a463c0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a463d0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class HUDMessageDisplayDataEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent > >* g_145a61b98;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a61b98) {
        g_145a61b98->~EventSource();
        g_145a61b98 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a463d0

// @f4 0x140a46400
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a46410 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class HUDQuestVaultBoySwfName;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName > >* g_145a61b88;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a61b88) {
        g_145a61b88->~EventSource();
        g_145a61b88 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a46410

// @f4 0x140a46440
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a46450 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class HasHUDMessagesEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent > >* g_145a61b70;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a61b70) {
        g_145a61b70->~EventSource();
        g_145a61b70 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a46450

// @f4 0x140a46480
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a46490 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class ShowingFeaturedItemVaultBoyEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent > >* g_145a61ba8;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a61ba8) {
        g_145a61ba8->~EventSource();
        g_145a61ba8 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a46490

// @f4 0x140a464c0
// BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a464d0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class CanDisplayNextHUDMessage;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage >* g_145a61bb0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a61bb0) {
        g_145a61bb0->~EventSource();
        g_145a61bb0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a464d0

// @f4 0x140a46500
// BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a46510 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class HUDMessageDisplayDataEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent >* g_145a61b90;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a61b90) {
        g_145a61b90->~EventSource();
        g_145a61b90 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a46510

// @f4 0x140a46540
// BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a46550 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class HUDQuestVaultBoySwfName;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName >* g_145a61b80;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a61b80) {
        g_145a61b80->~EventSource();
        g_145a61b80 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a46550

// @f4 0x140a46580
// BSTGlobalEvent::EventSource<HasHUDMessagesEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a46590 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class HasHUDMessagesEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HasHUDMessagesEvent >* g_145a61bb8;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HasHUDMessagesEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a61bb8) {
        g_145a61bb8->~EventSource();
        g_145a61bb8 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a46590

// @f4 0x140a465c0
// BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a465d0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ShowingFeaturedItemVaultBoyEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent >* g_145a61ba0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a61ba0) {
        g_145a61ba0->~EventSource();
        g_145a61ba0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a465d0

// @f4 0x140a46a70
// BSTEventSource<ClearHUDMessagesEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a46a80 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a46a80

// @f4 0x140a46c20
// BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >::RegisterSink   bstevent.h:131
namespace f4m_140a46c30 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a46c30

// @f4 0x140a46dd0
// BSTEventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140a46de0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_6(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a46de0

// @f4 0x140a46f80
// BSTEventSource<HUDMessageDisplayDataEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a46f90 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_3(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a46f90

// @f4 0x140a47130
// BSTEventSource<HUDQuestVaultBoySwfName>::RegisterSink   bstevent.h:131
namespace f4m_140a47140 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_5(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140a47140

// @f4 0x140a472e0
// BSTEventSource<ShowingFeaturedItemVaultBoyEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a472f0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_4(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140a472f0

// @f4 0x140a47490
// BSTArray<BSTEventSink<ClearHUDMessagesEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a474a0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a474a0

// @f4 0x140a474f0
// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a47500 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a47500

// @f4 0x140a47550
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a47560 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a47560

// @f4 0x140a475b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a475c0 {
void BSTArray_RemoveFast_4(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a475c0

// @f4 0x140a47610
// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a47620 {
void BSTArray_RemoveFast_5(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a47620

// @f4 0x140a47670
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a47680 {
void BSTArray_RemoveFast_6(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a47680

// @f4 0x140a476d0
// BSTArray<BSTEventSink<CanDisplayNextHUDMessage> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a476e0 {
void BSTArray_RemoveFast_7(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a476e0

// @f4 0x140a47730
// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a47740 {
void BSTArray_RemoveFast_8(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a47740

// @f4 0x140a47790
// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a477a0 {
void BSTArray_RemoveFast_9(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a477a0

// @f4 0x140a477f0
// BSTArray<BSTEventSink<HasHUDMessagesEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a47800 {
void BSTArray_RemoveFast_10(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a47800

// @f4 0x140a47850
// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a47860 {
void BSTArray_RemoveFast_11(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a47860

// @f4 0x140a478b0
// BSTOptional<ShowHUDMessageEvent>::SetValue   bstoptional.h:242
namespace f4m_140a478c0 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledFixedString {
    void* handle;  // 00
};

void BSFixedString_ctor(PooledFixedString* string, const PooledFixedString* other);  // BSFixedString's copy constructor
void BSFixedString_op_assign(PooledFixedString* string, const PooledFixedString* other);  // BSFixedString's assignment

// src: reasoned name. The value kept by the optional, as its members are copied.
struct SetValue_s0_s8_110_111_112 {
    PooledFixedString field00;  // 00
    PooledFixedString field08;  // 08
    uint8_t field10;  // 10
    uint8_t field11;  // 11
    uint8_t field12;  // 12
    char unk13[0x5];
};

// Constructs the value in place from the other one, member by member.
inline void ConstructCopy(SetValue_s0_s8_110_111_112* self, const SetValue_s0_s8_110_111_112* other)
{
    BSFixedString_ctor(&self->field00, &other->field00);
    BSFixedString_ctor(&self->field08, &other->field08);
    self->field10 = other->field10;
    self->field11 = other->field11;
    self->field12 = other->field12;
}

// src: reasoned name. An optional value with its flag at +0x18.
struct Optional_SetValue_s0_s8_110_111_112 {
    SetValue_s0_s8_110_111_112 value;  // 00
    bool present;  // 18
};

// src: reasoned name (one instance of an optional template, written out). Assigns the value member by member when
// one is held; otherwise constructs it member by member and marks it held.
void BSTOptional_SetValue(Optional_SetValue_s0_s8_110_111_112* optional, const SetValue_s0_s8_110_111_112* value)
{
    if (optional->present) {
        BSFixedString_op_assign(&optional->value.field00, &value->field00);
        BSFixedString_op_assign(&optional->value.field08, &value->field08);
        optional->value.field10 = value->field10;
        optional->value.field11 = value->field11;
        optional->value.field12 = value->field12;
    } else {
        ConstructCopy(&optional->value, value);
        optional->present = true;
    }
}
}   // namespace f4m_140a478c0

// @f4 0x140a47930
// BSTOptional<BSFixedString>::SetValue   bstoptional.h:242
namespace f4m_140a47940 {
// src: reasoned name. An optional value with its flag at +0x8.
struct OptionalAssignedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedString_op_assign(OptionalAssignedF8* optional, const void* value);  // assigns over the held value
void BSFixedString_ctor(OptionalAssignedF8* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void BSTOptional_SetValue_2(OptionalAssignedF8* optional, const void* value)
{
    if (optional->present) {
        BSFixedString_op_assign(optional, value);
    } else {
        BSFixedString_ctor(optional, value);
        optional->present = true;
    }
}
}   // namespace f4m_140a47940

// @f4 0x140a47960
// BSTValueEventSource<CanDisplayNextHUDMessage>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140a47970 {
typedef volatile long vlong;

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, int kind);
extern "C" void BSTValueEventSource_BroadcastEvent(void* obj);

struct CachedByteOwner
{
    char       unk00[8];
    uint8_t    value;
    bool       flag;
    char       pad[2];
    BSSpinLock lock;
};

bool BSTValueEventSource_SetValueIfDifferent(CachedByteOwner* self, const uint8_t* in)
{
    BSSpinLock* lock = &self->lock;
    BSSpinLock_Lock(lock, 0);

    int same = self->flag && self->value == *in;
    bool changed = !(unsigned char)same;
    if (changed)
    {
        self->value = *in;
        if (!self->flag)
            self->flag = true;
        BSTValueEventSource_BroadcastEvent(self);
    }

    if (lock)
    {
        long count = (long)lock->lockCount;
        if (count - 1 == 0)
        {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((vlong*)&lock->lockCount, 0, count);
        }
        else
        {
            _InterlockedDecrement((vlong*)&lock->lockCount);
        }
    }

    return changed;
}
}   // namespace f4m_140a47970

// @f4 0x140a47ae0
// BSTEventSource<ClearHUDMessagesEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a47af0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_7(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_7(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a47af0

// @f4 0x140a47c80
// BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >::UnregisterSink   bstevent.h:166
namespace f4m_140a47c90 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_4(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_4(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a47c90

// @f4 0x140a47e20
// BSTEventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140a47e30 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_5(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_5(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_5(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_5(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a47e30

// @f4 0x140a47fc0
// BSTEventSource<HUDMessageDisplayDataEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a47fd0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_8(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_8(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140a47fd0

// @f4 0x140a48160
// BSTEventSource<HUDQuestVaultBoySwfName>::UnregisterSink   bstevent.h:166
namespace f4m_140a48170 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_9(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_9(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a48170

// @f4 0x140a48300
// BSTEventSource<ShowingFeaturedItemVaultBoyEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a48310 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_11(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_3(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_3(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_11(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a48310

// @f4 0x142a7aad0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a7aae0 {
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
}   // namespace f4m_142a7aae0

// @f4 0x142a7ab00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a7ab10 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a7ab10

// @f4 0x142a7ab10
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a7ab20 {
union AxisPair
{
    struct Coordinates
    {
        float first;
        float second;
    } coordinates;
    uint64_t packed;
};

struct AffineTransform
{
    AxisPair row0XY;
    AxisPair row0ZW;
    AxisPair row1XY;
    AxisPair row1ZW;
    AxisPair row2XY;
    AxisPair row2ZW;
};

extern AffineTransform Render_Matrix3x4_Identity;

void init_Identity()
{
    AffineTransform& transform = Render_Matrix3x4_Identity;
    transform.row0XY.packed = 0;
    transform.row1XY.packed = 0;
    transform.row2ZW.packed = 0;

    transform.row0XY.coordinates.first = 1.0f;
    transform.row1XY.coordinates.second = 1.0f;
    transform.row2ZW.coordinates.first = 1.0f;

    transform.row0ZW.packed = 0;
    transform.row1ZW.packed = 0;
    transform.row2XY.packed = 0;
}
}   // namespace f4m_142a7ab20

// @f4 0x142a7ab60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a7ab70 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a7ab70

// @f4 0x142a7ab70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a7ab80 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a7ab80

// @f4 0x142a7ab80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a7ab90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a7ab90

// @f4 0x142bc9580
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc9590 {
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
void DestroyNiPtrArray_142bc9590() {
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
}   // namespace f4m_142bc9590

// @f4 0x142bc95e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc95f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc95f0

// @f4 0x142bc95f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc9600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc9600
