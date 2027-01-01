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
