#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include "BaseFormComponent.h"
#include "Setting.h"

// @f4 0x14080cbb0
// BGSSynchronizedAnimationInstance::AddCharactersToScene   bgssynchronizedanimationmanager.cpp:960
namespace f4m_14080cbc0 {
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class BSAnimationGraphManager {
public:
  struct Methods {
    void (*destroy)(BSAnimationGraphManager *, unsigned);
  } *methods;
  long refs;
  void Release() {
    if (!_InterlockedDecrement(&refs))
      methods->destroy(this, 1);
  }
};
class AnimationGraphHolder {
public:
  struct Methods {
    void *other[4];
    bool (*getManager)(AnimationGraphHolder *, BSAnimationGraphManager *&);
  } *methods;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char eventSinks[24];
  AnimationGraphHolder graphHolder;
};
class CFilter {
public:
  unsigned uiFilter;
};
class bhkNPCollisionObject {
public:
  struct Methods {
    void *other[48];
    void (*setFilter)(bhkNPCollisionObject *, unsigned);
  } *methods;
  CFilter GetCollisionFilterInfo() const;
};
class bhkCharacterController : public bhkNPCollisionObject {};
class Actor : public TESObjectREFR {
public:
  char referenceState[0x134 - 0x50];
  unsigned actorState;
  char actorData[0x43c - 0x138];
  unsigned uiFlags;
  bhkCharacterController *GetCharController() const;
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->Release();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->Release();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &src) { this->iBits = src.iBits; }
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

class hknpBSWorld;
extern hknpBSWorld *bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject *);
extern void hknpBSWorld_markForWrite(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
class WorldLock {
public:
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock() : world(0), mode(None) {}
  WorldLock(hknpBSWorld *p) : world(p), mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  void Release() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
  ~WorldLock() { Release(); }
  void Take(WorldLock &other) {
    if (world != other.world) {
      Release();
      world = other.world;
      mode = other.mode;
      other.world = 0;
    }
  }
};
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  unsigned data[2];
};
struct ReadGuard {
  BSReadWriteLock *lock;
  ReadGuard(BSReadWriteLock &l) : lock(&l) { lock->LockForRead(); }
  ~ReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
struct __declspec(align(16)) CharacterData {
  struct Transform {
    float rotation[3][4], translation[3], scale;
  };
  Transform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
  BSFixedString sEventName;
  ObjectRefHandle hRefr;
  struct : BSTArrayHeapAllocator, BSTArrayBase {
  } DeltaTransformSourceA;
  BSFixedString AnimationName;
  float LastFrameZTranslation, LastFrameZDelta;
  unsigned uiStoredCollisionGroup, CharacterStateType;
  bool bMarkComputed, bLead, bAddedToScene, bRemovedEarly,
      bFlaggedForEarlyRemoval, bForcedTo3rdPerson;
};
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *ptr;
  explicit BSTArrayIterator(T *p) : ptr(p) {}
  T &operator*() const { return *ptr; }
  bool operator!=(const BSTArrayIterator &rhs) const { return ptr != rhs.ptr; }
  BSTArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
};
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSTArrayIterator<T> begin() const {
    T *first = !size ? 0 : static_cast<T *>(data);
    return BSTArrayIterator<T>(first);
  }
  BSTArrayIterator<T> end() const {
    T *last = !size ? 0 : static_cast<T *>(data) + size;
    return BSTArrayIterator<T>(last);
  }
};
class BGSSynchronizedAnimationInstance {
public:
  char ownership[16];
  SceneArray<CharacterData> CurSceneCharactersA;
  char AllSceneCharactersA[24];
  BSReadWriteLock CharacterALock;
  CharacterData *pLeadCharacter;
  char synchronization[0xa0 - 0x50];
  unsigned uiCurrentNumCharactersInScene, uiCharacterUpdated;
  unsigned __int64 uiStartTime;
  bool AddCharactersToScene();
};
struct ChangeRegistrationForTransformDelta {
  BGSSynchronizedAnimationInstance &rSyncScene;
  Actor &rActor;
  bool bRegisterScene;
};
struct VisitGraph {
  ChangeRegistrationForTransformDelta &operation;
};
extern void BSAnimationGraphManager_ForEachAnimationGraph(BSAnimationGraphManager *, VisitGraph &);
extern unsigned __int64 DAT_145b5b6d8;
// src: PC_PDB_2019 0x14080cbc0
bool BGSSynchronizedAnimationInstance::AddCharactersToScene() {
  ReadGuard guard(CharacterALock);
  WorldLock currentWorld;
  pLeadCharacter = static_cast<CharacterData *>(CurSceneCharactersA.data);
  uiStartTime = DAT_145b5b6d8;
  uiCurrentNumCharactersInScene = CurSceneCharactersA.size;
  for (CharacterData &character : CurSceneCharactersA) {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(character.hRefr, spref);
    Actor *actor =
        spref->cFormType == 0x41 ? static_cast<Actor *>(spref.m_pObject) : 0;
    if (actor) {
      actor->uiFlags |= 1u << 23;
      {
        ChangeRegistrationForTransformDelta operation = {*this, *actor, true};
        VisitGraph visit = {operation};
        BSAnimationGraphManager *manager = 0;
        if (actor->graphHolder.methods->getManager(&actor->graphHolder,
                                                   manager))
          BSAnimationGraphManager_ForEachAnimationGraph(manager, visit);
        if (manager)
          manager->Release();
      }
      actor->actorState |= 1u << 21;
      if (&character != pLeadCharacter) {
        bhkCharacterController *controller = actor->GetCharController();
        if (controller) {
          {
            WorldLock next(bhkNPCollisionObject_GetWorld(controller));
            currentWorld.Take(next);
          }
          CFilter cfilter = controller->GetCollisionFilterInfo();
          cfilter.uiFilter = (cfilter.uiFilter & 0xffff) |
                             (pLeadCharacter->uiStoredCollisionGroup << 16);
          controller->methods->setFilter(controller, cfilter.uiFilter);
        }
      }
    }
    character.bAddedToScene = true;
  }
  return true;
}
}   // namespace f4m_14080cbc0

// @f4 0x14080ce80
// BGSSynchronizedAnimationInstance::ContainsCharacterRefr   bgssynchronizedanimationmanager.cpp:1044
namespace f4m_14080ce90 {
class HandleManager;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// The engine's intrusive smart pointer.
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
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Looks a handle up; clears the handle and the pointer when the handle is stale. The game compiles this template
    // member out of line in every file that uses it, and the caller depends on its body being visible: the compiler can then see
    // that it keeps no pointer to arSmartPointer, so the caller holds the reference in a register across its calls.
    // The body follows the game's function but is not checked byte for byte here.
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

class Actor;

// A read/write lock.
class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    unsigned int uiWriterThread;   // 0x0
    volatile unsigned int uiLock;  // 0x4
};

// Holds a lock for reading for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// Holds a lock for writing for its scope.
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

class BGSSynchronizedAnimationInstance
{
public:
    // One character taking part in the scene.  src: PC_PDB_2019 (name, 0x150 bytes); field names reasoned
    struct CharacterData
    {
        char cAnimData[0x108];                 // 0x000
        ObjectRefHandle hRefr;                 // 0x108
        char cTimingData[0x142 - 0x10C];       // 0x10C
        bool bInScene;                         // 0x142
        bool bRemoved;                         // 0x143
        bool bNeedsRevert;                     // 0x144
        char cPad145[0x150 - 0x145];           // 0x145
    };

    // The scene's characters (an array with a 16-byte aligned heap allocator).
    class CharacterArray
    {
    public:
        typedef BSTArrayIterator<CharacterData> iterator;
        iterator begin() { return iterator(uiSize == 0 ? 0 : pData); }
        iterator end() { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

        CharacterData* pData;      // 0x00
        unsigned int uiCapacity;   // 0x08
        unsigned int uiPad0C;      // 0x0C
        unsigned int uiSize;       // 0x10
    };

    bool ContainsCharacterRefr(ObjectRefHandle ahRefr, bool abRemoveFromScene);
    void RevertActorForSyncAnim(Actor& arActor);

    void* pTransformDeltaSinkVtable;         // 0x00 BSTEventSink<BSTransformDeltaEvent>
    unsigned int uiRefCount;                 // 0x08 BSIntrusiveRefCounted
    CharacterArray CurSceneCharactersA;      // 0x10
    char cAllSceneCharactersA[0x18];         // 0x28
    BSReadWriteLock CharacterALock;          // 0x40
};

// src: PC_PDB_2019 0x14080ce90
// Whether the reference is one of the scene's characters; with abRemoveFromScene the character is marked removed and an
// actor's animation state is reverted.
bool BGSSynchronizedAnimationInstance::ContainsCharacterRefr(ObjectRefHandle ahRefr, bool abRemoveFromScene)
{
    bool bFound = false;
    Actor* pActorToRevert = 0;
    {
        BSAutoReadLock kLock(&CharacterALock);
        for (CharacterArray::iterator it = CurSceneCharactersA.begin(), itEnd = CurSceneCharactersA.end(); it != itEnd; ++it)
        {
            bFound = it->bInScene && it->hRefr == ahRefr;
            if (bFound)
            {
                if (abRemoveFromScene)
                {
                    NiPointer<TESObjectREFR> sprefr;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(it->hRefr, sprefr);
                    if (sprefr && sprefr->cFormType == 0x41)
                        pActorToRevert = reinterpret_cast<Actor*>(sprefr.m_pObject);
                    it->bRemoved = true;
                    it->bNeedsRevert = true;
                }
                break;
            }
        }
    }
    if (pActorToRevert)
    {
        BSAutoWriteLock kLock(&CharacterALock);
        RevertActorForSyncAnim(*pActorToRevert);
    }
    return bFound;
}
}   // namespace f4m_14080ce90

// @f4 0x14080cff0
// BGSSynchronizedAnimationInstance::GetCharacters   bgssynchronizedanimationmanager.cpp:1089
namespace f4m_14080d000 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class TESObjectREFR;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14080d000Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14080d000Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(pBuffer) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void AddUnique(const T& item)
    {
        if (GetItemIndex(item) == (uint32_t)-1) {
            Add(item);
        }
    }
};

// A handle into the object handle table.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& other) const { return iHandle == other.iHandle; }

    uint32_t iHandle;
};

// A typed handle.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Unknown14080d000Handle;

// A reader-writer lock.  src: PC_PDB_2019 BSReadWriteLock
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// Locks a BSReadWriteLock for reading.  src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSReadLockPolicy>)
template <class T>
struct BSReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// One character of a synchronized animation.  src: PC_PDB_2019 BGSSynchronizedAnimationInstance::CharacterData
struct Unknown14080d000CharacterData {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t sEventName;
    Unknown14080d000Handle hRefr;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t AnimationName;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
};

// A position in the character array.
class Unknown14080d000Iterator {
public:
    explicit Unknown14080d000Iterator(Unknown14080d000CharacterData* item) : item(item) {}
    Unknown14080d000CharacterData& operator*() const { return *item; }
    Unknown14080d000Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown14080d000Iterator& other) const { return item != other.item; }

    Unknown14080d000CharacterData* item;
};

// The characters of a scene, on the aligned heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown14080d000CharacterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown14080d000Iterator begin() const
    {
        Unknown14080d000CharacterData* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown14080d000CharacterData*>(data);
        }
        return Unknown14080d000Iterator(first);
    }
    Unknown14080d000Iterator end() const
    {
        Unknown14080d000CharacterData* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown14080d000CharacterData*>(data) + size;
        }
        return Unknown14080d000Iterator(last);
    }
};

// A running synchronized animation.  src: PC_PDB_2019 BGSSynchronizedAnimationInstance
class BGSSynchronizedAnimationInstance {
public:
    virtual ~BGSSynchronizedAnimationInstance();

    void GetCharacters(BSScrapArray<Unknown14080d000Handle>& arCharacterArray) const;

    uint32_t refCount;
    Unknown14080d000CharacterArray CurSceneCharactersA;
    uint64_t AllSceneCharactersA;
    uint64_t unk30;
    uint64_t unk38;
    mutable BSReadWriteLock CharacterALock;
};

// src: PC_PDB_2019 0x14080d000
// Adds the handle of every character of the scene to arCharacterArray, each once.
void BGSSynchronizedAnimationInstance::GetCharacters(BSScrapArray<Unknown14080d000Handle>& arCharacterArray) const
{
    BSAutoLock<BSReadWriteLock, BSReadLockPolicy> guard(CharacterALock);
    for (auto& character : CurSceneCharactersA) {
        Unknown14080d000Handle hRefr = character.hRefr;
        if (arCharacterArray.GetItemIndex(hRefr) == (uint32_t)-1) {
            arCharacterArray.Add(hRefr);
        }
    }
}
}   // namespace f4m_14080d000

// @f4 0x14080d140
// BGSSynchronizedAnimationInstance::PrintDebugText   bgssynchronizedanimationmanager.cpp:1012
namespace f4m_14080d150 {
class __declspec(align(16)) NiPoint4 {
public:
  float x, y, z, w;
};
struct NiTransform {
  NiPoint4 rotation[3];
  NiPoint3 translate;
  float scale;
};
class IDebugText {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void Print(int aiColumn, int aiType, const char *apFormat, ...);
};
struct HandleBase {
  virtual ~HandleBase();
  virtual void DeleteThis();
  long count;
  void release() {
    long remaining = _InterlockedDecrement(&count);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  HandleBase handle;
  const char *GetBaseFullName() const;
};
struct RefPtr {
  TESObjectREFR *ref;
  RefPtr() : ref(0) {}
  ~RefPtr() {
    if (ref)
      ref->handle.release();
  }
};
extern int BSsprintf(char *apDest, unsigned __int64 auiSize, char const *apFormat, ...);
extern bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned &aHandle, TESObjectREFR *&spSmartPointerOut);
extern const char DAT_142d05af8[];
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const {
    if (!size)
      return 0;
    return entries();
  }
  T *end() const {
    if (!size)
      return 0;
    return entries() + size;
  }
};
struct CharacterData {
  NiTransform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
  const char *sEventName;
  unsigned hRefr;
  char DeltaTransformSourceA[24];
  char remainingState[40];
};
class BGSSynchronizedAnimationInstance {
public:
  char eventSinkAndRefCount[16];
  SceneArray<CharacterData> CurSceneCharactersA;
  char AllSceneCharactersA[24];
  char CharacterALock[8];
  CharacterData *pLeadCharacter;
  NiTransform LeadOffsetMS;
  float fSceneLocalTimeOffset;
  float fTotalSyncTime;
  unsigned uiFramesSinceProcessed;
  unsigned uiNumCharactersInScene;
  unsigned uiCurrentNumCharactersInScene;
  void PrintDebugText(IDebugText &arText) const;
};
// src: PC_PDB_2019 0x14080d150
void BGSSynchronizedAnimationInstance::PrintDebugText(IDebugText &arText) const {
  if (CurSceneCharactersA.size) {
    char pdebugTxtA[260];
    BSsprintf(pdebugTxtA, 260, DAT_142d05af8, uiCurrentNumCharactersInScene,
              uiNumCharactersInScene);
    arText.Print(0, 1, pdebugTxtA);
    arText.Print(0, 1, "Sync Actor Info:");
    arText.Print(0, 1, "---------------------------------------");
    for (CharacterData *it = CurSceneCharactersA.begin(),
                       *end = CurSceneCharactersA.end();
         it != end; ++it) {
      TESObjectREFR *resolved = 0;
      BSPointerHandleManagerInterface_GetSmartPointer(it->hRefr, resolved);
      RefPtr owner;
      owner.ref = resolved;
      TESObjectREFR *spref = owner.ref;
      if (spref) {
        char markDiffStr[260];
        BSsprintf(markDiffStr, 260, "(At Mark)");
        BSsprintf(pdebugTxtA, 260, "%s %s",
                  spref->GetBaseFullName() ? spref->GetBaseFullName()
                                               : "No Reference Name",
                  markDiffStr);
        arText.Print(0, 1, pdebugTxtA);
      }
    }
  }
}
}   // namespace f4m_14080d150

// @f4 0x14080d300
// BGSSynchronizedAnimationInstance::LoadGame   bgssynchronizedanimationmanager.cpp:1162
namespace f4m_14080d310 {
class BSFixedString
{
public:
    BSFixedString(const char* a_string);
    ~BSFixedString();

    void* data;
};

struct RefHandle
{
    RefHandle();

    uint32_t handle;
};

class TESObjectREFR : public TESForm
{
public:
    virtual ~TESObjectREFR();

    RefHandle TESObjectREFR_GetHandle();
};

struct Entry
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint32_t unk140;
    uint8_t unk144;
    uint8_t loaded;
    uint16_t unk146;
    uint64_t unk148;
};

void BGSLoadGameBuffer_LoadDataEndian(void* a_stream, void* a_dest, uint32_t a_size, uint32_t a_count);
bool BGSLoadGameBuffer_LoadFormID(void* a_stream, uint32_t* a_formID);
void BGSLoadGameBuffer_LoadStringA(void* a_stream, char* a_buffer);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

struct EntryArray
{
    void BSTArray_Clear(bool a_free);

    Entry* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
    uint32_t unk14;
};

struct ExtraArray
{
    void BSTSmallArrayHeapAllocatorCore_Deallocate();

    void* GetData() { return (capacity & 0x80000000) ? &data : data; }

    void Clear()
    {
        if (GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate();
            size = 0;
        }
    }

    uint32_t capacity;
    uint32_t unk04;
    void* data;
    uint32_t size;
    uint32_t unk14;
};

class LoadedRefList
{
public:
    void BGSSynchronizedAnimationInstance_LoadGame(void* a_stream);

    bool BGSSynchronizedAnimationInstance_AddCharacter(const RefHandle& a_ref, const BSFixedString& a_name);
    void BGSSynchronizedAnimationInstance_AddCharactersToScene();
    void BGSSynchronizedAnimationInstance_Revert();

    uint64_t unk00;
    uint64_t unk08;
    EntryArray entries;
    ExtraArray extra;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t savedCount;
    uint32_t loadedCount;
};

void LoadedRefList::BGSSynchronizedAnimationInstance_LoadGame(void* a_stream)
{
    BGSLoadGameBuffer_LoadDataEndian(a_stream, &unk90, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(a_stream, &loadedCount, 4, 4);
    entries.BSTArray_Clear(true);
    extra.Clear();

    uint32_t count;
    BGSLoadGameBuffer_LoadDataEndian(a_stream, &count, 4, 4);
    savedCount = count;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(a_stream, &formID);
        TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(formID));
        char name[260];
        BGSLoadGameBuffer_LoadStringA(a_stream, name);
        bool added = true;
        if (ref) {
            added = BGSSynchronizedAnimationInstance_AddCharacter(ref->TESObjectREFR_GetHandle(), BSFixedString(name));
        }
        uint8_t loaded = 0;
        BGSLoadGameBuffer_LoadDataEndian(a_stream, &loaded, 1, 1);
        if (added && entries.size) {
            entries.data[entries.size - 1].loaded = loaded;
        }
    }

    loadedCount = entries.size;
    if (loadedCount == savedCount) {
        BGSSynchronizedAnimationInstance_AddCharactersToScene();
    } else {
        BGSSynchronizedAnimationInstance_Revert();
    }

    for (uint32_t i = 0; i < count; ++i) {
        uint32_t skipped;
        BGSLoadGameBuffer_LoadDataEndian(a_stream, &skipped, 4, 4);
    }
}
}   // namespace f4m_14080d310

// @f4 0x14080e440
// BGSSynchronizedAnimationInstance::GetAnimTransformForCharacter   bgssynchronizedanimationmanager.cpp:1380
namespace f4m_14080e450 {
class BSFixedString {
public:
  unsigned int QLength() const throw();
  const char *pString;
};

class NiMatrix3 {
public:
  float entry[3][4];
};
class NiQuaternion {
public:
  float w, x, y, z;
  void ToRotation(NiMatrix3 &rot) const throw();
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  void MakeIdentity() throw();
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
};
class BSTEventSinkBase {
public:
  virtual ~BSTEventSinkBase();
  void *sinkData[2];
};

class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  volatile long refCount;
};
template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() throw() : ptr(0) {}
  ~BSTSmartPointer() throw() {
    T *object = ptr;
    if (object) {
      if (_InterlockedDecrement(&object->refCount) == 0)
        delete object;
    }
  }
  operator T *() const throw() { return ptr; }
  T *ptr;
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual void Unk1();
  virtual void Unk2();
  virtual void Unk3();
  virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager> &arspGraphManager) const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkBase, public IAnimationGraphManagerHolder {};
class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned int capacity;
  BSScrapArrayAllocator() throw() : heap(0), data(0), capacity(0) {}
  void Deallocate() throw();
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() { BSTArrayBase_ctor(this); }
  ~BSScrapArray() throw() {
    T *items = static_cast<T *>(data);
    if (items) {
      unsigned int count = size;
      if (count != 0) {
        unsigned long long n = count;
        do {
          items->~T();
          ++items;
          --n;
        } while (n != 0);
      }
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned int i) throw() { return static_cast<T *>(data)[i]; }
};

namespace AnimationSystemUtils {
struct UtilsClipData {
  ~UtilsClipData() throw();
  char clipData[0x18];
  float fLocalTime;
  char pad1c[4];
};
template <class F> struct VisithkbGraphFunctor {
  F &functor;
};
bool SumAnimationDataToTime(const BSScrapArray<UtilsClipData> &arClipData, float afTime, NiPoint3 &arTranslate,
                            NiQuaternion &arRotation) throw();
} // namespace AnimationSystemUtils

namespace {
struct GetAnimTimeFunctor {
  const BSFixedString &animName;
  BSScrapArray<AnimationSystemUtils::UtilsClipData> &clipData;
};
} // namespace

extern void BSAnimationGraphManager_VisitActiveGraph(const BSAnimationGraphManager *self,
                          const AnimationSystemUtils::VisithkbGraphFunctor<GetAnimTimeFunctor> &arFunctorC) throw();

struct CharacterData {
  char pad[0x108];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
  char pad10c[0x128 - 0x10c];
  BSFixedString strAnimName;
};

class BGSSynchronizedAnimationInstance {
public:
  bool GetAnimTransformForCharacter(CharacterData *apCharData, NiTransform &arAnimTransform, float &afAnimTime) const;
};

// src: PC_PDB_2019 0x14080e450
bool BGSSynchronizedAnimationInstance::GetAnimTransformForCharacter(CharacterData *apCharData,
                                                                     NiTransform &arAnimTransform,
                                                                     float &afAnimTime) const {
  bool bresult = false;
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(apCharData->hRef, spref);
  if (spref) {
    Actor *pactor = spref->cFormType == 0x41 ? static_cast<Actor *>(spref.m_pObject) : 0;
    if (pactor) {
      BSScrapArray<AnimationSystemUtils::UtilsClipData> allClipData;
      BSTSmartPointer<BSAnimationGraphManager> spgraphManager;
      pactor->GetAnimationGraphManagerImpl(spgraphManager);
      if (spgraphManager) {
        GetAnimTimeFunctor getTimeFunc = {apCharData->strAnimName, allClipData};
        AnimationSystemUtils::VisithkbGraphFunctor<GetAnimTimeFunctor> myhkbVisitor = {getTimeFunc};
        BSAnimationGraphManager_VisitActiveGraph(spgraphManager, myhkbVisitor);
        if (allClipData.size == 1 && apCharData->strAnimName.QLength()) {
          NiQuaternion animTotalRotationQ;
          AnimationSystemUtils::SumAnimationDataToTime(allClipData, allClipData[0].fLocalTime,
                                                       arAnimTransform.m_Translate, animTotalRotationQ);
          animTotalRotationQ.ToRotation(arAnimTransform.m_Rotate);
          arAnimTransform.m_fScale = 1.0f;
          afAnimTime = allClipData[0].fLocalTime;
          bresult = true;
        } else {
          arAnimTransform.MakeIdentity();
        }
      }
    }
  }
  return bresult;
}
}   // namespace f4m_14080e450

// @f4 0x14080e610
// BGSSynchronizedAnimationInstance::UpdateCurrentWorldSpacePosition   bgssynchronizedanimationmanager.cpp:1415
namespace f4m_14080e620 {
// src: PC_PDB_2019 0x14080e620

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arString);
    const char* QString() const;
    unsigned int QLength() const;
    void* pData;
};

struct ClipGen {
    char pad00[0x28];
    BSFixedString kAnimName;
};

class NiPoint4 {
public:
    float x, y, z, w;
    NiPoint4& operator=(const NiPoint4& o) { float fW = o.w; float fZ = o.z; float fY = o.y; float fX = o.x; x = fX; y = fY; z = fZ; w = fW; return *this; }
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform {
public:
    NiTransform operator*(const NiTransform& arXform) const;
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    unsigned int uiRefCount;
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESFormBase {
public:
    virtual ~TESFormBase();
    char pad08[0x18];
};

class TESObjectREFR : public TESFormBase, public BSHandleRefObject {
public:
    void GetTransform(NiTransform& arTransform) const;
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B> class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

template <unsigned int N> class BSStaticStringT {
public:
    BSStaticStringT() : pString(0), sLen(0), sMaxLen(0) {}
    const char* c_str() const { return pString ? pString : ""; }
    char cBuffer[N];
    const char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};


namespace FilePathUtilities {
    bool SplitPath(const char* apPath, BSStaticStringT<260>& arPath, BSStaticStringT<260>& arFilename);
}

namespace AnimationSystemUtils {
    struct UtilsClipData {
        UtilsClipData();
        ~UtilsClipData();
        void* p0;
        ClipGen* pClip;
        void* p10;
        void* p18;
    };
    bool GetClipInfoFromEvent(const TESObjectREFR& arRef, const BSFixedString& arEvent, UtilsClipData& arData);
}

struct __declspec(align(16)) CharacterData {
    char pad00[0x80];
    NiTransform kWorldTransform;     // 0x80
    NiTransform kOffset;             // 0xc0
    BSFixedString kEvent;            // 0x100
    BSPointerHandle<TESObjectREFR> kHandle;  // 0x108
    char pad10c[0x128 - 0x10c];
    BSFixedString kClipName;         // 0x128
    char pad130[0x150 - 0x130];
};

template <class T> class BSTArray {
public:
    T* begin() { if (!uiSize) return 0; return pData; }
    T* end() { if (!uiSize) return 0; return pData + uiSize; }
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad14;
    unsigned int uiSize;
};

class BGSSynchronizedAnimationInstance {
public:
    void UpdateCurrentWorldSpacePosition();
    void* vtbl;
    unsigned int uiRefCount;
    BSTArray<CharacterData> CurSceneCharactersA;
};

void BGSSynchronizedAnimationInstance::UpdateCurrentWorldSpacePosition()
{
    for (CharacterData* p = CurSceneCharactersA.begin(), *e = CurSceneCharactersA.end(); p != e; ++p) {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(p->kHandle, spref);
        if (spref) {
            if (p->kClipName.QLength() == 0) {
                AnimationSystemUtils::UtilsClipData clipData;
                if (AnimationSystemUtils::GetClipInfoFromEvent(*spref, p->kEvent, clipData)) {
                    BSStaticStringT<260> path;
                    BSStaticStringT<260> filename;
                    FilePathUtilities::SplitPath(clipData.pClip->kAnimName.QString(), path, filename);
                    p->kClipName = BSFixedString(filename.c_str());
                }
            }
            spref->GetTransform(p->kWorldTransform);
            p->kWorldTransform = p->kWorldTransform * p->kOffset;
        }
    }
}
}   // namespace f4m_14080e620

// @f4 0x14080f820
// BGSSynchronizedAnimationInstance::SetTransformDeltaSource   bgssynchronizedanimationmanager.cpp:1239
namespace f4m_14080f830 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();
    unsigned uiWriterThread;
    volatile unsigned uiLockCount;
};
template<class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};
template<class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

template<class T> class BSTArrayIterator {
public:
    BSTArrayIterator(T* p) : pEntry(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pEntry(other.pEntry) {}
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return pEntry != other.pEntry; }
    T* operator->() const { return pEntry; }
    T* pEntry;
};
template<unsigned N> class BSTSmallArrayHeapAllocator {
public:
    unsigned uiCapacity;
    union { void* pHeapBuffer; char cLocalBuffer[N]; }; // inline storage for N bytes of elements
};
template<class T, class A = BSTArrayHeapAllocator> class BSTArray : public A, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    void push_back(const T& item) {
        BSTArrayAllocatorFunctor<A> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(item);
    }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

class BSTransformDeltaEvent;
template<class T> class BSTEventSource;
template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };
class BSIntrusiveRefCounted { public: unsigned int uiRefCount; };
class __declspec(align(16)) NiPoint4 { public: float x, y, z, w; };
class NiMatrix3 { public: NiPoint4 m_pEntry[3]; };
class NiTransform { public: NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };

template<int IndexBits, int AgeBits> class BSUntypedPointerHandle { public: unsigned uiHandle; };
class TESObjectREFR;
template<class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR> RefrHandle;

class CFilter { public: uint16_t sCollisionLayer; uint16_t sGroup; };
class hknpCharacterState { public: enum hknpCharacterStateType { kUnknown }; };
class hknpCharacterContext { public: hknpCharacterState::hknpCharacterStateType getState() const; };
class bhkNPCollisionObject { public: CFilter GetCollisionFilterInfo() const; };
class bhkCharacterController : public bhkNPCollisionObject {
public:
    uint64_t uiUnknown08[84]; // layout of the leading members unknown
    hknpCharacterContext context;
    uint64_t uiUnknown2A8[11]; // layout unknown
    uint32_t uiUnknown300;
    uint32_t uiUnknown304;
};
class TESObjectREFR { public: RefrHandle GetHandle(); };
class Actor : public TESObjectREFR { public: bhkCharacterController* GetCharController() const; };

struct CharacterData {
    NiTransform uiUnknown00, uiUnknown40, uiUnknown80, uiUnknownC0; // meaning unknown
    BSFixedString uiUnknown100; // meaning unknown
    RefrHandle hRefr;
    BSTArray<BSTEventSource<BSTransformDeltaEvent>*> Sources;
    BSFixedString uiUnknown128; // meaning unknown
    unsigned uiUnknown130, uiUnknown134, uiCollisionFilterInfo, uiCharacterState, uiUnknown140; // meaning unknown
};
class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>, public BSIntrusiveRefCounted {
public:
    typedef BSTArray<CharacterData, BSTArrayHeapAllocator> CharacterArray;
    void SetTransformDeltaSource(Actor& arActor, BSTEventSource<BSTransformDeltaEvent>* apSource);
    BSTArray<CharacterData, BSTArrayHeapAllocator> CurSceneCharactersA;
    BSTArray<unsigned, BSTSmallArrayHeapAllocator<8> > AllSceneCharactersA;
    BSReadWriteLock CharacterALock;
};

// src: PC_PDB_2019 0x14080f830
void BGSSynchronizedAnimationInstance::SetTransformDeltaSource(Actor& arActor, BSTEventSource<BSTransformDeltaEvent>* apSource)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(CharacterALock);
    for (CharacterArray::iterator it = CurSceneCharactersA.begin(), end = CurSceneCharactersA.end(); it != end; ++it) {
        if (arActor.GetHandle().uiHandle == it->hRefr.uiHandle) {
            it->Sources.push_back(apSource);
            bhkCharacterController* pController = arActor.GetCharController();
            if (pController) {
                it->uiCollisionFilterInfo = pController->GetCollisionFilterInfo().sGroup;
                it->uiCharacterState = pController->context.getState();
                pController->uiUnknown300 &= 0xF9FFFFFF;
                pController->uiUnknown304 = 6;
            }
            break;
        }
    }
}
}   // namespace f4m_14080f830

// @f4 0x1408102a0
// BGSSynchronizedAnimationInstance::ProcessEvent   bgssynchronizedanimationmanager.cpp:1264
namespace f4m_1408102b0 {
class __declspec(align(16)) NiPoint4 {
public:
  float x, y, z, w;
  void Set(float vx, float vy, float vz, float vw) {
    x = vx;
    y = vy;
    z = vz;
    w = vw;
  }
  NiPoint4 &operator=(const NiPoint4 &r) {
    Set(r.x, r.y, r.z, r.w);
    return *this;
  }
};
struct NiTransform {
  NiPoint4 rotation[3];
  NiPoint3 translate;
  float scale;
};
class BSTransformDeltaEvent {
public:
  NiTransform delta;
};
template <class T> class BSTEventSource;
enum BSEventNotifyControl { Continue, Stop };
class BSReadWriteLock {
public:
  unsigned writer, state;
};
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
class ReadGuard {
  BSReadWriteLock *lock;

public:
  ReadGuard(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForRead(lock); }
  ~ReadGuard() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};
class AIProcess;
struct HandleBase {
  virtual ~HandleBase();
  virtual void DeleteThis();
  long count;
  void release() {
    long remaining = _InterlockedDecrement(&count);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  char formData[0x1a];
  unsigned char formType;
  HandleBase handle;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x30];
  AIProcess *currentProcess;
};
struct RefPtr {
  TESObjectREFR *ref;
  RefPtr() : ref(0) {}
  ~RefPtr() {
    if (ref)
      ref->handle.release();
  }
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_2(unsigned &, TESObjectREFR *&);
extern void AIProcess_SetAnimationGraphDelta(AIProcess *, const NiPoint3 &, float);
extern float DAT_145b5b6d0;
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const {
    if (!size)
      return 0;
    return entries();
  }
  T *end() const {
    if (!size)
      return 0;
    return entries() + size;
  }
  bool Contains(T value) const {
    for (unsigned i = 0; i < size; ++i)
      if (entries()[i] == value)
        return true;
    return false;
  }
};
struct CharacterData {
  NiTransform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
  const char *sEventName;
  unsigned hRefr;
  SceneArray<BSTEventSource<BSTransformDeltaEvent> *> DeltaTransformSourceA;
  char remainingState[40];
};
class BGSSynchronizedAnimationInstance {
public:
  char eventSinkAndRefCount[8];
  SceneArray<CharacterData> CurSceneCharactersA;
  char AllSceneCharactersA[24];
  BSReadWriteLock CharacterALock;
  char timingAndSceneState[104];
  long uiProcessEventsLockCount;

private:
  virtual BSEventNotifyControl
  ProcessEvent(const BSTransformDeltaEvent &,
               BSTEventSource<BSTransformDeltaEvent> *);
};
extern void BGSSynchronizedAnimationInstance_MoveActors(BGSSynchronizedAnimationInstance *);
// src: PC_PDB_2019 0x1408102b0
BSEventNotifyControl BGSSynchronizedAnimationInstance::ProcessEvent(
    const BSTransformDeltaEvent &arEvt,
    BSTEventSource<BSTransformDeltaEvent> *apSource) {
  bool moveActors = false;
  {
    ReadGuard guard(CharacterALock);
    CharacterData *current = CurSceneCharactersA.begin();
    CharacterData *end = CurSceneCharactersA.end();
    for (; current != end; ++current) {
      CharacterData &character = *current;
      if (character.DeltaTransformSourceA.Contains(apSource)) {
        character.UpdateDelta = arEvt.delta;
        if (static_cast<unsigned>(_InterlockedIncrement(
                &uiProcessEventsLockCount)) == CurSceneCharactersA.size)
          moveActors = true;
        TESObjectREFR *resolved = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_2(character.hRefr, resolved);
        RefPtr owner;
        owner.ref = resolved;
        TESObjectREFR *spref = owner.ref;
        if (spref) {
          Actor *actor =
              spref->formType == 65 ? static_cast<Actor *>(spref) : 0;
          if (actor && actor->currentProcess)
            AIProcess_SetAnimationGraphDelta(actor->currentProcess, arEvt.delta.translate,
                          DAT_145b5b6d0);
        }
      }
    }
  }
  if (moveActors)
    BGSSynchronizedAnimationInstance_MoveActors(this);
  return Continue;
}
}   // namespace f4m_1408102b0

// @f4 0x1408104f0
// BGSSynchronizedAnimationManager::BGSSynchronizedAnimationManager   bgssynchronizedanimationmanager.cpp:1760
namespace f4m_140810500 {
class BGSSynchronizedAnimationManager;
extern BGSSynchronizedAnimationManager* DAT_1459d7608;
template<class T>class BSTSingletonSDMOpStaticBuffer {};
template<class T,class Buffer>class BSTSDMTraits {public:typedef T value_type;};
template<class Traits>class BSTSingletonSDMBase:public Traits,public BSTSingletonSDMOpStaticBuffer<typename Traits::value_type> {};
template<class T,template<class>class Op>class BSTSingletonSDM:public BSTSingletonSDMBase<BSTSDMTraits<T,Op<T> > > {
public:BSTSingletonSDM(){DAT_1459d7608=static_cast<T*>(this);}
};
struct AnimationDataSetupEvent;struct AnimationDataCleanupEvent;
template<class E>class BSTEventSink {public:virtual ~BSTEventSink();};
template<class E>class BSTEventSource {
public:unsigned char eventSourceState[88];void RegisterSink(BSTEventSink<E>*);
};
class BSTGlobalEvent {
public:
    class KillSDMEventSource {};
    template<class E>class EventSource {
    public:EventSource(KillSDMEventSource*);unsigned char eventHeader[16];BSTEventSource<E> source;
    };
    unsigned char globalState[16];KillSDMEventSource killSource;
};
template<>class BSTGlobalEvent::EventSource<AnimationDataCleanupEvent> {
public:EventSource(void*);unsigned char eventHeader[16];BSTEventSource<AnimationDataCleanupEvent> source;
};
extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* DAT_1458cec78;
extern BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* DAT_1458cec80;
extern unsigned char DAT_1458cec90[],DAT_1458ced00[];
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
template<class Allocator>class ArrayAllocatorInit:public Allocator {public:ArrayAllocatorInit(){BSTArrayHeapAllocator_ctor(this);}};
class ArrayCountInit:public BSTArrayBase {public:ArrayCountInit(){BSTArrayBase_ctor(this);}};
template<class T,class Allocator>class BSTArray:public ArrayAllocatorInit<Allocator>,public ArrayCountInit {};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;};
class BGSSynchronizedAnimationInstance;
class BSReadWriteLock {public:unsigned int uiWriterThread;volatile unsigned int uiLock;BSReadWriteLock();};
class InitializedSpinLock:public BSSpinLock {public:InitializedSpinLock(){owningThread=0;lockCount=0;}};
class BGSSynchronizedAnimationManager:public BSTSingletonSDM<BGSSynchronizedAnimationManager,BSTSingletonSDMOpStaticBuffer>,public BSTEventSink<AnimationDataSetupEvent>,public BSTEventSink<AnimationDataCleanupEvent> {
public:
    virtual ~BGSSynchronizedAnimationManager();
    BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance>,BSTArrayHeapAllocator> CurrentSynchAnimA;
    BSReadWriteLock SynchAnimALock;int AtomicSyncLock;InitializedSpinLock InternalsLock;
    BGSSynchronizedAnimationManager();
};
// src: PC_PDB_2019 0x140810500
BGSSynchronizedAnimationManager::BGSSynchronizedAnimationManager() {
    BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* setup=DAT_1458cec78;
    if(!setup) {
        setup=new(DAT_1458cec90)BSTGlobalEvent::EventSource<AnimationDataSetupEvent>(&DAT_1458cec18->killSource);
        DAT_1458cec78=setup;
    }
    setup->source.RegisterSink(this);
    BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* cleanup=DAT_1458cec80;
    if(!cleanup) {
        cleanup=new(DAT_1458ced00)BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>(&DAT_1458cec18->killSource);
        DAT_1458cec80=cleanup;
    }
    cleanup->source.RegisterSink(this);
}
}   // namespace f4m_140810500

// @f4 0x1408105f0
// BGSSynchronizedAnimationManager::~BGSSynchronizedAnimationManager   bgssynchronizedanimationmanager.cpp:1953
namespace f4m_140810600 {
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() {};
};
extern char *DAT_1458cec78, *DAT_1458cec80;
extern void BSTEventSource_UnregisterSink(void *, void *), BSTEventSource_UnregisterSink_2(void *, void *);
extern void BSTArrayBase_dtor(BSTArrayBase *),
    BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
struct Instance {
  virtual ~Instance();
  volatile long refs;
  void Release() {
    if (!_InterlockedDecrement(&refs))
      delete this;
  }
};
struct InstancePtr {
  Instance *ptr;
  void Reset() {
    Instance *old = ptr;
    if (old) {
      ptr = 0;
      old->Release();
    }
  }
  ~InstancePtr() {
    Instance *old = ptr;
    if (old)
      old->Release();
  }
};
struct IteratorBase {
  ~IteratorBase() {}
};
struct ArrayIterator : IteratorBase {
  InstancePtr *p;
  InstancePtr &operator*() const { return *p; }
  bool operator!=(const ArrayIterator &other) const { return p != other.p; }
  void operator++() { ++p; }
  explicit ArrayIterator(InstancePtr *q) : p(q) {}
};
struct Instances : BSTArrayHeapAllocator, BSTArrayBase {
  ArrayIterator begin() {
    InstancePtr *p = 0;
    if (size)
      p = static_cast<InstancePtr *>(data);
    return ArrayIterator(p);
  }
  ArrayIterator end() {
    return ArrayIterator(!size ? 0 : static_cast<InstancePtr *>(data) + size);
  }
  ~Instances() {
    Clear();
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  void Clear() {
    InstancePtr *p = static_cast<InstancePtr *>(data);
    if (p) {
      if (size) {
        size_t n = size;
        do {
          p->~InstancePtr();
          ++p;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
  }
};
extern Instances DeferredSceneRemovalA;
struct SubgraphIdentifier {
  unsigned __int64 value;
};
class SyncData;
extern void BSTScatterTableKernel_NoOpFunctor(const SubgraphIdentifier &, SyncData *const &);
struct SyncEntry {
  SubgraphIdentifier key;
  SyncData *value;
  SyncEntry *next;
};
struct Scene {
  char arena[0x40];
  char table[40];
};
extern void BSTScatterTableBase_dtor(void *), BSTObjectArena_Clear(void *, bool);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *),
    MemoryManager_Deallocate(void *, void *, bool);
inline void freeStorage(void *p) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  MemoryManager_Deallocate(DAT_1438cc980, p, false);
}
struct SceneEntry {
  unsigned __int64 key;
  Scene *value;
  SceneEntry *next;
};
extern unsigned DAT_14374bb7c, DAT_14374bb80, DAT_14374bb84, DAT_14374bbac;
struct FreeSlots {
  unsigned count, index;
};
extern FreeSlots DAT_14374bbb0;
extern SyncEntry *DAT_14374bb98;
extern SceneEntry *DAT_14374bbc8;
class BGSSynchronizedAnimationManager;
extern BGSSynchronizedAnimationManager *DAT_1459d7608;
struct Singleton {
  ~Singleton() { DAT_1459d7608 = 0; }
};
class BGSSynchronizedAnimationManager
    : public Singleton,
      public BSTEventSink<AnimationDataSetupEvent>,
      public BSTEventSink<AnimationDataCleanupEvent> {
public:
  void *singleton;
  Instances CurrentSynchAnimA;
  virtual ~BGSSynchronizedAnimationManager();
};
// src: PC_PDB_2019 0x140810600
BGSSynchronizedAnimationManager::~BGSSynchronizedAnimationManager() {
  if (DAT_1458cec78)
    BSTEventSource_UnregisterSink(DAT_1458cec78 + 16,
                  static_cast<BSTEventSink<AnimationDataSetupEvent> *>(this));
  if (DAT_1458cec80)
    BSTEventSource_UnregisterSink_2(DAT_1458cec80 + 16,
                  static_cast<BSTEventSink<AnimationDataCleanupEvent> *>(this));
  for (auto &p : CurrentSynchAnimA)
    p.Reset();
  CurrentSynchAnimA.Clear();
  DeferredSceneRemovalA.Clear();
  SyncEntry *sync = DAT_14374bb98;
  if (sync) {
    for (unsigned n = DAT_14374bb7c; n; ++sync) {
      --n;
      if (sync->next) {
        BSTScatterTableKernel_NoOpFunctor(sync->key, sync->value);
        sync->next = 0;
      }
    }
  } else
    DAT_14374bb7c = 0;
  DAT_14374bb80 = DAT_14374bb7c;
  DAT_14374bb84 = DAT_14374bb7c;
  SceneEntry *entry = DAT_14374bbc8;
  if (entry) {
    for (unsigned n = DAT_14374bbac; n; ++entry) {
      --n;
      if (entry->next) {
        Scene *scene = entry->value;
        if (scene) {
          BSTScatterTableBase_dtor(scene->table);
          BSTObjectArena_Clear(scene, true);
          freeStorage(scene);
        }
        entry->next = 0;
      }
    }
    freeStorage(DAT_14374bbc8);
    DAT_14374bbc8 = 0;
  }
  DAT_14374bbac = 0;
  DAT_14374bbb0.count = DAT_14374bbb0.index = 0;
}
}   // namespace f4m_140810600

// @f4 0x1408108f0
// BGSSynchronizedAnimationManager::CreateSynchronizedAnimationInstance   bgssynchronizedanimationmanager.cpp:1970
namespace f4m_140810900 {
// src: PC_PDB_2019 0x140810900
extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void*MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
inline void*operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(n,0,false);}
class BSReadWriteLock{public:unsigned owner,state;void LockForWrite();void UnlockWrite();void Lock(){LockForWrite();}void Unlock(){UnlockWrite();}};
class BGSSynchronizedAnimationInstance{public:virtual void Destroy(unsigned);long refs;unsigned fieldc;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8; BGSSynchronizedAnimationInstance(unsigned);};
struct BSTSmartPointerIntrusiveRefCount{};template<class T,class P>class BSTSmartPointer{public:T*p;BSTSmartPointer(const BSTSmartPointer&other):p(other.p){if(other.p)_InterlockedIncrement(&other.p->refs);}BSTSmartPointer&operator=(T*next){T*old=p;if(next!=old){if(next)_InterlockedIncrement(&next->refs);p=next;if(old&&_InterlockedDecrement(&old->refs)==0)old->Destroy(1);}return*this;}};
typedef BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>InstancePtr;
struct ArrayStorage:BSTArrayHeapAllocator,BSTArrayBase{};
class BGSSynchronizedAnimationManager{public:void*f0;void*f8;void*f10;ArrayStorage CurrentSynchAnimA;BSReadWriteLock SynchAnimALock;void CreateSynchronizedAnimationInstance(InstancePtr&,unsigned);};
void BGSSynchronizedAnimationManager::CreateSynchronizedAnimationInstance(InstancePtr&arspAnimationInstance,unsigned auiNumCharactersInScene){BSAutoLock<BSReadWriteLock>guard(SynchAnimALock);arspAnimationInstance=new BGSSynchronizedAnimationInstance(auiNumCharactersInScene);ArrayStorage&array=CurrentSynchAnimA;BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>allocator(&array);unsigned index=array.AddUninitialized(allocator,array.capacity,sizeof(InstancePtr));if(index!=~0u){InstancePtr*slot=(InstancePtr*)array.data+index;if(slot)new(slot)InstancePtr(arspAnimationInstance);}}
}   // namespace f4m_140810900

// @f4 0x140811480
// BGSSynchronizedAnimationManager::ProcessesScenes   bgssynchronizedanimationmanager.cpp:2151
namespace f4m_140811490 {
struct BSReadWriteLock
{
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140811490
{
    explicit BSAutoWriteLock_140811490(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock_140811490() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class RefCounted_140811490
{
public:
    virtual ~RefCounted_140811490();
    volatile long refCount;     // 0x08
};

struct Predicate_140811490
{
    Predicate_140811490() throw() {}
};

void BSTArray_ConditionalRemove(void* apArray, const Predicate_140811490& apPredicate, int aiFlags);

extern BSTArrayHeapAllocator DeferredSceneRemovalA;
extern uint32_t DAT_145a588c8;

struct BGSSynchronizedAnimationManager
{
    void ProcessesScenes();

    char pad00[0x18];
    char CurrentSynchAnimA[0x18];       // 0x18
    BSReadWriteLock SynchAnimALock;     // 0x30
};

// src: PC_PDB_2019 0x140811490
void BGSSynchronizedAnimationManager::ProcessesScenes()
{
    BSAutoWriteLock_140811490 guard(&SynchAnimALock);
    BSTArray_ConditionalRemove(CurrentSynchAnimA, Predicate_140811490(), 0);
    RefCounted_140811490** it = (RefCounted_140811490**)DeferredSceneRemovalA.data;
    if (it)
    {
        if (DAT_145a588c8)
        {
            uint64_t n = DAT_145a588c8;
            do
            {
                RefCounted_140811490* p = *it;
                if (p && _InterlockedDecrement(&p->refCount) == 0)
                    delete p;
                ++it;
                --n;
            } while (n);
        }
        DeferredSceneRemovalA.Deallocate();
        DAT_145a588c8 = 0;
    }
}
}   // namespace f4m_140811490

// @f4 0x140811530
// BGSSynchronizedAnimationManager::IsSynchronizedEvent   bgssynchronizedanimationmanager.cpp:2222
namespace f4m_140811540 {
class BSFixedString
{
public:
    ~BSFixedString();

private:
    const char* value;
};

struct SubgraphIdentifier
{
    uint64_t value;
};

struct BGSBehaviorRootData
{
    BSFixedString behavior;
    BSFixedString root;
    SubgraphIdentifier identifier;
    bool hasDependencies;
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

// The common array header leaves the out-of-line base lifecycle and reserve undeclared.
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);
extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
    unsigned int count, unsigned int elementSize);

template <class T> class BSScrapArray : private BSScrapArrayAllocator, private BSTArrayBase
{
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }

    ~BSScrapArray()
    {
        if (data) {
            if (size) {
                T* items = static_cast<T*>(data);
                size_t count = size;
                do {
                    items->~T();
                    ++items;
                } while (--count);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    bool InitialReserve(unsigned int count)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        return BSTArrayBase_InitialReserve(this, allocator, count, sizeof(T));
    }

    unsigned int GetSize() const { return size; }
    const T* GetData() const { return static_cast<const T*>(data); }
};

static_assert(sizeof(BGSBehaviorRootData) == 0x20, "Behavior root layout");
static_assert(sizeof(BSScrapArray<BGSBehaviorRootData>) == 0x20, "Scrap array layout");

class TESObjectREFR
{
public:
    bool GetBehaviorRootData(bool firstPerson, BSScrapArray<BGSBehaviorRootData>& roots) const
    {
        return vtable->getBehaviorRootData(this, firstPerson, roots);
    }

private:
    struct PrimaryVTable
    {
        void (*otherMethods[0x4b8 / sizeof(void*)])();
        bool (*getBehaviorRootData)(const TESObjectREFR*, bool, BSScrapArray<BGSBehaviorRootData>&);
    };
    const PrimaryVTable* vtable;
};

extern "C" __declspec(thread) unsigned int etMemContextS;

enum MemoryContext { kSynchronizedAnimationContext = 0x73 };

class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS = previous;
    }

private:
    unsigned int previous;
};

bool IsSyncEvent(const SubgraphIdentifier& identifier, const BSFixedString& event);

class BGSSynchronizedAnimationManager
{
public:
    bool IsSynchronizedEvent(TESObjectREFR* reference, const BSFixedString& event);
};

// src: PC_PDB_2019 0x140811540
bool BGSSynchronizedAnimationManager::IsSynchronizedEvent(TESObjectREFR* reference, const BSFixedString& event)
{
    ScopedMemoryContext context(kSynchronizedAnimationContext);
    bool synchronized = false;
    if (reference) {
        BSScrapArray<BGSBehaviorRootData> roots;
        roots.InitialReserve(5);
        reference->GetBehaviorRootData(false, roots);
        for (unsigned int i = 0; i < roots.GetSize() && !synchronized; ++i) {
            const BGSBehaviorRootData* data = roots.GetData();
            const SubgraphIdentifier BGSBehaviorRootData::* member = &BGSBehaviorRootData::identifier;
            synchronized = IsSyncEvent(data[i].*member, event);
        }
    }
    return synchronized;
}
}   // namespace f4m_140811540

// @f4 0x140811680
// BGSSynchronizedAnimationManager::FindSceneCharacters   bgssynchronizedanimationmanager.cpp:2351
namespace f4m_140811690 {
// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>)
template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BGSSynchronizedAnimationInstance;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};
	class const_iterator {
	public:
		const_iterator(const T* ap) : p(ap) {}
		const T& operator*() const { return *p; }
		const T* operator->() const { return p; }
		const_iterator& operator++() { ++p; return *this; }
		bool operator!=(const const_iterator& o) const { return p != o.p; }
		const T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
	const_iterator begin() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data); }
	const_iterator end() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data + QSize()); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
	void GetCharacters(BSScrapArray<BSPointerHandle<TESObjectREFR> >& arCharacters) const;
};

template <class T, class P> class BSTSingletonSDM { char pad[8]; };
struct BSTSingletonSDMOpStaticBuffer;
template <class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	bool FindSceneCharacters(BSPointerHandle<TESObjectREFR> ahRef, BSScrapArray<BSPointerHandle<TESObjectREFR> >& arCharacters) const;

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811690
bool BGSSynchronizedAnimationManager::FindSceneCharacters(BSPointerHandle<TESObjectREFR> ahRef, BSScrapArray<BSPointerHandle<TESObjectREFR> >& arCharacters) const
{
	bool bFound = false;
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(ahRef, false)) {
			(*pIter)->GetCharacters(arCharacters);
			bFound = true;
			break;
		}
	}
	return bFound;
}
}   // namespace f4m_140811690

// @f4 0x140811740
// BGSSynchronizedAnimationManager::PrintDebugText   bgssynchronizedanimationmanager.cpp:2373
namespace f4m_140811750 {
// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>)
template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }
	bool operator!=(const BSUntypedPointerHandle& arOther) const { return iHandle != arOther.iHandle; }

	uint32_t iHandle;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;   // the invalid handle

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle() : H(BSUntypedPointerHandle_hNull) {}
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BGSSynchronizedAnimationInstance;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }
	operator T*() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};
	class const_iterator {
	public:
		const_iterator(const T* ap) : p(ap) {}
		const T& operator*() const { return *p; }
		const T* operator->() const { return p; }
		const_iterator& operator++() { ++p; return *this; }
		bool operator!=(const const_iterator& o) const { return p != o.p; }
		const T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
	const_iterator begin() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data); }
	const_iterator end() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data + QSize()); }
};

// src: PC_PDB_2019 (class IDebugText, 8 bytes: vtable only). Only the slot used here (+0x30) is known;
// the other slots are stand-ins.
class IDebugText
{
public:
	virtual ~IDebugText();
	virtual void Unk_08();
	virtual void Unk_10();
	virtual void Unk_18();
	virtual void Unk_20();
	virtual void Unk_28();
	virtual void PrintLine(int aiIndent, int aiLines, const char* apFormat, ...);   // 30 (printf-style)
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
	void PrintDebugText(IDebugText& arText) const;
};


template <class T, class P> class BSTSingletonSDM { char pad[8]; };
struct BSTSingletonSDMOpStaticBuffer;
template <class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	bool IsReferenceInSynchronizedScene(BSPointerHandle<TESObjectREFR> ahRef) const;
	void PrintDebugText(IDebugText& arText, BSPointerHandle<TESObjectREFR> ahRef) const;

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811750
void BGSSynchronizedAnimationManager::PrintDebugText(IDebugText& arText, BSPointerHandle<TESObjectREFR> ahRef) const
{
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	if (!CurrentSynchAnimA.IsEmpty() && (ahRef == BSUntypedPointerHandle_hNull || IsReferenceInSynchronizedScene(ahRef))) {
		BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pIter = CurrentSynchAnimA.begin();
		BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pEnd = CurrentSynchAnimA.end();
		for (; pIter != pEnd; ++pIter) {
			if (ahRef == BSUntypedPointerHandle_hNull || (*pIter)->ContainsCharacterRefr(ahRef, false)) {
				(*pIter)->PrintDebugText(arText);
				arText.PrintLine(0, 1, "");
			}
		}
	} else {
		arText.PrintLine(0, 1, "No Synchronized Animations currently active!");
	}
}
}   // namespace f4m_140811750

// @f4 0x140811910
// BGSSynchronizedAnimationManager::PlayerSwitchedBehaviorGraphs   bgssynchronizedanimationmanager.cpp:2307
namespace f4m_140811920 {
// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>)
template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class TESObjectREFR
{
public:
	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
	bool PlayerSwitchedBehaviorGraphs(Actor& arPlayer);
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
};

template <class T, class P> class BSTSingletonSDM { char pad[8]; };
struct BSTSingletonSDMOpStaticBuffer;
template <class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	bool PlayerSwitchedBehaviorGraphs(Actor& arPlayer);

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811920
bool BGSSynchronizedAnimationManager::PlayerSwitchedBehaviorGraphs(Actor& arPlayer)
{
	bool bResult = false;
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(arPlayer.GetHandle(), false)) {
			bResult = (*pIter)->PlayerSwitchedBehaviorGraphs(arPlayer);
			break;
		}
	}
	return bResult;
}
}   // namespace f4m_140811920

// @f4 0x1408119d0
// BGSSynchronizedAnimationManager::FlagActorForEarlyExit   bgssynchronizedanimationmanager.cpp:2324
namespace f4m_1408119e0 {
// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>)
template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class TESObjectREFR
{
public:
	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};


struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
};

// One synchronized character of an instance (0x150 bytes): only its reference handle and early-exit flag are known.
struct SyncAnimCharacter_1408119e0
{
	char pad000[0x108];
	BSPointerHandle<TESObjectREFR> hRef;   // 0x108
	char pad10C[0x38];
	bool bEarlyExit;                        // 0x144 (name guessed)
	char pad145[0xB];
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);

	char pad00[0x10];
	BSTArray<SyncAnimCharacter_1408119e0> CharactersA;   // 0x10
};

template <class T, class P> class BSTSingletonSDM { char pad[8]; };
struct BSTSingletonSDMOpStaticBuffer;
template <class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	void FlagActorForEarlyExit(Actor& arActor);

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x1408119e0
void BGSSynchronizedAnimationManager::FlagActorForEarlyExit(Actor& arActor)
{
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(arActor.GetHandle(), false)) {
			BSTArray<SyncAnimCharacter_1408119e0>& rCharacters = (*pIter)->CharactersA;
			BSTArray<SyncAnimCharacter_1408119e0>::iterator pCharIter = rCharacters.begin();
			BSTArray<SyncAnimCharacter_1408119e0>::iterator pCharEnd = rCharacters.end();
			for (; pCharIter != pCharEnd; ++pCharIter) {
				if (arActor.GetHandle() == pCharIter->hRef) {
					pCharIter->bEarlyExit = true;
					break;
				}
			}
		}
	}
}
}   // namespace f4m_1408119e0

// @f4 0x140811e40
// BGSSynchronizedAnimationManager::DisableSynchronizationForReference   bgssynchronizedanimationmanager.cpp:2467
namespace f4m_140811e50 {
// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForWrite();
	void UnlockWrite();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy>)
template <class T>
struct BSAutoLockWriteLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForWrite(); }
	static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
};

template <class T, class P> class BSTSingletonSDM { char pad[8]; };
struct BSTSingletonSDMOpStaticBuffer;
template <class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	bool DisableSynchronizationForReference(BSPointerHandle<TESObjectREFR> ahRef);

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811e50
bool BGSSynchronizedAnimationManager::DisableSynchronizationForReference(BSPointerHandle<TESObjectREFR> ahRef)
{
	bool bFound = false;
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(ahRef, true)) {
			bFound = true;
			break;
		}
	}
	return bFound;
}
}   // namespace f4m_140811e50

// @f4 0x140811ef0
// BGSSynchronizedAnimationManager::GetLeadForSceneContaining   bgssynchronizedanimationmanager.cpp:2416
namespace f4m_140811f00 {
// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>)
template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }
	bool operator!=(const BSUntypedPointerHandle& arOther) const { return iHandle != arOther.iHandle; }

	uint32_t iHandle;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;   // the invalid handle

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle() : H(BSUntypedPointerHandle_hNull) {}
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BGSSynchronizedAnimationInstance;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }
	operator T*() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};
	class const_iterator {
	public:
		const_iterator(const T* ap) : p(ap) {}
		const T& operator*() const { return *p; }
		const T* operator->() const { return p; }
		const_iterator& operator++() { ++p; return *this; }
		bool operator!=(const const_iterator& o) const { return p != o.p; }
		const T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
	const_iterator begin() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data); }
	const_iterator end() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data + QSize()); }
};

// The object the instance's lead pointer refers to: only its reference handle (+0x108) is known.
struct SyncAnimLead_140811f00
{
	char pad00[0x108];
	BSPointerHandle<TESObjectREFR> hRef;   // 0x108
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
	const BSPointerHandle<TESObjectREFR>& GetLead() const
	{
		return pLead ? pLead->hRef : static_cast<const BSPointerHandle<TESObjectREFR>&>(BSUntypedPointerHandle_hNull);
	}

	char pad00[0x48];
	SyncAnimLead_140811f00* pLead;   // 0x48
};

template <class T, class P> class BSTSingletonSDM { char pad[8]; };
struct BSTSingletonSDMOpStaticBuffer;
template <class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	BSPointerHandle<TESObjectREFR> GetLeadForSceneContaining(BSPointerHandle<TESObjectREFR> ahRef) const;

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811f00
BSPointerHandle<TESObjectREFR> BGSSynchronizedAnimationManager::GetLeadForSceneContaining(BSPointerHandle<TESObjectREFR> ahRef) const
{
	BSPointerHandle<TESObjectREFR> hLead;
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if (*pIter && (*pIter)->ContainsCharacterRefr(ahRef, false)) {
			hLead = (*pIter)->GetLead();
			if (hLead != BSUntypedPointerHandle_hNull) {
				break;
			}
		}
	}
	return hLead;
}
}   // namespace f4m_140811f00

// @f4 0x140812270
// BGSSynchronizedAnimationManager::SaveGame   bgssynchronizedanimationmanager.cpp:2487
namespace f4m_140812280 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveDataEndian(const void* apData, unsigned int auiLength, unsigned int auiSize, unsigned int auiVersion);
    void SaveData(const unsigned int* apValues, unsigned int auiLength, unsigned int auiVersion)
    {
        if (auiLength == 1) {
            unsigned int uiValue = *apValues;
            unsigned int uiEnd = iBufferPosition + 4;
            if (uiEnd > iBufferSize)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned int*>(pBuffer + iBufferPosition) = uiValue;
            iBufferPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, 4, auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiSize);

    unsigned char* pBuffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSSynchronizedAnimationInstance {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

template <class T>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

class BGSSynchronizedAnimationManager {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    unsigned long long uiUnknown00; // meaning unknown
    unsigned long long uiUnknown08; // meaning unknown
    unsigned long long uiUnknown10; // meaning unknown
    BSTSmartPointer<BGSSynchronizedAnimationInstance>* pData; // CurrentSynchAnimA data
    unsigned int uiCapacity; // CurrentSynchAnimA capacity
    unsigned int uiUnknown24; // meaning unknown
    unsigned int uiSize; // CurrentSynchAnimA size
    unsigned int uiUnknown2C; // meaning unknown
    mutable BSReadWriteLock SynchAnimALock;

    typedef BSTArrayIterator<BSTSmartPointer<BGSSynchronizedAnimationInstance> > iterator;
    iterator begin() const { return iterator(uiSize == 0 ? 0 : pData); }
    iterator end() const { return iterator(uiSize == 0 ? 0 : pData + uiSize); }
};

// src: PC_PDB_2019 0x140812280
void BGSSynchronizedAnimationManager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(SynchAnimALock);
    unsigned int uisceneSize = uiSize;
    apSaveGameBuffer->SaveData(&uisceneSize, 1, 0);

    iterator kCur = begin();
    iterator kEnd = end();
    for (; kCur != kEnd; ++kCur)
        (*kCur).pPtr->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140812280

// @f4 0x140812450
// BGSSynchronizedAnimationManager::AddSyncAnimData   bgssynchronizedanimationmanager.cpp:2537
namespace f4m_140812460 {
template<class A, class B> struct BSTTuple;
template<unsigned Alignment> struct BSTObjectArenaScrapAlignAlloc {
    ScrapHeap* pScrapHeap;
};
template<class T, class Allocator, unsigned Count>
class BSTObjectArena : public Allocator {
public:
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
};

struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
    bool operator==(const SubgraphIdentifier& rhs) const { return ulIdentifier == rhs.ulIdentifier; }
};
class BGSSynchronizedAnimationManager {
public:
    struct SceneEventData;
    typedef BSTObjectArena<BSTTuple<BSFixedString, SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32> SceneEvents;

    unsigned AddSyncAnimData(const SubgraphIdentifier& arGraphIdentifier, const SceneEvents& arEventToSceneDataM,
                             unsigned aSceneDataCRC);
private:
    void* eventSinksAndSingleton[3];
    unsigned char CurrentSynchAnimA[24];
    BSReadWriteLock SynchAnimALock;
    int AtomicSyncLock;
    BSSpinLock InternalsLock;
};
typedef BGSSynchronizedAnimationManager::SceneEvents SceneEvents;

class SyncData {
public:
    void* EventToSceneDataM[7];
    void* EventToSceneDataLookup[6];
    unsigned EventToSceneCRC;
    explicit SyncData(const SceneEvents& events);
    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

struct EventWords {
    unsigned*& pdata;
    int& count;
};
namespace BSContainer { enum ForEachResult : int; }
// The arena visitor receives references to the word buffer and its cursor.
extern BSContainer::ForEachResult BSTObjectArena_ForEach(const SceneEvents* self, const EventWords& aFunctor);

namespace BSCRC32 {
void GenerateCRC(unsigned& aiCRC, const void* __restrict apData, unsigned aiByteCount, unsigned aInitialValue);
void GenerateCRC(unsigned& aiCRC, unsigned auiData, unsigned aInitialValue);
void GenerateCRC(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}
// Each table call passes the kernel and its entries directly. The two key types use different specializations.
extern bool BSTScatterTableBase_QContainsKeyImpl(void *self, struct SubgraphIdentifier const & aKey);
extern bool BSTScatterTableKernel_SetAt(void* self, void* apTable, unsigned auiHashValue,
                         unsigned int const & aKey, SyncData* const& aValue, void* arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash(void *self);
extern bool BSTScatterTableKernel_SetAt_2(void* self, void* apTable, unsigned auiHashValue,
                         struct SubgraphIdentifier const & aKey, SyncData* const& aValue, void* arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_2(void *self);

template<class Key>
struct SyncTable {
    struct Entry {
        Key key;
        SyncData* value;
        Entry* next;
    };
    struct NoOpPreviousValueFunctor {};
    unsigned policy, capacity, freeCount, good;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    static unsigned hash(unsigned key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }
    static unsigned hash(const SubgraphIdentifier& key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key.ulIdentifier, 0);
        return crc;
    }
    __forceinline Entry* Find(const Key& key) const {
        unsigned code = hash(key);
        Entry* found = 0;
        if (entries) {
            Entry* entry = &entries[(capacity - 1) & code];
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
        return found;
    }
    __forceinline void SetAt(const unsigned& key, SyncData* const& value) {
        NoOpPreviousValueFunctor handler;
        unsigned code = hash(key);
        while (!BSTScatterTableKernel_SetAt(this, entries, code, key, value, &handler))
            BSTScatterTableBase_Rehash(this);
    }
    __forceinline void SetAt(const SubgraphIdentifier& key, SyncData* const& value) {
        NoOpPreviousValueFunctor handler;
        unsigned code = hash(key);
        while (!BSTScatterTableKernel_SetAt_2(this, entries, code, key, value, &handler))
            BSTScatterTableBase_Rehash_2(this);
    }
};
extern SyncTable<SubgraphIdentifier> DAT_14374bb78;
extern SyncTable<unsigned> DAT_14374bba8;

static inline SyncTable<SubgraphIdentifier>* GetSyncDataTable() { return &DAT_14374bb78; }

// src: PC_PDB_2019 0x140812460
unsigned BGSSynchronizedAnimationManager::AddSyncAnimData(const SubgraphIdentifier& arGraphIdentifier,
    const SceneEvents& arEventToSceneDataM, unsigned aSceneDataCRC)
{
    BSAutoLock<BSSpinLock> lock(InternalsLock);
    if (!aSceneDataCRC) {
        const int words = arEventToSceneDataM.Size << 1;
        MemoryManager::AutoScrapBuffer buffer(words * sizeof(unsigned), 8);
        unsigned* pdata = static_cast<unsigned*>(buffer.pPtr);
        int count = 0;
        EventWords visitor = { pdata, count };
        BSTObjectArena_ForEach(&arEventToSceneDataM, visitor);
        BSCRC32::GenerateCRC(aSceneDataCRC, pdata, words * 4, 0);
    }

    SyncData* existing = 0;
    SyncData* psyncData = existing;
    if (auto entry = DAT_14374bba8.Find(aSceneDataCRC))
        psyncData = existing = entry->value;

    if (BSTScatterTableBase_QContainsKeyImpl(&DAT_14374bb78, arGraphIdentifier)) {
        // An existing graph triggers a second lookup whose result is discarded.
        DAT_14374bb78.Find(arGraphIdentifier);
    }

    if (!existing) {
        psyncData = new SyncData(arEventToSceneDataM);
        psyncData->EventToSceneCRC = aSceneDataCRC;
        DAT_14374bba8.SetAt(aSceneDataCRC, psyncData);
    }

    SyncTable<SubgraphIdentifier>* table = GetSyncDataTable();
    if (table)
        table->SetAt(arGraphIdentifier, psyncData);
    return aSceneDataCRC;
}
}   // namespace f4m_140812460

// @f4 0x140812a40
// CharacterData::CharacterData   bgssynchronizedanimationmanager.cpp:168
namespace f4m_140812a50 {
extern uint32_t BSUntypedPointerHandle_hNull; // the invalid pointer handle value

extern const __m128 NiTransform_IDENTITY; // identity rotation, first row
extern const __m128 DAT_145c08dc0; // identity rotation, second row
extern const __m128 DAT_145c08dd0; // identity rotation, third row
extern const __m128 DAT_145c08de0; // zero translation with unit scale

struct NiMatrix3
{
    __m128 entry[3];

    NiMatrix3()
    {
        _mm_store_ps(reinterpret_cast<float*>(&entry[0]), _mm_load_ps(reinterpret_cast<const float*>(&NiTransform_IDENTITY)));
        _mm_store_ps(reinterpret_cast<float*>(&entry[1]), _mm_load_ps(reinterpret_cast<const float*>(&DAT_145c08dc0)));
        _mm_store_ps(reinterpret_cast<float*>(&entry[2]), _mm_load_ps(reinterpret_cast<const float*>(&DAT_145c08dd0)));
    }
};

struct NiTransform
{
    NiMatrix3 m_Rotate; // 00
    union
    {
        struct
        {
            NiPoint3 m_Translate; // 30
            float m_fScale;       // 3c
        };
        __m128 m_TranslateScale;
    };

    NiTransform()
    {
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_TranslateScale), _mm_load_ps(reinterpret_cast<const float*>(&DAT_145c08de0)));
    }
};

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

struct BSUntypedPointerHandle
{
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}

    uint32_t uiHandle;
};

extern BSFixedString DAT_1458d4170; // shared empty string
extern uint32_t DAT_1458d4178;      // initialization guard of the shared empty string
void QEmptyString_2_destroy_empty();               // releases the shared empty string at exit
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator); // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* apArray);              // BSTArrayBase::BSTArrayBase

inline const BSFixedString& EmptyString()
{
    const uint32_t initialized = 1;
    if (!(DAT_1458d4178 & initialized))
    {
        DAT_1458d4178 |= initialized;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

class BSTransformDeltaEvent;
template <class Event>
class BSTEventSource;

// A heap-allocated array: the allocator's block followed by the element count.
template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10
};

class CharacterData
{
public:
    CharacterData();

    NiTransform InitialMarkMS;                    // 000
    NiTransform CurrentOffsetMS;                  // 040
    NiTransform CurrentTransWS;                   // 080
    NiTransform UpdateDelta;                      // 0c0
    BSFixedString sEventName;                     // 100
    BSUntypedPointerHandle hRefr;                 // 108
    BSTArray<BSTEventSource<BSTransformDeltaEvent>*> DeltaTransformSourceA; // 110
    BSFixedString AnimationName;                  // 128
    float LastFrameZTranslation;                  // 130
    float LastFrameZDelta;                        // 134
    uint32_t uiStoredCollisionGroup;              // 138
    uint32_t CharacterStateType;                  // 13c
    bool bMarkComputed;                           // 140
    bool bLead;                                   // 141
    bool bAddedToScene;                           // 142
    bool bRemovedEarly;                           // 143
    bool bFlaggedForEarlyRemoval;                 // 144
    bool bForcedTo3rdPerson;                      // 145
};

// src: PC_PDB_2019 0x140812a50
CharacterData::CharacterData()
    : sEventName(EmptyString()),
      AnimationName(EmptyString()),
      LastFrameZTranslation(0.0f),
      LastFrameZDelta(0.0f),
      uiStoredCollisionGroup(0),
      CharacterStateType(0),
      bMarkComputed(false),
      bLead(false),
      bAddedToScene(false),
      bRemovedEarly(false),
      bFlaggedForEarlyRemoval(false),
      bForcedTo3rdPerson(false)
{
}
}   // namespace f4m_140812a50

// @f4 0x1408137f0
// GetMatchingSyncEvent   bgssynchronizedanimationmanager.cpp:508
namespace f4m_140813800 {
extern void BSFixedString_ctor(void *);

extern void BSFixedString_dtor(void *);

class BSFixedString {
public:
  const char *data;
  unsigned __int64 hashValue() const {
    return reinterpret_cast<unsigned __int64>(data);
  }
  bool equals(const BSFixedString &rhs) const { return data == rhs.data; }

public:
  BSFixedString() { BSFixedString_ctor(this); }

  ~BSFixedString() { BSFixedString_dtor(this); }
};

struct SubgraphIdentifier {
  unsigned __int64 identifier;
  unsigned __int64 hashValue() const { return identifier; }
  bool equals(const SubgraphIdentifier &rhs) const {
    return identifier == rhs.identifier;
  }
};

class __declspec(align(16)) NiMatrix3 {
public:
  __m128 rows[3];
  NiMatrix3(const NiMatrix3 &o) {
    rows[0] = o.rows[0];
    rows[1] = o.rows[1];
    rows[2] = o.rows[2];
  }
};
struct NiTransform;
extern const NiTransform NiTransform_IDENTITY;
struct NiTransform {
  NiMatrix3 rotation;
  NiPoint3 translate;
  float scale;
  NiTransform(const NiTransform &other)
      : rotation(other.rotation), scale(1.0f) {
    _mm_store_ps(&translate.x, _mm_load_ps(&other.translate.x));
  }
};

struct SceneEventData {
  NiTransform transform;
  unsigned uiLinkCRC;
  BSFixedString BehaviorGraphName;

  SceneEventData() : transform(NiTransform_IDENTITY), uiLinkCRC(0) {}
};

extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
template <class K, class V> struct EventMap {
  struct Node {
    K key;
    V value;
    Node *next;
  };
  unsigned flags, capacity, freeCount, freeIndex;
  Node *sentinel;
  void *allocator;
  Node *entries;
  bool get(const K &key, V &out) const {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, key.hashValue(), 0);
    Node *found = 0;
    if (entries) {
      Node *n = &entries[hash & (capacity - 1)];
      if (n && n->next) {
        do {
          if (n->key.equals(key)) {
            found = n;
            break;
          }
          n = n->next;
        } while (n && n != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }
};
struct SyncData {
  char arena[0x40];
  EventMap<BSFixedString, SceneEventData *> events;
};
extern EventMap<SubgraphIdentifier, SyncData *> DAT_14374bb78;
inline EventMap<SubgraphIdentifier, SyncData *> *GetSyncDataTable() {
  return &DAT_14374bb78;
}
struct GraphInfo {
  BSFixedString graph, name;
  SubgraphIdentifier id;
  unsigned __int64 flags;
};
class BSScrapArrayAllocator {
public:
  void *heap;
  GraphInfo *data;
  unsigned capacity;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
struct GraphArray : BSScrapArrayAllocator, BSTArrayBase {
  GraphArray() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f(this);
    BSTArrayBase_InitialReserve(this, f, 5, sizeof(GraphInfo));
  }
  ~GraphArray() {
    if (data) {
      GraphInfo *p = data;
      unsigned n = size;
      if (n) {
        size_t remaining = n;
        do {
          p->~GraphInfo();
          ++p;
        } while (--remaining);
      }
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
class TESObjectREFR {
public:
  struct Methods {
    void *preceding[151];
    void (*graphs)(const TESObjectREFR *, unsigned, GraphArray &);
  };
  Methods *methods;
};
extern bool GetMatchingSyncEvent_f(const SubgraphIdentifier &, SceneEventData &,
                          BSFixedString &);
extern void *BGSSynchronizedAnimationManager_SceneEventData_op_assign(SceneEventData *, const SceneEventData *);
// src: PC_PDB_2019 0x140813800
bool GetMatchingSyncEvent(const SubgraphIdentifier &arGraphIdentifier,
                          const TESObjectREFR *apTargetRef,
                          const BSFixedString &arEventName,
                          BSFixedString &arFoundEvent) {
  bool result = false;
  SceneEventData eventData;
  SyncData *sync;
  SceneEventData *event;
  EventMap<SubgraphIdentifier, SyncData *> *table = GetSyncDataTable();
  if (table && table->get(arGraphIdentifier, sync) &&
      sync->events.get(arEventName, event)) {
    BGSSynchronizedAnimationManager_SceneEventData_op_assign(&eventData, event);
    bool matched = false;
    GraphArray graphs;
    apTargetRef->methods->graphs(apTargetRef, 0, graphs);
    for (unsigned i = 0; i < graphs.size && !matched; ++i)
      matched = GetMatchingSyncEvent_f(graphs.data[i].id, eventData, arFoundEvent);
    result = true;
  }
  return result;
}
}   // namespace f4m_140813800

// @f4 0x140813a60
// GetMatchingSyncEvent   bgssynchronizedanimationmanager.cpp:530
namespace f4m_140813a70 {
// The engine's thread-local memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Selects a memory context for the current thread and restores the previous one on scope exit.  src: reasoned name
struct AllocatorContext {
    AllocatorContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~AllocatorContext() { etMemContextS = saved; }

    uint32_t saved;
};

// src: RTTI (class name)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (type of GetMatchingSyncEvent's first parameter)
struct SubgraphIdentifier {
    uint64_t identifier;
};

// src: PC_PDB_2019 0x140431bf0 (constructor arguments)
struct BGSBehaviorRootData {
    BSFixedString behaviorGraph;
    BSFixedString rootName;
    SubgraphIdentifier identifier;
    bool firstPerson;
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    void* heap;
    void* data;
    uint32_t capacity;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base);

// The engine's dynamic array.  src: RTTI (class key)
template <class T, class Allocator>
class BSTArray {
public:
    explicit BSTArray(uint32_t reserveCount)
    {
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, reserveCount, sizeof(T));
    }

    ~BSTArray()
    {
        T* items = (T*)allocator.data;
        if (items) {
            uint32_t count = base.size;
            if (count) {
                uint64_t remaining = count;
                do {
                    items->~T();
                    ++items;
                } while (--remaining);
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    T* GetData() { return (T*)allocator.data; }

    Allocator allocator;
    BSTArrayBase base;
};

// src: RTTI (class name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t reserveCount) : BSTArray<T, BSScrapArrayAllocator>(reserveCount) {}
};

// src: RTTI (class name)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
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
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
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
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    // src: PC_PDB_2019 0x140430800
    virtual bool GetBehaviorRootData(bool firstPersonOnly, BSScrapArray<BGSBehaviorRootData>& rootData) const;
};

// src: PC_PDB_2019 0x140813800
bool GetMatchingSyncEvent(const SubgraphIdentifier& subgraph, const TESObjectREFR* partner, const BSFixedString& eventName, BSFixedString& matchingEvent);

// src: PC_PDB_2019 0x140813a70
bool GetMatchingSyncEvent(const TESObjectREFR* ref, const BSFixedString& eventName, const TESObjectREFR* partner, BSFixedString& matchingEvent)
{
    AllocatorContext context(0x73);
    bool found = false;
    if (ref && partner) {
        BSScrapArray<BGSBehaviorRootData> rootData(5);
        ref->GetBehaviorRootData(false, rootData);
        for (uint32_t i = 0; i < rootData.base.size && !found; ++i) {
            found = GetMatchingSyncEvent(rootData.GetData()[i].identifier, partner, eventName, matchingEvent);
        }
    }
    return found;
}
}   // namespace f4m_140813a70

// @f4 0x140813d70
// IsFirstPersonGraph   bgssynchronizedanimationmanager.cpp:581
namespace f4m_140813d80 {
namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

private:
    void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

public:
    class iterator
    {
    public:
        iterator(T* apCurrent, Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}

        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T& operator*() const { return *pCurrent; }

        iterator& operator++()
        {
            T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }

    private:
        T* pCurrent;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena();

    __forceinline iterator end() const
    {
        T* p = pEnd;
        if (pTail && p >= pTail->aItems + N && pTail->pNext)
            p = pTail->pNext->aItems;
        return iterator(p, 0);
    }

    __forceinline iterator begin() const
    {
        return pBegin == pEnd ? end() : iterator(pHead ? pBegin : 0, pHead);
    }

    __forceinline void Add(const T& arItem)
    {
        T* pItem = AddUninitialized();
        if (pItem)
            new (pItem) T(arItem);
    }

private:
    __forceinline T* AddUninitialized()
    {
        if (!pTail || pEnd == pTail->aItems + N) {
            Page* pPage = pFree;
            if (pPage)
                pFree = pPage->pNext;
            else
                pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));

            if (pPage) {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
                pTail = pPage;
                pEnd = pPage->aItems;
            } else {
                pEnd = 0;
                pTail = 0;
            }
            pBegin = pBegin ? pBegin : pEnd;
        }
        ++uiSize;
        return pEnd++;
    }

    Page* pHead;
    Page** ppTail;
    Page* pTail;
    Page* pFree;
    T* pEnd;
    T* pBegin;
    unsigned int uiSize;
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> BehaviorRootArena;

class AIProcess
{
public:
    bool GetSubGraphIdleManagerRoots(bool abFirstPerson, BehaviorRootArena& arRoots) const;
};

class BGSBehaviorGraphModel : public BaseFormComponent
{
public:
    virtual const char* GetModel() const;

private:
    char modelData[0x28];
};

class TESRace
{
public:
    char raceData[0x2E8];
    BGSBehaviorGraphModel behaviorGraph[2];
};

enum SEX { SEX_MALE, SEX_FEMALE };

class Actor
{
public:
    SEX GetAnimationSex() const;

    char referenceData[0x300];
    AIProcess* pCurrentProcess;
    char processData[0x110];
    TESRace* pRace;
};

struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

void SubgraphIdentifier_ctor(SubgraphIdentifier* apIdentifier);

namespace AnimationSystemUtils
{
    bool GetPotentialFirstPersonProject(const char* apProject, BSFixedString& arProject);
}

namespace BSSubBehaviorUtils
{
    bool CreateID(const char* apRoot, SubgraphIdentifier& arIdentifier);
}

// src: PC_PDB_2019 0x140813d80
bool IsFirstPersonGraph(const Actor& arActor, const SubgraphIdentifier& arGraphIdentifier)
{
    bool bFound = false;
    BehaviorRootArena behaviorRootA;
    if (arActor.pCurrentProcess)
        arActor.pCurrentProcess->GetSubGraphIdleManagerRoots(true, behaviorRootA);

    BSFixedString sfirstBehaviorProject;
    const TESRace* pRace = arActor.pRace;
    const char* pProject = pRace->behaviorGraph[arActor.GetAnimationSex()].GetModel();
    if (AnimationSystemUtils::GetPotentialFirstPersonProject(pProject, sfirstBehaviorProject))
        behaviorRootA.Add(sfirstBehaviorProject);

    SubgraphIdentifier graphIdentifier;
    SubgraphIdentifier_ctor(&graphIdentifier);
    for (BehaviorRootArena::iterator it = behaviorRootA.begin(), itEnd = behaviorRootA.end();
         it != itEnd && !bFound; ++it) {
        bFound = BSSubBehaviorUtils::CreateID((*it).QString(), graphIdentifier) &&
                 arGraphIdentifier.ulIdentifier == graphIdentifier.ulIdentifier;
    }
    return bFound;
}
}   // namespace f4m_140813d80

// @f4 0x140814b50
// BSTArray<CharacterData,BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<CharacterData const &>   bstarray.inl:1352
namespace f4m_140814b60 {
class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString*, const BSFixedString&);
class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString& rhs) { BSFixedString_ctor_2(this, rhs); }
};

struct TransformSources;
extern void BSTArray_ctor(TransformSources*, const TransformSources&);
struct TransformSources : BSTArrayHeapAllocator, BSTArrayBase {
    TransformSources(const TransformSources& rhs) { BSTArray_ctor(this, rhs); }
};

struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];
    NiPoint4() {}
    NiPoint4(const NiPoint4& v) { _mm_store_ps(m_pt, _mm_load_ps(v.m_pt)); }
    NiPoint4& operator=(const NiPoint4& v) {
        _mm_store_ps(m_pt, _mm_load_ps(v.m_pt));
        return *this;
    }
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
    NiMatrix3(const NiMatrix3& other) {
        m_pEntry[0] = other.m_pEntry[0];
        m_pEntry[1] = other.m_pEntry[1];
        m_pEntry[2] = other.m_pEntry[2];
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    union {
        __m128 translationAndScale;
        struct { float x, y, z, m_fScale; };
    };
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate), m_fScale(1.0f) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
    }
};

struct CharacterData {
    NiTransform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
    BSFixedString sEventName;
    unsigned hRefr;
    TransformSources DeltaTransformSourceA;
    BSFixedString AnimationName;
    float LastFrameZTranslation, LastFrameZDelta;
    unsigned uiStoredCollisionGroup, CharacterStateType;
    bool bMarkComputed, bLead, bAddedToScene, bRemovedEarly, bFlaggedForEarlyRemoval, bForcedTo3rdPerson;
};

template<int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
};

template<int Alignment> class BSTAlignedHeapArrayAllocator<Alignment>::Allocator {
protected:
    void* data;
    unsigned capacity;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned, unsigned, Arg);
};

template<> template<>
// src: PC_PDB_2019 0x140814b60
void BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const CharacterData&>(
    unsigned aiStartIndex, unsigned aiCount, const CharacterData& aP0) {
    CharacterData* next = static_cast<CharacterData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CharacterData(aP0);
}
}   // namespace f4m_140814b60

// @f4 0x1408174f0
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::~BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::Sc   bstobjectarena.h:149
namespace f4m_140817500 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The base of the scrap-heap page allocators: holds the heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase  // src: PC_PDB_2019 0x141b13890
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: PC_PDB_2019 (class name)
template <uint32_t ALIGN>
struct BSTObjectArenaScrapAlignAlloc : public BSTObjectArenaScrapAllocBase {
    void Deallocate(void* block) { heap->Deallocate(block); }
};

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // BSFixedString::~BSFixedString  // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();
    void* data;
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// A transform: rotation, translation and scale (64 bytes, 16-byte aligned).  src: reasoned
struct __declspec(align(16)) NiTransform {
    float data[16];
};

namespace BGSSynchronizedAnimationManager {
    // What a synchronized scene event carries.  src: PC_PDB_2019
    struct SceneEventData {
        NiTransform Offset;
        unsigned int uiLinkCRC;
        BSFixedString BehaviorGraphName;
    };
}

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();

    // Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
    void ClearFront(bool freePages)
    {
        front->~T();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }

    // Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
    void Clear(bool freePages)
    {
        while (size) {
            ClearFront(freePages);
        }
        while (head) {
            Page* next = head->next;
            if (head == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(head);
            } else {
                head->next = this->freePages;
                this->freePages = head;
            }
            head = next;
        }
        last = 0;
        back = 0;
        front = 0;
        tail = &head;
        if (freePages) {
            while (this->freePages) {
                Page* next = this->freePages->next;
                this->Deallocate(this->freePages);
                this->freePages = next;
            }
        }
    }

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Frees every item and page.  src: PC_PDB_2019 0x140817500
template <>
BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace f4m_140817500

// @f4 0x1408189c0
// BSTObjectArena<BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::Add   bstobjectarena.h:185
namespace f4m_1408189d0 {
// src: PC_PDB_2019 0x1408189d0
// BSTObjectArena<BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>>::Add: reserves
// a slot, copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};


struct SubgraphIdentifier
{
    unsigned __int64 uiID;
};

struct __declspec(align(16)) NiTransform
{
    // The rotation rows are copied first; the translate/scale block is default-initialised (scale 1) and then
    // assigned.
    NiTransform(const NiTransform& arSrc)
    {
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[0]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[0])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[1]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[1])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[2]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[2])));
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[3]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[3])));
    }

    union
    {
        __m128 m_Block[4];
        struct
        {
            float m_afPad[15];
            float m_fScale;
        };
    };
};

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        NiTransform kTransform;
        unsigned int uiValue;
        BSFixedString kName;
    };
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const BSTTuple& arRHS) : first(arRHS.first), second(arRHS.second) {}

    T1 first;
    T2 second;
};

template <unsigned int Align>
struct BSTObjectArenaScrapAlignAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(const T& arElem);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add(const BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>& arElem)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>(arElem);
    return uiSize - 1;
}
}   // namespace f4m_1408189d0

// @f4 0x140818a30
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaHeapAlignAlloc<16>,32>::Add   bstobjectarena.h:185
namespace f4m_140818a40 {
// src: PC_PDB_2019 0x140818a40
// BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>>::Add: reserves
// a slot, copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    BSFixedString(BSFixedString&& arString);

    const char* pData;
};


struct SubgraphIdentifier
{
    unsigned __int64 uiID;
};

struct __declspec(align(16)) NiTransform
{
    // The rotation rows are copied first; the translate/scale block is default-initialised (scale 1) and then
    // assigned.
    NiTransform(const NiTransform& arSrc)
    {
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[0]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[0])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[1]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[1])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[2]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[2])));
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[3]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[3])));
    }

    union
    {
        __m128 m_Block[4];
        struct
        {
            float m_afPad[15];
            float m_fScale;
        };
    };
};

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        NiTransform kTransform;
        unsigned int uiValue;
        BSFixedString kName;
    };
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(BSTTuple&& arRHS) : first(static_cast<T1&&>(arRHS.first)), second(static_cast<T2&&>(arRHS.second)) {}

    T1 first;
    T2 second;
};

template <unsigned int Align>
struct BSTObjectArenaHeapAlignAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(T&& amValue);

private:
    void* Reserve();

    uint8_t unk00[0x30];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaHeapAlignAlloc<16>, 32>::Add(BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>&& amValue)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>(static_cast<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>&&>(amValue));
    return uiSize - 1;
}
}   // namespace f4m_140818a40

// @f4 0x140818b30
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::Add   bstobjectarena.h:185
namespace f4m_140818b40 {
// src: PC_PDB_2019 0x140818b40
// BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>>::Add: reserves
// a slot, copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    BSFixedString(BSFixedString&& arString);

    const char* pData;
};


struct SubgraphIdentifier
{
    unsigned __int64 uiID;
};

struct __declspec(align(16)) NiTransform
{
    // The rotation rows are copied first; the translate/scale block is default-initialised (scale 1) and then
    // assigned.
    NiTransform(const NiTransform& arSrc)
    {
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[0]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[0])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[1]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[1])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[2]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[2])));
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[3]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[3])));
    }

    union
    {
        __m128 m_Block[4];
        struct
        {
            float m_afPad[15];
            float m_fScale;
        };
    };
};

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        NiTransform kTransform;
        unsigned int uiValue;
        BSFixedString kName;
    };
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(BSTTuple&& arRHS) : first(static_cast<T1&&>(arRHS.first)), second(static_cast<T2&&>(arRHS.second)) {}

    T1 first;
    T2 second;
};

template <unsigned int Align>
struct BSTObjectArenaScrapAlignAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(T&& amValue);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add(BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>&& amValue)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>(static_cast<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>&&>(amValue));
    return uiSize - 1;
}
}   // namespace f4m_140818b40

// @f4 0x140819420
// BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BSTObjectArenaScrapAlignAlloc<16>,32>::Clear   bstobjectarena.h:367
namespace f4m_140819430 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: PC_PDB_2019 (class name)
template <uint32_t ALIGN>
struct BSTObjectArenaScrapAlignAlloc {
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // BSFixedString::~BSFixedString  // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();
    void* data;
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// A transform: rotation, translation and scale (64 bytes, 16-byte aligned).  src: reasoned
struct __declspec(align(16)) NiTransform {
    float data[16];
};

namespace BGSSynchronizedAnimationManager {
    // What a synchronized scene event carries.  src: PC_PDB_2019
    struct SceneEventData {
        NiTransform Offset;
        unsigned int uiLinkCRC;
        BSFixedString BehaviorGraphName;
    };
}

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x140819430
template <>
void BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool freePages)
{
    while (size) {
        front->~BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace f4m_140819430

// @f4 0x142a6c6b0
// `dynamic initializer for 'bDisplayMarkWarningS''   bgssynchronizedanimationmanager.cpp:306
namespace f4m_142a6c6c0 {
// src: PC_PDB_2019 0x142a6c6c0: bDisplayMarkWarningS. One definition, two functions: its dynamic initializer 0x142a6c6c0 and its atexit
// destructor 0x142bc29c0.
SettingT<INISettingCollection> bDisplayMarkWarningS("bDisplayMarkWarning:Animation", false);
}   // namespace f4m_142a6c6c0

// @f4 0x142bc29b0
// `dynamic atexit destructor for 'bDisplayMarkWarningS''
namespace f4m_142bc29c0 {
// src: PC_PDB_2019 0x142a6c6c0: bDisplayMarkWarningS. One definition, two functions: its dynamic initializer 0x142a6c6c0 and its atexit
// destructor 0x142bc29c0.
SettingT<INISettingCollection> bDisplayMarkWarningS("bDisplayMarkWarning:Animation", false);
}   // namespace f4m_142bc29c0

// @f4 0x142bc29f0
// `dynamic atexit destructor for 'fMaxTimeToMarkSecS''
namespace f4m_142bc2a00 {
// src: PC_PDB_2019 0x142a6c780: fMaxTimeToMarkSecS. One definition, two functions: its dynamic initializer 0x142a6c780 and its atexit
// destructor 0x142bc2a00.
SettingT<INISettingCollection> fMaxTimeToMarkSecS("fMaxTimeToMarkSec:Animation", 3.0f);
}   // namespace f4m_142bc2a00
