#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "BSFixedString.h"
#include <string.h>
#include <atomic>
#include <Windows.h>
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417107f0
// SharedBehaviorGraphData::SharedBehaviorGraphData   bssubbehaviorgraphsingleton.cpp:31
namespace f4m_141710800 {
extern const unsigned char DAT_14382e420;
extern const unsigned char DAT_143827bd4;
extern const unsigned char DAT_143827bd0;

// BSTArrayBase::BSTArrayBase() (0x141b10d00); BSTArray.h does not declare it yet, so it is called by placeholder.
void BSTArrayBase_ctor(BSTArrayBase* apArray);

class BSFixedString;
class hkbAnimationBindingWithTriggers;
class hkbBehaviorGraph;
class hkbStateMachine;
class BShkbGlobalTransitionData;
struct BSTSmartPointerHavokRefCount;

template <class T, class RefManager = BSTSmartPointerHavokRefCount>
struct BSTSmartPointer
{
    BSTSmartPointer() : pPtr(0) {}
    T* pPtr;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel(const void* apTerminator)
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator((entry_type*)apTerminator) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase(const void* apTerminator)
        : BSTScatterTableKernel<Traits>(apTerminator), pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > base_type;
    BSTDefaultScatterTable(const void* apTerminator) : base_type(apTerminator) {}
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    BSTHashMapBase(const void* apTerminator) : Traits::table_type(apTerminator) {}
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
public:
    BSTHashMap(const void* apTerminator) : BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >(apTerminator) {}
};

// Capacity at +0 (top bit set while the elements use the local buffer), then the pointer or local buffer.
template <unsigned N>
struct BSTSmallArrayHeapAllocator
{
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000u) {}
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // real inline element storage of the small array
    } kData;
};

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase
{
    BSTArray() { BSTArrayBase_ctor(this); }
};

template <class T, int N>
struct BSTSmallArray : BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

struct LoadedBehavior
{
    void* pUnknown00;   // meaning unknown
};

class SharedBehaviorGraphData
{
public:
    SharedBehaviorGraphData();

    BSTHashMap<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers> > AnimationBindingMap;
    BSTHashMap<BSFixedString, int> mNameToEventID;
    BSTHashMap<BSFixedString, int> mNameToVariableID;
    BSTHashMap<BSFixedString, int> mNameToCharacterPropertyID;
    hkbBehaviorGraph* pRootSubGraph;
    BSTSmallArray<LoadedBehavior, 1> LoadedSubBehaviorA;
    BSTHashMap<unsigned short, hkbStateMachine*> StateMachineTemplateMap;
    BSTSmartPointer<BShkbGlobalTransitionData> spGlobalTransitionData;
};

// src: PC_PDB_2019 0x141710800
SharedBehaviorGraphData::SharedBehaviorGraphData()
    : AnimationBindingMap(&DAT_14382e420),
      mNameToEventID(&DAT_143827bd4),
      mNameToVariableID(&DAT_143827bd4),
      mNameToCharacterPropertyID(&DAT_143827bd4),
      pRootSubGraph(0),
      StateMachineTemplateMap(&DAT_143827bd0)
{
}
}   // namespace f4m_141710800

// @f4 0x1417108a0
// BSSubBehaviorGraphSingleton::BSSubBehaviorGraphSingleton   bssubbehaviorgraphsingleton.cpp:309
namespace f4m_1417108b0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1417108b0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown1417108b0Functor& functor, uint32_t count, uint32_t itemSize);

// The end-of-chain marker shared by empty scatter tables.
extern uint32_t DAT_14382e424;

// A BSTHashMap<SubgraphHandle, NiPointer<BSSubBehaviorGraphSingletonData> >.  src: PC_PDB_2019 (48 bytes)
struct Unknown1417108b0Map {
    Unknown1417108b0Map() : capacity(0), freeCount(0), good(0), sentinel(&DAT_14382e424), entries(nullptr) {}

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    const uint32_t* sentinel;
    uint64_t allocatorPad;
    void* entries;
};

// A BSTArray<unsigned char>.
struct Unknown1417108b0Array {
    explicit Unknown1417108b0Array(uint32_t reserve)
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        InitialReserve(reserve);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown1417108b0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(uint8_t));
        functor.vtable = DAT_142c496c8;
    }

    void Add(const uint8_t& item)
    {
        Unknown1417108b0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint8_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<uint8_t*>(allocator.data) + index) uint8_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A BSSpinLock that starts unlocked.
struct Unknown1417108b0Lock : BSSpinLock {
    Unknown1417108b0Lock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// The empty singleton base.  src: PC_PDB_2019 BSSubBehaviorGraphSingleton (base)
class BSSubBehaviorGraphSingleton;

// The singleton's instance.
extern BSSubBehaviorGraphSingleton* DAT_145b03590;

template <class T, class Storage>
struct BSTSingletonSDM {
    BSTSingletonSDM() { DAT_145b03590 = static_cast<T*>(this); }

    uint8_t unk00;
};
struct BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 BSSubBehaviorGraphSingleton
class BSSubBehaviorGraphSingleton : public BSTSingletonSDM<BSSubBehaviorGraphSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    BSSubBehaviorGraphSingleton();

    Unknown1417108b0Map SubBehaviorMap;
    Unknown1417108b0Array SubBehaviorIDSetA;
    Unknown1417108b0Lock InternalsLock;
};

// Registers the singleton and fills the free sub-behavior id set with 0..127.
// src: PC_PDB_2019 0x1417108b0
BSSubBehaviorGraphSingleton::BSSubBehaviorGraphSingleton() : SubBehaviorIDSetA(127)
{
    for (uint8_t i = 1; i < 128; ++i) {
        SubBehaviorIDSetA.Add(i);
    }
}
}   // namespace f4m_1417108b0

// @f4 0x141710990
// BSSubBehaviorGraphSingleton::~BSSubBehaviorGraphSingleton   bssubbehaviorgraphsingleton.cpp:317
namespace f4m_1417109a0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_1417109a0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_1417109a0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Member_FUN_141713670
{
public:
    ~Member_FUN_141713670() throw();
    char pad[0x28];
};

class Holder_1417109a0
{
public:
    void BSSubBehaviorGraphSingleton_dtor();

    char pad00[0x10];
    Member_FUN_141713670 member;            // 0x10
    BSTArray_1417109a0<void*> entries;      // 0x38
};

extern Holder_1417109a0* DAT_145b03590;

void Holder_1417109a0::BSSubBehaviorGraphSingleton_dtor()
{
    this->Holder_1417109a0::~Holder_1417109a0();
    DAT_145b03590 = 0;
}
}   // namespace f4m_1417109a0

// @f4 0x1417109f0
// BSSubBehaviorGraphSingleton::InitSDM   bssubbehaviorgraphsingleton.cpp:322
namespace f4m_141710a00 {
extern unsigned char DAT_145b04790[];
extern unsigned char DAT_145b047f0[];
extern void* DAT_145b03590;
extern void* DAT_145b04780;
void* BSSubBehaviorGraphSingleton_ctor(void*);
void* CleanupQueue_ctor(void*);

void BSSubBehaviorGraphSingleton_InitSDM()
{
    if (DAT_145b03590 == 0)
    {
        DAT_145b03590 = BSSubBehaviorGraphSingleton_ctor(DAT_145b04790);
    }
    if (DAT_145b04780 == 0)
    {
        DAT_145b04780 = CleanupQueue_ctor(DAT_145b047f0);
    }
}
}   // namespace f4m_141710a00

// @f4 0x141710a40
// BSSubBehaviorGraphSingleton::KillSDM   bssubbehaviorgraphsingleton.cpp:328
namespace f4m_141710a50 {
// src: PC_PDB_2019 0x141710a50

extern "C" void BSTArrayBase_dtor(uint32_t* size);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);
extern "C" void BSTScatterTableBase_dtor(void* table);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t pad14;
    void Destroy() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(&this->size);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class CleanupQueue {
public:
    virtual ~CleanupQueue();
};

class BSSubBehaviorGraphSingleton {
public:
    uint8_t pad00[0x10];
    uint8_t SubBehaviorMap[0x28];
    BSTArray<unsigned char> SubBehaviorIDSetA;
    BSSpinLock InternalsLock;

    static void KillSDM();
};

extern "C" BSSubBehaviorGraphSingleton* DAT_145b03590;
extern "C" CleanupQueue* DAT_145b04780;

void BSSubBehaviorGraphSingleton::KillSDM() {
    BSSubBehaviorGraphSingleton* inst = DAT_145b03590;
    if (inst) {
        inst->SubBehaviorIDSetA.Destroy();
        BSTScatterTableBase_dtor(inst->SubBehaviorMap);
        DAT_145b03590 = nullptr;
    }
    if (DAT_145b04780) {
        DAT_145b04780->~CleanupQueue();
        DAT_145b04780 = nullptr;
    }
}
}   // namespace f4m_141710a50

// @f4 0x141711140
// `anonymous namespace'::QueuedSubBehaviorHandles::DoOnCollectionFinished   bssubbehaviorgraphsingleton.cpp:595
namespace f4m_141711150 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
}

struct AutoMemContext {
    uint32_t prev;
    AutoMemContext(uint32_t ctx) throw() { // Q14: target has no EH frame
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~AutoMemContext() throw() { // Q14: target has no EH frame
        etMemContextS = prev;
    }
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BSAnimationDBData;

namespace BShkbHkxDB {
struct DBTraits {};
}

namespace BSResource {
class IEntryDB {
public:
    class PostFlushNotify {
    public:
        virtual ~PostFlushNotify() throw(); // Q14: target has no EH frame
        virtual bool OnPostFlush() throw(); // Q14: target has no EH frame
    };
};

template <class T>
class EntryDB {};

template <class Traits, class DB>
class EntryDBTraits {
public:
    struct CArgs {};
};

template <class T, class Args>
class Entry {};

template <class EntryT, class DBT>
class RHandleType {
public:
    void* pEntry;
};
}

typedef BSResource::RHandleType<
    BSResource::Entry<
        BSAnimationDBData*,
        BSResource::EntryDBTraits<
            BShkbHkxDB::DBTraits,
            BSResource::EntryDB<BShkbHkxDB::DBTraits>
        >::CArgs
    >,
    BSResource::EntryDB<BShkbHkxDB::DBTraits>
> HkxDBHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* pObject = 0) throw() { // Q14: target has no EH frame
        m_pObject = pObject;
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& ptr) throw() { // Q14: target has no EH frame
        T* p = ptr.m_pObject;
        m_pObject = p;
        if (p) {
            p->IncRefCount();
        }
    }

    ~NiPointer() throw() { // Q14: target has no EH frame
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* pObject) throw() { // Q14: target has no EH frame
        T* pTmp = m_pObject;
        if (pTmp != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            m_pObject = pObject;
            if (pTmp) {
                pTmp->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& ptr) throw() { // Q14: target has no EH frame
        return operator=(ptr.m_pObject);
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

struct BSTSmartPointerGamebryoRefCount {
    template <class T>
    static void IncrementRef(T* p) throw() { // Q14: target has no EH frame
        _InterlockedIncrement(&p->refCount);
    }
    template <class T>
    static void DecrementRef(T* p) throw() { // Q14: target has no EH frame
        if (p) {
            p->DecRefCount();
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerGamebryoRefCount>
class BSTSmartPointer {
public:
    T* ptr;

    BSTSmartPointer() throw() : ptr(0) {} // Q14: target has no EH frame
    BSTSmartPointer(const BSTSmartPointer& other) throw() : ptr(other.ptr) { // Q14: target has no EH frame
        if (ptr) {
            RefCountPolicy::IncrementRef(ptr);
        }
    }
    ~BSTSmartPointer() throw() { // Q14: target has no EH frame
        RefCountPolicy::DecrementRef(ptr);
    }

    BSTSmartPointer& operator=(T* p) throw() { // Q14: target has no EH frame
        T* old = ptr;
        if (old != p) {
            if (p) {
                RefCountPolicy::IncrementRef(p);
            }
            ptr = p;
            RefCountPolicy::DecrementRef(old);
        }
        return *this;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other) throw() { // Q14: target has no EH frame
        return operator=(other.ptr);
    }

    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

class BSSubBehaviorGraphSingletonData {
public:
    virtual ~BSSubBehaviorGraphSingletonData() throw(); // Q14: target has no EH frame
    char pad_0008[0x28];
    long refCount;

    void IncRefCount() {
        _InterlockedIncrement(&refCount);
    }
    unsigned int DecRefCount() throw() { // Q14: target has no EH frame
        unsigned int uiCount = _InterlockedDecrement(&refCount);
        if (!uiCount) {
            delete this;
        }
        return uiCount;
    }

    void OnLoadFinished() throw(); // Q14: target has no EH frame
};

class QueuedFile {
public:
    virtual ~QueuedFile() throw(); // Q14: target has no EH frame
    char pad_0008[0x07];
    uint8_t priority;
    char pad_0010[0x20];
    long refCount;
    char pad_0034[0x2C];

    unsigned int DecRefCount() throw() { // Q14: target has no EH frame
        unsigned int uiCount = _InterlockedDecrement(&refCount);
        if (!uiCount) {
            delete this;
        }
        return uiCount;
    }

    void QueueMe() throw(); // Q14: target has no EH frame
};

template <class T>
class BSAutoQueuedResourceCollection {
public:
    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
    QueuedFile* pParent;
    uint32_t priority;

    BSAutoQueuedResourceCollection(QueuedFile* parent, uint8_t prio) throw() // Q14: target has no EH frame
        : spCollection() {
        pParent = parent;
        priority = prio;
    }

    virtual ~BSAutoQueuedResourceCollection() throw() { // Q14: target has no EH frame
        if (spCollection) {
            spCollection->QueueMe();
        }
    }

    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->() throw(); // Q14: target has no EH frame
};

struct QueuedSubBehaviorEntry {
    HkxDBHandle handle;
    BSFixedString name;
    uint64_t extra;
};

template <class T, uint32_t N>
class SmallResourceArray {
public:
    uint32_t capacity;
    uint32_t pad_04;
    union {
        T* heap;
        char local[sizeof(T) * N];
    } data;
    uint32_t count;

    __forceinline const T* Data() const {
        return (capacity >> 31) ? reinterpret_cast<const T*>(data.local) : data.heap;
    }

    __forceinline const T& operator[](uint32_t idx) const {
        return Data()[idx];
    }
};

namespace BShkbHkxDB {

class QueuedHandles : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    char pad_0068[0x20];
    SmallResourceArray<QueuedSubBehaviorEntry, 2> resources;
    char pad_00c8[0x18];

protected:
    template <class F>
    void ForEachLoadedHandle(F& arFunctor) const throw(); // Q14: target has no EH frame
};

template <class F>
void QueuedHandles::ForEachLoadedHandle(F& arFunctor) const throw() { // Q14: target has no EH frame
    BSContainer::ForEachResult res = BSContainer::kContinue;
    for (uint32_t i = 0; i < resources.count && res == BSContainer::kContinue; ++i) {
        res = arFunctor(resources[i].name, resources[i].handle);
    }
}

}

namespace {

class QueuedSubBehaviorHandles;

struct LoadAppropriateDataFunctor {
    BSSubBehaviorGraphSingletonData* pData;
    BSAutoQueuedResourceCollection<QueuedSubBehaviorHandles>* pCollection;
    bool bMore;

    LoadAppropriateDataFunctor(const NiPointer<BSSubBehaviorGraphSingletonData>& data,
                               BSAutoQueuedResourceCollection<QueuedSubBehaviorHandles>* coll) throw() { // Q14: target has no EH frame
        pData = data;
        pCollection = coll;
        bMore = false;
    }

    BSContainer::ForEachResult operator()(const BSFixedString& name, const HkxDBHandle& handle) throw(); // Q14: target has no EH frame
};

class QueuedSubBehaviorHandles : public BShkbHkxDB::QueuedHandles {
public:
    NiPointer<BSSubBehaviorGraphSingletonData> spData;

private:
    // Processes completed sub-behavior handle loads and queues follow-up loads or finalizes.
    // src: symbol index (?DoOnCollectionFinished@QueuedSubBehaviorHandles@?A0x011e4942@@EEAAXXZ)
    virtual void DoOnCollectionFinished();
};

void QueuedSubBehaviorHandles::DoOnCollectionFinished() {
    AutoMemContext memCtx(0x73);
    NiPointer<BSSubBehaviorGraphSingletonData> localData(spData);
    if (localData) {
        BSAutoQueuedResourceCollection<QueuedSubBehaviorHandles> nextCollection(this, priority);
        LoadAppropriateDataFunctor functor(localData, &nextCollection);
        ForEachLoadedHandle(functor);
        if (functor.bMore) {
            nextCollection->spData = localData;
        } else {
            localData->OnLoadFinished();
        }
    }
    spData = 0;
}

}
}   // namespace f4m_141711150

// @f4 0x141711320
// <lambda_a86ae8b25739c77abd19b2dca890e80e>::operator()   bssubbehaviorgraphsingleton.cpp:220
namespace f4m_141711330 {
struct FixedString;
struct TextField;

// Menu with a text field and a pending-update flag.
struct TextMenu
{
    uint8_t headerData[0x158];
    TextField* field;        // 0x158
    uint8_t pad160[0x44];
    bool needsUpdate;        // 0x1a4
};

// Callback state: the menu it updates.
struct SetTextCallback
{
    TextMenu* menu;

    int lambda_a86ae8b2_op_call(const FixedString& text);
};

const char* BSFixedString_QString(const FixedString& text);
void BShkbHkxDB_QueuedHandles_AddhkxRequestExtensionFixed(TextField* field, const char* text);

// Puts the text into the menu's field when it has one and marks the menu for update.
int SetTextCallback::lambda_a86ae8b2_op_call(const FixedString& text)
{
    if (menu->field)
        BShkbHkxDB_QueuedHandles_AddhkxRequestExtensionFixed(menu->field, BSFixedString_QString(text));
    menu->needsUpdate = true;
    return 1;
}
}   // namespace f4m_141711330

// @f4 0x1417115f0
// `anonymous namespace'::GetAnimationFilenameFromPath   bssubbehaviorgraphsingleton.cpp:456
namespace f4m_141711600 {
// Real name: anonymous namespace::GetAnimationFilenameFromPath  // src: PC_PDB_2019 0x141711600
// Splits an animation file path into its extension and the extension-less filename.

// src: PDB 1.10.155 BSStaticStringT<260>
struct StaticString260
{
    char pMemberString[260];
    const char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

extern "C" {
extern const unsigned char DAT_142c4bb83[];

bool BSStringT_Set(StaticString260* self, const char* text, unsigned __int64 length);
bool FilePathUtilities_SplitPath(const char* path, StaticString260* directory, StaticString260* filename);
bool FilePathUtilities_SplitExt(const char* path, StaticString260* name, StaticString260* extension);
BSFixedString* BSFixedString_ctor(BSFixedString* self, const char* text);
BSFixedString& BSFixedString_op_assign(BSFixedString* self, BSFixedString&& other);
void BSFixedString_dtor(BSFixedString* self);
}

void GetAnimationFilenameFromPath_f(const char* apAnimationFilePath, StaticString260* arFilenameWithExtension,
                   BSFixedString* arFilenameSansExtension)
{
    StaticString260 tempString;
    StaticString260 animNameWithoutExtension;

    tempString.pString = nullptr;
    animNameWithoutExtension.pString = nullptr;
    animNameWithoutExtension.sLen = 0;
    animNameWithoutExtension.sMaxLen = 0;
    tempString.sLen = 0;
    tempString.sMaxLen = 0;

    BSStringT_Set(arFilenameWithExtension, apAnimationFilePath, 0);

    const char* animationName = reinterpret_cast<const char*>(DAT_142c4bb83);
    const char* pathForSplit =
        arFilenameWithExtension->pString ? arFilenameWithExtension->pString : animationName;
    FilePathUtilities_SplitPath(pathForSplit, &tempString, arFilenameWithExtension);

    const char* pathForExtension =
        arFilenameWithExtension->pString ? arFilenameWithExtension->pString : animationName;
    FilePathUtilities_SplitExt(pathForExtension, &animNameWithoutExtension, &tempString);

    if (animNameWithoutExtension.pString != nullptr)
        animationName = animNameWithoutExtension.pString;

    BSFixedString nameHolder;
    BSFixedString* constructed = BSFixedString_ctor(&nameHolder, animationName);
    BSFixedString_op_assign(arFilenameSansExtension, static_cast<BSFixedString&&>(*constructed));
    BSFixedString_dtor(&nameHolder);
}
}   // namespace f4m_141711600

// @f4 0x141711a20
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::Add<hkStringPtr>   bstarray.inl:629
namespace f4m_141711a30 {
struct Object;
struct Object2;

struct Object
{
    void** m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object2
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c496c8;
extern unsigned char DAT_142c4a948[];
Object2* hkStringPtr_ctor(void*, void*);
void hkStringPtr_dtor(Object2*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void BSFixedString_ctor(void*, unsigned __int64);

int BSTArray_Add_2(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    __int64 tmp2;
    int value = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c4a948;
    unsigned int result = BSTArrayBase_AddUninitialized(&apArg1->m10, &tmp, value, 8);
    tmp.m0 = &DAT_142c496c8;
    if (result != -1)
    {
        Object2* result2 = hkStringPtr_ctor(&tmp2, apArg2);
        void** dest = apArg1->m0 + result;
        Object2* result3 = result2;
        if (dest)
        {
            BSFixedString_ctor(dest, ((unsigned __int64)result3->m0) & 0xfffffffffffffffe);
        }
        hkStringPtr_dtor(result3);
    }
    hkStringPtr_dtor((Object2*)apArg2);
    return result;
}
}   // namespace f4m_141711a30

// @f4 0x141711ad0
// IDDQueueCollection::AddToQueue<NiPointer<BSSubBehaviorGraphSingletonData>,CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,D   ideferreddeleter.h:479
namespace f4m_141711ae0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_141711ae0
{
    explicit ScopedMemoryContext_141711ae0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141711ae0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class BSSubBehaviorGraphSingletonData
{
public:
    virtual ~BSSubBehaviorGraphSingletonData();
    char pad08[0x30 - 8];
    volatile long m_uiRefCount;     // 0x30
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& other) throw() : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement((long*)&m_pObject->m_uiRefCount);
    }
    ~NiPointer() throw()
    {
        if (m_pObject && AtomicDecrement((long*)&m_pObject->m_uiRefCount) == 0)
            delete m_pObject;
    }
    T* m_pObject;
};

template <class T, int N>
class QueueWithOverflow
{
public:
    void Push(const T& item) throw();
    char data[0xF00];
};

class IGCQueue_141711ae0
{
public:
    virtual bool IsEnabled();
};

class CleanupQueue_141711ae0 : public IGCQueue_141711ae0
{
public:
    char pad08[0x80 - 8];
    QueueWithOverflow<NiPointer<BSSubBehaviorGraphSingletonData>, 64> ItemQueue;   // 0x80
};

void IDDQueueCollection_AddToQueue(IGCQueue_141711ae0* collection, const NiPointer<BSSubBehaviorGraphSingletonData>& aObject, CleanupQueue_141711ae0& aQueue)
{
    if (collection->IsEnabled())
    {
        ScopedMemoryContext_141711ae0 scope(0x73);
        aQueue.ItemQueue.Push(aObject);
    }
    else
    {
        ScopedMemoryContext_141711ae0 scope(0x73);
        NiPointer<BSSubBehaviorGraphSingletonData> discarded(aObject);
    }
}
}   // namespace f4m_141711ae0

// @f4 0x141711bb0
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphHandle,NiPointer<BSSubBehaviorGraphSingletonData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphHandle>,BSTScatterTableHe   bstscattertable.h:606
namespace f4m_141711bc0 {
struct RefObj_141711bc0 {
    virtual ~RefObj_141711bc0();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr_141711bc0 {
    RefObj_141711bc0* ptr;

    __forceinline ~NiPtr_141711bc0() {
        RefObj_141711bc0* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }

};

struct ScatterEntry_141711bc0 {
    uint64_t key;
    NiPtr_141711bc0 value;
    ScatterEntry_141711bc0* next;

    __forceinline ~ScatterEntry_141711bc0() {
        next = 0;
    }
};

struct AlwaysMatch_141711bc0 {};

struct ScatterTable_141711bc0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141711bc0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_141711bc0* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_141711bc0* pred);
};

// src: PC_PDB_2019 0x141711bc0
bool ScatterTable_141711bc0::ConditionalRemoveAt(ScatterEntry_141711bc0* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_141711bc0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_141711bc0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_141711bc0* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_141711bc0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_141711bc0();
                    } else {
                        cur->~ScatterEntry_141711bc0();
                        memcpy_s(cur, sizeof(ScatterEntry_141711bc0), next, sizeof(ScatterEntry_141711bc0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141711bc0

// @f4 0x141711d00
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::ConstructItems<hkStringPtr>   bstarray.inl:1352
namespace f4m_141711d10 {
extern void hkStringPtr_dtor(uint64_t);
extern void BSFixedString_ctor(uint64_t, uint64_t);

void BSTArray_ConstructItems(int64_t *argument1,uint32_t argument2,uint32_t argument3,uint64_t *argument4)
{
  int64_t value1;
  uint64_t value2;

  value1 = *argument1 + (uint64_t)argument2 * 8;
  if (argument3 != 0) {
    value2 = (uint64_t)argument3;
    do {
      if (value1 != 0) {
        BSFixedString_ctor((uint64_t)(value1), (uint64_t)(*argument4 & 0xfffffffffffffffe));
      }
      value1 = value1 + 8;
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  hkStringPtr_dtor((uint64_t)(argument4));
  return;
}
}   // namespace f4m_141711d10

// @f4 0x141711d60
// Find<BSFixedString,ArrayEqualFunctor<BSFixedString,hkStringPtr>,BSTArrayHeapAllocator,hkStringPtr>   bstarrayalg.h:197
namespace f4m_141711d70 {
extern "C" bool op_equals(void* a, uint64_t b);

struct Cls_141711d70 {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" uint32_t Find_f(Cls_141711d70* self, uint64_t* key, uint32_t start)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = start;
    while (i < count && idx == 0xFFFFFFFF) {
        void** data = self->data;
        uint64_t k = *key & 0xFFFFFFFFFFFFFFFEULL;
        if (op_equals(&data[i], k)) {
            idx = i;
        }
        ++i;
    }
    return idx;
}
}   // namespace f4m_141711d70

// @f4 0x141711de0
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::ForEach<<lambda_a86ae8b25739c77abd19b2dca890e80e> >   bstarray.h:712
namespace f4m_141711df0 {
struct Target_141711df0
{
    char pad[0x158];
    void* field158;         // 0x158
    char pad160[0x1a4 - 0x160];
    uint8_t dirty;          // 0x1a4
};

struct Visitor_141711df0
{
    Target_141711df0* target;
};

struct Name_141711df0
{
    const char* value;
};

const char* BSFixedString_QString(Name_141711df0* name);
void BShkbHkxDB_QueuedHandles_AddhkxRequestExtensionFixed(void* list, const char* value);

struct NameArray_141711df0
{
    Name_141711df0* data;       // 0x00
    char pad08[8];
    uint32_t size;              // 0x10

    Name_141711df0* begin() { return size == 0 ? 0 : data; }
    Name_141711df0* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach(Visitor_141711df0* visitor);
};

int NameArray_141711df0::BSTArray_ForEach(Visitor_141711df0* visitor)
{
    Name_141711df0* it = begin();
    Name_141711df0* last = end();
    for (; it != last; ++it)
    {
        if (visitor->target->field158)
            BShkbHkxDB_QueuedHandles_AddhkxRequestExtensionFixed(visitor->target->field158, BSFixedString_QString(it));
        visitor->target->dirty = 1;
    }
    return 1;
}
}   // namespace f4m_141711df0

// @f4 0x141711e60
// BShkbHkxDB::QueuedHandles::ForEachLoadedHandle<`anonymous namespace'::LoadAppropriateDataFunctor>   bshkbhkxdb.h:347
namespace f4m_141711e70 {
// ForEachLoadedHandle: run a functor over the queued handles that have loaded.

struct QueuedHandle {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
};

// The functor is a separate function in the anonymous namespace; it is bound by
// its address.  It returns 1 to keep going.
extern int LoadAppropriateDataFunctor_op_call(void* functor, void* next, void* current);

// Small array whose first two elements live in the object itself.
template <class T, int N>
class SmallArray {
public:
    uint32_t GetSize() const { return m_size; }

    T& operator[](uint32_t index) { return Data()[index]; }

    T* Data() { return (m_capacityAndFlags >> 31) != 0 ? m_inline : m_data; }

private:
    uint32_t m_capacityAndFlags;   // bit 31 says the storage is inline
    union {
        T* m_data;
        T m_inline[N];
    };
    uint32_t m_size;
};

// Stand-in for BShkbHkxDB::QueuedHandles while the shared header is built.
class QueuedHandles {
public:
    uint8_t m_unknown0[0x88];
    SmallArray<QueuedHandle, 2> m_handles;   // 0x88: flags, storage at 0x90, size at 0xc0
};

int BShkbHkxDB_QueuedHandles_ForEachLoadedHandle(QueuedHandles* self, void* functor)
{
    int result = 1;
    for (uint32_t i = 0; i < self->m_handles.GetSize() && result == 1; ++i) {
        result = LoadAppropriateDataFunctor_op_call(functor, &self->m_handles[i].field_08, &self->m_handles[i].field_00);
    }
    return result;
}
}   // namespace f4m_141711e70

// @f4 0x141711f80
// IsInArray<BSFixedString,ArrayEqualFunctor<BSFixedString,hkStringPtr>,BSTArrayHeapAllocator,hkStringPtr>   bstarrayalg.h:305
namespace f4m_141711f90 {
struct Object
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

bool op_equals(void** entry, void* value);

bool IsInArray_f(Object* object, void** target)
{
    uint32_t index = 0;
    uint32_t count = object->count;
    int found = -1;
    if (count)
    {
        do
        {
            if (found != -1)
                break;
            if (op_equals(&object->entries[index], (void*)((uintptr_t)*target & ~1)))
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace f4m_141711f90

// @f4 0x141712000
// IsInArray<BSFixedString,BSTArrayHeapAllocator,hkStringPtr>   bstarrayalg.h:310
namespace f4m_141712010 {
struct BSFixedString
{
    void* entry;

    bool op_equals(const char* text) const;
};

// A string handle whose low bit is a flag.
struct TaggedString
{
    uintptr_t raw;

    const char* GetText() const { return reinterpret_cast<const char*>(raw & ~static_cast<uintptr_t>(1)); }
};

struct NameArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool IsInArray_2(const TaggedString& name);
};

// Returns whether any name in the array equals the given string.
bool NameArray::IsInArray_2(const TaggedString& name)
{
    uint32_t count = size;
    int index = -1;
    for (uint32_t i = 0; i < count && index == -1; ++i)
    {
        if (static_cast<BSFixedString*>(data)[i].op_equals(name.GetText()))
            index = static_cast<int>(i);
    }
    return index != -1;
}
}   // namespace f4m_141712010

// @f4 0x141712080
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphHandle,NiPointer<BSSubBehaviorGraphSingletonData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphHandle>,BSTScatterTableHeap   bstscattertable.h:962
namespace f4m_141712090 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x4];
    unsigned int m4;
    int m8;
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8;
    void* m10;
};

struct Object3
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    long m30;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void BSTScatterTableBase_KillTable(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m10 != zero)
                {
                    ((void (*)(void*, void*))apArg2)(pTable, (uint8_t*)pTable + 8);
                    Object3* value = pTable->m8;
                    pTable->m10 = zero;
                    if (value != nullptr)
                    {
                        long refCount = _InterlockedDecrement(&value->m30);
                        if (refCount == 0)
                        {
                            value->vf0(1);
                        }
                    }
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x18);
            } while (count != 0);
        }
        if (apArg3 != 0)
        {
            Object2* block = (Object2*)apArg1->m20;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, block, 0);
            apArg1->m4 = 0;
            apArg1->m20 = zero;
        }
    }
    else
    {
        apArg1->m4 = 0;
    }
    int value2 = apArg1->m4;
    apArg1->m8 = value2;
    apArg1->mc = value2;
}
}   // namespace f4m_141712090

// @f4 0x141712270
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::ProcessBusyHandles<<lambda_506b67641ed97b4158bd0c350d929172> >   bsqueuedresourcecollection.h:192
namespace f4m_141712280 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry(void*, void*, uint32_t);
}
extern void* DAT_1438ccfd0;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_141712280

// @f4 0x141712390
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::ProcessBusyHandles<<lambda_696994dcb3f181f4c79d1ae194919d60> >   bsqueuedresourcecollection.h:192
namespace f4m_1417123a0 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int BSQueuedResourceCollection_ProcessBusyHandles_2(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = DAT_1438ccfd0;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        BSResource_EntryDBBase_ForceLoadEntry(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace f4m_1417123a0

// @f4 0x141712e10
// CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue<`anonymous namespace'::BSSubBehav   ideferreddeleter.h:513
namespace f4m_141712e20 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142dc1f88;   // CleanupQueue vftable
extern void* DAT_145b04780;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor(ItemQueue_140d261c0* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145b04780 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142dc1f88;
    queue.Init();
    if (DAT_145a73d10)
        IDDQueueCollection_RegisterQueue(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_141712e20

// @f4 0x141712f50
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSSubBehaviorGraphSingletonData>,128,0>,NiPointer<BSSubBehaviorGraphSingletonData>,64,0>::ObjQueueBase<BSTLocklessQueue::Ptr   bstlocklessqueue.h:386
namespace f4m_141712f60 {
struct SubBehaviorGraphSingletonDataQueueItem {
    void* object;

    SubBehaviorGraphSingletonDataQueueItem() : object(0) {}
};

struct SubBehaviorGraphSingletonDataPointerQueue {
    SubBehaviorGraphSingletonDataQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    SubBehaviorGraphSingletonDataPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add(SubBehaviorGraphSingletonDataPointerQueue* queue, SubBehaviorGraphSingletonDataQueueItem* item);

// src: Reasoned from the BSSubBehaviorGraphSingletonDataQueuePolicy caller and the BSTLocklessQueue object layout.
struct SubBehaviorGraphSingletonDataObjectQueue {
    SubBehaviorGraphSingletonDataQueueItem data[64];
    SubBehaviorGraphSingletonDataPointerQueue queued;
    SubBehaviorGraphSingletonDataPointerQueue free;

    SubBehaviorGraphSingletonDataObjectQueue();
};

SubBehaviorGraphSingletonDataObjectQueue::SubBehaviorGraphSingletonDataObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add(&free, &data[i]);
}
}   // namespace f4m_141712f60

// @f4 0x141713380
// BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask::BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask   bssubbehaviorgraphsingleton.cpp:289
namespace f4m_141713390 {
extern "C" void IOTask_ctor(void* self, int a, uint8_t b);
extern "C" void* DAT_142dc1fc8;

struct Ref_141713390 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls_141713390 {
    void* vtable;
    uint8_t unk08[0x38];
    Ref_141713390* ptr40;
};

extern "C" Cls_141713390* BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_ctor(Cls_141713390* self, Ref_141713390** src)
{
    IOTask_ctor(self, 2, 1);
    self->vtable = &DAT_142dc1fc8;
    Ref_141713390* p = *src;
    self->ptr40 = p;
    p = *src;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    self->ptr40 = p;
    return self;
}
}   // namespace f4m_141713390

// @f4 0x141713410
// `anonymous namespace'::QueuedSubBehaviorHandles::QueuedSubBehaviorHandles   bssubbehaviorgraphsingleton.cpp:41
namespace f4m_141713420 {
struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
	char pad68[0x18];
	volatile unsigned char u80;
	char pad81[0x5f];
	volatile unsigned __int64 ue0;
};
extern void* DAT_142dc1e18[];
void BShkbHkxDB_QueuedHandles_ctor(Object* apThis);
extern void* DAT_142dc1ed0[];

Object* QueuedSubBehaviorHandles_ctor(Object* apThis)
{
	BShkbHkxDB_QueuedHandles_ctor(apThis);
	apThis->pVtable = DAT_142dc1e18;
	apThis->pVtable60 = DAT_142dc1ed0;
	apThis->ue0 = 0;
	apThis->u80 = 0;
	return apThis;
}
}   // namespace f4m_141713420

// @f4 0x141713450
// BSAutoQueuedResourceCollection<`anonymous namespace'::QueuedSubBehaviorHandles>::~BSAutoQueuedResourceCollection<`anonymous namespace'::QueuedSubBehaviorHandles>   bsqueuedresourcecollection.h:310
namespace f4m_141713460 {
class DispatchInterface141713460_3d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t QueuedFile_QueueMe(uint64_t);

extern unsigned char DAT_142dc2020[];

void BSAutoQueuedResourceCollection_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142dc2020);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value191 == 0)) {
        QueuedFile_QueueMe(value191);
    }
    const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value331 == 0)) {
        const uint32_t atomicValue421 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value331 + 0x30)->fetch_sub(1) - 1);
        if (!(atomicValue421 != 0)) {
            const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value331);
            reinterpret_cast<DispatchInterface141713460_3d*>(value331)->Invoke(1);
        }
    }
}
}   // namespace f4m_141713460

// @f4 0x141713520
// BSTObjectArena<NiPointer<BSSubBehaviorGraphSingletonData>,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<NiPointer<BSSubBehaviorGraphSingletonData>,BSTObjectArenaHeapAlloc,256>   bstobjectarena.h:149
namespace f4m_141713530 {
struct RefObj_141713530 {
    virtual void DeleteObj(int freeMem);
    uint64_t headerFields[5];
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteObj(1);
        }
        return remaining;
    }
};
struct QueueElem_141713530 {
    RefObj_141713530* ptr;
    ~QueueElem_141713530() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_141713530 {
    QueueElem_141713530 items[256];
    QueuePage_141713530* next;
};

struct PagedQueue_141713530 {
    QueuePage_141713530* headPage;
    QueuePage_141713530** tailNextPtr;
    QueuePage_141713530* tailPage;
    QueuePage_141713530* freePages;
    QueueElem_141713530* writePtr;
    QueueElem_141713530* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_141713530* queue, QueuePage_141713530* page);

inline void PagedQueue_141713530::ReleaseHeadPage(bool freeMem) {
    QueuePage_141713530* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_141713530(PagedQueue_141713530* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_141713530();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_141713530* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_141713530

// @f4 0x141713660
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphHandle,NiPointer<BSSubBehaviorGraphSingletonData>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphHandle>,BSTScatterTableHeap   bstscattertable.h:1024
namespace f4m_141713670 {
struct OwnedObject;

struct RefObject_141713670
{
    virtual void unk00(int flags) = 0;
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    long refCount;                   
};

struct MapEntry_141713670
{
    uint64_t unk00;                  
    RefObject_141713670* value;      
    MapEntry_141713670* next;        
};

struct HashMap_141713670
{
    uint32_t unk00;                  
    uint32_t count;                  
    uint32_t unk08;                  
    uint32_t unk0c;                  
    uint32_t unk10;                  
    uint32_t unk14;                  
    void* allocator;                 
    MapEntry_141713670* buckets;     
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor(MapEntry_141713670* entry, RefObject_141713670** value);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

void BSTScatterTableBase_dtor(HashMap_141713670* map)
{
    MapEntry_141713670* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                    RefObject_141713670* value = entry->value;
                    entry->next = 0;
                    if (value != 0) {
                        long count0 = _InterlockedDecrement(&value->refCount);
                        if (count0 == 0)
                            value->unk00(1);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = map->buckets;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), &DAT_1438cce00);
        MemoryManager_Deallocate((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), (OwnedObject*)block, false);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_141713670

// @f4 0x141713910
// CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::~CleanupQueue<`anonymous namespace'::BSSubBeha   ideferreddeleter.h:524
namespace f4m_141713920 {
struct RefCounted {
    virtual void DeleteThis(int);
};

extern unsigned char DAT_142d3b428[];
extern unsigned char DAT_142dc1f88[];
extern unsigned char DAT_145a73d10[];
extern unsigned char DAT_145b04780[];

__int64 BSTObjectArena_dtor(__int64) throw();
unsigned char QueueWithOverflow_Pop(__int64, __int64);
int IDDQueueCollection_UnregisterQueue(__int64, __int64);

__int64 CleanupQueue_dtor(__int64 a0)
{
    __int64 zero;
    union {
    RefCounted* item;
    unsigned char pad_1[4]; };
    long refs;
    
    RefCounted** p;
    int i;
    

    zero = 0;
    *(__int64*)(((char*)a0)) = (__int64)DAT_142dc1f88;

    unsigned char popped;

    do {
        item = (RefCounted*)zero;
        popped = QueueWithOverflow_Pop(a0 + 0x80, (__int64)&item);
        if (item != 0) {
            refs = _InterlockedDecrement((long*)((char*)item + 0x30));
            if (refs == 0)
                item->DeleteThis(1);
        }
    } while (popped != 0);
    __int64 coll;

    coll = *(__int64*)DAT_145a73d10;
    if (coll != 0)
        IDDQueueCollection_UnregisterQueue(coll, a0);

    BSTObjectArena_dtor(a0 + 0xe88);

    p = (RefCounted**)((char*)a0 + 0x280);
    i = 63;
    do {
        RefCounted* obj = *--p;
        if (obj != 0) {
            refs = _InterlockedDecrement((long*)((char*)obj + 0x30));
            if (refs == 0)
                obj->DeleteThis(1);
        }
    } while (--i >= 0);
    __int64 vt;

    vt = (__int64)DAT_142d3b428;
    *(__int64*)DAT_145b04780 = zero;
    *(__int64*)((char*)a0) = vt;
    return vt;
}
}   // namespace f4m_141713920

// @f4 0x141713a40
// BSTLocklessQueue::ObjMultiProdCons<NiPointer<BSSubBehaviorGraphSingletonData>,64,0>::~ObjMultiProdCons<NiPointer<BSSubBehaviorGraphSingletonData>,64,0>
namespace f4m_141713a50 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// Sixty-four pointers to such objects; BSTLocklessQueue_ObjMultiProdCons_dtor releases them last to first.
struct CountAt30PointerArray13a50
{
	NiPointer<RefObjectCountAt30> m_items[64];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_dtor();
};

void CountAt30PointerArray13a50::BSTLocklessQueue_ObjMultiProdCons_dtor()
{
	NiPointer<RefObjectCountAt30>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_141713a50

// @f4 0x141713a90
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSSubBehaviorGraphSingletonData>,128,0>,NiPointer<BSSubBehaviorGraphSingletonData>,64,0>::~ObjQueueBase<BSTLocklessQueue::Pt
namespace f4m_141713aa0 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// Sixty-four pointers to such objects; BSTLocklessQueue_ObjQueueBase_dtor releases them last to first.
struct CountAt30PointerArray13aa0
{
	NiPointer<RefObjectCountAt30> m_items[64];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor();
};

void CountAt30PointerArray13aa0::BSTLocklessQueue_ObjQueueBase_dtor()
{
	NiPointer<RefObjectCountAt30>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_141713aa0

// @f4 0x141713b40
// BSSubBehaviorGraphSingletonData::~BSSubBehaviorGraphSingletonData   bssubbehaviorgraphsingleton.cpp:91
namespace f4m_141713b50 {
struct BSSubBehaviorGraphSingletonData;
struct Object2;
struct Object3;
struct Object4;

struct BSSubBehaviorGraphSingletonData
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x117];
    Object4* m158; // +0x158
    unsigned char m160; // +0x160
    uint8_t pad161[0x17];
    unsigned char m178; // +0x178
    uint8_t pad179[0x17];
    unsigned char m190; // +0x190
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object4
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern unsigned char DAT_142dc1ef8[];
void* SharedBehaviorGraphData_dtor(void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSFixedString_dtor(void*);
void IOTask_dtor(void*);

void BSSubBehaviorGraphSingletonData_dtor(BSSubBehaviorGraphSingletonData* apThis)
{
    apThis->m0 = DAT_142dc1ef8;
    BSFixedString_dtor(&apThis->m190);
    Object2* sub = (Object2*)&apThis->m178;
    void* value10 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value8 = sub->m0;
        if (sub->m10 != 0)
        {
            int value3 = sub->m10;
            void* value4 = sub->m0;
            void* cur = value4;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value10 = value8;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    Object3* sub2 = (Object3*)&apThis->m160;
    void* value21 = sub2->m0;
    if (sub2->m0 != 0)
    {
        void* value19 = sub2->m0;
        if (sub2->m10 != 0)
        {
            void* value14 = sub2->m0;
            int value15 = sub2->m10;
            void* cur3 = value14;
            unsigned __int64 cur4 = (unsigned int)value15;
            do
            {
                BSFixedString_dtor(cur3);
                cur3 = (uint8_t*)cur3 + 0x8;
                cur4 = cur4 - 1;
            } while ((cur4) != 0);
            value19 = cur3;
        }
        BSTArrayHeapAllocator_Deallocate(sub2);
        sub2->m10 = 0;
        value21 = value19;
    }
    BSTArrayBase_dtor(&sub2->m10);
    BSTArrayHeapAllocator_dtor(sub2);
    if (apThis->m158 != 0)
    {
        Object4* value24 = apThis->m158;
        long count0 = _InterlockedDecrement((long*)&apThis->m158->m30);
        if (count0 == 0)
        {
            value24->vf0(1);
        }
    }
    SharedBehaviorGraphData_dtor(&apThis->m40);
    IOTask_dtor(apThis);
}
}   // namespace f4m_141713b50

// @f4 0x141713c50
// BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask::~BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask   bssubbehaviorgraphsingleton.cpp:293
namespace f4m_141713c60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object2* m40; // +0x40
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern unsigned char DAT_142dc1fc8[];
void* AddSubBehaviorGraphSingletonDataToQueue(void*);
void IOTask_dtor(void*);

void BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dc1fc8;
    void* value2 = apArg1->m40;
    if (apArg1->m40 != 0)
    {
        void* value = apArg1->m40;
        _InterlockedIncrement((long*)&apArg1->m40->m30);
        value2 = value;
    }
    {
        void* tmp;
        tmp = value2;
        AddSubBehaviorGraphSingletonDataToQueue(&tmp);
    }
    if (apArg1->m40 != 0)
    {
        Object2* value4 = apArg1->m40;
        apArg1->m40 = 0;
        long count0 = _InterlockedDecrement((long*)&value4->m30);
        if (count0 == 0)
        {
            value4->vf0(1);
        }
    }
    if (apArg1->m40 != 0)
    {
        Object2* value6 = apArg1->m40;
        if (_InterlockedDecrement((long*)&apArg1->m40->m30) == 0)
        {
            value6->vf0(1);
        }
    }
    IOTask_dtor(apArg1);
}
}   // namespace f4m_141713c60

// @f4 0x141713ce0
// `anonymous namespace'::QueuedSubBehaviorHandles::~QueuedSubBehaviorHandles
namespace f4m_141713cf0 {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// An object holding a counted pointer at +0xe0.  src: reasoned name
struct Holder {
    char unknown000[0xe0];
    RefObject* object;

    void QueuedSubBehaviorHandles_dtor();
};

void BShkbHkxDB_QueuedHandles_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::QueuedSubBehaviorHandles_dtor()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BShkbHkxDB_QueuedHandles_dtor(this);
}
}   // namespace f4m_141713cf0

// @f4 0x141713de0
// BSTSmartPointer<`anonymous namespace'::QueuedSubBehaviorHandles,BSTSmartPointerGamebryoRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141713df0 {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_141713df0

// @f4 0x141713f30
// NiPointer<`anonymous namespace'::QueuedSubBehaviorHandles>::operator=   nismartpointer.h:155
namespace f4m_141713f40 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign_3(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_141713f40

// @f4 0x141714030
// BSAutoQueuedResourceCollection<`anonymous namespace'::QueuedSubBehaviorHandles>::operator->   bsqueuedresourcecollection.h:291
namespace f4m_141714040 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    uint8_t pad34[0x2c];
    void* m60; // +0x60
    uint8_t pad68[0x18];
    unsigned char m80; // +0x80
    uint8_t pad81[0x5f];
    void* me0; // +0xe0
};

struct Object3
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern unsigned char DAT_142dc1e18[];
extern unsigned char DAT_142dc1ed0[];
extern unsigned char DAT_1438cc980[];
void* BShkbHkxDB_QueuedHandles_ctor(Object2*, int, void*);
Object2* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSAutoQueuedResourceCollection_op_arrow(Object* apArg1)
{
    if (apArg1->m8 == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        Object2* result2 = (Object2*)(MemoryManager_Allocate(DAT_1438cc980, 0xe8, 0, 0));
        Object2* value5;
        if (result2 != 0)
        {
            BShkbHkxDB_QueuedHandles_ctor(result2, apArg1->m18, apArg1->m10);
            result2->m0 = DAT_142dc1e18;
            result2->m60 = DAT_142dc1ed0;
            (&result2->me0)[0] = 0;
            result2->m80 = 0;
            value5 = result2;
        }
        else
        {
            value5 = 0;
        }
        if ((void*)value5 != (void*)apArg1->m8)
        {
            Object3* value7 = apArg1->m8;
            if (value5 != 0)
            {
                void* value6 = apArg1->m8;
                _InterlockedIncrement((long*)&value5->m30);
                value7 = (Object3*)value6;
            }
            apArg1->m8 = (Object3*)value5;
            if (value7 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value7->m30);
                if (count0 == 0)
                {
                    value7->vf0(1);
                }
            }
        }
    }
    return &apArg1->m8;
}
}   // namespace f4m_141714040

// @f4 0x141714b10
// BSAutoQueuedResourceCollection<`anonymous namespace'::QueuedSubBehaviorHandles>::`scalar deleting destructor'
namespace f4m_141714b20 {
extern "C" void* DAT_142dc2020[];
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" void QueuedFile_QueueMe(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct HandleBlock_141714b20 {
    virtual void DeleteThis(uint32_t freeMem);
    uint8_t pad08[0x28];
    volatile long refCount;
};

// Queued resource collection (QueuedSubBehaviorHandles of anon b32c14a7): vtable at 0, handle block at 8.
struct QueuedCollection_141714b20 {
    void* vtbl;
    HandleBlock_141714b20* handles;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr_141714b20() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// src: reasoned name
void* QueuedCollection_141714b20::DeletingDtor(uint32_t flags)
{
    vtbl = DAT_142dc2020;
    if (handles) {
        QueuedFile_QueueMe(handles);
    }
    HandleBlock_141714b20* block = handles;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        block->DeleteThis(1);
    }
    if (flags & 1) {
        MemoryManager_Deallocate(GetMemMgr_141714b20(), this, false);
    }
    return this;
}
}   // namespace f4m_141714b20

// @f4 0x141714cc0
// CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::`scalar deleting destructor'
namespace f4m_141714cd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CleanupQueue_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CleanupQueue_dtor(apArg1, apArg2);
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
}   // namespace f4m_141714cd0

// @f4 0x141714d90
// BSSubBehaviorGraphSingleton::`scalar deleting destructor'
namespace f4m_141714da0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    int m48; // +0x48
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b03590;
void* BSTScatterTableBase_dtor(void*);
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

Object* BSSubBehaviorGraphSingleton_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m38 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m38, apArg2);
        apArg1->m48 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m48);
    BSTArrayHeapAllocator_dtor(&apArg1->m38);
    BSTScatterTableBase_dtor(&apArg1->m10);
    DAT_145b03590 = 0;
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
}   // namespace f4m_141714da0

// @f4 0x141714e30
// BSSubBehaviorGraphSingletonData::`scalar deleting destructor'
namespace f4m_141714e40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSSubBehaviorGraphSingletonData;

void BSSubBehaviorGraphSingletonData_dtor(BSSubBehaviorGraphSingletonData* object);  // BSSubBehaviorGraphSingletonData's destructor

// src: RTTI (slot 0 of BSSubBehaviorGraphSingletonData's vtable, .?AVBSSubBehaviorGraphSingletonData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSubBehaviorGraphSingletonData* object, unsigned int flags)
{
    BSSubBehaviorGraphSingletonData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141714e40

// @f4 0x141714e90
// BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask::`scalar deleting destructor'
namespace f4m_141714ea0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask;

void BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_dtor(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* object);  // BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask's destructor

// src: RTTI (slot 0 of BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask's vtable, .?AVBSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* object, unsigned int flags)
{
    BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141714ea0

// @f4 0x141714ef0
// `anonymous namespace'::QueuedSubBehaviorHandles::`scalar deleting destructor'
namespace f4m_141714f00 {
// The refcounted member object with a virtual destructor.
struct Member
{
    virtual ~Member();
    unsigned char pad08[0x28];
    volatile long refCount;   // 0x30
};

// The owning object.
struct Self
{
    unsigned char pad[0xe0];
    Member* member;           // 0xe0
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" int32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern "C" void BShkbHkxDB_QueuedHandles_dtor(void* self);

// Destroys the object and, when deleting is set, frees its storage.
extern "C" void* QueuedSubBehaviorHandles_scalar_deleting_destructor(Self* self, uint32_t deleting)
{
    Member* member = self->member;
    if (member != 0)
    {
        if (_InterlockedDecrement(&member->refCount) == 0)
            delete member;
    }

    BShkbHkxDB_QueuedHandles_dtor(self);

    if ((deleting & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(self, false);
    }
    return self;
}
}   // namespace f4m_141714f00

// @f4 0x141715050
// CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::Add   ideferreddeleter.h:541
namespace f4m_141715060 {
// CleanupQueue_Add: 69 bytes. Saves the thread-local memory context tag, sets it
// to 0x73 for the duration of one call, then restores it.

void QueueWithOverflow_Push(void* object, void* argument);
extern __declspec(thread) int etMemContextS;

void CleanupQueue_Add(char* object, void* argument)
{
    int previous = etMemContextS;
    etMemContextS = 0x73;
    QueueWithOverflow_Push(object + 0x80, argument);
    etMemContextS = previous;
}
}   // namespace f4m_141715060

// @f4 0x1417151a0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<BSSubBehaviorGraphSingletonData>,128,0>,NiPointer<BSSubBehaviorGraphSingletonData>,64,0>::AllocAndProduce   bstlocklessqueue.h:358
namespace f4m_1417151b0 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(void* self, void* item);

struct RefCounted_1417151b0 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls_1417151b0 {
    uint8_t unk00[0x200];
    uint8_t unk200[0x600];
};

extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce(Cls_1417151b0* self, void** value)
{
    void* item = BSTLocklessQueue_PtrMultiProdCons_Next(reinterpret_cast<uint8_t*>(self) + 0x800);
    if (item == nullptr) {
        return false;
    }
    void* old = *reinterpret_cast<void**>(item);
    void* nw = *value;
    if (old != nw) {
        if (nw != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_1417151b0*>(nw)->refCount);
        }
        *reinterpret_cast<void**>(item) = nw;
        if (old != nullptr) {
            long v = _InterlockedExchangeAdd(&reinterpret_cast<RefCounted_1417151b0*>(old)->refCount, -1) - 1;
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(old, 1);
            }
        }
    }
    BSTLocklessQueue_PtrMultiProdCons_Add(reinterpret_cast<uint8_t*>(self) + 0x200, item);
    return true;
}
}   // namespace f4m_1417151b0

// @f4 0x141715360
// BSSubBehaviorGraphSingletonData::Cancel   bssubbehaviorgraphsingleton.cpp:115
namespace f4m_141715370 {
extern void* pIOManager;

void IOManager_CancelTask(void* manager, void* item, void* extra);

struct Object_141715370 {
    char unk000[0x158];
    void* item;      // 158
    char unk160[0x43];
    bool disabled;   // 1a3
};

// src: reasoned; IOManager_CancelTask on the global manager with the +0x158 item unless disabled. Name unknown.
void BSSubBehaviorGraphSingletonData_Cancel(const Object_141715370* object)
{
    if (!object->disabled) {
        IOManager_CancelTask(pIOManager, object->item, 0);
    }
}
}   // namespace f4m_141715370

// @f4 0x141715390
// BSSubBehaviorGraphSingletonData::CancelSingletonDataTask   bssubbehaviorgraphsingleton.cpp:107
namespace f4m_1417153a0 {
extern void* pIOManager;
void IOManager_CancelTask(void*, void*, int);

void BSSubBehaviorGraphSingletonData_CancelSingletonDataTask(void* apArg1)
{
    IOManager_CancelTask(pIOManager, apArg1, 0);
}
}   // namespace f4m_1417153a0

// @f4 0x1417153b0
// CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanNextItem   ideferreddeleter.h:634
namespace f4m_1417153c0 {
struct Object_1417153c0;
struct Object2_1417153c0;

struct Object_1417153c0
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct Object2_1417153c0
{
    virtual void* unk0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Holder_1417153c0
{
    Object2_1417153c0* ptr;

    void Release()
    {
        if (ptr != 0)
        {
            long count0 = _InterlockedDecrement((long*)&ptr->m30);
            if (count0 == 0)
                ptr->unk0(1);
        }
    }
};


unsigned char QueueWithOverflow_Pop(void*, void*);

int CleanupQueue_CleanNextItem(Object_1417153c0* apArg1)
{
    Holder_1417153c0 tmp;
    tmp.ptr = 0;
    unsigned char result = QueueWithOverflow_Pop(&apArg1->m80, &tmp);
    tmp.Release();
    return result;
}
}   // namespace f4m_1417153c0

// @f4 0x141715490
// BSTObjectArena<NiPointer<BSSubBehaviorGraphSingletonData>,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_1417154a0 {
struct RefObj_1417154a0 {
    virtual void DeleteObj(int freeMem);
    uint64_t headerFields[5];
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteObj(1);
        }
        return remaining;
    }
};
struct QueueElem_1417154a0 {
    RefObj_1417154a0* ptr;
    ~QueueElem_1417154a0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_1417154a0 {
    QueueElem_1417154a0 items[256];
    QueuePage_1417154a0* next;
};

struct PagedQueue_1417154a0 {
    QueuePage_1417154a0* headPage;
    QueuePage_1417154a0** tailNextPtr;
    QueuePage_1417154a0* tailPage;
    QueuePage_1417154a0* freePages;
    QueueElem_1417154a0* writePtr;
    QueueElem_1417154a0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_1417154a0* queue, QueuePage_1417154a0* page);

inline void PagedQueue_1417154a0::ReleaseHeadPage(bool freeMem) {
    QueuePage_1417154a0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_1417154a0(PagedQueue_1417154a0* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1417154a0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_1417154a0* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_1417154a0

// @f4 0x141715620
// BSTObjectArena<NiPointer<BSSubBehaviorGraphSingletonData>,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_141715630 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEB30
{
	NiPointer<RefObjectCountAt30> m_items[256];  // 000
	PointerQueuePageEB30*  m_next;        // 800
};

struct PointerQueueEB30_141715630;

void BSTObjectArena_RemoveHeadPage(PointerQueueEB30_141715630* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront drops the front entry.
struct PointerQueueEB30_141715630
{
	PointerQueuePageEB30*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<RefObjectCountAt30>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront(bool a_arg);
};

void PointerQueueEB30_141715630::BSTObjectArena_ClearFront(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage(this, a_arg);
	}
	--m_count;
}
}   // namespace f4m_141715630

// @f4 0x141715790
// BSTSingletonSDMOpStaticBuffer<BSSubBehaviorGraphSingleton>::Destroy   bstsingleton.h:225
namespace f4m_1417157a0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_1417157a0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_1417157a0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Member_FUN_141713670
{
public:
    ~Member_FUN_141713670() throw();
    char pad[0x28];
};

class Holder_1417157a0
{
public:
    void BSTSingletonSDMOpStaticBuffer_Destroy();

    char pad00[0x10];
    Member_FUN_141713670 member;            // 0x10
    BSTArray_1417157a0<void*> entries;      // 0x38
};

extern Holder_1417157a0* DAT_145b03590;

void Holder_1417157a0::BSTSingletonSDMOpStaticBuffer_Destroy()
{
    this->Holder_1417157a0::~Holder_1417157a0();
    DAT_145b03590 = 0;
}
}   // namespace f4m_1417157a0

// @f4 0x141715880
// `anonymous namespace'::QueuedSubBehaviorHandles::DoClearHandles   bssubbehaviorgraphsingleton.cpp:57
namespace f4m_141715890 {
// Does nothing (an empty override or callback).
void QueuedSubBehaviorHandles_DoClearHandles()
{
}
}   // namespace f4m_141715890

// @f4 0x141715890
// `anonymous namespace'::QueuedSubBehaviorHandles::DoOnCanceled   bssubbehaviorgraphsingleton.cpp:52
namespace f4m_1417158a0 {
// QueuedSubBehaviorHandles_DoOnCanceled: QueuedSubBehaviorHandles, virtual function slot 13: drops the held behaviour
// graph reference.

struct BehaviorGraphRef
{
    virtual void DeleteThis(unsigned int a_flags);

    unsigned char pad08[0x28];
    long refCount;
};

struct QueuedSubBehaviorHandles
{
    void QueuedSubBehaviorHandles_DoOnCanceled();

    unsigned char pad00[0xe0];
    BehaviorGraphRef* graph;
};

void QueuedSubBehaviorHandles::QueuedSubBehaviorHandles_DoOnCanceled()
{
    BehaviorGraphRef* held = graph;
    if (held) {
        graph = 0;
        if (_InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }
}
}   // namespace f4m_1417158a0

// @f4 0x141715920
// BSSubBehaviorGraphSingletonData::Finish   bssubbehaviorgraphsingleton.cpp:234
namespace f4m_141715930 {
class BSSubBehaviorGraphSingletonData;

void BSSubBehaviorGraphSingletonData_Finish(BSSubBehaviorGraphSingletonData*)
{
}
}   // namespace f4m_141715930

// @f4 0x141715930
// BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask::Finish   bssubbehaviorgraphsingleton.cpp:300
namespace f4m_141715940 {
class BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask;

void BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_Finish(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask*)
{
}
}   // namespace f4m_141715940

// @f4 0x141715b00
// CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::GetName   ideferreddeleter.h:579
namespace f4m_141715b10 {
// Returns the string "DeferredDeleter:BSSubBehaviorGraphSingletonData".  src: STRING "DeferredDeleter:BSSubBehaviorGraphSingletonData"
const char* GetDeferredDeleterBSSubBehaviorGraphSingletonDataName()
{
    return "DeferredDeleter:BSSubBehaviorGraphSingletonData";
}
}   // namespace f4m_141715b10

// @f4 0x141715c10
// CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::HasItems   ideferreddeleter.h:586
namespace f4m_141715c20 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_141715c20

// @f4 0x141715c50
// DoNothingProcessPolicy<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy>::HasItems   ideferreddeleter.h:410
namespace f4m_141715c60 {
// Always false (a trivial override).
bool DoNothingProcessPolicy_HasItems()
{
    return false;
}
}   // namespace f4m_141715c60

// @f4 0x141715d30
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>:   bstsingleton.h:184
namespace f4m_141715d40 {
extern unsigned char DAT_145b047f0[];
extern void* DAT_145b04780;
void* CleanupQueue_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_145b04780 == 0)
    {
        DAT_145b04780 = CleanupQueue_ctor(DAT_145b047f0);
    }
}
}   // namespace f4m_141715d40

// @f4 0x141715d90
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSD   bstsingleton.h:101
namespace f4m_141715da0 {
extern unsigned char DAT_145b047f0[];
extern void* DAT_145b04780;
void* CleanupQueue_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145b04780 == 0)
    {
        DAT_145b04780 = CleanupQueue_ctor(DAT_145b047f0);
    }
}
}   // namespace f4m_141715da0

// @f4 0x141715e70
// CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::ItemCount   ideferreddeleter.h:595
namespace f4m_141715e80 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int CleanupQueue_ItemCount() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::CleanupQueue_ItemCount() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_141715e80

// @f4 0x141715ea0
// DoNothingProcessPolicy<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy>::ItemCount   ideferreddeleter.h:414
namespace f4m_141715eb0 {
// src: reasoned; a stub that reports no value.
int DoNothingProcessPolicy_ItemCount()
{
    return 0;
}
}   // namespace f4m_141715eb0

// @f4 0x141715ee0
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>:   bstsingleton.h:197
namespace f4m_141715ef0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145b04780;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM() {
    if (DAT_145b04780) {
        DAT_145b04780->Destroy(false);
        DAT_145b04780 = nullptr;
    }
}
}   // namespace f4m_141715ef0

// @f4 0x141715f70
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSD   bstsingleton.h:128
namespace f4m_141715f80 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145b04780;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDMBase_KillSDM() {
    if (DAT_145b04780) {
        DAT_145b04780->Destroy(false);
        DAT_145b04780 = nullptr;
    }
}
}   // namespace f4m_141715f80

// @f4 0x141716880
// CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PostCleanup   ideferreddeleter.h:610
namespace f4m_141716890 {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup()
{
    etMemContextS = etMemContextS;
}
}   // namespace f4m_141716890

// @f4 0x1417168a0
// CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::ProcessNextItem   ideferreddeleter.h:622
namespace f4m_1417168b0 {
// Always false (a trivial override).
bool CleanupQueue_ProcessNextItem()
{
    return false;
}
}   // namespace f4m_1417168b0

// @f4 0x1417168b0
// DoNothingProcessPolicy<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy>::ProcessNow   ideferreddeleter.h:398
namespace f4m_1417168c0 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x28];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

uint32_t DoNothingProcessPolicy_ProcessNow(RefPointerSlot* self, RefPointerSlot* source, RefPointerSlot* target)
{
    RefObject* oldPointer = target->pointer;
    RefObject* newPointer = source->pointer;
    if (oldPointer != newPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                oldPointer->unknown000(1);
        }
    }
    return 0;
}
}   // namespace f4m_1417168c0

// @f4 0x141716b80
// CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::QueueSize   ideferreddeleter.h:603
namespace f4m_141716b90 {
// Returns the fixed value 0x40; what the value means is not known yet.
int CleanupQueue_QueueSize()
{
    return 0x40;
}
}   // namespace f4m_141716b90

// @f4 0x141716b90
// DoNothingProcessPolicy<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy>::QueueSize   ideferreddeleter.h:418
namespace f4m_141716ba0 {
// src: reasoned; a stub that reports no value.
int DoNothingProcessPolicy_QueueSize()
{
    return 0;
}
}   // namespace f4m_141716ba0

// @f4 0x141717260
// BSSubBehaviorGraphSingletonData::Run   bssubbehaviorgraphsingleton.cpp:204
namespace f4m_141717270 {
// Queues the files a sub-behavior graph needs: its speed, stance and clip data, its behavior file and every
// extra behavior file registered for the subgraph, then queues the load itself.

// A reference-counted engine string.  src: modding community
class BSFixedString {
public:
    // src: PC_PDB_2019 0x141b41fe0
    const char* QString() const;

    void* data;  // 00
};

// The engine's dynamic array.  src: modding community
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// A file being loaded in the background.  src: PC_PDB_2019 (class name)
class QueuedFile {
public:
    virtual ~QueuedFile();

    // src: PC_PDB_2019 0x141ca7d50
    void QueueMe();
};

namespace BShkbHkxDB {

// The behavior files queued for one graph.  src: PC_PDB_2019 (class name)
class QueuedHandles : public QueuedFile {
public:
    // src: PC_PDB_2019 0x1414a7990
    bool AddhkxRequestExtensionFixed(const char* name);
};

}  // namespace BShkbHkxDB

// Identifies one sub-behavior graph.  src: PC_PDB_2019 (class name)
struct SubgraphIdentifier {
    uint64_t unk00;
};

namespace AnimationSpeedInformationSingleton {
// src: PC_PDB_2019 0x14164af30
bool QueueSpeedInformationForSubgraph(const SubgraphIdentifier& subgraph, BShkbHkxDB::QueuedHandles& handles);
}

namespace AnimationStanceDataSingleton {
// src: PC_PDB_2019 0x1416ab5f0
bool QueueStanceDataForSubgraph(const SubgraphIdentifier& subgraph, BShkbHkxDB::QueuedHandles& handles);
}

// src: PC_PDB_2019 (class name)
class AnimationClipDataSingleton {
public:
    // src: PC_PDB_2019 0x14160ee10
    bool QueueSubgraphAndOffsetData(const SubgraphIdentifier& subgraph, BShkbHkxDB::QueuedHandles& handles);
};

extern AnimationClipDataSingleton* DAT_1458d0770;

// The extra behavior files registered for a subgraph.
BSTArray<BSFixedString, BSTArrayHeapAllocator>* AnimationFileLookupSingleton_GetSubgraphFilenames(const SubgraphIdentifier& subgraph);

// src: PC_PDB_2019 (class name)
class BSSubBehaviorGraphSingletonData {
private:
    virtual void Run();

public:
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
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    BShkbHkxDB::QueuedHandles* handles;                         // 158  src: reasoned name
    BSTArray<BSFixedString, BSTArrayHeapAllocator> behaviorFiles;  // 160  src: reasoned name
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    SubgraphIdentifier subgraph;                                 // 198  src: reasoned name
    uint32_t unk1A0;
    bool hasExtraFiles;                                          // 1A4  src: reasoned name
};

// src: PC_PDB_2019 0x141717270
void BSSubBehaviorGraphSingletonData::Run()
{
    AnimationSpeedInformationSingleton::QueueSpeedInformationForSubgraph(subgraph, *handles);
    AnimationStanceDataSingleton::QueueStanceDataForSubgraph(subgraph, *handles);
    DAT_1458d0770->QueueSubgraphAndOffsetData(subgraph, *handles);
    if (behaviorFiles.size != 0) {
        handles->AddhkxRequestExtensionFixed(behaviorFiles[0].QString());
    }
    BSTArray<BSFixedString, BSTArrayHeapAllocator>* extraFiles = AnimationFileLookupSingleton_GetSubgraphFilenames(subgraph);
    BSFixedString* file = extraFiles->begin();
    BSFixedString* last = extraFiles->end();
    for (; file != last; ++file) {
        if (handles) {
            handles->AddhkxRequestExtensionFixed(file->QString());
        }
        hasExtraFiles = true;
    }
    if (handles) {
        handles->QueueMe();
    }
}
}   // namespace f4m_141717270

// @f4 0x142ae1240
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ae1250 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ae1250
