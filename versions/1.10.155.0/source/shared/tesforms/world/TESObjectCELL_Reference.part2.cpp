#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <memory>
#include <string.h>
#include "BSPointerHandle.h"
#include <windows.h>
#include <atomic>
#include <cstdint>
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "OBJ_REFR.h"
#include "NiTransform.h"

// @f4 0x1403e0ff0
// TESObjectCELL::QueueAttachChild   tesobjectcell_reference.cpp:1868
namespace f4m_1403e1000 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern void* DAT_1459d6e70;


struct Node_1403e1000
{
    virtual void Slot0();
    virtual void Destroy() throw();
    long refCount;       // 0x08
    char pad0c[0x28 - 0xc];
    void* field28;
};
void QueuedCellAttachManager_UnqueueAttach(void* manager, void* object) throw();
void QueuedCellAttachManager_QueueAttach(void* manager, Node_1403e1000** parent, void* object, uint8_t flag) throw();

class Owner_1403e10d0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void* GetData();
};

struct Scope_1403e1000
{
    uint32_t saved;
    Scope_1403e1000(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~Scope_1403e1000() throw() { etMemContextS = saved; }
};

void TESObjectCELL_QueueAttachChild(Owner_1403e10d0* obj, Node_1403e1000* parent, uint8_t flag)
{
    Scope_1403e1000 scope(0x67);
    if (obj)
    {
        Node_1403e1000* data = (Node_1403e1000*)obj->GetData();
        if (data)
        {
            if (data->field28 == parent)
            {
                QueuedCellAttachManager_UnqueueAttach(DAT_1459d6e70, obj);
            }
            else
            {
                Node_1403e1000* ref = parent;
                if (ref)
                    _InterlockedIncrement(&ref->refCount);
                QueuedCellAttachManager_QueueAttach(DAT_1459d6e70, &ref, obj, flag);
                Node_1403e1000* p = ref;
                if (p && AtomicDecrement(&p->refCount) == 0)
                    p->Destroy();
            }
        }
    }
}
}   // namespace f4m_1403e1000

// @f4 0x1403e10c0
// TESObjectCELL::UnqueueAttachChild   tesobjectcell_reference.cpp:1893
namespace f4m_1403e10d0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern void* DAT_1459d6e70;

class Object_1403e10d0
{
public:
    virtual void Slot0();
};

void QueuedCellAttachManager_UnqueueAttach(void* manager, void* object);

class Owner_1403e10d0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void* GetData();
};

struct Scope_1403e10d0
{
    uint32_t saved;
    Scope_1403e10d0(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~Scope_1403e10d0() throw() { etMemContextS = saved; }
};
void TESObjectCELL_UnqueueAttachChild(Owner_1403e10d0* obj)
{
    Scope_1403e10d0 scope(0x67);
    if (obj && obj->GetData())
        QueuedCellAttachManager_UnqueueAttach(DAT_1459d6e70, obj);
}
}   // namespace f4m_1403e10d0

// @f4 0x1403e1780
// TESObjectCELL::RemoveAnimatedRef   tesobjectcell_reference.cpp:2095
namespace f4m_1403e1790 {
// src: PC_PDB_2019 0x1403e1790

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) {}
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](int aiIndex) { return static_cast<T*>(data)[aiIndex]; }
    void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};

class TESObjectREFR;

struct AnimatedRefEntry {
    BSPointerHandle<TESObjectREFR> hRef;
    uint32_t uiData;
};

struct LOADED_CELL_DATA {
    unsigned char pad000[0xf0];
    BSTArray<AnimatedRefEntry> AnimatedRefs;                  // 0xf0
    BSTArray<BSPointerHandle<TESObjectREFR> > AnimatedRefHandles;   // 0x108
};

bool RemoveFirstEqual(BSTArray<BSPointerHandle<TESObjectREFR> >& arArray, const BSPointerHandle<TESObjectREFR>& arItem);

class TESObjectCELL {
public:
    void RemoveAnimatedRef(BSPointerHandle<TESObjectREFR> ahRef, TESObjectREFR& arRef, bool abCheckQueue);
    static void QueueAnimatedRefOperation(TESObjectREFR* apRef, bool abAdd);
    void KillRefVelocities(TESObjectREFR& arRef);

    unsigned char pad000[0xd0];
    LOADED_CELL_DATA* pLoadedData;   // 0xd0
};

void TESObjectCELL::RemoveAnimatedRef(BSPointerHandle<TESObjectREFR> ahRef, TESObjectREFR& arRef, bool abCheckQueue)
{
    MemoryContextScope kContext(0x67);
    if (pLoadedData) {
        if (abCheckQueue)
            QueueAnimatedRefOperation(&arRef, false);
        BSTArray<AnimatedRefEntry>& kArray = pLoadedData->AnimatedRefs;
        BSPointerHandle<TESObjectREFR> hRef(ahRef);
        uint32_t uiIndex = 0xFFFFFFFF;
        uint32_t uiSize = kArray.GetSize();
        for (uint32_t i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i) {
            if (kArray[i].hRef == hRef)
                uiIndex = i;
        }
        if (uiIndex != 0xFFFFFFFF)
            kArray.RemoveAt(uiIndex);
        bool bRemoved = RemoveFirstEqual(pLoadedData->AnimatedRefHandles, ahRef);
        bRemoved |= uiIndex != 0xFFFFFFFF;
        if (bRemoved)
            KillRefVelocities(arRef);
    }
}
}   // namespace f4m_1403e1790

// @f4 0x1403e19c0
// TESObjectCELL::AddFlickeringLight   tesobjectcell_reference.cpp:2077
namespace f4m_1403e19d0 {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (class name).  Virtual slots this unit does not call are placeholders.
class NiAVObject {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction008();
    virtual void VirtualFunction010();
    virtual void VirtualFunction018();
    virtual NiAVObject* IsLight();
};

// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name).  Virtual slots this unit does not call are placeholders.
class TESObjectREFR {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction008();
    virtual void VirtualFunction010();
    virtual void VirtualFunction018();
    virtual void VirtualFunction020();
    virtual void VirtualFunction028();
    virtual void VirtualFunction030();
    virtual void VirtualFunction038();
    virtual void VirtualFunction040();
    virtual void VirtualFunction048();
    virtual void VirtualFunction050();
    virtual void VirtualFunction058();
    virtual void VirtualFunction060();
    virtual void VirtualFunction068();
    virtual void VirtualFunction070();
    virtual void VirtualFunction078();
    virtual void VirtualFunction080();
    virtual void VirtualFunction088();
    virtual void VirtualFunction090();
    virtual void VirtualFunction098();
    virtual void VirtualFunction0A0();
    virtual void VirtualFunction0A8();
    virtual void VirtualFunction0B0();
    virtual void VirtualFunction0B8();
    virtual void VirtualFunction0C0();
    virtual void VirtualFunction0C8();
    virtual void VirtualFunction0D0();
    virtual void VirtualFunction0D8();
    virtual void VirtualFunction0E0();
    virtual void VirtualFunction0E8();
    virtual void VirtualFunction0F0();
    virtual void VirtualFunction0F8();
    virtual void VirtualFunction100();
    virtual void VirtualFunction108();
    virtual void VirtualFunction110();
    virtual void VirtualFunction118();
    virtual void VirtualFunction120();
    virtual void VirtualFunction128();
    virtual void VirtualFunction130();
    virtual void VirtualFunction138();
    virtual void VirtualFunction140();
    virtual void VirtualFunction148();
    virtual void VirtualFunction150();
    virtual void VirtualFunction158();
    virtual void VirtualFunction160();
    virtual void VirtualFunction168();
    virtual void VirtualFunction170();
    virtual void VirtualFunction178();
    virtual void VirtualFunction180();
    virtual void VirtualFunction188();
    virtual void VirtualFunction190();
    virtual void VirtualFunction198();
    virtual void VirtualFunction1A0();
    virtual void VirtualFunction1A8();
    virtual void VirtualFunction1B0();
    virtual void VirtualFunction1B8();
    virtual void VirtualFunction1C0();
    virtual void VirtualFunction1C8();
    virtual void VirtualFunction1D0();
    virtual void VirtualFunction1D8();
    virtual void VirtualFunction1E0();
    virtual void VirtualFunction1E8();
    virtual void VirtualFunction1F0();
    virtual void VirtualFunction1F8();
    virtual void VirtualFunction200();
    virtual void VirtualFunction208();
    virtual void VirtualFunction210();
    virtual void VirtualFunction218();
    virtual void VirtualFunction220();
    virtual void VirtualFunction228();
    virtual void VirtualFunction230();
    virtual void VirtualFunction238();
    virtual void VirtualFunction240();
    virtual void VirtualFunction248();
    virtual void VirtualFunction250();
    virtual void VirtualFunction258();
    virtual void VirtualFunction260();
    virtual void VirtualFunction268();
    virtual void VirtualFunction270();
    virtual void VirtualFunction278();
    virtual void VirtualFunction280();
    virtual void VirtualFunction288();
    virtual void VirtualFunction290();
    virtual void VirtualFunction298();
    virtual void VirtualFunction2A0();
    virtual void VirtualFunction2A8();
    virtual void VirtualFunction2B0();
    virtual void VirtualFunction2B8();
    virtual void VirtualFunction2C0();
    virtual void VirtualFunction2C8();
    virtual void VirtualFunction2D0();
    virtual void VirtualFunction2D8();
    virtual void VirtualFunction2E0();
    virtual void VirtualFunction2E8();
    virtual void VirtualFunction2F0();
    virtual void VirtualFunction2F8();
    virtual void VirtualFunction300();
    virtual void VirtualFunction308();
    virtual void VirtualFunction310();
    virtual void VirtualFunction318();
    virtual void VirtualFunction320();
    virtual void VirtualFunction328();
    virtual void VirtualFunction330();
    virtual void VirtualFunction338();
    virtual void VirtualFunction340();
    virtual void VirtualFunction348();
    virtual void VirtualFunction350();
    virtual void VirtualFunction358();
    virtual void VirtualFunction360();
    virtual void VirtualFunction368();
    virtual void VirtualFunction370();
    virtual void VirtualFunction378();
    virtual void VirtualFunction380();
    virtual void VirtualFunction388();
    virtual void VirtualFunction390();
    virtual void VirtualFunction398();
    virtual void VirtualFunction3A0();
    virtual void VirtualFunction3A8();
    virtual void VirtualFunction3B0();
    virtual void VirtualFunction3B8();
    virtual void VirtualFunction3C0();
    virtual void VirtualFunction3C8();
    virtual void VirtualFunction3D0();
    virtual void VirtualFunction3D8();
    virtual void VirtualFunction3E0();
    virtual void VirtualFunction3E8();
    virtual void VirtualFunction3F0();
    virtual void VirtualFunction3F8();
    virtual void VirtualFunction400();
    virtual void VirtualFunction408();
    virtual void VirtualFunction410();
    virtual void VirtualFunction418();
    virtual void VirtualFunction420();
    virtual void VirtualFunction428();
    virtual void VirtualFunction430();
    virtual void VirtualFunction438();
    virtual void VirtualFunction440();
    virtual void VirtualFunction448();
    virtual void VirtualFunction450();
    virtual void VirtualFunction458();
    virtual NiAVObject* Get3D() const;

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;

    void DecRefCount() { kHandleRef.DecRefCount(); }
};

template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer(T* apObject, Adopt) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    uint32_t uiHandle;
};

// BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer (returns the reference with a count taken) and
// BSTArray<ObjectRefHandle>::Add (bound in the shared symbol map)
bool BSPointerHandleManagerInterface_GetSmartPointer(ObjectRefHandle& arHandle, TESObjectREFR*& arpRef);
struct ObjectRefHandleArray;
unsigned int BSTArray_Add(ObjectRefHandleArray* apArray, const ObjectRefHandle& arHandle);

// The cell's loaded data.  Reasoned layout.
struct LOADED_CELL_DATA {
    uint8_t unk000[0x108];
    uint8_t FlickeringLights[0x18];   // BSTArray<ObjectRefHandle>
};

// src: PC_PDB_2019 (class name and member)
class TESObjectCELL {
public:
    void AddFlickeringLight(ObjectRefHandle ahRef);

    uint8_t unk000[0xd0];
    LOADED_CELL_DATA* pCellData;
};

// src: PC_PDB_2019 0x1403e19d0
void TESObjectCELL::AddFlickeringLight(ObjectRefHandle ahRef)
{
    ScopedMemoryContext context(103);
    TESObjectREFR* pLookup = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(ahRef, pLookup);
    NiPointer<TESObjectREFR> spRef(pLookup, NiPointer<TESObjectREFR>::Adopt());
    if (pCellData && spRef && spRef->Get3D() && spRef->Get3D()->IsLight()) {
        BSTArray_Add(reinterpret_cast<ObjectRefHandleArray*>(pCellData->FlickeringLights), ahRef);
    }
}
}   // namespace f4m_1403e19d0

// @f4 0x1403e1ad0
// TESObjectCELL::AddEmittanceRef   tesobjectcell_reference.cpp:2170
#pragma push_macro("FOUR_SLOTS")
#pragma push_macro("SIXTEEN_SLOTS")
namespace f4m_1403e1ae0 {
extern __declspec(thread) unsigned int etMemContextS;
struct MemoryContextScope {
  unsigned int uiPrevious;
  explicit MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
  ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

class NiColor {
public:
  float r, g, b;
  NiColor() {}
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  void Set(T *apObject) {
    T *pold = m_pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
  }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long m_uiRefCount;
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->uiHandle = other.uiHandle; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
struct BSHandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern BSHandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) {
    if (aHandle.uiHandle) {
      unsigned int uiindex = aHandle.uiHandle & 0x1fffff;
      unsigned int uiage = aHandle.uiHandle & 0x3e00000;
      BSHandleEntry &entry = BSPointerHandleManager_HandleEntries[uiindex];
      spSmartPointerOut.Set(static_cast<T *>(entry.pObject));
      if (!(entry.uiState & 0x4000000) || (entry.uiState & 0x3e00000) != uiage ||
          (static_cast<unsigned int>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != uiindex) {
        spSmartPointerOut.Set(0);
        aHandle.uiHandle = 0;
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.m_pObject != 0;
  }
};

class NiAVObject;
class NiNode;
class TESObjectLIGH : public TESForm {
public:
    char lightData[0x180];
    NiColor EmittanceColor;
};
class TESRegion : public TESForm {
public:
    char regionData[0x20];
    NiColor EmittanceColor;
};
class Sky {
public:
    char skyState[0xa8];
    NiColor SkyColor[19];
    static Sky* GetInstance();
    void AddSkyStaticReference(ObjectRefHandle ahRef);
};
#define FOUR_SLOTS(n) virtual void n##A(); virtual void n##B(); virtual void n##C(); virtual void n##D();
#define SIXTEEN_SLOTS(n) FOUR_SLOTS(n##A) FOUR_SLOTS(n##B) FOUR_SLOTS(n##C) FOUR_SLOTS(n##D)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    SIXTEEN_SLOTS(slot74) SIXTEEN_SLOTS(slot90) SIXTEEN_SLOTS(slot106) SIXTEEN_SLOTS(slot122)
    virtual void slot138(); virtual void slot139();
    virtual NiNode* Get3D();
    TESForm* GetEmittanceSource();
    bool IsSkyStaticRef() const;
    char refData[0xb0];
    TESForm* pObjectReference;
};
extern void BSShaderManager_SetExternalEmittanceRecurse(NiNode* apObject, NiColor* apColor);
namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned, unsigned); }
struct NoOpPreviousValueFunctor {};
template<class V> struct RefMap {
    char tableState[0x20];
    void* table;
    bool SetAt(void*, unsigned, const ObjectRefHandle&, V const&, NoOpPreviousValueFunctor&);
    void Rehash();
    static unsigned Hash(const ObjectRefHandle& handle) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, handle.uiHandle, 0);
        return crc;
    }
    __forceinline void Set(const ObjectRefHandle& handle, V const& value) {
        unsigned crc = Hash(handle);
        NoOpPreviousValueFunctor previous;
        while (!SetAt(table, crc, handle, value, previous))
            Rehash();
    }

};
extern bool BSTScatterTableKernel_SetAt(void*, void*, unsigned, const ObjectRefHandle&, NiNode* const&, NoOpPreviousValueFunctor&);
extern void BSTScatterTableBase_Rehash(void*);
template<> inline bool RefMap<NiNode*>::SetAt(void* entries, unsigned hash, const ObjectRefHandle& key, NiNode* const& value, NoOpPreviousValueFunctor& previous) {
    return BSTScatterTableKernel_SetAt(this, entries, hash, key, value, previous);
}
template<> inline void RefMap<NiNode*>::Rehash() { BSTScatterTableBase_Rehash(this); }
extern bool BSTScatterTableKernel_SetAt_2(void*, void*, unsigned, const ObjectRefHandle&, TESForm* const&, NoOpPreviousValueFunctor&);
extern void BSTScatterTableBase_Rehash_2(void*);
template<> inline bool RefMap<TESForm*>::SetAt(void* entries, unsigned hash, const ObjectRefHandle& key, TESForm* const& value, NoOpPreviousValueFunctor& previous) {
    return BSTScatterTableKernel_SetAt_2(this, entries, hash, key, value, previous);
}
template<> inline void RefMap<TESForm*>::Rehash() { BSTScatterTableBase_Rehash_2(this); }
template<class V> struct EmittanceRefMap {
    void* allocatorState;
    RefMap<V> kernel;
};
struct LOADED_CELL_DATA {
    EmittanceRefMap<TESForm*> EmittanceSourceRefMap;
    EmittanceRefMap<NiNode*> EmittanceLightRefMap;
};
class TESObjectCELL : public TESForm {
public:
    char cellState[0xb0];
    LOADED_CELL_DATA* pLoadedData;
    void AddEmittanceRef(ObjectRefHandle ahRef);
};

// src: PC_PDB_2019 0x1403e1ae0
void TESObjectCELL::AddEmittanceRef(ObjectRefHandle ahRef) {
    MemoryContextScope memoryContext(0x67);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (pLoadedData && spref && spref->Get3D()) {
        if (spref->pObjectReference->cFormType == 0x22) {
            pLoadedData->EmittanceLightRefMap.kernel.Set(ahRef, spref->Get3D());
        } else {
            TESForm* psource = spref->GetEmittanceSource();
            NiColor* color = 0;
            bool saveSource = true;
            if (psource) {
                int type = static_cast<int>(psource->cFormType);
                switch (type) {
                case 0x22: color = &static_cast<TESObjectLIGH*>(psource)->EmittanceColor; break;
                case 0x3d: color = &static_cast<TESRegion*>(psource)->EmittanceColor; break;
                }
            }
            if (spref->IsSkyStaticRef()) {
                color = &Sky::GetInstance()->SkyColor[13];
                saveSource = false;
                Sky::GetInstance()->AddSkyStaticReference(ahRef);
            }
            if (color) {
                BSShaderManager_SetExternalEmittanceRecurse(spref->Get3D(), color);
                if (saveSource)
                    pLoadedData->EmittanceSourceRefMap.kernel.Set(ahRef, psource);
            }
        }
    }
}
}   // namespace f4m_1403e1ae0
#pragma pop_macro("FOUR_SLOTS")
#pragma pop_macro("SIXTEEN_SLOTS")

// @f4 0x1403e1d60
// TESObjectCELL::RemoveEmittanceRef   tesobjectcell_reference.cpp:2234
namespace f4m_1403e1d70 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class NiNode;
class TESForm;

// src: PC_PDB_2019 (TESBoundObject: its form type at 0x1a)
class TESBoundObject
{
public:
    char cFormData[0x1a];
    unsigned char cFormType;   // 0x1a
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: its BSHandleRefObject at 0x20, the base object at 0xe0)
class TESObjectREFR
{
public:
    __declspec(noalias) bool IsSkyStaticRef() const throw();
    __declspec(noalias) TESForm* GetEmittanceSource() throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0xe0 - 0x30];
    TESBoundObject* pObjectReference;     // 0xe0: data.objectReference
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Sky)
class Sky
{
public:
    static Sky* GetInstance() throw();
    __declspec(noalias) void RemoveSkyStaticReference(BSPointerHandle<TESObjectREFR> ahRef) throw();
};

// src: PC_PDB_2019 (BSTDefaultScatterTable, BSTHashMapTraits, BSTHashMapBase)
template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
};

template <class Traits>
class BSTHashMapBase
{
public:
    __declspec(noalias) bool Remove(const typename Traits::key_type& arKey) throw();

    char cTableData[0x30];
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, BSTDefaultScatterTable<Key, Value> > >
{
};

// src: PC_PDB_2019 (LOADED_CELL_DATA: the emittance map at 0x00, the light node map at 0x30; field names assumed)
struct LOADED_CELL_DATA
{
    BSTHashMap<BSPointerHandle<TESObjectREFR>, TESForm*> EmittanceSourceRefMap;   // 0x00
    BSTHashMap<BSPointerHandle<TESObjectREFR>, NiNode*> EmittanceLightRefMap;     // 0x30
};

extern __declspec(thread) unsigned int etMemContextS;   // the thread's current work context

// Sets the thread's work context for the scope and puts the previous one back after.
class ScopedThreadContext
{
public:
    explicit ScopedThreadContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedThreadContext() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

// src: PC_PDB_2019 (TESObjectCELL, 240 bytes: pLoadedData at 0xd0)
class TESObjectCELL
{
public:
    void RemoveEmittanceRef(BSPointerHandle<TESObjectREFR> ahRef);

    char cCellData[0xd0];
    LOADED_CELL_DATA* pLoadedData;   // 0xd0
};

// Takes a reference out of the cell's emittance bookkeeping (or the sky's statics).
// src: PC_PDB_2019 0x1403e1d70
void TESObjectCELL::RemoveEmittanceRef(BSPointerHandle<TESObjectREFR> ahRef)
{
    ScopedThreadContext kContext(0x67);
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spRef);
    if (pLoadedData && spRef)
    {
        if (spRef->IsSkyStaticRef())
            Sky::GetInstance()->RemoveSkyStaticReference(ahRef);
        else if (spRef->pObjectReference->cFormType == 0x22)
            pLoadedData->EmittanceLightRefMap.Remove(ahRef);
        else if (spRef->GetEmittanceSource())
            pLoadedData->EmittanceSourceRefMap.Remove(ahRef);
    }
}
}   // namespace f4m_1403e1d70

// @f4 0x1403e1fb0
// TESObjectCELL::AddActivatingRef   tesobjectcell_reference.cpp:2290
namespace f4m_1403e1fc0 {
class MemoryManager;
extern bool BSPointerHandleManagerInterface_GetSmartPointer(void * aHandle, void * spSmartPointerOut);
extern void BSSimpleList_AddTail(void *self, void * item, void * apAllocateFn, void * apArg);
extern void MemoryManager_UpdateInitState(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void * MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};
struct TESObjectREFR;
struct ReferenceMethods {
    void *formMethods[13];
    void (*AddChange)(TESObjectREFR *, unsigned);
};
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() {
        if (!(_InterlockedDecrement(&refCount) & 0x3ff))
            DeleteThis();
    }
};
struct TESObjectREFR {
    ReferenceMethods *vtable;
    char formState[24];
    BSHandleRefObject handleRef;
};
struct ReferenceOwner {
    TESObjectREFR *ref;
    explicit ReferenceOwner(TESObjectREFR *p) : ref(p) {}
    ~ReferenceOwner() { if (ref) ref->handleRef.DecRefCount(); }
};
template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned iBits;
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
template<class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSSimpleList<RefHandle> RefList;
struct RefNode : RefList {
    static void *operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), size, 0, false);
    }
    static RefList MakeNode(const RefHandle &handle) {
        RefList value = { handle, 0 };
        return value;
    }
    RefNode(const RefHandle &handle) : RefList(MakeNode(handle)) {}
};
struct LOADED_CELL_DATA {
    char cellData[0x198];
    RefList ActivatingRefs;
};
struct TESObjectCELL {
    char cellState[0xd0];
    LOADED_CELL_DATA *pLoadedData;
    void AddActivatingRef(RefHandle ahRef);
};

// src: PC_PDB_2019 0x1403e1fc0
void TESObjectCELL::AddActivatingRef(RefHandle ahRef)
{
    MemoryContext context(103);
    if (!pLoadedData)
        return;
    RefList *list = &pLoadedData->ActivatingRefs;
    RefList *last = 0;
    for (; list; list = list->m_pkNext) {
        if (!(list->m_pkNext || list->m_item.iBits)) break;
        if (list->m_item.iBits == ahRef.iBits) return;
        last = list;
    }
    TESObjectREFR *resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&ahRef, &resolved);
    ReferenceOwner spref(resolved);
    if (spref.ref)
        spref.ref->vtable->AddChange(spref.ref, 0x04000000);
    if (last) {
        BSSimpleList_AddTail(last, &ahRef, 0, 0);
    } else {
        last = &pLoadedData->ActivatingRefs;
        if (ahRef.iBits) {
            if (last->m_item.iBits) {
                RefList *node = new RefNode(last->m_item);
                node->m_pkNext = last->m_pkNext;
                last->m_pkNext = node;
                last->m_item = ahRef;
            } else {
                last->m_item = ahRef;
            }
        }
    }
}
}   // namespace f4m_1403e1fc0

// @f4 0x1403e2150
// TESObjectCELL::RemoveActivatingRef   tesobjectcell_reference.cpp:2321
namespace f4m_1403e2160 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    // src: PC_PDB_2019 0x1401529b0 (TESForm::RemoveChange)
    virtual void RemoveChange(int aiChangeFlags);

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown1403e2160ContextScope {
    explicit Unknown1403e2160ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown1403e2160ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// BSSimpleList<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::Remove.  src: f4decomp_symbols.json 0x1400b4530
void BSSimpleList_Remove(BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >* apList,
                   const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arItem,
                   void (*apFreeFunc)(BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >*, void*),
                   void* apUserData);

// A BSTHashMap.  src: PC_PDB_2019 (BSTHashMap<K,V,BSTDefaultScatterTable> layout, 0x30 bytes)
struct Unknown1403e2160HashMap {
    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t uiAllocatorPad;
    void* pEntries;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
struct Unknown1403e2160Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The data a loaded cell keeps.  src: PC_PDB_2019 LOADED_CELL_DATA
struct LOADED_CELL_DATA {
    Unknown1403e2160HashMap EmittanceSourceRefMap;
    Unknown1403e2160HashMap EmittanceLightRefMap;
    Unknown1403e2160HashMap MultiboundRefMap;
    Unknown1403e2160HashMap RefMultiboundMap;
    Unknown1403e2160Array PreCombinedA;
    Unknown1403e2160Array AttachedTransitionCellA;
    Unknown1403e2160Array AnimatedRefA;
    Unknown1403e2160Array FlickeringLightA;
    Unknown1403e2160Array MovingRefs;
    Unknown1403e2160Array DecalRefsA;
    Unknown1403e2160Array SkyActorsA;
    Unknown1403e2160Array FlightAvoidAreasA;
    void* kWaterLock;
    void* hCombinedGeometry;
    void* spCombinedGeometryTask;
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > ActivatingRefs;
};

// A cell of the world.  src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {
public:
    void RemoveActivatingRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

    void* fullNameVtable;
    void* strFullName;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    Unknown1403e2160Array ReferencesA;
    void* spAutoWater;
    Unknown1403e2160HashMap WaterSet;
    BSSpinLock kSpinLock;
    void* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
};

// Takes the reference off the cell's list of activating references.
// src: PC_PDB_2019 0x1403e2160
void TESObjectCELL::RemoveActivatingRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    Unknown1403e2160ContextScope scope(0x67);
    if (pLoadedData) {
        BSSimpleList_Remove(&pLoadedData->ActivatingRefs, ahRef, nullptr, nullptr);
    }
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref) {
        spref->RemoveChange(0x4000000);
    }
}
}   // namespace f4m_1403e2160

// @f4 0x1403e2230
// TESObjectCELL::AddWaterRef   tesobjectcell_reference.cpp:2345
namespace f4m_1403e2240 {
// src: PC_PDB_2019 0x1403e2240

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    int32_t iLock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

class TESObjectREFR;

template <class T, class Base>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& aRhs) { uiHandle = aRhs.uiHandle; return *this; }
    bool IsNull() const { return uiHandle == 0; }
    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

template <int A, int B>
class BSUntypedPointerHandle {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// The engine's list, with the members this function needs.
template <class T>
class BSSimpleListT {
public:
    BSSimpleListT() : m_item(), m_pkNext(0) {}
    BSSimpleListT(const T& aItem) : m_item(aItem), m_pkNext(0) {}
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    bool IsEmpty() const { return !m_item; }
    __forceinline void AddHeadIfValid(const T& aItem)
    {
        if (aItem) {
            AddHead(aItem);
        }
    }
    __forceinline void AddHead(const T& aItem)
    {
        if (IsEmpty()) {
            m_item = aItem;
        } else {
            BSSimpleListT<T>* pNode = new BSSimpleListT<T>(m_item);
            pNode->m_pkNext = m_pkNext;
            m_pkNext = pNode;
            m_item = aItem;
        }
    }

    T m_item;
    BSSimpleListT<T>* m_pkNext;
};

struct LOADED_CELL_DATA {
    unsigned char unknown0[0x180];
    BSReadWriteLock WaterLock;                       // 0x180
    unsigned char unknown188[0x1a8 - 0x188];
    BSSimpleListT<ObjectRefHandle> WaterRefList;     // 0x1a8
};

class TESObjectCELL {
public:
    void AddWaterRef(ObjectRefHandle ahRef);

    unsigned char unknown0[0xd0];
    LOADED_CELL_DATA* pLoadedData;   // 0xd0
};

void TESObjectCELL::AddWaterRef(ObjectRefHandle ahRef)
{
    MemoryContextScope Context(0x67);
    if (pLoadedData) {
        BSAutoWriteLock Lock(&pLoadedData->WaterLock);
        pLoadedData->WaterRefList.AddHeadIfValid(ahRef);
    }
}
}   // namespace f4m_1403e2240

// @f4 0x1403e2340
// TESObjectCELL::RemoveWaterRef   tesobjectcell_reference.cpp:2357
namespace f4m_1403e2350 {
typedef uint64_t vfunc_t(...);

class BSReadWriteLock;
void TESObjectCELL_RemoveWaterRef(uint8_t *self, uint8_t *a2);
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

extern __declspec(thread) uint32_t etMemContextS;
void BSSimpleList_Remove(uint8_t *, uint8_t *, vfunc_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void TESObjectCELL_RemoveWaterRef(uint8_t *self, uint8_t *a2)
{
    struct { uint8_t *v; } w_this_00;

    MemoryContextScope ctx0(0x67);
    if (*(int64_t *)(self + 0xd0) != 0) {
        w_this_00.v = (uint8_t *)(*(int64_t *)(self + 0xd0) + 0x180);
        ((BSReadWriteLock *)(w_this_00.v))->LockForWrite();
        BSSimpleList_Remove((uint8_t *)(*(int64_t *)(self + 0xd0) + 0x1a8),a2, (vfunc_t *)0x0,(uint8_t *)0x0);
        if (w_this_00.v != (uint8_t *)0x0) {
            ((BSReadWriteLock *)(w_this_00.v))->UnlockWrite();
        }
    }
    return;
}
}   // namespace f4m_1403e2350

// @f4 0x1403e2f40
// TESObjectCELL::AttachMultiBoundNodes   tesobjectcell_reference.cpp:2588
namespace f4m_1403e2f50 {
// 0x1403e2f50 (375 B)
// src: PC_PDB_2019 0x1403e2f50
// src: fnv_decomp\src\fallout_shared\tesobjectcell.cpp:2974

extern __declspec(thread) int etMemContextS;

struct AutoMemContext {
    int iOldContext;

    AutoMemContext(int a_iContext) {
        iOldContext = etMemContextS;
        etMemContextS = a_iContext;
    }

    ~AutoMemContext() {
        etMemContextS = iOldContext;
    }
};

class NiNode;

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* a_pObject = 0) : m_pObject(a_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& a_rPtr) : m_pObject(a_rPtr.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& a_rPtr) {
        if (m_pObject != a_rPtr.m_pObject) {
            if (m_pObject) {
                m_pObject->DecRefCount();
            }
            m_pObject = a_rPtr.m_pObject;
            if (m_pObject) {
                m_pObject->IncRefCount();
            }
        }
        return *this;
    }

    operator T*() const {
        return m_pObject;
    }

    T* operator->() const {
        return m_pObject;
    }
};

class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
public:
    unsigned char pad10[0x18];
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
};

template <class T>
class NiTArray {
public:
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    T GetAt(unsigned int a_uiIndex) const {
        if (a_uiIndex >= m_usSize) {
            return 0;
        }
        return m_pBase[a_uiIndex];
    }
};

class NiNode : public NiAVObject {
public:
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void AttachChild(NiAVObject* a_pkChild, bool a_bFirstAvail = true);

    unsigned char pad30[0xF0];
    NiTArray<NiAVObject*> m_kChildren;
};

class BSMultiBoundNode : public NiNode {
};

template <class Key, class Value>
class BSTHashMap {
public:
    struct Entry {
        Key first;
        Value second;
        Entry* next;
    };

    class iterator {
    public:
        Entry* m_entry;
        Entry* m_end;

        iterator(Entry* a_entry, Entry* a_end)
            : m_entry(a_entry), m_end(a_end) {
        }

        static void Advance(Entry*& a_entry, Entry* a_end) {
            do {
                ++a_entry;
            } while (a_entry < a_end && !a_entry->next);
        }

        iterator& operator++() {
            Advance(m_entry, m_end);
            return *this;
        }

        bool operator!=(const iterator& a_rhs) const {
            return m_entry != a_rhs.m_entry;
        }

        Value GetValue() const {
            Value result;
            if (m_entry) {
                result = m_entry->second;
            }
            return result;
        }
    };

    unsigned char pad00[0x0C];
    unsigned int m_size;
    unsigned char pad10[0x18];
    Entry* m_entries;

    static bool IsEmpty(const Entry* a_cur, const Entry* a_end) {
        return a_cur < a_end && !a_cur->next;
    }

    iterator begin() {
        Entry* entries = m_entries;
        Entry* cur = 0;
        Entry* last = 0;
        if (entries) {
            cur = entries;
            last = entries + m_size;
            while (IsEmpty(cur, last)) {
                ++cur;
            }
        }
        return iterator(cur, last);
    }

    iterator end() {
        Entry* entries = m_entries;
        Entry* last = entries ? entries + m_size : 0;
        return iterator(last, last);
    }
};

struct CELL_LOADED_DATA {
    unsigned char pad00[0x60];
    BSTHashMap<unsigned __int64, NiPointer<BSMultiBoundNode> > kMultiBoundMap;
};

class TESObjectCELL {
public:
    unsigned char pad00[0xD0];
    CELL_LOADED_DATA* pLoadedData;

    NiNode* Get3D() const;
    void AttachMultiBoundNodes();
};

void TESObjectCELL::AttachMultiBoundNodes() {
    AutoMemContext kMemContext(0x67);

    NiNode* pCell3D = Get3D();
    if (!pCell3D) {
        return;
    }

    NiNode* pMultiBoundNode = static_cast<NiNode*>(pCell3D->m_kChildren.GetAt(7));
    if (!pMultiBoundNode) {
        return;
    }

    CELL_LOADED_DATA* pData = pLoadedData;
    if (!pData) {
        return;
    }

    BSTHashMap<unsigned __int64, NiPointer<BSMultiBoundNode> >::iterator iter =
        pData->kMultiBoundMap.begin();
    BSTHashMap<unsigned __int64, NiPointer<BSMultiBoundNode> >::iterator end =
        pData->kMultiBoundMap.end();
    while (iter != end) {
        NiPointer<BSMultiBoundNode> spNode = iter.GetValue();
        ++iter;
        if (spNode) {
            if (!spNode->m_pkParent) {
                pMultiBoundNode->AttachChild(spNode, true);
            }
        }
    }
}
}   // namespace f4m_1403e2f50

// @f4 0x1403e30c0
// TESObjectCELL::AddReferenceSimple   tesobjectcell_reference.cpp:1151
namespace f4m_1403e30d0 {
class ExtraDataList;
class TESObjectCELL;
class TESObjectREFR;
void TESObjectCELL_AddReferenceSimple(uint8_t *self,uint8_t *a1);
class ExtraDataList {
public:
    void SetPersistentCell(TESObjectCELL *);
};
class TESObjectCELL {
    friend void TESObjectCELL_AddReferenceSimple(uint8_t *self,uint8_t *a1);
public:
    bool GetPersistentCell() const;
    void RemoveReference(TESObjectREFR *);
private:
    void CellRefLockEnter();
    void CellRefLockLeave();
};
class TESObjectREFR {
public:
    void AddLight();
};

extern uint32_t BSUntypedPointerHandle_hNull;
extern __declspec(thread) char TESDataHandler_bSaveLoad;
extern __declspec(thread) uint32_t etMemContextS;
uint8_t * BSPointerHandleManagerInterface_CreateHandle(uint8_t *, uint8_t *);
bool BSPointerHandleManagerInterface_GetSmartPointer(uint8_t *, uint8_t *);

uint32_t BSTArray_Add_2(uint8_t *, uint8_t *);
char TESObjectREFR_GetRefPersists(uint8_t *);

inline bool bit_14(uint32_t f) { return (f >> 14) & 1; }

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

void TESObjectCELL_AddReferenceSimple(uint8_t *self,uint8_t *a1)
{
    int64_t v6;
    bool v7;
    char v8;
    uint32_t home_10;
    int64_t home_18;

    MemoryContextScope ctx0(0x67);
    if (!((a1 == (uint8_t *)0x0) || ((*(uint32_t *)(a1 + 0x28) & 0x3ff) != 0))) {
        home_10 = BSUntypedPointerHandle_hNull;
    }
    else {
        BSPointerHandleManagerInterface_CreateHandle((uint8_t *)&home_10,a1);
    }
    if ((a1 != (uint8_t *)0x0) && (*(int64_t *)(a1 + 0xe0) != 0)) {
        v7 = ((TESObjectCELL *)(self))->GetPersistentCell();
        if (v7) {
            ((TESObjectCELL *)((uint8_t *)self))->CellRefLockEnter();
            BSTArray_Add_2 ((uint8_t *)(self + 0x70),a1);
            ((TESObjectCELL *)((uint8_t *)self))->CellRefLockLeave();
            home_18 = 0;
            BSPointerHandleManagerInterface_GetSmartPointer((uint8_t *)&home_10, (uint8_t *)&home_18);
            v6 = home_18;
            ((ExtraDataList *)(*(uint8_t **)(home_18 + 0x100)))->SetPersistentCell((TESObjectCELL *)(self));
            if (TESDataHandler_bSaveLoad == '\0') {
                (*(void (**)(uint8_t *, bool))(*(int64_t *)self + 0x148))(self,true);
            }
            DecRefCount((uint8_t *)(v6 + 0x20));
        }
        else {
            if (*(uint8_t **)(a1 + 0xb8) != (uint8_t *)0x0) {
                ((TESObjectCELL *)(*(uint8_t **)(a1 + 0xb8)))->RemoveReference((TESObjectREFR *)(a1));
            }
            ((TESObjectCELL *)((uint8_t *)self))->CellRefLockEnter();
            BSTArray_Add_2 ((uint8_t *)(self + 0x70),a1);
            (*(void (**)(uint8_t *, uint8_t *))(*(int64_t *)a1 + 0x5f8))(a1,self);
            ((TESObjectCELL *)((uint8_t *)self))->CellRefLockLeave();
            if (!bit_14(*(uint32_t *)(a1 + 0x10))) {
                v8 = TESObjectREFR_GetRefPersists(a1);
                if ((v8 == '\0') && (TESDataHandler_bSaveLoad == '\0')) {
                    (*(void (**)(uint8_t *, bool))(*(int64_t *)self + 0x148))(self,true);
                }
            }
            ((TESObjectREFR *)(a1))->AddLight();
        }
    }
    return;
}
}   // namespace f4m_1403e30d0

// @f4 0x1403e32f0
// TESObjectCELL::GetFirstRefr   tesobjectcell_reference.cpp:769
namespace f4m_1403e3300 {
// src: PC_PDB_2019 class layouts
class TESObject;
class TESObjectCELL;
class TESObjectLAND;
class NavMeshArray;
class ExtraDataList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// src: PC_PDB_2019 class key and base; modding community reference count mask
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019 array bases
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](int index) const { return static_cast<const T*>(Allocator::data)[index]; }
};

// src: PC_PDB_2019 event sink and source names; modding community event source layout
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;
};

// src: PC_PDB_2019 secondary bases
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 class key and base; modding community full name component
class TESFullName : public BaseFormComponent {
    BSFixedString fullName;
};

// src: PC_PDB_2019 class name; modding community aligned position type
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

// src: PC_PDB_2019 reference data name; modding community position and rotation
struct OBJ_REFR {
    NiPoint3 angle;
    NiPoint3A location;
    TESObject* pObjectReference;
};

// src: PC_PDB_2019 reference bases and fields
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;

    bool IsDeleted() const
    {
        enum { kDeleted = 1 << 5 };  // src: modding community
        return (iFormFlags & kDeleted) != 0;
    }
};

// src: PC_PDB_2019 NiPointer template; modding community ownership semantics
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object)
                object->IncRefCount();
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = object;
        }
        return *this;
    }

    T* get() const { return m_pObject; }

private:
    NiPointer(const NiPointer& other);
    NiPointer& operator=(const NiPointer& other);

    T* m_pObject;
};

// src: PC_PDB_2019 cell bases, fields and lock methods
class TESObjectCELL : public TESForm, public TESFullName {
public:
    TESObjectREFR* GetFirstRefr(TESObject* apObject, bool abSkipDeleted);

private:
    void CellRefLockEnter();
    void CellRefLockLeave();

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
};

// src: PC_PDB_2019 0x1403e3300
TESObjectREFR* TESObjectCELL::GetFirstRefr(TESObject* apObject, bool abSkipDeleted)
{
    NiPointer<TESObjectREFR> result;
    if (apObject) {
        CellRefLockEnter();
        for (int index = static_cast<int>(ReferencesA.size) - 1; index >= 0 && !result.get(); --index) {
            TESObjectREFR* reference = ReferencesA[index].get();
            if (reference) {
                reference->IncRefCount();
                TESObject* baseObject = reference->data.pObjectReference;
                if (baseObject && (!abSkipDeleted || !reference->IsDeleted()) && baseObject == apObject) {
                    result = reference;
                }
                reference->DecRefCount();
            }
        }
        CellRefLockLeave();
    }
    return result.get();
}
}   // namespace f4m_1403e3300

// @f4 0x1403e35b0
// TESObjectCELL::PerformCellNodeAttach   tesobjectcell_reference.cpp:1746
namespace f4m_1403e35c0 {
class Actor;
class BSLight;
class BSMultiBoundNode;
class BSShadowDirectionalLight;
class BSFaceGenAnimationData;
class BSFaceGenNiNode;
class BSFogProperty;
class NiAVObject;
class NiCamera;
class NiCollisionObject;
class NiExtraDataContainer;
class NiLight;
class NiNode;
class NiTimeController;
class TESForm;
class TESObjectREFR;
struct REFR_LIGHT;

// src: PDB 1.10.155
class BSStringPool {
public:
    struct Entry;
};

extern BSFixedString NodeChildLockTag;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

private:
    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer() {
        T* object = m_pObject;
        if (object) {
            object->DecRefCount();
        }
    }

    T* get() const { return m_pObject; }

private:
    T* m_pObject;
};

// The unused virtual slots preserve the inherited positions of the calls below.
class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;

private:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiPoint4 {
    float m_pt[4];
};

class NiMatrix3 {
    NiPoint4 m_pEntry[3];
};

class NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiAVObject : public NiObjectNET {
public:
    virtual void slot_40();
    virtual void slot_41();
    virtual void slot_42();
    virtual void slot_43();
    virtual void slot_44();
    virtual void slot_45();
    virtual void slot_46();
    virtual void slot_47();
    virtual void UpdateDownwardPass(NiUpdateData& updateData, unsigned int flags);
    virtual void slot_49();
    virtual void slot_50();
    virtual void slot_51();
    virtual void slot_52();
    virtual void slot_53();
    virtual void slot_54();
    virtual void slot_55();
    virtual void slot_56();
    virtual void slot_57();

    NiNode* GetParent() { return m_pkParent; }
    bool HasLockedChildren() const { return (m_uFlags.Flags & LOCKED_CHILDREN) != 0; }

private:
    static const uint64_t LOCKED_CHILDREN = uint64_t(1) << 47;

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    struct {
        uint64_t Flags;
    } m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* child, bool firstAvail);
    virtual void InsertChildAt(unsigned int index, NiAVObject* child);
    virtual void DetachChild(NiAVObject* child);
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& detached);

private:
    class ChildArray {
    public:
        virtual ~ChildArray();

    private:
        NiPointer<NiAVObject>* m_pBase;
        unsigned short m_usMaxSize;
        unsigned short m_usSize;
        unsigned short m_usESize;
        unsigned short m_usGrowBy;
    };

    ChildArray m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class BSFaceGenNiNode : public NiNode {
    NiMatrix3 BaseRotation;
    NiPointer<BSFaceGenAnimationData> spAnimationData;
    float fLastTime;

public:
    unsigned short usFlags;
};

class NiLight : public NiAVObject {};
class BSLight : public NiRefObject {};

struct REFR_LIGHT {
    NiPointer<NiLight> spLight;
    NiPointer<BSLight> spBSLight;
    float fWantDimmer;
};

class BSPortalGraph {
public:
    void DetachQAlwaysRenderChild(NiAVObject* node);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {};

class BSDeferredDecal {
public:
    class BSDFDecal;
};

class BSNonReentrantSpinLock {
    unsigned int uiLock;
};

class ShadowSceneNode : public NiNode {
public:
    BSLight* AddLight(NiLight* light, bool dynamic);

private:
    bool bFrustumAddedToVis;
    float fStoredFarClip;
    unsigned int uiVisibleNonShadowLights;
    unsigned int uiVisibleShadowLights;
    unsigned int uiVisibleAmbientLights;
    BSTArray<NiPointer<BSLight> > lLightList;
    BSTArray<NiPointer<BSLight> > lShadowLightList;
    BSTArray<NiPointer<BSLight> > lAmbientLightList;
    BSTArray<NiPointer<BSLight> > lLightQueueAdd;
    BSTArray<NiPointer<BSLight> > lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    BSTArray<NiPointer<BSDeferredDecal::BSDFDecal> > DecalList;
    BSNonReentrantSpinLock DecalListLock;
    BSLight* pSunLight;
    BSLight* pCloudSunLight;
    BSShadowDirectionalLight* pSunShadowLight;
    BSLight* pLocalSunLight;
    NiPoint3 AverageLightPos;
    unsigned char cSceneGraphIndex;
    bool bDisableLightUpdate;
    bool bWireframe;
    bool bOpaqueWireframe;
    bool bAlwaysUpdateLights;
    NiPointer<BSFogProperty> spFog;

public:
    BSPortalGraph* pBSPortalGraph;
};

class BSShaderManager {
public:
    struct State {
        ShadowSceneNode* pShadowSceneNode[5];
    };
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern BSShaderManager::State BSShaderManager_St;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* parent);
    virtual void CopyComponent(BaseFormComponent* from, TESForm* parent);
    virtual void CopyComponent(BaseFormComponent* from);
};

class TESFileArray;

class TESFileContainer {
    const TESFileArray* pArray;
};

enum ENUM_FORM_ID {
    ACHR_ID = 0x41
};

class TESForm : public BaseFormComponent {
public:
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual void slot_33();
    virtual void slot_34();
    virtual void slot_35();
    virtual void slot_36();
    virtual void slot_37();
    virtual void slot_38();
    virtual void slot_39();
    virtual void slot_40();
    virtual void slot_41();
    virtual void slot_42();
    virtual void slot_43();
    virtual void slot_44();
    virtual void slot_45();
    virtual void slot_46();
    virtual void slot_47();
    virtual void slot_48();
    virtual void slot_49();
    virtual void slot_50();
    virtual void slot_51();
    virtual void slot_52();
    virtual void slot_53();
    virtual void slot_54();
    virtual void slot_55();
    virtual void slot_56();
    virtual void slot_57();
    virtual void slot_58();
    virtual void slot_59();
    virtual void slot_60();
    virtual void slot_61();
    virtual void slot_62();
    virtual void slot_63();
    virtual void slot_64();
    virtual void slot_65();
    virtual void slot_66();
    virtual void slot_67();
    virtual void slot_68();
    virtual void slot_69();
    virtual void slot_70();
    virtual void slot_71();
    virtual void slot_72();
    virtual void slot_73();

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BSFixedStringCS {
    BSStringPool::Entry* pData;
};

class BGSLocalizedString {
    BSFixedStringCS StringData;
};

class TESFullName : public BaseFormComponent {
    BGSLocalizedString strFullName;
};

class ExtraDataList;
class TESObjectLAND;
class NavMeshArray;

class BGSWaterCollisionManager {
public:
    class AutoWater;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
    T* pObject;
};

namespace {

// The water update set's fields are needed for the following cell lock's layout.
struct WaterUpdateSetTraits {};
struct WaterUpdateScatterTraits {};
struct WaterUpdateHashPolicy {};
struct WaterUpdateAllocator {};
struct WaterUpdateEntry;

struct WaterUpdateScatterKernel : WaterUpdateScatterTraits, WaterUpdateHashPolicy {
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    WaterUpdateEntry* pTerminator;
};

struct WaterUpdateScatterTable : WaterUpdateScatterKernel, WaterUpdateAllocator {
    WaterUpdateEntry* pTable;
};

struct WaterUpdateSet : WaterUpdateSetTraits, WaterUpdateScatterTable {};

}  // namespace

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSPortalGraph* GetPortalGraph() const;
    void AttachObjectToMultibounds(TESObjectREFR* apRef, bool attach, bool checkBounds);

private:
    void PerformCellNodeAttach(TESObjectREFR* apRef, NiNode* apParent, bool aMultiboundTest);

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater, BSTSmartPointerIntrusiveRefCount> spAutoWater;
    WaterUpdateSet WaterSet;
    BSSpinLock kSpinLock;
};

class TESObjectREFR : public TESForm {
public:
    bool GetLight(REFR_LIGHT& lightData) const;
    bool GetEditorDead() const;

    virtual void slot_74();
    virtual void slot_75();
    virtual void slot_76();
    virtual void slot_77();
    virtual void slot_78();
    virtual void slot_79();
    virtual void slot_80();
    virtual void slot_81();
    virtual void slot_82();
    virtual void slot_83();
    virtual void slot_84();
    virtual void slot_85();
    virtual void slot_86();
    virtual void slot_87();
    virtual void slot_88();
    virtual void slot_89();
    virtual void slot_90();
    virtual void slot_91();
    virtual void slot_92();
    virtual void slot_93();
    virtual void slot_94();
    virtual void slot_95();
    virtual void slot_96();
    virtual void slot_97();
    virtual void slot_98();
    virtual void slot_99();
    virtual void slot_100();
    virtual void slot_101();
    virtual void slot_102();
    virtual void slot_103();
    virtual void slot_104();
    virtual void slot_105();
    virtual void slot_106();
    virtual void slot_107();
    virtual void slot_108();
    virtual void slot_109();
    virtual void slot_110();
    virtual void slot_111();
    virtual void slot_112();
    virtual void slot_113();
    virtual void slot_114();
    virtual void slot_115();
    virtual void slot_116();
    virtual void slot_117();
    virtual void slot_118();
    virtual void slot_119();
    virtual void slot_120();
    virtual void slot_121();
    virtual void slot_122();
    virtual void slot_123();
    virtual void slot_124();
    virtual void slot_125();
    virtual void slot_126();
    virtual void slot_127();
    virtual void slot_128();
    virtual void slot_129();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual void slot_131();
    virtual void slot_132();
    virtual void slot_133();
    virtual void slot_134();
    virtual void slot_135();
    virtual void slot_136();
    virtual void slot_137();
    virtual void slot_138();
    virtual void slot_139();
    virtual NiAVObject* Get3D() const;
};

class Actor : public TESObjectREFR {
public:
    void ReAddCasterLights(ShadowSceneNode& shadowSceneNode);
};

namespace {

class BSChildLockExtra : public NiExtraData {
public:
    class AutoLock {
    public:
        explicit AutoLock(NiAVObject* object) : pLock(nullptr) {
            if (object->HasLockedChildren()) {
                pLock = static_cast<BSChildLockExtra*>(object->GetExtraData(NodeChildLockTag));
                if (pLock) {
                    pLock->Lock.Lock();
                }
            }
        }

        ~AutoLock() {
            if (pLock) {
                pLock->Lock.Unlock();
            }
        }

    private:
        BSChildLockExtra* pLock;
    };

private:
    BSSpinLock Lock;
};

class CellLock {
public:
    explicit CellLock(BSSpinLock* lock) : pLock(lock) { pLock->Lock(); }

    ~CellLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }

private:
    BSSpinLock* pLock;
};

}  // namespace

enum MEM_CONTEXT {
    MC_GAME_CELL = 0x67
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : iOldMemContext(etMemContextS) {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PC_PDB_2019 0x1403e35c0
void TESObjectCELL::PerformCellNodeAttach(TESObjectREFR* apRef, NiNode* apParent, bool aMultiboundTest) {
    AutoMemContext context(MC_GAME_CELL);
    if (!apRef) {
        return;
    }
    {
        NiAVObject* node = apRef->Get3D();
        NiNode* parent = node ? node->GetParent() : nullptr;
        if (node && parent != apParent) {
            if (!GetPortalGraph()) {
                aMultiboundTest = false;
            }
            if (apParent) {
                if (parent) {
                    BSChildLockExtra::AutoLock first(apParent < parent ? apParent : parent);
                    BSChildLockExtra::AutoLock second(apParent < parent ? parent : apParent);
                    apParent->AttachChild(node, true);
                } else {
                    BSChildLockExtra::AutoLock only(apParent);
                    apParent->AttachChild(node, true);
                }
                if (aMultiboundTest && !apParent->IsMultiBoundNode()) {
                    CellLock guard(&kSpinLock);
                    AttachObjectToMultibounds(apRef, true, false);
                } else {
                    BSPortalGraph* graph = BSShaderManager_St.pShadowSceneNode[0]->pBSPortalGraph;
                    if (graph) {
                        graph->DetachQAlwaysRenderChild(node);
                    }
                }
            } else {
                if (parent) {
                    BSChildLockExtra::AutoLock only(parent);
                    parent->DetachChild(node);
                }
                if (aMultiboundTest) {
                    CellLock guard(&kSpinLock);
                    AttachObjectToMultibounds(apRef, true, false);
                }
            }
            Actor* actor = apRef->cFormType == ACHR_ID ? static_cast<Actor*>(apRef) : nullptr;
            if (actor && actor != TESObjectREFR_pPlayerRefr) {
                REFR_LIGHT lightData;
                if (apRef->GetLight(lightData)) {
                    ShadowSceneNode* shadowSceneNode = BSShaderManager_St.pShadowSceneNode[0];
                    shadowSceneNode->AddLight(lightData.spLight.get(), true);
                    actor->ReAddCasterLights(*shadowSceneNode);
                }
                if (actor->GetEditorDead()) {
                    BSFaceGenNiNode* face = actor->GetFaceNode();
                    if (face) {
                        face->usFlags |= 0x100;
                        NiUpdateData data;
                        data.fTime = 0.0f;
                        data.pCamera = nullptr;
                        data.Flags = 1;
                        data.RenderObjects = 0;
                        data.FadeNodeDepth = 0;
                        face->UpdateDownwardPass(data, 0);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1403e35c0

// @f4 0x1403e3a60
// TESObjectCELL::AddMovingRef   tesobjectcell_reference.cpp:2019
namespace f4m_1403e3a70 {
extern __declspec(thread) uint32_t etMemContextS;
uint32_t AddUnique(uint8_t *, uint8_t *);


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void TESObjectCELL_AddMovingRef(uint8_t *self, uint8_t *a2)
{

    MemoryContextScope ctx0(0x67);
    if (*(int64_t *)(self + 0xd0) != 0) {
        AddUnique ((uint8_t *)(*(int64_t *)(self + 0xd0) + 0x120),a2);
    }
    return;
}
}   // namespace f4m_1403e3a70

// @f4 0x1403e3b90
// TESObjectCELL::InitQueuedAttachSystem   tesobjectcell_reference.cpp:614
namespace f4m_1403e3ba0 {
class TESObjectCELL;
class TESObjectCELL {
private:
    static void InitQueuedAttachSystem();
};

extern int64_t DAT_1459d6e70;
extern __declspec(thread) uint32_t etMemContextS;
int64_t BSTSingletonSDMOpStaticBuffer_Create();

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1403e3ba0
void TESObjectCELL::InitQueuedAttachSystem()
{
    bool v3;

    v3 = DAT_1459d6e70 == 0;
    MemoryContextScope ctx0(0x67);
    if (v3) {
        DAT_1459d6e70 = BSTSingletonSDMOpStaticBuffer_Create();
    }
    return;
}
}   // namespace f4m_1403e3ba0

// @f4 0x1403e3c80
// `anonymous namespace'::LockChildAccess   tesobjectcell_reference.cpp:192
namespace f4m_1403e3c90 {
class Handler_1403e5b50 {
public:
    void Dispatch(void* a_key, void* a_out);
};

class NiNode : public Handler_1403e5b50 {
public:
    bool IsFlagged() const { return ((flags >> 47) & 1) != 0; }

    uint8_t unk000[0x108];
    uint64_t flags;       // +0x108
};

struct Unused_1403e3c90 {};

extern BSSpinLock DAT_1459d6e38;
extern BSFixedString NodeChildLockTag;

// (anonymous namespace)::LockChildAccess in the 2019 build's symbols (internal linkage, so it keeps its placeholder
// name here). Under the global lock: the first time, sets the node's flag bit 47 and creates its extra data.
void LockChildAccess_f(NiNode& arNode)
{
    BSAutoLock<BSSpinLock> guard(DAT_1459d6e38);
    if (!arNode.IsFlagged()) {
        arNode.flags |= 0x800000000000ull;
        Unused_1403e3c90 out;
        arNode.Dispatch(&NodeChildLockTag, &out);
    }
}
}   // namespace f4m_1403e3c90

// @f4 0x1403e3fa0
// `anonymous namespace'::QueuedCellAttachManager::QueueAttach   tesobjectcell_reference.cpp:436
namespace f4m_1403e3fb0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (class BSNonReentrantSpinLock, 4 bytes: the lock word); body as in verified work/140f8de20.
class BSNonReentrantSpinLock
{
public:
	void Lock()
	{
		// Q14: the spin counter as a brace-initialised POD local (by-value aggregate recipe) puts it in ebx, the lock pointer in rdi.
		struct SpinCount { uint32_t uiCount; };
		SpinCount kSpin = { 0 };
		while (_InterlockedCompareExchange((long*)&uiLock, 1, 0) != 0)
		{
			if (kSpin.uiCount < 10000)
			{
				++kSpin.uiCount;
				Sleep(0);
			}
			else
			{
				Sleep(1);
			}
		}
		_mm_mfence();
	}
	void Unlock()
	{
		_mm_mfence();
		_InterlockedExchange((long*)&uiLock, 0);
	}

	volatile uint32_t uiLock;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* p = 0) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) { unsigned int uiCount = _InterlockedDecrement((long*)&m_pObject->m_uiRefCount); if (!uiCount) m_pObject->DeleteThis(); } }
	T* m_pObject;
};

class NiNode;
class TESObjectREFR;
class QueuedCellAttach : public NiRefObject
{
public:
	using NiRefObject::DeleteThis;
};

class QueuedCellAttachManager
{
public:
	char pad00[0x50];
	BSNonReentrantSpinLock Lock;   // 0x50
};

// Anonymous-namespace members of QueuedCellAttachManager, written as free functions with the same ABI.
void QueuedCellAttachManager_UnqueueAttachImpl(QueuedCellAttachManager* apThis, TESObjectREFR& aChildRef, NiPointer<QueuedCellAttach>& arspOut);
void QueuedCellAttachManager_QueueAttachImpl(QueuedCellAttachManager* apThis, const NiPointer<NiNode>& apParentNode, TESObjectREFR& aChildRef, bool aRunMultiboundTest);

// src: PC_PDB_2019 0x1403e3fb0
// `anonymous namespace'::QueuedCellAttachManager::QueueAttach(NiPointer<NiNode> const&, TESObjectREFR&, bool)
void QueuedCellAttachManager_QueueAttach(QueuedCellAttachManager* apThis, const NiPointer<NiNode>& apParentNode, TESObjectREFR& aChildRef, bool aRunMultiboundTest)
{
	BSAutoLock<BSNonReentrantSpinLock> kLocker(apThis->Lock);
	NiPointer<QueuedCellAttach> spExisting;
	QueuedCellAttachManager_UnqueueAttachImpl(apThis, aChildRef, spExisting);
	QueuedCellAttachManager_QueueAttachImpl(apThis, apParentNode, aChildRef, aRunMultiboundTest);
}
}   // namespace f4m_1403e3fb0

// @f4 0x1403e4080
// `anonymous namespace'::QueuedCellAttachManager::UnqueueAttach   tesobjectcell_reference.cpp:448
namespace f4m_1403e4090 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

struct RefTarget {
    virtual void f0();
    virtual void f1();
    long refs;
};

class SmartPtr {
public:
    SmartPtr() : p(0) {}
    ~SmartPtr()
    {
        if (p != 0)
        {
            long n = _InterlockedDecrement(&p->refs);
            if (n == 0)
            {
                p->f1();
            }
        }
    }
    RefTarget* p;
};

void QueuedCellAttachManager_UnqueueAttachImpl(void* apManager, void* apChildRef, SmartPtr* apOut);

void QueuedCellAttachManager_UnqueueAttach(void* apManager, void* apChildRef)
{
    SmartPtr spoldParentDummy;
    long* pLock = (long*)((uint8_t*)apManager + 0x50);
    unsigned int spins = 0;
    if (_InterlockedCompareExchange(pLock, 1, 0) != 0)
    {
        do
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        while (_InterlockedCompareExchange(pLock, 1, 0) != 0);
    }
    _mm_mfence();
    QueuedCellAttachManager_UnqueueAttachImpl(apManager, apChildRef, &spoldParentDummy);
    if (pLock != 0)
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
}
}   // namespace f4m_1403e4090

// @f4 0x1403e41d0
// `anonymous namespace'::QueuedCellAttachManager::DispatchToJobs   tesobjectcell_reference.cpp:469
namespace f4m_1403e41e0 {
// src: PC_PDB_2019 0x1403e41e0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and template argument names, bases, virtual
// slots and layouts of the stand-in types; untouched ranges are gaps named by their offset)
// The handle is the shared header's BSUntypedPointerHandle<21,5> with its special-members
// switch: its zeroing default constructor is the engine's.

#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class NiAVObject;
class NiNode;
class TESObjectREFR;
class BSMultiBoundNode;
class TESBoundObject;

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        T* pOldObject = m_pObject;
        m_pObject = Acquire(arPtr.m_pObject);
        Release(pOldObject);
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }
    bool operator!=(T* pObject) const { return m_pObject != pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount and DecRefCount): the low
// ten bits of the count are the references
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (base, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}

    bool operator==(const BSPointerHandle& arOther) const { return iBits == arOther.iBits; }
};

class HandleManager;

// src: PDB 1.10.155 (the interface: GetSmartPointer, the handle-reference overload at
// 0x14000ab60 and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PDB 1.10.155 (base over NiPointer<TESObjectREFR>, the constructor from the handle):
// the constructor resolves the handle through the interface
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and
// QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage
// base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the four-byte form and the one that picks it
    // by size)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned int*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two
// GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool RemoveAt(EntryType* apTable, unsigned int aHashValue, const KeyType& aKey)
    {
        if (!apTable)
            return false;
        EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
        if (!pEntry->pNext)
            return false;
        EntryType* pPrev = 0;
        do
        {
            if (pEntry->QKey() == aKey)
            {
                EntryType* pNext = pEntry->pNext;
                if (pNext == pTerminator)
                {
                    if (pPrev)
                        pPrev->pNext = pNext;
                    pEntry->pNext = 0;
                }
                else
                {
                    memcpy_s(pNext, sizeof(EntryType), pEntry, sizeof(EntryType));
                    pNext->pNext = 0;
                }
                return true;
            }
            pPrev = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pTerminator);
        return false;
    }

    static EntryType* GetOccupied(EntryType* apBegin, const EntryType* apEnd)
    {
        while (apBegin < apEnd && apBegin->pNext == 0)
            ++apBegin;
        return apBegin;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, GetAtImpl and the
// iterators with BeginImpl and EndImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator() : pCurr(0), pEnd(0) {}
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}

        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        ConstIterator& operator++()
        {
            if (pCurr)
            {
                ++pCurr;
                while (pCurr && pCurr->pNext == 0 && pCurr != pEnd)
                    ++pCurr;
            }
            return *this;
        }

        const EntryType* pCurr;
        const EntryType* pEnd;
    };

    struct Iterator : public ConstIterator
    {
        Iterator() : ConstIterator() {}
        Iterator(EntryType* apCurr, const EntryType* apEnd) : ConstIterator(apCurr, apEnd) {}

        Iterator& operator++()
        {
            ConstIterator::operator++();
            return *this;
        }

        operator ConstIterator&() { return static_cast<ConstIterator&>(*this); }
    };

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

    Iterator FindImpl(const KeyType& aKey)
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        return pEntry ? Iterator(const_cast<EntryType*>(pEntry), pTable ? &pTable[this->uiSize] : 0) : EndImpl();
    }

    bool RemoveImpl(const KeyType& aKey)
    {
        if (this->RemoveAt(pTable, this->Hash(aKey), aKey))
        {
            ++this->uiFree;
            return true;
        }
        return false;
    }

    Iterator BeginImpl()
    {
        EntryType* pEntry = pTable;
        if (pEntry && pEntry->pNext == 0)
        {
            EntryType* pEnd = &pTable[this->uiSize];
            ++pEntry;
            while (pEntry && pEntry != pEnd && pEntry->pNext == 0)
                ++pEntry;
        }
        return Iterator(pEntry, pTable ? &pTable[this->uiSize] : 0);
    }

    Iterator EndImpl()
    {
        EntryType* pEnd = pTable ? &pTable[this->uiSize] : 0;
        return Iterator(pEnd, pEnd);
    }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (class template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }

    typename TTraits::TableType::Iterator Find(const typename TTraits::KeyType& aKey) { return this->FindImpl(aKey); }
    bool Remove(const typename TTraits::KeyType& aKey) { return this->RemoveImpl(aKey); }

    typename TTraits::TableType::Iterator Begin() { return this->BeginImpl(); }
    typename TTraits::TableType::Iterator End() { return this->EndImpl(); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

class NiSwitchNode;
class BSFadeNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class NiCullingProcess;
class NiRTTI;
class BSFixedString;

// src: PDB 1.10.155 (members, the destructor, GetSize, GetAt and its parameter)
template <class T, class TInterface>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (base)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};







// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (base over the shared NiRefObject, virtual slots 2 to 39 with their parameters; the IsNode
// overload pair in descending slot order)
// src: PDB 1.10.155 (base, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

private:
    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (member, GetBit and its parameter)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }

    T Flags;
};

class BSFixedString;

// src: PDB 1.10.155 (base, virtual slots 40 to 57 with their parameters, members m_pkParent, m_uFlags and
// fFadeAmount; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    NiNode* m_pkParent;
    unsigned char unknown030[0xd8];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned char unknown110[0x8];
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char unknown11d[0x3];
};


// src: PDB 1.10.155 (base, virtual slots 58 to 66 with their parameters; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();
    virtual void AttachChild(NiAVObject*, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject>&);
    virtual void DetachChildAt(unsigned int);
    virtual void SetAt(unsigned int, NiAVObject*, NiPointer<NiAVObject>&);
    virtual void SetAt(unsigned int, NiAVObject*);
    virtual void UpdateUpwardPass(NiUpdateData&);

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned char unknown138[0x8];
};


// src: PDB 1.10.155 (class template BSTArrayIterator: member pCurrent, the dereference and increment)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator() : pCurrent(0) {}
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    T* operator->() const { return pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the shared allocator and base: the constructor, the
// destructor, begin, end, operator[], QSize, Swap and Clear)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    void Swap(BSTArray& arOther)
    {
        std::swap(size, arOther.size);
        std::swap(capacity, arOther.capacity);
        std::swap(data, arOther.data);
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

struct LOADED_CELL_DATA
{
    unsigned char unknown000[0x60];
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<BSMultiBoundNode>, BSTDefaultScatterTable> MultiboundRefMap;
    unsigned char unknown090[0x218 - 0x90];
};

// src: PDB 1.10.155 (bases; the size, 0xf0)
class TESObjectCELL
{
public:
    unsigned char unknown000[0xd0];
    LOADED_CELL_DATA* pLoadedData;
    unsigned char unknown0d8[0x18];

    // src: PC_PDB_2019 0x1403b30f0
    NiNode* Get3D() const;

    void AttachMultiBoundNodes();
};

// src: PDB 1.10.155 (bases, members pParentCell and pLoadedData; the size, 0x110)
class TESObjectREFR : public BSHandleRefObject
{
public:
    unsigned char unknown010[0xa8];
    TESObjectCELL* pParentCell;
    unsigned char unknown0c0[0x20];
    TESBoundObject* pObjectReference;
    unsigned char unknown0e8[0x28];

    // src: PC_PDB_2019 0x141b107a0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

// src: PDB 1.10.155 (class BSMultiBoundNode: base; the size, 0x150)
class BSMultiBoundNode : public NiNode
{
public:
    unsigned char unknown140[0x10];

    NiPointer<class BSMultiBound> spMultiBound;
    int CullingMode;
    float fLastAccumTime;
};


// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (member, Lock and Unlock): a private stand-in because the shared header declares
// only the lock word; the bodies are the engine's spinlock form (the compare-exchange loop with the
// safe sleep, and the fenced exchange on release)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&uiLock), 0);
    }

    unsigned int uiLock;
};

namespace BSJobs
{
    // src: PC_PDB_2019 0x141b503d0
    class JobList
    {
    public:
        void AddJob(void (*apFunc)(void*), void* apData, const char* apName);
    };
}

struct BSTObjectArenaHeapAlloc;

template <class T, class Alloc, unsigned int Count>
class BSTObjectArena
{
public:
    ~BSTObjectArena();
};

namespace
{

class QueuedAttachData;

// src: PDB 1.10.155 (members)
class QueuedNodeAttaches
{
public:
    const NiPointer<NiNode> spParentNode;
    void (*pAttachFunc)(TESObjectREFR&, NiNode*, bool);
    BSTObjectArena<QueuedAttachData, BSTObjectArenaHeapAlloc, 128> ChildrenToAttach;

    // src: PC_PDB_2019 0x1403e3dd0
    void UnqueueAttach(TESObjectREFR& arChildRef);
};

// src: PDB 1.10.155 (base, members; the size, 0x58)
class QueuedCellAttachManager
{
public:
    unsigned char unknown000[0x8];
    BSTArray<std::unique_ptr<QueuedNodeAttaches>, BSTArrayHeapAllocator> QueuedAttaches;
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int, BSTDefaultScatterTable> QueuedReferenceMap;
    BSNonReentrantSpinLock DataLock;
    unsigned char unknown054[0x4];

    bool DispatchToJobs(void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool), BSJobs::JobList& arJobList);

private:
    // src: PC_PDB_2019 0x1403e4660
    void ClearImpl();
    // src: PC_PDB_2019 0x1403e4b40
    static void RunCellAttachJob(void* apData);
};

}


// src: PC_PDB_2019 0x1403e41e0
bool QueuedCellAttachManager::DispatchToJobs(void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool), BSJobs::JobList& arJobList)
{
    BSTArray<std::unique_ptr<QueuedNodeAttaches>, BSTArrayHeapAllocator> localQueue;
    {
        BSAutoLock<BSNonReentrantSpinLock> guard(DataLock); // Q14: the scoped lock guard, kept for the bytes (the PDB lists no such local)
        QueuedAttaches.Swap(localQueue);
        ClearImpl();
    }

    bool bDispatched = localQueue.QSize() != 0; // Q14: whether any job was dispatched, kept for the bytes (the PDB lists no such local)
    BSTArrayIterator<std::unique_ptr<QueuedNodeAttaches> >& iter = localQueue.begin();
    BSTArrayIterator<std::unique_ptr<QueuedNodeAttaches> > iterEnd = localQueue.end();
    for (; iter != iterEnd; ++iter)
    {
        (*iter)->pAttachFunc = apPerformAttachFunc;
        arJobList.AddJob(&QueuedCellAttachManager::RunCellAttachJob, iter->release(), 0);
    }
    return bDispatched;
}
}   // namespace f4m_1403e41e0

// @f4 0x1403e43b0
// `anonymous namespace'::QueuedCellAttachManager::PerformAttaches   tesobjectcell_reference.cpp:503
namespace f4m_1403e43c0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1403e43c0 (function name); src: PDB 1.10.155 (class, member, method and parameter names, layouts)

class TESObjectREFR;
class NiNode;
class HandleManager;

// src: PDB 1.10.155 (class template: the array, its iterator, the destructor and Clear as the game's own copies have them)
struct BSTArrayIteratorBase
{
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase
{
public:
    BSTArrayIterator() : pCurrent(0) {}
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}
    T& operator*() const { return *pCurrent; }
    T* operator->() const { return pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T* pCurrent;
};

template <class T, class TAllocator>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator() : pCurrent(0) {}
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    const T& operator*() const { return *pCurrent; }
    const T* operator->() const { return pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T* pCurrent;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: the constructor, the destructor, begin, end,
// operator[], Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()));
    }
    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size);
    }
    BSTArrayConstIterator<T, TAllocator> begin() const
    {
        return BSTArrayConstIterator<T, TAllocator>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T, TAllocator> end() const
    {
        return BSTArrayConstIterator<T, TAllocator>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
    void Swap(BSTArray& arOther)
    {
        unsigned int uiSize = size;
        unsigned int uiOtherSize = arOther.size;
        arOther.size = uiSize;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        unsigned int uiCapacity = this->QAllocSize();
        unsigned int uiOtherCapacity = arOther.QAllocSize();
        arOther.capacity = uiCapacity;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        void* pBuffer = this->QBuffer();
        void* pOtherBuffer = arOther.QBuffer();
        size = uiOtherSize;
        this->capacity = uiOtherCapacity;
        arOther.data = pBuffer;
        this->data = pOtherBuffer;
    }
};

// src: PDB 1.10.155 (class template: the scatter table entry over the handle key and the count value)
template <class KeyType, class T, class KVSPolicy>
struct BSTScatterTableEntry
{
    KeyType key;          // 0x00
    T value;              // 0x04
    void* unknown008;     // 0x08
};

struct BSTScatterTableDefaultKVStorage;

template <class KeyType>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class KeyType, class T, class KVSPolicy, class HashPolicy, class EntryAllocator, unsigned int Count>
struct BSTScatterTableTraits
{
    uint8_t unknown000[0x8]; // 0x00
};

template <class Traits>
class BSTScatterTableKernel : public Traits
{
public:
    // The scatter kernel's no-op functor (src: PDB 1.10.155); the shared map names no copy, so it is called
    // under its placeholder.
    static void BSTScatterTableKernel_NoOpFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >&,
                              const unsigned int&);

    unsigned int unknown008;    // 0x08
    unsigned int uiSize;        // 0x0c
    unsigned int uiFree;        // 0x10
    unsigned int uiLastFree;    // 0x14
    uint8_t unknown018[0x10];   // 0x18
    BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int,
                         BSTScatterTableDefaultKVStorage>* pTerminator; // 0x28
};

template <class Traits>
class BSTScatterTableBase : protected BSTScatterTableKernel<Traits>
{
protected:
    ~BSTScatterTableBase();
};

template <class KeyType, class T, class KVSPolicy, template <class> class HashPolicy,
          template <class> class EntryAllocator, unsigned int Count>
class BSTScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<KeyType, T, KVSPolicy, HashPolicy<KeyType>,
                                                       EntryAllocator<BSTScatterTableEntry<KeyType, T, KVSPolicy> >, Count> >
{
};

template <class KeyType, class T>
class BSTDefaultScatterTable : public BSTScatterTable<KeyType, T, BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

template <class KeyType, class T, class Policy>
struct BSTHashMapTraits
{
};

template <class Traits>
class BSTHashMapBase;

template <class KeyType, class T, class Policy>
class BSTHashMapBase<BSTHashMapTraits<KeyType, T, Policy> > : public BSTHashMapTraits<KeyType, T, Policy>, private Policy
{
};

template <class KeyType, class T, template <class, class> class Policy>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<KeyType, T, Policy<KeyType, T> > >
{
};

// src: PDB 1.10.155 (smart pointer over a reference-counted object; the queued node's first member, at offset 0)
template <class TObject>
class NiPointer
{
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    TObject* m_pObject; // 0x00
};

// src: PDB 1.10.155 (class: the non-reentrant spin lock, its member at offset 0)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) != 0)
        {
            if (uiSpins < 0x2710)
            {
                ++uiSpins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&uiLock), 0);
    }

    unsigned int uiLock; // 0x00
};

// Inline operator delete over the engine's memory manager, as the game's own copy (0x140003110) has it; the
// unique_ptr release in the queue drain reaches it.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (class template: the arena over the queued attach data; its destructor is the game's)
struct BSTObjectArenaHeapAlloc
{
};

namespace
{
class QueuedAttachData;
}

template <class T, class Allocator, unsigned int Count>
class BSTObjectArena
{
public:
    struct Page;
    ~BSTObjectArena();

    Page* pHead;        // 0x00
    Page** ppTail;      // 0x08
    Page* pCurr;        // 0x10
    Page* pAvail;       // 0x18
    char* pCurrAddPos;  // 0x20
    char* pCurrHeadPos; // 0x28
    unsigned int Size;  // 0x30
    unsigned int unknown034;
};

namespace
{
// src: PDB 1.10.155 (class, members)
class QueuedNodeAttaches
{
public:
    void PerformAttaches() const;

    NiPointer<NiRefObject> unknown000;                          // 0x00
    void (*pAttachFunc)(TESObjectREFR&, NiNode*, bool); // 0x08
    BSTObjectArena<QueuedAttachData, BSTObjectArenaHeapAlloc, 128> ChildrenToAttach; // 0x10
};

// src: PDB 1.10.155 (the traits, the static-buffer policy's Destroy, the singleton base with its policy as its private
// base, QInstancePtr and KillSDM, the singleton with KillSDM)
template <class T, class Op>
struct BSTSDMTraits
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    static void Destroy(T* apPtr) { apPtr->~T(); }
};

template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : public BSTSDMTraits<T, Op>, private Op
{
    static void KillSDM();
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > >
{
    static void KillSDM();
};

// src: PDB 1.10.155 (base, members)
class QueuedCellAttachManager : public BSTSingletonSDM<QueuedCellAttachManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void PerformAttaches(void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool));

    BSTArray<std::unique_ptr<QueuedNodeAttaches>, BSTArrayHeapAllocator> QueuedAttaches; // 0x08
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int, BSTDefaultScatterTable> QueuedReferenceMap; // 0x20
    BSNonReentrantSpinLock DataLock; // 0x50
};
}

void QueuedCellAttachManager::PerformAttaches(void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool))
{
    bool bHadWork = false; // Q14: holds whether the swapped queue had work, kept for the bytes (the PDB lists no such local)
    do
    {
        BSTArray<std::unique_ptr<QueuedNodeAttaches>, BSTArrayHeapAllocator> localQueue;
        {
            BSAutoLock<BSNonReentrantSpinLock> lock(DataLock); // Q14: scoped lock guard for the swap and clear, kept for the bytes (the PDB lists no such local)

            localQueue.Swap(QueuedAttaches);
            QueuedAttaches.Clear(true);

            typedef BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >,
                unsigned int, BSTScatterTableDefaultKVStorage,
                BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >,
                BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int,
                                             BSTScatterTableDefaultKVStorage> >, 8> > KernelType;
            KernelType* pKernel = reinterpret_cast<KernelType*>(&QueuedReferenceMap);
            if (pKernel->pTerminator)
            {
                BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int,
                                     BSTScatterTableDefaultKVStorage>* pEntry =
                    reinterpret_cast<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int,
                                                          BSTScatterTableDefaultKVStorage>*>(pKernel->pTerminator);
                unsigned int uiRemaining = pKernel->uiSize;
                while (uiRemaining--)
                {
                    if (pEntry->unknown008)
                    {
                        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > key;
                        key.iBits = pEntry->key.iBits;
                        KernelType::BSTScatterTableKernel_NoOpFunctor(key, pEntry->value);
                        pEntry->unknown008 = 0;
                    }
                    ++pEntry;
                }
            }
            else
            {
                pKernel->uiSize = 0;
            }
            pKernel->uiFree = pKernel->uiSize;
            pKernel->uiLastFree = pKernel->uiSize;
        }

        bHadWork = localQueue.size != 0;

        for (auto& queuedNode : localQueue)
        {
            queuedNode->pAttachFunc = apPerformAttachFunc;
            queuedNode->PerformAttaches();
        }
    } while (bHadWork);
}
}   // namespace f4m_1403e43c0

// @f4 0x1403e4d50
// <lambda_35d787848a093e942668eb13e44efbab>::operator()   tesobjectcell_reference.cpp:2143
namespace f4m_1403e4d60 {
// Set while this thread already holds the physics world's lock.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class hkVector4f;

class hknpBSWorld {
public:
    void hknpBSWorld_markForWrite();  // markForWrite
    void hknpBSWorld_unmarkForWrite();  // unmarkForWrite
    void hknpBSWorld_unmarkForRead();  // unmarkForRead
};

class bhkNPCollisionObject {
public:
    bool IsBodyStaticOrKeyframed() const;
    bool IsBodyStatic() const;
    hknpBSWorld* bhkNPCollisionObject_GetWorld();  // AccessWorld
    bool SetVelocity(const hkVector4f& arLinear, const hkVector4f& arAngular);

    uint8_t objectData[0x18];
    uint16_t usFlags;
};

// The zero vector.
extern const hkVector4f DAT_143828470;

// Holds a read or write lock on a physics world.
struct bhkWorldLock {
    enum Mode { kRead, kWrite, kNone };

    bhkWorldLock(hknpBSWorld* apWorld) : pWorld(apWorld), eMode(kWrite)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (pWorld)
                pWorld->hknpBSWorld_markForWrite();
        } else {
            pWorld = 0;
            eMode = kNone;
        }
    }
    ~bhkWorldLock() { Release(); }

    void Release()
    {
        if (pWorld) {
            if (eMode == kRead)
                pWorld->hknpBSWorld_unmarkForRead();
            else
                pWorld->hknpBSWorld_unmarkForWrite();
        }
    }

    bhkWorldLock& operator=(bhkWorldLock&& arOther)
    {
        if (pWorld != arOther.pWorld) {
            if (pWorld) {
                Release();
                pWorld = 0;
                eMode = kNone;
            }
            pWorld = arOther.pWorld;
            eMode = arOther.eMode;
            arOther.pWorld = 0;
        }
        return *this;
    }

    hknpBSWorld* pWorld;
    Mode eMode;
};

enum BSEventNotifyControl { kContinue, kStop };

// Stops a keyframed body, locking its world for writing unless it is the world already locked (a cell-reference lambda).
struct StopKeyframedBody {
    BSEventNotifyControl lambda_35d78784_op_call(bhkNPCollisionObject* apObject) const;

    bhkWorldLock* pLock;
    hknpBSWorld* pLockedWorld;
};

// src: PC_PDB_2019 0x1403e4d60 (lambda in TESObjectCELL_Reference.cpp)
BSEventNotifyControl StopKeyframedBody::lambda_35d78784_op_call(bhkNPCollisionObject* apObject) const
{
    if (apObject && apObject->IsBodyStaticOrKeyframed() && !apObject->IsBodyStatic()) {
        if (pLockedWorld != apObject->bhkNPCollisionObject_GetWorld())
            *pLock = bhkWorldLock(apObject->bhkNPCollisionObject_GetWorld());
        apObject->usFlags |= 0x40;
        apObject->SetVelocity(DAT_143828470, DAT_143828470);
    }
    return kContinue;
}
}   // namespace f4m_1403e4d60

// @f4 0x1403e5280
// <lambda_0655501c8aed3d3d4b90103adca46176>::operator()   niobjectnet.h:131
namespace f4m_1403e5290 {
// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern const BSFixedString NodeChildLockTag;   // the extra data's name

class NiObject
{
public:
    virtual ~NiObject();
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    long m_uiRefCount;
};

class NiExtraData : public NiObject
{
public:
    NiExtraData();
    // NiExtraData::SetName
    void NiExtraData_SetName(const BSFixedString& arName);
    void* m_kName;
};

namespace
{
class BSChildLockExtra : public NiExtraData
{
public:
    BSChildLockExtra() { NiExtraData_SetName(NodeChildLockTag); }
    virtual ~BSChildLockExtra();
    InitializedSpinLock kLock;      // +0x18
};
}

// src: PC_PDB_2019 0x1403e5290 (creates the extra data that carries a child lock)
NiExtraData* lambda_0655501c_op_call()
{
    return new BSChildLockExtra;
}
}   // namespace f4m_1403e5290

// @f4 0x1403e5ab0
// NiExtraDataContainer::GetOrCreate<<lambda_0655501c8aed3d3d4b90103adca46176> >   niextradata.h:166
namespace f4m_1403e5ac0 {
class BSReadWriteLock
{
public:
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct SortedEntryList
{
    void** entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t count;
    uint32_t unk14;
    BSReadWriteLock lock;
};

int NiExtraDataContainer_FindIndex(SortedEntryList* list, void* key);
void BSTArray_Add_3(SortedEntryList* list, void* entry);
void NiExtraDataContainer_CheckLargeSize(SortedEntryList* list);
void* lambda_0655501c_op_call(void* data);

void* NiExtraDataContainer_GetOrCreate(SortedEntryList* list, void* key, void* data)
{
    BSAutoWriteLock guard(&list->lock);
    void* entry;
    int index = NiExtraDataContainer_FindIndex(list, key);
    if (index >= 0)
    {
        entry = list->entries[(uint32_t)index];
    }
    else
    {
        entry = lambda_0655501c_op_call(data);
        if (entry)
        {
            BSTArray_Add_3(list, entry);
            NiExtraDataContainer_CheckLargeSize(list);
        }
    }
    return entry;
}
}   // namespace f4m_1403e5ac0

// @f4 0x1403e7700
// `anonymous namespace'::QueuedCellAttachManager::~QueuedCellAttachManager
namespace f4m_1403e7710 {
class TESObjectREFR;

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class H>
class BSPointerHandle {
public:
    uint32_t value;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

struct BSTScatterTableDefaultKVStorage {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase {
protected:
    ~BSTScatterTableBase();
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        RefHandle,
        uint32_t,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<RefHandle>,
        BSTScatterTableHeapAllocator<
            BSTScatterTableEntry<RefHandle, uint32_t, BSTScatterTableDefaultKVStorage>
        >,
        8
    >
> MapBase;

struct Map : public MapBase {
    ~Map() {}
};

extern "C" void BSTArray_Clear(void*, bool);
extern "C" void BSTArrayHeapAllocator_dtor(void*);
extern "C" void BSTArrayBase_dtor(void*);

extern uint64_t DAT_1459d6e70;

struct ArrWrap {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    ~ArrWrap() {
        BSTArray_Clear(this, true);
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&alloc);
    }
};

struct SingletonBase {
    ~SingletonBase() {
        DAT_1459d6e70 = 0;
    }
};

struct RefTracker : public SingletonBase {
    uint64_t pad00;
    ArrWrap arr;
    uint8_t pad20[8];
    Map map;

    ~RefTracker();
};

RefTracker::~RefTracker() {}
}   // namespace f4m_1403e7710

// @f4 0x1403e8970
// BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::QueuedCellAttachManager>::Destroy   bstsingleton.h:225
namespace f4m_1403e8980 {
class TESObjectREFR;

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class H>
class BSPointerHandle {
public:
    uint32_t value;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

struct BSTScatterTableDefaultKVStorage {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase {
protected:
    ~BSTScatterTableBase();
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        RefHandle,
        uint32_t,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<RefHandle>,
        BSTScatterTableHeapAllocator<
            BSTScatterTableEntry<RefHandle, uint32_t, BSTScatterTableDefaultKVStorage>
        >,
        8
    >
> MapBase;

struct Map : public MapBase {
    ~Map() {}
};

extern "C" void BSTArray_Clear(void*, bool);
extern "C" void BSTArrayHeapAllocator_dtor(void*);
extern "C" void BSTArrayBase_dtor(void*);

extern uint64_t DAT_1459d6e70;

struct ArrWrap {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    ~ArrWrap() {
        BSTArray_Clear(this, true);
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&alloc);
    }
};

struct SingletonBase {
    ~SingletonBase() {
        DAT_1459d6e70 = 0;
    }
};

struct RefTracker2 : public SingletonBase {
    uint64_t pad00;
    ArrWrap arr;
    uint8_t pad20[8];
    Map map;

    ~RefTracker2();
};

RefTracker2::~RefTracker2() {}
}   // namespace f4m_1403e8980

// @f4 0x1403e92a0
// `anonymous namespace'::QueuedNodeAttaches::PerformAttaches   tesobjectcell_reference.cpp:315
namespace f4m_1403e92b0 {
class NiAVObject;
class NiNode;
class NiTimeController;
class NiCollisionObject;
class NiExtraDataContainer;
template <class T> class NiTNewInterface;

// src: PC_PDB_2019 (m_pObject and the pointer operations)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 layouts
class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

template <class Storage, class Owner>
class NiTFlags
{
public:
    Storage uiUnknown00; // meaning unknown
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T, class Allocator>
class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int uiMaxSize);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

// The shared header omits this virtual table.
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void UnknownVirtual4A();
    virtual void UnknownVirtual4B();
    virtual void UnknownVirtual4C();
    virtual void UnknownVirtual4D();
    virtual void UnknownVirtual4E();
    virtual void UnknownVirtual4F();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual51();
    virtual void UnknownVirtual52();
    virtual void UnknownVirtual53();
    virtual void UnknownVirtual54();
    virtual void UnknownVirtual55();
    virtual void UnknownVirtual56();
    virtual void UnknownVirtual57();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual59();
    virtual void UnknownVirtual5A();
    virtual void UnknownVirtual5B();
    virtual void UnknownVirtual5C();
    virtual void UnknownVirtual5D();
    virtual void UnknownVirtual5E();
    virtual void UnknownVirtual5F();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual61();
    virtual void UnknownVirtual62();
    virtual void UnknownVirtual63();
    virtual void UnknownVirtual64();
    virtual void UnknownVirtual65();
    virtual void UnknownVirtual66();
    virtual void UnknownVirtual67();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual69();
    virtual void UnknownVirtual6A();
    virtual void UnknownVirtual6B();
    virtual void UnknownVirtual6C();
    virtual void UnknownVirtual6D();
    virtual void UnknownVirtual6E();
    virtual void UnknownVirtual6F();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual71();
    virtual void UnknownVirtual72();
    virtual void UnknownVirtual73();
    virtual void UnknownVirtual74();
    virtual void UnknownVirtual75();
    virtual void UnknownVirtual76();
    virtual void UnknownVirtual77();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual79();
    virtual void UnknownVirtual7A();
    virtual void UnknownVirtual7B();
    virtual void UnknownVirtual7C();
    virtual void UnknownVirtual7D();
    virtual void UnknownVirtual7E();
    virtual void UnknownVirtual7F();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual81();
    virtual void UnknownVirtual82();
    virtual void UnknownVirtual83();
    virtual void UnknownVirtual84();
    virtual void UnknownVirtual85();
    virtual void UnknownVirtual86();
    virtual void UnknownVirtual87();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual89();
    virtual void UnknownVirtual8A();
    virtual void UnknownVirtual8B();
    virtual NiAVObject* Get3D() const;
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x03e00000;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x04000000) || (rEntry.uiBits & 0x03e00000) != uiAge ||
                (aspObject->NiRefObject::GetRefCount() >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject.getPtr() != 0;
    }
};

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
};

extern BSFixedString NodeChildLockTag;

struct BSTObjectArenaHeapAlloc {};

// src: PC_PDB_2019 (arena member names from its other instantiations)
template <class T, class Allocator, unsigned int Count>
class BSTObjectArena : private Allocator
{
public:
    struct Page
    {
        char cUnknown00[sizeof(T) * Count]; // meaning unknown, used here as arena entry storage
        Page* pUnknown400; // meaning unknown
    };
    struct Iterator
    {
        T* pUnknown00; // meaning unknown
        Page* pUnknown08; // meaning unknown
        Iterator(T* apCurrPos, Page* apCurrPage) : pUnknown00(apCurrPos), pUnknown08(apCurrPage) {}
        T* operator->() const { return pUnknown00; }
        Iterator& operator++()
        {
            ++pUnknown00;
            if (pUnknown00 >= reinterpret_cast<T*>(&pUnknown08->pUnknown400))
            {
                pUnknown08 = pUnknown08->pUnknown400;
                if (pUnknown08)
                    pUnknown00 = reinterpret_cast<T*>(pUnknown08->cUnknown00);
            }
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pUnknown00 != arOther.pUnknown00; }
    };

    // src: PC_PDB_2019 0x1403eaed0
    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? Iterator(end().pUnknown00, 0) // Q14: Preserve the two iterator temporaries.
                                           : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        T* pPos = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr && pPos >= reinterpret_cast<T*>(&pCurr->pUnknown400) && pCurr->pUnknown400)
            pPos = reinterpret_cast<T*>(pCurr->pUnknown400->cUnknown00);
        return Iterator(pPos, pCurr);
    }

    Page* pHead;        // 0x00
    Page** ppTail;      // 0x08
    Page* pCurr;        // 0x10
    Page* pAvail;       // 0x18
    char* pCurrAddPos;  // 0x20
    char* pCurrHeadPos; // 0x28
    unsigned int Size;  // 0x30
};

namespace
{
class BSChildLockExtra : public NiExtraData
{
public:
    BSSpinLock kUnknown18; // meaning unknown

    class AutoLock
    {
    public:
        explicit AutoLock(NiNode& node) : pUnknown00(0) // src: PC_PDB_2019 0x1403e71d0
        {
            if (static_cast<unsigned char>(node.m_uFlags.uiUnknown00 >> 47) & 1) // Q14: Narrow after shifting to produce the byte test.
            {
                pUnknown00 = static_cast<BSChildLockExtra*>(node.GetExtraData(NodeChildLockTag));
                if (pUnknown00)
                    pUnknown00->kUnknown18.Lock();
            }
        }

        ~AutoLock()
        {
            if (pUnknown00)
                pUnknown00->kUnknown18.Unlock();
        }

    private:
        BSChildLockExtra* pUnknown00; // meaning unknown
    };
};

class QueuedAttachData
{
public:
    mutable BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hUnknown00; // meaning unknown
    bool bUnknown04; // meaning unknown


    // src: PC_PDB_2019 0x1403e9220
    void PerformAttach(const NiPointer<NiNode>& aspParent,
                       void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool)) const
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spChildRef(
            hUnknown00);
        if (spChildRef.getPtr() && spChildRef->Get3D() != 0)
        {
            apPerformAttachFunc(*spChildRef.getPtr(), aspParent.getPtr(), bUnknown04);
        }
    }
};

class QueuedNodeAttaches
{
public:
    void PerformAttaches() const;

    NiPointer<NiNode> spUnknown00; // meaning unknown
    void (*pUnknown08)(TESObjectREFR&, NiNode*, bool); // meaning unknown
    BSTObjectArena<QueuedAttachData, BSTObjectArenaHeapAlloc, 128> kUnknown10; // meaning unknown
};
}

// src: PC_PDB_2019 0x1403e92b0
void QueuedNodeAttaches::PerformAttaches() const
{
    if (spUnknown00.getPtr() &&
        static_cast<unsigned int>(spUnknown00->m_kChildren.m_usMaxSize) - spUnknown00->m_kChildren.m_usESize < kUnknown10.Size)
    {
        BSChildLockExtra::AutoLock lock(*spUnknown00.getPtr());
        spUnknown00->m_kChildren.SetSize(static_cast<unsigned int>(spUnknown00->m_kChildren.m_usGrowBy) +
                                        spUnknown00->m_kChildren.m_usESize + kUnknown10.Size);
    }

    BSTObjectArena<QueuedAttachData, BSTObjectArenaHeapAlloc, 128>::Iterator iter = kUnknown10.begin();
    BSTObjectArena<QueuedAttachData, BSTObjectArenaHeapAlloc, 128>::Iterator iterEnd = kUnknown10.end();
    for (; iter != iterEnd; ++iter)
    {
        iter->PerformAttach(spUnknown00, pUnknown08);
    }
}
}   // namespace f4m_1403e92b0
