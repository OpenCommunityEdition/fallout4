#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <intrin.h>
#include "BSTArray_inst.h"
#include <string.h>
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include "BSTEventSink.h"
#include "BSIntrusiveRefCounted.h"
#include <stddef.h>

// @f4 0x1416a6b60
// AnimationFileManagerSingleton::LoadSavedIdle   animationfilemanagersingleton.cpp:687
namespace f4m_1416a6b70 {
class BSAnimationDBData;

namespace BShkbHkxDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint64_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> HkxDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, HkxDB>::CArgs> HkxEntry;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
        static EntryDB* GetSingleton();
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType() : pEntry(0) {}
        ~RHandleType() {
            T* pEntry = this->pEntry;
            if (pEntry) {
                DB* pDB = DB::GetSingleton();
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEntry))
                    pDB->ReleaseQueue.Push(pEntry);
            }
        }
    };
}

extern "C" HkxDB* DAT_1438ccfd0;
inline HkxDB* HkxDB::GetSingleton() { return DAT_1438ccfd0; }

typedef BSResource::RHandleType<HkxEntry, HkxDB> HkxHandle;

// File-local helpers of this unit (LoadIdle and AddLoadedIdle in an unnamed namespace).
bool LoadIdle_f(const BSFixedString& arAnimationFilename, HkxHandle& arHandle);
uint32_t AddLoadedIdle_f(const BSFixedString& arAnimationName, HkxHandle& arIdleHandle, uint64_t auiAnimGraph);

class AnimationFileManagerSingleton {
public:
    bool LoadSavedIdle(const BSFixedString& arAnimationFilename, uint64_t auiAnimationGraph) const;
};

// src: PC_PDB_2019 0x1416a6b70
bool AnimationFileManagerSingleton::LoadSavedIdle(const BSFixedString& arAnimationFilename, uint64_t auiAnimationGraph) const {
    bool bResult = false;
    HkxHandle tempHandle;
    if (LoadIdle_f(arAnimationFilename, tempHandle))
        bResult = AddLoadedIdle_f(arAnimationFilename, tempHandle, auiAnimationGraph) != (uint32_t)-1;
    return bResult;
}
}   // namespace f4m_1416a6b70

// @f4 0x1416a6c10
// AnimationFileManagerSingleton::Update   animationfilemanagersingleton.cpp:412
namespace f4m_1416a6c20 {
class BSFixedString {
public:
  const char *data;
};
struct LoadedIdleAnimData {
  BSFixedString AnimationFilename;
  void *IdleHandle;
  void *spBindingWithTriggers;
  unsigned __int64 uiTemplate, uiAnimationGraph;
  ~LoadedIdleAnimData();
};
struct LoadingIdleAnimData {
  BSFixedString EventName;
  BSFixedString AnimationFilename;
  void *IdleHandle;
  unsigned __int64 spAnimGraph;
  void *spManager;
  ~LoadingIdleAnimData();
};

enum VisitAction { Stop, Continue };
struct IdleVisitor {
  VisitAction operator()(LoadedIdleAnimData &item, bool &remove) const {
    remove = item.uiTemplate == 0xffffffffu;
    return Continue;
  }
};
struct IterBase {
  ~IterBase() {}
};
template <class T> struct Iter : IterBase {
  T *ptr;
  Iter(T *p) : ptr(p) {}
  template <class A> Iter(A &a, unsigned i) {
    ptr = !a.size ? 0 : static_cast<T *>(a.data) + i;
  }
  Iter(const Iter &it) : ptr(it.ptr) {}
  Iter &operator=(const Iter &o) {
    if (this != &o)
      ptr = o.ptr;
    return *this;
  }
  ~Iter() {}
  bool operator!=(const Iter &other) const { return ptr != other.ptr; }
  Iter &operator++() {
    ++ptr;
    return *this;
  }
  T &operator*() const { return *ptr; }
  T *operator->() const { return ptr; }
};

template <class T> struct IdleArray : BSTArrayHeapAllocator, BSTArrayBase {
  Iter<T> begin() const { return !size ? 0 : static_cast<T *>(data); }
  Iter<T> end() const { return !size ? 0 : static_cast<T *>(data) + size; }
  void clear() {
    if (data) {
      T *p = static_cast<T *>(data);
      if (size)
        for (size_t count = size; count; --count) {
          p->~T();
          ++p;
        }
      size = 0;
    }
  }
};
class BSReadWriteLock;
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *);
extern void LoadingHandleQueue_AddLoadedIdles(void *, void *);
extern unsigned AddLoadedIdle_f(const BSFixedString &, void *, unsigned __int64);
extern __declspec(thread) unsigned etMemContextS;
extern IdleArray<LoadedIdleAnimData> DAT_145b02f38;
extern IdleArray<LoadingIdleAnimData> DAT_145b02f70;
extern BSReadWriteLock DAT_145b02f50;
extern char DAT_145b02f58;
struct Context {
  unsigned previous;
  Context() : previous(etMemContextS) { etMemContextS = 0x73; }
  ~Context() { etMemContextS = previous; }
};
class AnimationFileManagerSingleton {
public:
  void Update();
};
// src: PC_PDB_2019 0x1416a6c20
void AnimationFileManagerSingleton::Update() {
  Context context;
  BSReadWriteLock_LockForWrite(&DAT_145b02f50);
  VisitAction action = Continue;
  IdleVisitor visitor;
  Iter<LoadedIdleAnimData> it(DAT_145b02f38, 0);
  while (it != Iter<LoadedIdleAnimData>(DAT_145b02f38, DAT_145b02f38.size) &&
         action == Continue) {
    bool remove;
    action = visitor(*it, remove);
    if (remove) {
      unsigned index = static_cast<unsigned>(
          it.ptr - static_cast<LoadedIdleAnimData *>(DAT_145b02f38.data));
      unsigned tail = DAT_145b02f38.size - index - 1;
      unsigned moves = tail < 1 ? tail : 1;
      (static_cast<LoadedIdleAnimData *>(DAT_145b02f38.data) + index)
          ->~LoadedIdleAnimData();
      DAT_145b02f38.MoveItems(DAT_145b02f38.data, index,
                              DAT_145b02f38.size - moves, moves,
                              sizeof(LoadedIdleAnimData));
      --DAT_145b02f38.size;
      it = Iter<LoadedIdleAnimData>(DAT_145b02f38, index);
    } else
      ++it;
  }
  DAT_145b02f70.clear();
  LoadingHandleQueue_AddLoadedIdles(&DAT_145b02f58, &DAT_145b02f70);
  for (auto &item : DAT_145b02f70)
    AddLoadedIdle_f(item.AnimationFilename, &item.IdleHandle, item.spAnimGraph);
  BSReadWriteLock_UnlockWrite(&DAT_145b02f50);
}
}   // namespace f4m_1416a6c20

// @f4 0x1416a6e40
// AnimationFileManagerSingleton::UpdateForManager   animationfilemanagersingleton.cpp:439
namespace f4m_1416a6e50 {
class BSAnimationGraphManager;
class BShkbAnimationGraph;
class BSAnimationDBData;
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

private:
    unsigned int writerThread;
    unsigned int lockState;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

namespace BShkbHkxDB {
    struct DBTraits;
}

namespace BSResource {
    template <class Traits> class EntryDB;
    template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template <class Data, class Args> class Entry;

    template <class EntryType, class DB>
    class RHandleType {
        mutable EntryType* entry;
    };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> IdleDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, IdleDB>::CArgs> IdleEntry;

struct LoadingIdleAnimData {
    BSFixedString animationName;
    BSFixedString eventName;
    BSResource::RHandleType<IdleEntry, IdleDB> resourceHandle;
    BSTSmartPointer<BShkbAnimationGraph> graph;
    BSTSmartPointer<BSAnimationGraphManager> manager;
};

struct LoadedIdleAnimData;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }
};

struct IdleRequestVisitor {
    const LoadingIdleAnimData& idle;
    bool& accepted;
};

extern BSTArray<LoadedIdleAnimData> DAT_145b02f38;
extern BSReadWriteLock DAT_145b02f50;
extern BSTArray<LoadingIdleAnimData> DAT_145b02f70;
extern "C" void BSAnimationGraphManager_VisitActiveGraph(BSAnimationGraphManager*, const IdleRequestVisitor&);
extern "C" void BSTArray_ConditionalRemove(BSTArray<LoadedIdleAnimData>*, const LoadingIdleAnimData* const&, bool);

inline bool SendIdleRequest(const LoadingIdleAnimData& idle)
{
    bool accepted = false;
    const IdleRequestVisitor visitor = { idle, accepted };
    BSAnimationGraphManager_VisitActiveGraph(idle.manager.get(), visitor);
    return accepted;
}

enum MEM_CONTEXT { MC_ANIMATION = 0x73 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};

class AnimationFileManagerSingleton {
public:
    void UpdateForManager(const BSTSmartPointer<BSAnimationGraphManager>& manager);
};

// src: PC_PDB_2019 0x1416a6e50
void AnimationFileManagerSingleton::UpdateForManager(const BSTSmartPointer<BSAnimationGraphManager>& manager)
{
    AutoMemContext context(MC_ANIMATION);
    DAT_145b02f50.LockForRead();
    const unsigned int notFound = static_cast<unsigned int>(-1);
    unsigned int index = notFound;
    for (unsigned int i = 0; i < DAT_145b02f70.GetSize(); ++i) {
        if (index != notFound)
            break;
        if (DAT_145b02f70[i].manager.get() == manager.get())
            index = i;
    }
    const bool requested = index != notFound && SendIdleRequest(DAT_145b02f70[index]);
    DAT_145b02f50.UnlockRead();
    if (index != notFound && !requested) {
        DAT_145b02f50.LockForWrite();
        const LoadingIdleAnimData* idle = &DAT_145b02f70[index];
        BSTArray_ConditionalRemove(&DAT_145b02f38, idle, true);
        DAT_145b02f50.UnlockWrite();
    }
}
}   // namespace f4m_1416a6e50

// @f4 0x1416a7d30
// `anonymous namespace'::AddIdleWaitForLoad   animationfilemanagersingleton.cpp:300
namespace f4m_1416a7d40 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" BSReadWriteLock DAT_145b02f50;
extern "C" uint8_t DAT_145b02f58[];
extern "C" void BSTArray_Add(void* table, void* self, void* a, void* b, void* c, void* d);

struct AutoMemContext_1416a7d40 {
    explicit AutoMemContext_1416a7d40(uint32_t id) : prev(etMemContextS) {
        etMemContextS = id;
    }
    ~AutoMemContext_1416a7d40() {
        etMemContextS = prev;
    }
    uint32_t prev;
};

struct Target_1416a7d40 {
    void Fn(void* a, void* b, void* c, void* d);
};

void Target_1416a7d40::Fn(void* a, void* b, void* c, void* d) {
    AutoMemContext_1416a7d40 ctx(0x73);
    BSReadWriteLock_LockForWrite(&DAT_145b02f50);
    BSTArray_Add(DAT_145b02f58, this, a, b, c, d);
    DAT_145b02f50.UnlockWrite();
}
}   // namespace f4m_1416a7d40

// @f4 0x1416a7ef0
// `anonymous namespace'::GetBindingWithTriggersAtIndex   animationfilemanagersingleton.cpp:336
namespace f4m_1416a7f00 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject {};
namespace BSStringPool { struct Entry; }
namespace BSResource { struct EntryBase; }

// Field names inferred from the constructor and destructor.
struct LoadedIdleAnimData
{
    BSFixedString name;
    BSResource::EntryBase* entry;
    hkRefPtr<hkbAnimationBindingWithTriggers> binding;
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};

extern BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator> DAT_145b02f38; // LoadedHandleAndBindingA
extern BSReadWriteLock DAT_145b02f50; // LoadedIdleLock

namespace
{
// src: PC_PDB_2019 0x1416a7f00
void GetBindingWithTriggersAtIndex(unsigned int auiIndex,
    hkRefPtr<hkbAnimationBindingWithTriggers>& arOutBindingWithTrigger)
{
    DAT_145b02f50.LockForRead();
    arOutBindingWithTrigger = auiIndex < DAT_145b02f38.size
        ? DAT_145b02f38[auiIndex].binding
        : hkRefPtr<hkbAnimationBindingWithTriggers>();
    DAT_145b02f50.UnlockRead();
}
}
}   // namespace f4m_1416a7f00

// @f4 0x1416a80d0
// `anonymous namespace'::GetHandleAndNameAtIndex   animationfilemanagersingleton.cpp:346
namespace f4m_1416a80e0 {
// src: PC_PDB_2019 0x1416a80e0

class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& other);
    void* pData;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& lock) : m_lock(lock) { m_lock.LockForRead(); }
    ~BSAutoReadLock() { m_lock.UnlockRead(); }
private:
    BSReadWriteLock& m_lock;
    BSAutoReadLock& operator=(const BSAutoReadLock&);
};

namespace BSResource {
struct RHandleTypeDummy {
    void* handle;
};
}

struct LoadedIdleAnimData {
    BSFixedString filename;
    BSResource::RHandleTypeDummy handle;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct LoadedIdleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    const LoadedIdleAnimData& operator[](unsigned int index) const {
        return static_cast<const LoadedIdleAnimData*>(data)[index];
    }
};

extern "C" LoadedIdleArray DAT_145b02f38;
extern "C" BSReadWriteLock DAT_145b02f50;
extern "C" BSResource::RHandleTypeDummy nullHandle;
extern "C" unsigned int DAT_145b02f90;
extern "C" void GetHandleAndNameAtIndex_2_destroy_nullHandle();
extern "C" int atexit(void (*func)(void));

namespace {

const BSResource::RHandleTypeDummy& GetHandleAndNameAtIndex_f(unsigned int auiIndex, BSFixedString& arAnimationFilename) {
    if ((DAT_145b02f90 & 1) == 0) {
        DAT_145b02f90 |= 1;
        nullHandle.handle = 0;
        atexit(GetHandleAndNameAtIndex_2_destroy_nullHandle);
    }

    BSAutoReadLock lock(DAT_145b02f50);
    bool valid = auiIndex < DAT_145b02f38.size;
    if (valid) {
        arAnimationFilename = DAT_145b02f38[auiIndex].filename;
    }
    if (valid) return DAT_145b02f38[auiIndex].handle;
    return nullHandle;
}

}
}   // namespace f4m_1416a80e0

// @f4 0x1416a8660
// <lambda_577a9ac94a1d5a35b485a81cc94a044f>::operator()   animationfilemanagersingleton.cpp:516
namespace f4m_1416a8670 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        const uint32_t uiTail = size - uiIndex - 1;
        const uint32_t uiMove = uiTail < 1 ? uiTail : 1;
        static_cast<T*>(Allocator::data)[uiIndex].~T();
        MoveItems(Allocator::data, uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSTArrayIterator<T> it = begin();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    void* pData;
};

// A loaded idle animation (0x28 bytes; field names assumed).
struct LoadedIdleAnimData
{
public:
    ~LoadedIdleAnimData();

    BSFixedString sAnimFile;          // 0x00
    void* pHandle[2];                 // 0x08
    unsigned __int64 uiRequestID;     // 0x18
    const void* pOwner;               // 0x20
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped write lock.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

extern BSTArray<LoadedIdleAnimData> DAT_145b02f38;   // the loaded idles
extern BSReadWriteLock DAT_145b02f50;                // guards the idle arrays

class BSAnimationGraphManager;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, Policy>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;   // 0x0
};

// The lambda in AnimationFileManagerSingleton.cpp that drops, under the idle lock, every loaded idle the animation
// graph manager still holds without a request.
class lambda_577a9ac94a1d5a35b485a81cc94a044f
{
public:
    void operator()(const BSTSmartPointer<BSAnimationGraphManager>& aspAnimationGraphC) const;
};

// src: PC_PDB_2019 0x1416a8670
void lambda_577a9ac94a1d5a35b485a81cc94a044f::operator()(const BSTSmartPointer<BSAnimationGraphManager>& aspAnimationGraphC) const
{
    BSAutoWriteLock lock(DAT_145b02f50);
    DAT_145b02f38.ConditionalRemove([&](LoadedIdleAnimData& arData, bool& rbRemove) -> BSContainer::ForEachResult
    {
        rbRemove = arData.pOwner == aspAnimationGraphC.pPtr && arData.uiRequestID == 0xffffffff;
        return BSContainer::Continue;
    }, true);
}
}   // namespace f4m_1416a8670

// @f4 0x1416a8a50
// BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::Add<BSFixedString const &,BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::E   bstarray.inl:653
namespace f4m_1416a8a60 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1416a8a60Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown1416a8a60Entry;
class hkbAnimationBindingWithTriggers;

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& aRHS);

    const char* data;
};

// A handle to a loaded animation resource; copying it hands the entry over and empties the source.
// src: PC_PDB_2019 (BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*,...>,BSResource::EntryDB<BShkbHkxDB::DBTraits> >)
class Unknown1416a8a60Handle {
public:
    Unknown1416a8a60Handle(const Unknown1416a8a60Handle& aRHS)
    {
        Unknown1416a8a60Entry* pOther = aRHS.pEntry;
        aRHS.pEntry = nullptr;
        pEntry = pOther;
    }

    mutable Unknown1416a8a60Entry* pEntry;
};

// A Havok reference-counted pointer.  src: PC_PDB_2019 hkRefPtr<hkbAnimationBindingWithTriggers>
class Unknown1416a8a60BindingPtr {
public:
    Unknown1416a8a60BindingPtr() : pObject(nullptr) {}

    hkbAnimationBindingWithTriggers* pObject;
};

// An idle animation loaded for a graph.  src: PC_PDB_2019 LoadedIdleAnimData
class LoadedIdleAnimData {
public:
    LoadedIdleAnimData(const BSFixedString& aFilename, const Unknown1416a8a60Handle& aHandle, uint64_t auiAnimationGraph)
        : AnimationFilename(aFilename), IdleHandle(aHandle), uiTemplate(0xffffffff), uiAnimationGraph(auiAnimationGraph)
    {
    }

    BSFixedString AnimationFilename;
    Unknown1416a8a60Handle IdleHandle;
    Unknown1416a8a60BindingPtr spBindingWithTriggers;
    uint64_t uiTemplate;
    const uint64_t uiAnimationGraph;
};

static_assert(sizeof(LoadedIdleAnimData) == 40, "LoadedIdleAnimData");

// A BSTArray<LoadedIdleAnimData> on the heap allocator.
template <class T>
class Unknown1416a8a60Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Appends an item built from the arguments and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x1416a8a60 (BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::Add)
    template <class A0, class A1, class A2>
    uint32_t BSTArray_Add_2(A0 aP0, A1 aP1, A2 aP2)
    {
        Unknown1416a8a60Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(aP0, aP1, aP2);
        }
        return index;
    }
};

template uint32_t Unknown1416a8a60Array<LoadedIdleAnimData>::BSTArray_Add_2<const BSFixedString&, const Unknown1416a8a60Handle&, uint64_t>(
    const BSFixedString& aP0, const Unknown1416a8a60Handle& aP1, uint64_t aP2);
}   // namespace f4m_1416a8a60

// @f4 0x1416a8b10
// BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_1cc7119b1d08ea4692e995411f8301ce> >   bstarray.h:614
namespace f4m_1416a9030 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString, 8 bytes; its destructor and pointer comparison)
class BSFixedString
{
public:
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;   // 0x0
};

// src: PC_PDB_2019 (LoadingIdleAnimData, 40 bytes)
struct LoadingIdleAnimData
{
    ~LoadingIdleAnimData();

    char cData00[0x28];
};

// The lambda (named by the pack's callee list) that handles each loading idle; its body is not inlined.
class lambda_1cc7119b1d08ea4692e995411f8301ce
{
public:
    BSContainer::ForEachResult operator()(const LoadingIdleAnimData& arData, bool& rbRemove) const { return lambda_1cc7119b_op_call(arData, rbRemove); }

    // The lambda body (not inlined in the game).
    BSContainer::ForEachResult lambda_1cc7119b_op_call(const LoadingIdleAnimData& arData, bool& rbRemove) const;

    char cCaptures[0x8];
};

// Removes the elements the functor marks, until the functor stops.
// src: reasoned 0x1416a9030 (the pack names its callee <lambda_1cc7119b1d08ea4692e995411f8301ce>::operator(): this is that lambda's ConditionalRemove)
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<LoadingIdleAnimData>::ConditionalRemove<lambda_1cc7119b1d08ea4692e995411f8301ce>(
    const lambda_1cc7119b1d08ea4692e995411f8301ce& aFunctor, bool abRemoveFast);
}   // namespace f4m_1416a9030

// @f4 0x1416a8cd0
// BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_2e4fee3c7a8d6c3460eb9ae1b4abb4dc> >   bstarray.h:614
namespace f4m_1416a8b20 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString, 8 bytes; its destructor and pointer comparison)
class BSFixedString
{
public:
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;   // 0x0
};

// src: PC_PDB_2019 (LoadedIdleAnimData, 40 bytes: its key at 0x20; names assumed)
struct LoadedIdleAnimData
{
    ~LoadedIdleAnimData();

    char cData00[0x20];
    const void* pAnimKey;   // 0x20
};

// The lambda in AnimationFileManagerSingleton.cpp that marks the loaded idles of one animation and records a hit.
class lambda_2e4fee3c7a8d6c3460eb9ae1b4abb4dc
{
public:
    BSContainer::ForEachResult operator()(const LoadedIdleAnimData& arData, bool& rbRemove) const
    {
        const bool bMatch = arData.pAnimKey == rpAnimKey;
        rbFound = rbFound || bMatch;
        rbRemove = bMatch;
        return BSContainer::Continue;
    }

    const void* const& rpAnimKey;
    bool& rbFound;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1416a8b20
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<LoadedIdleAnimData>::ConditionalRemove<lambda_2e4fee3c7a8d6c3460eb9ae1b4abb4dc>(
    const lambda_2e4fee3c7a8d6c3460eb9ae1b4abb4dc& aFunctor, bool abRemoveFast);
}   // namespace f4m_1416a8b20

// @f4 0x1416a8e70
// BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_4c0aa971614721513b997af605a0fbb9> >   bstarray.h:614
namespace f4m_1416a8cc0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        const uint32_t uiTail = size - uiIndex - 1;
        const uint32_t uiMove = uiTail < 1 ? uiTail : 1;
        static_cast<T*>(Allocator::data)[uiIndex].~T();
        MoveItems(Allocator::data, uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    void* pData;
};

// A loaded idle animation (0x28 bytes; field names assumed).
struct LoadedIdleAnimData
{
public:
    ~LoadedIdleAnimData();

    BSFixedString sAnimFile;          // 0x00
    void* pHandle[2];                 // 0x08
    unsigned __int64 uiRequestID;     // 0x18
    const void* pOwner;               // 0x20
};

// The idle request the lambda looks for (field names assumed).
struct IdleAnimRequest
{
    void* pVtbl;
    BSFixedString sAnimFile;          // 0x08
    void* pData10;
    const void* pOwner;               // 0x18
};

// The lambda in AnimationFileManagerSingleton.cpp that finds the first unrequested entry of an animation and owner
// and drops it.
class lambda_4c0aa971614721513b997af605a0fbb9
{
public:
    bool IsMatch(const LoadedIdleAnimData& arData) const
    {
        return arData.pOwner == rRequest.pOwner && arData.uiRequestID == 0xffffffff && arData.sAnimFile == rRequest.sAnimFile;
    }

    BSContainer::ForEachResult operator()(LoadedIdleAnimData& arData, bool& rbRemove) const
    {
        const bool bMatch = IsMatch(arData);
        rbRemove = bMatch;
        return bMatch ? BSContainer::Stop : BSContainer::Continue;
    }

    const IdleAnimRequest& rRequest;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1416a8cc0
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<LoadedIdleAnimData>::ConditionalRemove<lambda_4c0aa971614721513b997af605a0fbb9>(
    const lambda_4c0aa971614721513b997af605a0fbb9& aFunctor, bool abRemoveFast);
}   // namespace f4m_1416a8cc0

// @f4 0x1416a91e0
// BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_c6e46cb0d4792d75c187bf157593daf2> >   bstarray.h:614
namespace f4m_1416a91f0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString, 8 bytes; its destructor and pointer comparison)
class BSFixedString
{
public:
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;   // 0x0
};

// src: PC_PDB_2019 (LoadedIdleAnimData, 40 bytes: its key at 0x20; names assumed)
struct LoadedIdleAnimData
{
    ~LoadedIdleAnimData();

    char cData00[0x18];
    unsigned __int64 uiRequestID;   // 0x18
    const void* pAnimKey;           // 0x20
};

// The lambda in AnimationFileManagerSingleton.cpp that marks the unrequested loaded idles of one animation.
class lambda_c6e46cb0d4792d75c187bf157593daf2
{
public:
    BSContainer::ForEachResult operator()(const LoadedIdleAnimData& arData, bool& rbRemove) const
    {
        if (arData.pAnimKey == rpAnimKey && arData.uiRequestID == 0xffffffff)
            rbRemove = true;
        return BSContainer::Continue;
    }

    const void* const& rpAnimKey;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1416a91f0
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<LoadedIdleAnimData>::ConditionalRemove<lambda_c6e46cb0d4792d75c187bf157593daf2>(
    const lambda_c6e46cb0d4792d75c187bf157593daf2& aFunctor, bool abRemoveFast);
}   // namespace f4m_1416a91f0

// @f4 0x1416a9380
// BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>::ConstructItems<LoadingIdleAnimData const &>   bstarray.inl:1352
namespace f4m_1416a9390 {
class BSFixedString { public: const char* text; BSFixedString(); BSFixedString& operator=(const BSFixedString&); };


struct Entry;
struct Queue;
extern void BSResource_EntryQueue_Push(Queue*,Entry*);
struct Queue { Entry* head; Entry* tail; uint64_t state; void Push(Entry* entry) { BSResource_EntryQueue_Push(this,entry); } };
struct Database { void Push(Entry* entry) { uint32_t s = writeBucket + 31U; Buckets[static_cast<size_t>(s) & 31U].Push(entry); }
 char streamer[0x22700]; Queue Buckets[32]; volatile unsigned writeBucket; };
extern Database* DAT_1438ccfd0;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry*);
extern void BSResource_EntryQueue_Push(Queue*,Entry*);
struct RefObject { virtual ~RefObject(); volatile long references; };
struct SmartPtr {
    SmartPtr() : pointer(0) {}
    RefObject* pointer;
    void Assign(RefObject* next) {
        RefObject* old = pointer;
        if (next != old) {
            if (next) _InterlockedIncrement(&next->references);
            pointer = next;
            if (old && !_InterlockedDecrement(&old->references)) delete old;
        }
    }
};
struct LoadingIdleAnimData {
    BSFixedString eventName, filename;
    mutable Entry* idle;
    SmartPtr graph, manager;
    LoadingIdleAnimData(const LoadingIdleAnimData& other) : idle(0) {
        eventName = other.eventName;
        filename = other.filename;
        Entry* incoming = other.idle;
        Entry* old = idle;
        if (incoming != old) {
            other.idle = 0;
            idle = incoming;
            if (old) {
                Database* db = DAT_1438ccfd0;
                if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old)) {
                    db->Push(old);
                }
            }
        }
        graph.Assign(other.graph.pointer);
        manager.Assign(other.manager.pointer);
    }
};
struct IdleArray {
    LoadingIdleAnimData* data;
    void BSTArray_ConstructItems(unsigned start, unsigned count, const LoadingIdleAnimData& source);
};
// src: PC_PDB_2019 0x1416a9390
void IdleArray::BSTArray_ConstructItems(unsigned start, unsigned count, const LoadingIdleAnimData& source) {
    LoadingIdleAnimData* current = data + start;
    for(unsigned i = 0; i < count; ++i, ++current)
        new(current) LoadingIdleAnimData(source);
}
}   // namespace f4m_1416a9390

// @f4 0x1416a94e0
// BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>::ConstructItems<BSFixedString const &,BSFixedString const &,BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<   bstarray.inl:1408
namespace f4m_1416a94f0 {
// Constructs a run of idle animation load records in place, each from the same arguments.

// A pooled, reference-counted string.  src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

class BSAnimationDBData;

namespace BShkbHkxDB {
struct DBTraits;
}

namespace BSResource {

template <class Traits>
class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs;
};

template <class Data, class Args>
class Entry;

// A handle to a resource entry; copying hands the entry over to the new handle.  src: PC_PDB_2019
template <class EntryType, class DB>
class RHandleType {
public:
    RHandleType(const RHandleType& other) : entry(other.Release()) {}

    EntryType* Release() const
    {
        EntryType* released = entry;
        entry = 0;
        return released;
    }

    mutable EntryType* entry;
};

}  // namespace BSResource

// The reference count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object)
    {
        _InterlockedIncrement(&object->refCount);
    }
};

// A counted reference to an object.  src: PC_PDB_2019
template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : object(other.object)
    {
        if (other.object) {
            RefCountPolicy::Acquire(other.object);
        }
    }

    T* object;
};

class BShkbAnimationGraph {
public:
    uint64_t unk00;
    long refCount;
};

class BSAnimationGraphManager {
public:
    uint64_t unk00;
    long refCount;
};

typedef BSResource::RHandleType<
    BSResource::Entry<BSAnimationDBData*,
                      BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BShkbHkxDB::DBTraits> >
    AnimationDBHandle;

// An idle animation whose behavior graph is still loading.  src: PC_PDB_2019
struct LoadingIdleAnimData {
    LoadingIdleAnimData(const BSFixedString& name, const BSFixedString& path, const AnimationDBHandle& handle,
                        const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph,
                        const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& manager)
        : name(name), path(path), handle(handle), graph(graph), manager(manager)
    {
    }

    BSFixedString name;
    BSFixedString path;
    AnimationDBHandle handle;
    BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> graph;
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> manager;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A1, class A2, class A3, class A4, class A5>
    void ConstructItems(uint32_t index, uint32_t count, A1&& a1, A2&& a2, A3&& a3, A4&& a4, A5&& a5);
};

// src: PC_PDB_2019 0x1416a94f0
template <class T, class Allocator>
template <class A1, class A2, class A3, class A4, class A5>
void BSTArray<T, Allocator>::ConstructItems(uint32_t index, uint32_t count, A1&& a1, A2&& a2, A3&& a3, A4&& a4,
                                            A5&& a5)
{
    T* item = static_cast<T*>(this->data) + index;
    for (uint32_t i = 0; i < count; ++i, ++item) {
        new (item) T(a1, a2, a3, a4, a5);
    }
}

template void BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::ConstructItems<
    const BSFixedString&, const BSFixedString&, const AnimationDBHandle&,
    const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&,
    const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&>(
    uint32_t, uint32_t, const BSFixedString&, const BSFixedString&, const AnimationDBHandle&,
    const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&,
    const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
}   // namespace f4m_1416a94f0

// @f4 0x1416a95c0
// BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::ConstructItems<BSFixedString const &,BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BS   bstarray.inl:1380
namespace f4m_1416a95d0 {
class BSFixedString  // src: RTTI
{
public:
	BSFixedString(const BSFixedString& a_rhs);

	const char* data;  // 00
};

struct OwnedObject;

struct OwnedPointer
{
	OwnedPointer(OwnedPointer&& a_rhs)
	{
		OwnedObject* moved = a_rhs.ptr;
		a_rhs.ptr = 0;
		ptr = moved;
	}

	OwnedObject* ptr;
};

struct NamedEntry
{
	NamedEntry(const BSFixedString& a_name, OwnedPointer&& a_object, uint64_t a_value) :
		name(a_name), object(static_cast<OwnedPointer&&>(a_object)), unk10(0), index(0xFFFFFFFF), value(a_value)
	{}

	BSFixedString name;    // 00
	OwnedPointer  object;  // 08
	uint64_t      unk10;   // 10
	uint64_t      index;   // 18
	uint64_t      value;   // 20
};

struct NamedEntryArray
{
	void BSTArray_ConstructItems_2(uint32_t a_start, uint32_t a_count, const BSFixedString& a_name, OwnedPointer&& a_object, uint64_t a_value);

	NamedEntry* data;  // 00
};

void NamedEntryArray::BSTArray_ConstructItems_2(uint32_t a_start, uint32_t a_count, const BSFixedString& a_name, OwnedPointer&& a_object, uint64_t a_value)
{
	NamedEntry* entry = data + a_start;
	for (uint32_t i = 0; i < a_count; ++i, ++entry)
		new (entry) NamedEntry(a_name, static_cast<OwnedPointer&&>(a_object), a_value);
}
}   // namespace f4m_1416a95d0

// @f4 0x1416a96c0
// BSAnimationGraphManager::ForEachAnimationGraph<<lambda_1638893e1e4f2f9c8b80aa8bb41e5b6b> >   bsanimationgraphmanager.h:170
namespace f4m_1416a96d0 {
// The names of the allocation contexts are unknown.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// src: symbol map (BSAutoLockWriteLockPolicy<BSReadWriteLock>::Lock / Unlock)
template <class T>
struct BSAutoLockWriteLockPolicy;

template <>
struct BSAutoLockWriteLockPolicy<BSReadWriteLock> {
    static void Lock(BSReadWriteLock& arLock) { arLock.LockForWrite(); }
    static void Unlock(BSReadWriteLock& arLock) { arLock.UnlockWrite(); }
};

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

namespace Private
{
template <class T, class Allocator>
class RemovalArray : public ::BSTArray<T, Allocator> {
public:
    // Q14: The end iterator is rebuilt after each visit. After a fast removal,
    // the item moved into the vacated slot must be visited before advancing.
    class iterator {
    public:
        iterator(RemovalArray* array, uint32_t index) : ptr(array->size == 0 ? 0 : static_cast<T*>(array->data) + index) {}
        ~iterator() {}
        iterator& operator=(const iterator& other)
        {
            if (this != &other)
                ptr = other.ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        T* ptr;
    };

    void DestructItems(uint32_t index, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i)
            (static_cast<T*>(this->data) + index + i)->~T();
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t moveCount = count;
        if (size - index - count < count)
            moveCount = size - index - count;
        DestructItems(index, count);
        MoveItems(this->data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }

    void RemoveAt(uint32_t index, uint32_t count)
    {
        DestructItems(index, count);
        if (size == count) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it(this, 0);
        BSContainer::ForEachResult result = BSContainer::Continue;
        while (it != iterator(this, size) && result == BSContainer::Continue) {
            bool bShouldDelete = false;
            result = aFunctor(*it.ptr, bShouldDelete);
            if (bShouldDelete) {
                uint32_t index;
                if (abRemoveFast) {
                    index = (uint32_t)(it.ptr - static_cast<T*>(this->data));
                    RemoveFast(index, 1);
                    it = iterator(this, index);
                } else {
                    index = (uint32_t)(it.ptr - static_cast<T*>(this->data));
                    RemoveAt(index, 1);
                    it = iterator(this, index);
                }
            } else {
                it.ptr++;
            }
        }
    }
};
}

class BShkbAnimationGraph;
class BSAnimationGraphChannel;
class BSAnimationGraphEvent;
class hkbVariableValue;
struct AnimVariableCacheInfo;

// src: PC_PDB_2019 BSAnimationGraphManager and bssystem/bstsmartpointer.h
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;
template<class T>
class BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> {
public:
    T* pPtr;
};

// src: PC_PDB_2019 LoadedIdleAnimData (40 bytes)
struct LoadedIdleAnimData {
    ~LoadedIdleAnimData();

    BSFixedString AnimationFilename;       // +0x00
    void* IdleHandle;                      // +0x08 BSResource::RHandleType<...>
    void* spBindingWithTriggers;           // +0x10 hkRefPtr<hkbAnimationBindingWithTriggers>
    uint64_t uiTemplate;                   // +0x18
    const uint64_t uiAnimationGraph;       // +0x20
};

// src: symbol map (AnimationFileManagerSingleton::LoadedHandleAndBindingA, AnimationFileManagerSingleton::LoadedIdleLock)
extern Private::RemovalArray<LoadedIdleAnimData, BSTArrayHeapAllocator> DAT_145b02f38;
extern BSReadWriteLock DAT_145b02f50;

// The closure of the lambda that removes the loaded idles bound to a graph; captures by reference.
struct lambda_1638893e1e4f2f9c8b80aa8bb41e5b6b {
    bool& rbRemoved;

    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph>& arGraph) const;
};

struct LoadedIdleGraphMatch {
    bool& rbFound;
    const BSTSmartPointer<BShkbAnimationGraph>& rGraph;
    BSContainer::ForEachResult operator()(LoadedIdleAnimData& arData, bool& abDelete) const
    {
        abDelete = arData.uiAnimationGraph == reinterpret_cast<uint64_t>(rGraph.pPtr);
        rbFound = rbFound || abDelete;
        return BSContainer::Continue;
    }
};

__forceinline BSContainer::ForEachResult lambda_1638893e1e4f2f9c8b80aa8bb41e5b6b::operator()(const BSTSmartPointer<BShkbAnimationGraph>& arGraph) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(DAT_145b02f50);
    bool& rbFound = rbRemoved;
    LoadedIdleGraphMatch kMatch = { rbFound, arGraph };
    DAT_145b02f38.ConditionalRemove(kMatch, true);
    return BSContainer::Continue;
}

typedef BSTSmartPointer<BShkbAnimationGraph> GraphPointer;
// src: PC_PDB_2019 BSAnimationGraphManager::spGraphA, bscore/bstsmallarray.h
template<class T, int N> class BSTSmallArray;
template<> class BSTSmallArray<GraphPointer, 1> : public BSTArray<GraphPointer, BSTSmallArrayHeapAllocator<8> >
{
};
typedef BSTSmallArray<GraphPointer, 1> GraphArray;

// BSTSmallArrayHeapAllocator<8>::ExtendedBuffer has no named record in the PDB.
// The capacity high bit selects the inline slot in the second word.
struct GraphStorage {
    uint32_t capacity;
    union { const GraphPointer* external; unsigned char local[8]; } buffer;
};
static inline const GraphPointer* GraphData(const GraphArray& graphs)
{
    const GraphStorage* s = reinterpret_cast<const GraphStorage*>(graphs.ExtendedBuffer);
    return (s->capacity & 0x80000000u)
        ? reinterpret_cast<const GraphPointer*>(&graphs.ExtendedBuffer[offsetof(GraphStorage, buffer)])
        : s->buffer.external;
}

// src: PC_PDB_2019 BSAnimationGraphVariableCache (64 bytes)
class BSAnimationGraphVariableCache {
public:
    BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator> VariableCacheA;  // +0x00
    BSTArray<hkbVariableValue*, BSTArrayHeapAllocator> VariableQuickLookupA;  // +0x18
    BSSpinLock& rLock;  // +0x30
    BSTSmartPointer<BShkbAnimationGraph> spGraphToCacheFor;  // +0x38
};

// src: PC_PDB_2019 BSAnimationGraphManager (224 bytes)
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    struct DependentManagerSmartPtr;
    struct EventPair;   // BSTTuple<BSFixedString, BSFixedString>

    template<class F> void ForEachAnimationGraph(const F& arFunctorC) const;

    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator> spBoundChannelA;  // +0x10
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator> spBumpedChannelA;  // +0x28
    GraphArray spGraphA;  // +0x40
    BSTArray<DependentManagerSmartPtr, BSTArrayHeapAllocator> spSubManagersA;  // +0x58
    BSTArray<EventPair, BSTArrayHeapAllocator> EventQueueA;  // +0x70
    BSAnimationGraphVariableCache VariableCache;  // +0x88
    mutable BSSpinLock slUpdateLock;  // +0xc8
    mutable BSSpinLock slDependentManagerLock;  // +0xd0
    uint32_t uiActiveGraph;  // +0xd8
    uint32_t uiGenerateDepth;  // +0xdc
};

static_assert(sizeof(LoadedIdleAnimData) == 40, "idle array stride");
static_assert(offsetof(LoadedIdleAnimData, uiAnimationGraph) == 0x20, "graph identity");
static_assert(offsetof(GraphStorage, buffer) == 8, "local slot");
static_assert(sizeof(GraphStorage) == sizeof(BSTSmallArrayHeapAllocator<8>), "small array storage");
static_assert(sizeof(GraphArray) == 0x18, "graph array");
static_assert(offsetof(BSAnimationGraphManager, spGraphA) == 0x40, "graphs");
static_assert(offsetof(BSAnimationGraphManager, slUpdateLock) == 0xc8, "update lock");
static_assert(sizeof(BSAnimationGraphManager) == 0xe0, "manager size");

// src: PC_PDB_2019 0x1416a96d0
template<> void BSAnimationGraphManager::ForEachAnimationGraph<lambda_1638893e1e4f2f9c8b80aa8bb41e5b6b>(const lambda_1638893e1e4f2f9c8b80aa8bb41e5b6b& arFunctorC) const
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x73), false, 0, 0);
    BSAutoLock<BSSpinLock> kLock(slUpdateLock);
    BSContainer::ForEachResult result = BSContainer::Continue;
    uint32_t i = 0;
    while (i < spGraphA.size && result == BSContainer::Continue)
    {
        const GraphPointer& graph = GraphData(spGraphA)[i];
        result = arFunctorC(graph);
        ++i;
    }
}
}   // namespace f4m_1416a96d0

// @f4 0x1416aa080
// LoadedIdleAnimData::~LoadedIdleAnimData
namespace f4m_1416aa090 {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject {};

class BSAnimationDBData;
namespace BShkbHkxDB { struct DBTraits {}; }

namespace BSResource {
    struct EntryBase;
    template <class T, class A> class Entry {};
    template <class D> class EntryDB;
    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };
    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> AnimEntry;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<AnimEntry> aQueues[32];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;

class LoadedIdleAnimData {
public:
    ~LoadedIdleAnimData();
    BSFixedString AnimationFilename;
    BSResource::RHandleType<AnimEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> > IdleHandle;
    hkRefPtr<hkbAnimationBindingWithTriggers> spBindingWithTriggers;
    uint64_t uiTemplate;
    const uint64_t uiAnimationGraph;
};

namespace BSResource {
    template <class T, class DB> inline RHandleType<T, DB>::~RHandleType() {
        T* pEnt = pEntry;
        if (pEnt) {
            DB* pDB = DAT_1438ccfd0;
            if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEnt)) {
                // The ring slot before the current one; kept as add/and like the shipped code.
                const uint32_t& ruiPrev = pDB->uiQueueIndex + 31;
                pDB->aQueues[ruiPrev & 31].Push(pEnt);
            }
        }
    }
}

// src: PC_PDB_2019 0x1416aa090
LoadedIdleAnimData::~LoadedIdleAnimData() {
}
}   // namespace f4m_1416aa090

// @f4 0x1416aa7b0
// `anonymous namespace'::LoadingHandleQueue::AddLoadedIdles   animationfilemanagersingleton.cpp:188
namespace f4m_1416aa7c0 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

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
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }
};

// src: PC_PDB_2019 (LoadingIdleAnimData, 0x28 bytes)
struct LoadingIdleAnimData
{
    char cData[0x28];
};

// src: PC_PDB_2019 (BSTScatterTable building blocks)
struct BSTSetKeyValuePolicy
{
};
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

// The end marker every empty scatter table points at.
extern char DAT_1436cfe80[];

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType Entry;

    BSTScatterTableBase()
        : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<Entry*>(DAT_1436cfe80)), pEntries(0)
    {
    }

protected:
    ~BSTScatterTableBase();

public:
    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
    void* pAllocatorPad;        // 0x18
    Entry* pEntries;            // 0x20
};

template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits>
{
};

// src: PC_PDB_2019 (BSTSet<K>: 8 bytes, then the scatter table)
template <class Key>
class BSTSet
{
public:
    void* pPad00;
    BSTScatterTable<BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> > kTable;   // 0x08
};

// The functor AddLoadedIdles hands to ConditionalRemove (body out of line).  src: PC_PDB_2019 (<lambda_1cc7119b1d08ea4692e995411f8301ce>)
struct lambda_1cc7119b1d08ea4692e995411f8301ce
{
    BSTSet<unsigned __int64>& loadedButNotBound;
    BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>& arCopyTo;

    BSContainer::ForEachResult operator()(LoadingIdleAnimData& arData, bool& abShouldDelete) const
    {
        return lambda_1cc7119b_op_call(arData, abShouldDelete);
    }

    BSContainer::ForEachResult lambda_1cc7119b_op_call(LoadingIdleAnimData& arData, bool& abShouldDelete) const;
};

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::LoadingHandleQueue)
class LoadingHandleQueue
{
public:
    void AddLoadedIdles(BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>& arCopyTo);

    BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator> kQueue;   // 0x00
};

// src: PC_PDB_2019 0x1416aa7c0
void LoadingHandleQueue::AddLoadedIdles(BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>& arCopyTo)
{
    BSTSet<unsigned __int64> loadedButNotBound;
    lambda_1cc7119b1d08ea4692e995411f8301ce kFunctor = { loadedButNotBound, arCopyTo };
    // Hand every queued idle to the functor, dropping the ones it marks, until it says stop.
    BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::iterator it = kQueue.begin();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (it != kQueue.end() && eResult == BSContainer::kContinue)
    {
        bool bshouldDelete = false;
        eResult = kFunctor(*it, bshouldDelete);
        if (bshouldDelete)
            it = kQueue.RemoveAt(it);
        else
            ++it;
    }
}
}
}   // namespace f4m_1416aa7c0
