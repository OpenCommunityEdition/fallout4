#include "f4_common.h"
#include <new>
#include <type_traits>
#include <vector>
#include <windows.h>
#include <intrin.h>
#include <utility>
#include <stdexcept>

// @f4 0x1425f5160
// ?MakePtr@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_9399aef1f3d23d97f9f1ddcffcd7a809>@@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_1425f5170 {
class CallbackWrapper_1425f5170;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425f5170Ptr
{
public:
    ~CallbackWrapper_1425f5170Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425f5170* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425f5170*);
};

CallbackWrapper_1425f5170Ptr bnet_CallbackFactory_Create(CallbackWrapper_1425f5170& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast(CallbackWrapper_1425f5170Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425f5170.
class CallbackWrapper_1425f5170
{
public:
    virtual bnet_UniquePtr_dtor MakePtr();
};

// src: PDB 1.10.155 0x1425f5170
bnet_UniquePtr_dtor CallbackWrapper_1425f5170::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_1425f5170

// @f4 0x1425f51c0
// ?MakePtr@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_d7c73fab7dc6a0b97bfa0a1cf0071488>@@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_1425f51d0 {
class CallbackWrapper_1425f51d0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425f51d0Ptr
{
public:
    ~CallbackWrapper_1425f51d0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425f51d0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425f51d0*);
};

CallbackWrapper_1425f51d0Ptr bnet_CallbackFactory_Create_2(CallbackWrapper_1425f51d0& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast_2(CallbackWrapper_1425f51d0Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425f51d0.
class CallbackWrapper_1425f51d0
{
public:
    virtual bnet_UniquePtr_dtor MakePtr();
};

// src: PDB 1.10.155 0x1425f51d0
bnet_UniquePtr_dtor CallbackWrapper_1425f51d0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_1425f51d0

// @f4 0x1425f5260
// ?NewArray@NetworkLoopArrayAllocator@Network@bnet@@QEAAPEAVNetworkLoop@3@_K@Z
namespace f4m_1425f5270 {
// src: reasoned name for the record used to initialize each array element.
struct RecordInitializer
{
    std::aligned_storage<0xd028, 8>::type recordData;
    uint32_t key;
    uint32_t flags;
    const void* payload;
    uintptr_t metadata;
    uintptr_t context;
};

// src: reasoned name for the records allocated and constructed here.
class LargeArrayElement
{
public:
    explicit LargeArrayElement(RecordInitializer& source);

private:
    std::aligned_storage<0xd590, 8>::type recordData;
};

extern void* (*impl_Memory_s_allocator)(size_t);
extern void bnet_NetworkLoop_ctor(LargeArrayElement* element, RecordInitializer& source,
                          uint32_t flags, uint32_t* key, const void* payload,
                          uintptr_t* context, uintptr_t* metadata);

inline LargeArrayElement::LargeArrayElement(RecordInitializer& source)
{
    bnet_NetworkLoop_ctor(this, source, source.flags, &source.key, source.payload,
                  &source.context, &source.metadata);
}

LargeArrayElement* Network_NetworkLoopArrayAllocator_NewArray(RecordInitializer& source, size_t count)
{
    LargeArrayElement* records =
        static_cast<LargeArrayElement*>(impl_Memory_s_allocator(count * sizeof(LargeArrayElement)));
    if (count != 0)
    {
        LargeArrayElement* next = records;
        do
        {
            void* destination = next;
            new (destination) LargeArrayElement(source);
            ++next;
        } while (--count != 0);
    }
    return records;
}
}   // namespace f4m_1425f5270

// @f4 0x1425f5310
// ?NewArray@ThreadAllocator@ThreadContainer@Network@bnet@@QEAAPEAVThread@4@_K@Z
namespace f4m_1425f5320 {
struct Entry_1425f5320
{
    char data[0xd588];
    struct Info { uint32_t value; bool initialized;
    } info;
};

struct Table_1425f5320
{
    char data[0xd048];
    uint64_t maxIndex;
    Entry_1425f5320* entries;
};

namespace bnet_Thread_ctor {
struct Result
{
    void* unk00;
    void* unk08;
    uint32_t value;
    uint32_t unk14;
    void* unk18;
    Result(void* source, Entry_1425f5320* entry, void* ptr, uint32_t val);
};
}

struct Context_1425f5320
{
    void* source;
    Table_1425f5320* table;
    void** pointers;
    void** pointersEnd;
    void* unk20;
    void* unk28;
    void* inlinePointers[4];
    uint32_t* values;
    uint32_t* valuesEnd;
    void* unk60;
    void* unk68;
    uint32_t inlineValues[4];
    uint64_t startIndex;

    uint32_t& Value(uint64_t i) { return values != valuesEnd ? values[i] : inlineValues[i]; }
    void*& Pointer(uint64_t i) { return pointers != pointersEnd ? pointers[i] : inlinePointers[i]; }
};

extern void* (*impl_Memory_s_allocator)(uint64_t size);

// src: reasoned name (allocates count results, constructs each from its table entry and caches the result value in the entry) 0x1425f5320
bnet_Thread_ctor::Result* BuildEntryResults(Context_1425f5320* ctx, uint64_t count)
{
    if (!ctx->table)
        return 0;
    uint64_t start = ctx->startIndex;
    if (count - 1 + start > ctx->table->maxIndex)
        return 0;
    bnet_Thread_ctor::Result* results = (bnet_Thread_ctor::Result*)impl_Memory_s_allocator(count * sizeof(bnet_Thread_ctor::Result));
    for (uint64_t i = ctx->startIndex; i < ctx->startIndex + count; ++i)
    {
        Entry_1425f5320* entry = &ctx->table->entries[i];
        uint32_t& val = ctx->Value(i);
        void*& ptr = ctx->Pointer(i);
        bnet_Thread_ctor::Result* r = results + i;
        new (r) bnet_Thread_ctor::Result(ctx->source, entry, ptr, val);
        uint32_t v = r->value;
        Entry_1425f5320::Info& e = ctx->table->entries[i].info;
        if (!e.initialized) { new (&e.value) uint32_t(v); e.initialized = true; } else { e.value = v; }
    }
    return results;
}
}   // namespace f4m_1425f5320

// @f4 0x1425f5460
// ?OnConnectionFailure@Network@bnet@@UEBA?AW4BNetError@2@KW4BNetServer@2@@Z
namespace f4m_1425f5470 {
extern "C" void* bnet_Network_GetConnectionProvider(void* self);

extern "C" void bnet_Network_OnConnectionFailure(void* self, uint32_t a, uint32_t b)
{
    void* obj = bnet_Network_GetConnectionProvider(static_cast<uint8_t*>(self) - 8);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void(*Fn)(void*, uint32_t, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vtable[4]);
    fn(obj, a, b);
}
}   // namespace f4m_1425f5470

// @f4 0x1425f54a0
// ?OnNotify@?$ConfigurationVariable@H@bnet@@UEAAXAEAVConfigurationEntry@2@@Z
namespace f4m_1425f54b0 {
extern "C" const wchar_t DAT_14304cef0[];
extern "C" const wchar_t DAT_14304ce20[];
extern "C" void* imp_wassert;

struct VTable_1425f54b0 {
    uint64_t unk_field_1[7];
    int32_t (__fastcall* func38)(void* self, bool* out);
};

struct Object_1425f54b0 {
    VTable_1425f54b0* vtable;
};

struct Target_1425f54b0 {
    uint64_t unk_field_2[4];
    int32_t unk20;
};

extern "C" void bnet_ConfigurationVariable_OnNotify(Target_1425f54b0* self, Object_1425f54b0* obj)
{
    bool result;
    int32_t value = obj->vtable->func38(obj, &result);
    self->unk20 = value;
    if (!result) {
        void (__stdcall* assertFn)(const wchar_t*, const wchar_t*, unsigned int) =
            reinterpret_cast<void (__stdcall*)(const wchar_t*, const wchar_t*, unsigned int)>(imp_wassert);
        assertFn(DAT_14304cef0, DAT_14304ce20, 0x21);
    }
}
}   // namespace f4m_1425f54b0

// @f4 0x1425f54f0
// ?Pick@Network@bnet@@UEAA?AV?$UniquePtr@VJob@bnet@@@2@XZ
namespace f4m_1425f5500 {
void impl_Mutex_lock(void* mutex);   // bnet::_impl::Mutex::lock
void impl_Mutex_unlock(void* mutex);   // bnet::_impl::Mutex::unlock
void std_vector_clear(void* list);    // std::vector<bnet::UniquePtr<bnet::Job>,...>::clear

namespace bnet
{
class Job;

// src: PDB 1.10.155
template <class T>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    UniquePtr(UniquePtr& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter)
    {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }
    ~UniquePtr() { if (m_ptr) m_deleter(m_ptr); }

    T* m_ptr;
    void (*m_deleter)(T*);
};

// bnet::UniquePtr<bnet::Job> as a returned value, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    bnet_UniquePtr_dtor_2() : m_ptr(0), m_deleter(0) {}
    bnet_UniquePtr_dtor_2(UniquePtr<Job>& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter)
    {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }
    ~bnet_UniquePtr_dtor_2();

    Job* m_ptr;
    void (*m_deleter)(Job*);
};
typedef bnet_UniquePtr_dtor_2 JobPtr;

// Element storage of the job queue: a standard three-pointer vector of
// UniquePtr<Job>.  // src: reasoned
template <class T>
class JobList
{
public:
    UniquePtr<T>* m_begin;
    UniquePtr<T>* m_end;
    UniquePtr<T>* m_capacity;

    size_t size() const { return (size_t)(m_end - m_begin); }
    UniquePtr<T>& operator[](size_t index) { return m_begin[index]; }
};

namespace _impl
{
class Mutex
{
public:
    unsigned char m_reserved[0x28];
};

// Holds the queue's mutex for as long as the guard lives.  // src: reasoned
class ScopedLock
{
public:
    ScopedLock(Mutex* mutex) : m_mutex(mutex) { if (m_mutex) impl_Mutex_lock(m_mutex); }
    ~ScopedLock() { if (m_mutex) impl_Mutex_unlock(m_mutex); }

private:
    Mutex* m_mutex;
};

// The job store at Network+0x450: slot 0 empties the store, slot 2 hands out
// its element vector.  // src: reasoned
class JobQueue
{
public:
    virtual void clear();
    virtual void reserved();
    virtual JobList<Job>* items();

private:
    unsigned char m_reserved[0x88];
};
} // namespace _impl

// src: PDB 1.10.155
class Network
{
public:
    virtual JobPtr Pick();

private:
    unsigned char m_reserved[0x448];
    _impl::JobQueue m_queue;
    unsigned __int64 m_next;
    _impl::Mutex m_mutex;
};

// src: PDB 1.10.155  bnet::Network::Pick
JobPtr Network::Pick()
{
    _impl::ScopedLock lock(&m_mutex);

    if (m_next >= m_queue.items()->size())
    {
        std_vector_clear(m_queue.items());
        m_next = 0;
        m_queue.clear();
    }

    JobList<Job>* items = m_queue.items();
    if (items->m_begin == items->m_end)
        return JobPtr();

    return JobPtr((*items)[m_next++]);
}
} // namespace bnet
}   // namespace f4m_1425f5500

// @f4 0x1425f5a20
// ?PushInternalError@Network@bnet@@QEAAXAEBVBNetErrorResult@2@@Z
namespace f4m_1425f5a30 {
struct Object_1425f5a30
{
    uint8_t unk00[0x18];             
    void* workArea;                  
    uint8_t unk20[0x360];            
    void* lockArea;                  
};

void impl_Mutex_lock(void* lockArea);
void impl_Mutex_unlock(void* lockArea);
void impl_FixedVector_push_back(void* workArea, void* arg);

struct Guard_1425f5a30
{
    void* lockArea;                  

    Guard_1425f5a30(void* lock) : lockArea(lock)
    {
        if (lockArea != 0)
            impl_Mutex_lock(lockArea);
    }

    ~Guard_1425f5a30()
    {
        if (lockArea != 0)
            impl_Mutex_unlock(lockArea);
    }
};

void bnet_Network_PushInternalError(Object_1425f5a30* object, void* arg)
{
    Guard_1425f5a30 guard(&object->lockArea);
    impl_FixedVector_push_back(&object->workArea, arg);
}
}   // namespace f4m_1425f5a30

// @f4 0x1425f5a90
// ?RemoveObserver@?$OneToManyObservable@VConfigurationEntry@bnet@@@_impl@bnet@@IEAAXPEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@23@@Z
namespace f4m_1425f5aa0 {
struct PointerListLock;

// PointerList and PointerListLock are reasoned names: a pointer array that keeps
// ten entries inline and moves to a heap vector when it grows past them.
struct PointerList
{
    uint64_t uiUnknown00; // meaning unknown
    std::vector<void*> overflow;
    size_t count;
    void* inlineEntries[10];
    PointerListLock* lock;

    void** begin()
    {
        if (!overflow.empty())
            return overflow.data();
        return inlineEntries;
    }

    void** end()
    {
        if (!overflow.empty())
            return overflow.data() + count;
        return inlineEntries + count;
    }

    void*& back()
    {
        if (!overflow.empty())
            return overflow.data()[count - 1];
        return inlineEntries[count - 1];
    }

    void pop_back()
    {
        const size_t oldCount = count;
        if (oldCount) {
            if (!overflow.empty())
                overflow.pop_back();
            count = oldCount - 1;
        }
    }
};

struct PointerListLock
{
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    CRITICAL_SECTION section;
};

void impl_Mutex_lock(CRITICAL_SECTION* section);
void impl_Mutex_unlock(CRITICAL_SECTION* section);

struct ScopedLock
{
    PointerListLock* lock;

    explicit ScopedLock(PointerListLock* value) : lock(value)
    {
        if (lock)
            impl_Mutex_lock(&lock->section);
    }

    ~ScopedLock()
    {
        if (lock)
            impl_Mutex_unlock(&lock->section);
    }
};

// src: reasoned name (remove a pointer by replacing it with the last entry)
void RemovePointerUnordered(PointerList* list, void* value)
{
    ScopedLock guard(list->lock);
    void** it = list->begin();
    void** stop = list->end();
    for (; it != stop; ++it) {
        if (*it == value) {
            *it = list->back();
            list->pop_back();
            return;
        }
    }
}
}   // namespace f4m_1425f5aa0

// @f4 0x1425f5b80
// ?SetSuspendTimePoint@InternalBNet@bnet@@QEAAXXZ
namespace f4m_1425f5b90 {
extern "C" {
    extern void* imp_Xtime_get_ticks[];
}

struct GlobalState {
    uint8_t unk00[0x1c7b8];
    uint64_t ticks;
};

void bnet_InternalBNet_SetSuspendTimePoint(GlobalState* self) {
    uint64_t ticks = ((uint64_t (*)(void))imp_Xtime_get_ticks[0])();
    self->ticks = ticks;
}
}   // namespace f4m_1425f5b90

// @f4 0x1425f5bc0
// ?Size@?$ProducerConsumerQueue@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@UEBA_KXZ
namespace f4m_1425f5bd0 {
// src: RTTI (bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, bnet::ta::ThreadSafe>, vtable slot 5)
// Counts the queued items of both locked buffers.

namespace bnet
{
    class Job;

    // src: RTTI (class key); an owning pointer plus its deleter
    template <class T>
    class UniquePtr
    {
    public:
        T* pObject;       // 00
        void* pDeleter;   // 08
    };

    namespace ta
    {
        // the buffer lock (a CRITICAL_SECTION)
        struct Mutex
        {
            char m_section[0x28];
        };
    }
}

void impl_Mutex_lock(bnet::ta::Mutex* apMutex) throw();   // lock
void impl_Mutex_unlock(bnet::ta::Mutex* apMutex) throw();   // unlock

namespace bnet
{
    namespace ta
    {
        // src: RTTI (bnet::ta::ThreadSafe policy)
        struct ThreadSafe
        {
            template <class T>
            class Buffer
            {
            public:
                unsigned __int64 Size()
                {
                    impl_Mutex_lock(&m_lock);
                    unsigned __int64 uiSize = m_end - m_begin;
                    impl_Mutex_unlock(&m_lock);
                    return uiSize;
                }

                Mutex m_lock;      // 00
                T* m_begin;        // 28
                T* m_end;          // 30
                T* m_capacity;     // 38
            };
        };
    }

    // src: RTTI
    template <class T>
    class IProducerConsumerQueue
    {
    public:
        virtual ~IProducerConsumerQueue() {}
    };

    // src: RTTI
    template <class T, class Policy>
    class ProducerConsumerQueue : public IProducerConsumerQueue<T>
    {
    public:
        unsigned __int64 bnet_ProducerConsumerQueue_Size();

        int m_current;                                   // 08
        typename Policy::template Buffer<T> m_buffers[2];  // 10
    };

    template <class T, class Policy>
    unsigned __int64 ProducerConsumerQueue<T, Policy>::bnet_ProducerConsumerQueue_Size()
    {
        return m_buffers[0].Size() + m_buffers[1].Size();
    }

    template class ProducerConsumerQueue<UniquePtr<Job>, ta::ThreadSafe>;
}
}   // namespace f4m_1425f5bd0

// @f4 0x1425f5c30
// ?Size@?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@UEBA_KXZ
namespace f4m_1425f5c40 {
// src: RTTI (bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, bnet::ta::ThreadSafe>, vtable slot 5)
// Counts the queued items of both locked buffers.

namespace bnet
{
    class Job;

    // src: RTTI (class key); an owning pointer plus its deleter
    template <class T>
    class UniquePtr
    {
    public:
        T* pObject;       // 00
        void* pDeleter;   // 08
    };

    namespace ta
    {
        // the buffer lock (a CRITICAL_SECTION)
        struct Mutex
        {
            char m_section[0x28];
        };
    }
}

void impl_Mutex_lock(bnet::ta::Mutex* apMutex) throw();   // lock
void impl_Mutex_unlock(bnet::ta::Mutex* apMutex) throw();   // unlock

namespace bnet
{
    namespace ta
    {
        // src: RTTI (bnet::ta::ThreadSafe policy)
        struct ThreadSafe
        {
            template <class T>
            class Buffer
            {
            public:
                unsigned __int64 Size()
                {
                    impl_Mutex_lock(&m_lock);
                    unsigned __int64 uiSize = m_end - m_begin;
                    impl_Mutex_unlock(&m_lock);
                    return uiSize;
                }

                Mutex m_lock;      // 00
                T* m_begin;        // 28
                T* m_end;          // 30
                T* m_capacity;     // 38
            };
        };
    }

    // src: RTTI
    template <class T>
    class IProducerConsumerQueue
    {
    public:
        virtual ~IProducerConsumerQueue() {}
    };

    // src: RTTI
    template <class T, class Policy>
    class ProducerConsumerQueue : public IProducerConsumerQueue<T>
    {
    public:
        unsigned __int64 bnet_ProducerConsumerQueue_Size_2();

        int m_current;                                   // 08
        typename Policy::template Buffer<T> m_buffers[2];  // 10
    };

    template <class T, class Policy>
    unsigned __int64 ProducerConsumerQueue<T, Policy>::bnet_ProducerConsumerQueue_Size_2()
    {
        return m_buffers[0].Size() + m_buffers[1].Size();
    }

    template class ProducerConsumerQueue<UniquePtr<Job>, ta::ThreadSafe>;
}
}   // namespace f4m_1425f5c40

// @f4 0x1425f5ca0
// ?Size@__QueueInternal_ThreadSafe@?$ProducerConsumerQueue@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@QEBA_KXZ
namespace f4m_1425f5cb0 {
struct Object;

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

void impl_Mutex_lock();
void impl_Mutex_unlock(Object*);

unsigned __int64 ProducerConsumerQueue_QueueInternal_ThreadSafe_Size(Object* apThis)
{
	impl_Mutex_lock();
	unsigned __int64 v0 = (__int64)(apThis->u30 - apThis->u28) >> 4;
	impl_Mutex_unlock(apThis);
	return v0;
}
}   // namespace f4m_1425f5cb0

// @f4 0x1425f5ce0
// ?Size@__QueueInternal_ThreadSafe@?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@QEBA_KXZ
namespace f4m_1425f5cf0 {
struct FUN_1425f5cf0_Element {
    uint64_t first;
    uint64_t second;
};

struct FUN_1425f5cf0_Container {
    uint8_t base[0x28];
    FUN_1425f5cf0_Element* begin;
    FUN_1425f5cf0_Element* end;
};

void impl_Mutex_lock(FUN_1425f5cf0_Container* container);
void impl_Mutex_unlock(FUN_1425f5cf0_Container* container);

// Returns the element count while holding the container's lock.
int64_t ProducerConsumerQueue_QueueInternal_ThreadSafe_Size_2(FUN_1425f5cf0_Container* container)
{
    impl_Mutex_lock(container);
    int64_t count = container->end - container->begin;
    impl_Mutex_unlock(container);
    return count;
}
}   // namespace f4m_1425f5cf0

// @f4 0x1425f5da0
// ?Swap@?$ProducerConsumerQueue@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@UEAAXXZ
namespace f4m_1425f5db0 {
class Object;

struct Member10_Object
{
	char data[0x40];
};

struct Member50_Object
{
	char data[0x8];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
	Member50_Object k50;
};

void impl_Mutex_lock(void*);
void impl_Mutex_unlock(void*);

void bnet_ProducerConsumerQueue_Swap(Object* apThis)
{
	impl_Mutex_lock(&apThis->k10);
	impl_Mutex_lock(&apThis->k50);
	apThis->V2();
	apThis->u8 = apThis->u8 ^ 1;
	impl_Mutex_unlock(&apThis->k50);
	impl_Mutex_unlock(&apThis->k10);
}
}   // namespace f4m_1425f5db0

// @f4 0x1425f5e00
// ?Swap@?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@UEAAXXZ
namespace f4m_1425f5e10 {
class Object;

struct Member10_Object
{
	char data[0x40];
};

struct Member50_Object
{
	char data[0x8];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
	Member50_Object k50;
};

void impl_Mutex_lock(void*);
void impl_Mutex_unlock(void*);

void bnet_ProducerConsumerQueue_Swap_2(Object* apThis)
{
	impl_Mutex_lock(&apThis->k10);
	impl_Mutex_lock(&apThis->k50);
	apThis->V2();
	apThis->u8 = apThis->u8 ^ 1;
	impl_Mutex_unlock(&apThis->k50);
	impl_Mutex_unlock(&apThis->k10);
}
}   // namespace f4m_1425f5e10

// @f4 0x1425f5e60
// ?SwapInternal@?$ProducerConsumerQueue@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@AEAAXU?$integral_constant@_N$00@std@@@Z
namespace f4m_1425f5e70 {
struct Tag {};

struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    unsigned char m50; // +0x50
};

void impl_Mutex_lock(void*);
void impl_Mutex_unlock(void*);

void bnet_ProducerConsumerQueue_SwapInternal(Object* apArg1, Tag)
{
    impl_Mutex_lock(&apArg1->m10);
    impl_Mutex_lock(&apArg1->m50);
    apArg1->vf2();
    apArg1->m8 ^= 1;
    impl_Mutex_unlock(&apArg1->m50);
    impl_Mutex_unlock(&apArg1->m10);
}
}   // namespace f4m_1425f5e70

// @f4 0x1425f5ec0
// ?SwapInternal@?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@AEAAXU?$integral_constant@_N$00@std@@@Z
namespace f4m_1425f5ed0 {
struct Tag {};

struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    unsigned char m50; // +0x50
};

void impl_Mutex_lock(void*);
void impl_Mutex_unlock(void*);

void bnet_ProducerConsumerQueue_SwapInternal_2(Object* apArg1, Tag)
{
    impl_Mutex_lock(&apArg1->m10);
    impl_Mutex_lock(&apArg1->m50);
    apArg1->vf2();
    apArg1->m8 ^= 1;
    impl_Mutex_unlock(&apArg1->m50);
    impl_Mutex_unlock(&apArg1->m10);
}
}   // namespace f4m_1425f5ed0
