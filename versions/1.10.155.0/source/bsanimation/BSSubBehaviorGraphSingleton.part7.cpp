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

// @f4 0x141715b00
// CleanupQueue<`anonymous namespace'::BSSubBehaviorGraphSingletonDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::GetName   ideferreddeleter.h:579
namespace f4m_141715b10 {
// Returns the string "DeferredDeleter:BSSubBehaviorGraphSingletonData".  src: STRING "DeferredDeleter:BSSubBehaviorGraphSingletonData"
const char* GetDeferredDeleterBSSubBehaviorGraphSingletonDataName()
{
    return "DeferredDeleter:BSSubBehaviorGraphSingletonData";
}
}   // namespace f4m_141715b10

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
