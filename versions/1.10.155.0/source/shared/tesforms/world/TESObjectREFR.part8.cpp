#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "TESForm.h"

// @f4 0x1403eb580
// TESObjectREFR::TESObjectREFR   tesobjectrefr.cpp:567
namespace f4m_1403eb590 {
extern long NiRefObject_ms_uiObjects;
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();

class TESForm {
public:
  TESForm() throw();
  virtual ~TESForm();
  void* pSourceFiles;
  unsigned int flags, formID;
  unsigned short inGameFormFlags;
  unsigned char cFormType;
};
class NiRefObject {
public:
  NiRefObject() throw() : refs(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
  virtual ~NiRefObject();
  long refs;
};
class BSHandleRefObject : public NiRefObject {
public:
  BSHandleRefObject() throw() { refs &= 0x3ff; }
  virtual ~BSHandleRefObject();
};
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
protected:
  IAnimationGraphManagerHolder() throw();
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner() {}
};
template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  void Initialize() throw() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
};
namespace ActorValueEvents { struct ActorValueChangedEvent; }
template <class Event> class BSTEventSource {
  BSSpinLock lock;
  BSTArray<BSTEventSink<Event>*> sinks, pendingRegisters, pendingUnregisters;
  unsigned char notifying;
public:
  BSTEventSource() throw() {
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock;
    sinks.Initialize();
    pendingRegisters.Initialize();
    pendingUnregisters.Initialize();
    notifying = 0;
  }
  ~BSTEventSource();
};
extern void ExtraDataList_dtor(class ExtraDataList* self) throw();
class ExtraDataList {
public:
  ExtraDataList() throw();
  long refCount;
  char listData[0x28 - 4];
  static void* operator new(unsigned __int64 aSize) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), aSize, 0, false);
  }
  ~ExtraDataList() throw() { ExtraDataList_dtor(this); }
  static void operator delete(void* memory) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), memory, false);
  }
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer {
public:
  BSTSmartPointer(T* apObject) throw() : ptr(apObject) {
    if (apObject)
      _InterlockedIncrement(&apObject->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer& o) throw() : ptr(o.ptr) {
    if (o.ptr)
      _InterlockedIncrement(&o.ptr->refCount);
  }
  ~BSTSmartPointer() throw() {
    T* object = ptr;
    if (object && !_InterlockedDecrement(&object->refCount))
      delete object;
  }
  T* ptr;
};
template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() throw();
};
class HandleManager;
class TESObjectREFR;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apPtr) throw();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
  class TESObjectCELL* pParentCell;
  struct { char anglesAndLocation[32]; TESForm* pObjectReference; char scale[8]; } data;
  class LOADED_REF_DATA* pLoadedData;
  class BGSInventoryList* pInventoryList;
  BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
  unsigned short usRefScale;
  unsigned char eModelState;
  bool bPredestroyed;

public:
  TESObjectREFR();
  virtual void InitializeData() throw();
protected:
  virtual ~TESObjectREFR();
};

// src: PC_PDB_2019 0x1403eb590
TESObjectREFR::TESObjectREFR()
    : pParentCell(0), pLoadedData(0), pInventoryList(0), spExtraList(new ExtraDataList), eModelState(0), bPredestroyed(false)
{
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
  cFormType = 0x40;
  InitializeData();
  data.pObjectReference = 0;
}
}   // namespace f4m_1403eb590

// @f4 0x1403eb760
// TESObjectREFR::TESObjectREFR   tesobjectrefr.cpp:594
namespace f4m_1403eb770 {
extern long NiRefObject_ms_uiObjects;
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();

class TESForm {
public:
  TESForm() throw();
  virtual ~TESForm();
  void* pSourceFiles;
  unsigned int flags, formID;
  unsigned short inGameFormFlags;
  unsigned char cFormType;
};
class NiRefObject {
public:
  NiRefObject() throw() : refs(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
  virtual ~NiRefObject();
  long refs;
};
class BSHandleRefObject : public NiRefObject {
public:
  BSHandleRefObject() throw() { refs &= 0x3ff; }
  virtual ~BSHandleRefObject();
};
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
protected:
  IAnimationGraphManagerHolder() throw();
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner() {}
};
template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  void Initialize() throw() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
};
namespace ActorValueEvents { struct ActorValueChangedEvent; }
template <class Event> class BSTEventSource {
  BSSpinLock lock;
  BSTArray<BSTEventSink<Event>*> sinks, pendingRegisters, pendingUnregisters;
  unsigned char notifying;
public:
  BSTEventSource() throw() {
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock;
    sinks.Initialize();
    pendingRegisters.Initialize();
    pendingUnregisters.Initialize();
    notifying = 0;
  }
  ~BSTEventSource();
};
extern void ExtraDataList_dtor(class ExtraDataList* self) throw();
class ExtraDataList {
public:
  long refCount;
  ~ExtraDataList() throw() { ExtraDataList_dtor(this); }
  static void operator delete(void* memory) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), memory, false);
  }
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer {
public:
  BSTSmartPointer(const BSTSmartPointer& o) throw() : ptr(o.ptr) {
    if (o.ptr)
      _InterlockedIncrement(&o.ptr->refCount);
  }
  ~BSTSmartPointer() throw() {
    T* object = ptr;
    if (object && !_InterlockedDecrement(&object->refCount))
      delete object;
  }
  T* ptr;
};
template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() throw();
};
class HandleManager;
class TESObjectREFR;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apPtr) throw();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
  class TESObjectCELL* pParentCell;
  struct { char anglesAndLocation[32]; TESForm* pObjectReference; char scale[8]; } data;
  class LOADED_REF_DATA* pLoadedData;
  class BGSInventoryList* pInventoryList;
  BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
  unsigned short usRefScale;
  unsigned char eModelState;
  bool bPredestroyed;

public:
  TESObjectREFR(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);
  virtual void InitializeData() throw();
protected:
  virtual ~TESObjectREFR();
};

// src: PC_PDB_2019 0x1403eb770
TESObjectREFR::TESObjectREFR(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra)
    : pParentCell(0), pLoadedData(0), pInventoryList(0), spExtraList(aspExtra), eModelState(0), bPredestroyed(false)
{
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
  cFormType = 0x40;
  InitializeData();
  data.pObjectReference = 0;
}
}   // namespace f4m_1403eb770
