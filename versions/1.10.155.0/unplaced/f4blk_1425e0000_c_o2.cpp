#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>
#include <intrin.h>


// 1.10.163: 0x1425ec710
namespace f4m_1425ec710 {
// src: string "vector<T> too long".
extern const char DAT_142c67f50[];

namespace bnet
{
class Job;

// src: reasoned from the owned job pointer and its destruction callback.
struct FinishedJob
{
    Job* job;
    void (*destroy)(Job*);

    FinishedJob(FinishedJob&& other)
        : job(other.job), destroy(other.destroy)
    {
        other.job = nullptr;
        other.destroy = nullptr;
    }

    ~FinishedJob()
    {
        if (destroy)
            destroy(job);
        job = nullptr;
    }
};

// src: reasoned from the null check before destroying a finished job.
template <class T>
struct FinishedJobAllocator : std::allocator<T>
{
    template <class U>
    struct rebind
    {
        typedef FinishedJobAllocator<U> other;
    };

    void destroy(T* entry)
    {
        if (entry)
            entry->~T();
    }
};

typedef std::vector<FinishedJob, FinishedJobAllocator<FinishedJob>> FinishedJobVector;

// src: reasoned from the begin, end, and capacity pointers.
struct FinishedJobRange
{
    FinishedJob* first;
    FinishedJob* last;
    FinishedJob* storageEnd;
};

// src: reasoned from the cached size and ten inline entries.
struct FinishedJobList : FinishedJobRange
{
    static const size_t InlineCapacity = 10;
    size_t count;
    FinishedJob inlineJobs[InlineCapacity];
};

// src: reasoned from virtual collection and access to finished jobs.
class FinishedJobSource
{
public:
    virtual void CollectFinished();
    virtual void ClearFinished();
    virtual FinishedJobVector& GetFinishedJobs();
};

namespace _detail
{
// src: RTTI Composite; the collection call and finished-job storage describe its role.
class Composite
{
public:
    virtual ~Composite();
    virtual void Start();
    virtual void Update();
    virtual void Cancel();
    virtual bool IsFinished() const;
    virtual void CollectFinished();
    virtual void OnStart();
    virtual void OnFinish();
    virtual FinishedJobSource* GetCollection();

    void FUN_1425ec710();

private:
    Job* parentJob;
    void* collectionInterface;
    FinishedJobSource* collection;
    FinishedJobList finishedJobs;
};
}
}

void FUN_1425eca70(bnet::FinishedJobList* jobs, size_t capacity);
void FUN_1425ece70(bnet::FinishedJobList* jobs, size_t capacity);
void FUN_1425ecf50(bnet::FinishedJobRange* jobs, size_t additional);
void FUN_1425ed3c0(bnet::FinishedJobRange* jobs, bnet::FinishedJob&& job);

// src: reasoned from gathering finished jobs and moving them into the composite.
void bnet::_detail::Composite::FUN_1425ec710()
{
    FinishedJobSource* source = GetCollection();
    source->CollectFinished();
    FinishedJobVector& incoming = source->GetFinishedJobs();
    FinishedJobList* jobs = &finishedJobs;

    const size_t required = jobs->count + incoming.size();
    const size_t capacity = jobs->first != jobs->last
        ? static_cast<size_t>(jobs->storageEnd - jobs->first)
        : FinishedJobList::InlineCapacity;
    if (required > capacity && static_cast<size_t>(jobs->storageEnd - jobs->first) < required)
    {
        if (required > static_cast<size_t>(-1) / sizeof(FinishedJob))
            std::_Xlength_error(DAT_142c67f50);
        FUN_1425ece70(jobs, required);
    }

    for (auto job = incoming.begin(), end = incoming.end(); job != end; ++job)
    {
        FinishedJob* entry = &*job;
        if (jobs->first != jobs->last)
        {
            if (entry < jobs->last && jobs->first <= entry)
            {
                const ptrdiff_t index = entry - jobs->first;
                if (jobs->last == jobs->storageEnd)
                    FUN_1425ecf50(jobs, 1);
                // Q14: Resolve the source slot before constructing the new entry.
                FinishedJob* relocatedJob = jobs->first + index;
                new (jobs->last) FinishedJob(std::move(*relocatedJob));
            }
            else
            {
                if (jobs->last == jobs->storageEnd)
                    FUN_1425ecf50(jobs, 1);
                new (jobs->last) FinishedJob(std::move(*entry));
            }
            ++jobs->last;
            jobs->count = jobs->last - jobs->first;
        }
        else
        {
            const size_t nextCount = jobs->count + 1;
            if (nextCount > FinishedJobList::InlineCapacity)
            {
                FUN_1425eca70(jobs, nextCount);
                FUN_1425ed3c0(jobs, std::move(*entry));
                jobs->count = jobs->last - jobs->first;
            }
            else
            {
                // Q14: Reuse the checked count to compute the inline slot.
                new (&jobs->inlineJobs[nextCount - 1]) FinishedJob(std::move(*entry));
                ++jobs->count;
            }
        }
    }

    incoming.clear();
}
}   // namespace f4m_1425ec710

// 1.10.163: 0x1425ec940
namespace f4m_1425ec940 {
namespace bnet {
class Job {
public:
    virtual ~Job();
    virtual void UnknownVirtual08();
    virtual void Tick();
    virtual void UnknownVirtual18();
    virtual void SetError(uint64_t error); // inferred from error propagation
    virtual bool IsFinished(); // inferred
    uint64_t error;
    uint32_t started;
    uint32_t errorReported;
};

class IJobCollection {
public:
    virtual void UnknownVirtual00();
};

template<class T> struct UniquePtr {
    T* ptr;
    void (*deleter)(T*); // guessed: second word swapped with the pointer
    void Swap(UniquePtr& kOther) {
        void (*pTempDeleter)(T*) = deleter; deleter = kOther.deleter; kOther.deleter = pTempDeleter;
        T* pTemp = ptr; ptr = kOther.ptr; kOther.ptr = pTemp;
    }
};

template<class T, size_t N> struct SmallVector { // inferred
    T* first;
    T* last;
    T* limit;
    size_t count;
    T local[N]; // ten jobs fit inline before the vector allocates

    T* begin() { return first != last ? first : local; }
    T& operator[](size_t i) { return first != last ? first[i] : local[i]; }
};

namespace _detail {
class Composite;
}
}

bnet::UniquePtr<bnet::Job>* FUN_1425ecc90(bnet::_detail::Composite* pThis); // end() of the job vector
void FUN_1425ed4f0(bnet::SmallVector<bnet::UniquePtr<bnet::Job>, 10>* pVector, size_t uiCount); // resize

namespace bnet {
namespace _detail {
class Composite : public Job, public IJobCollection {
public:
    virtual void CollectFinished(); // inferred
    SmallVector<UniquePtr<Job>, 10> jobs;
};
}
}

// src: reasoned 0x1425ec940, Composite virtual slot 6: drop the finished jobs, keep the rest in order
void bnet::_detail::Composite::CollectFinished()
{
    bool bFoundFinished = false;
    size_t uiKept = 0;
    for (UniquePtr<Job>* pJob = jobs.begin(); pJob != FUN_1425ecc90(this); ++pJob) {
        if (pJob->ptr->IsFinished()) {
            bFoundFinished = true;
        } else {
            if (bFoundFinished) {
                jobs[uiKept].Swap(*pJob);
            }
            ++uiKept;
        }
    }
    FUN_1425ed4f0(&jobs, uiKept);
}
}   // namespace f4m_1425ec940

// 1.10.163: 0x1425eca10
namespace f4m_1425eca10 {
// One registered slot: a value and the callback that was registered with it.  src: reasoned name
struct CallbackSlot {
    void* value;                    // 0x00
    void (*callback)(void* value);  // 0x08
};

// A fixed-capacity table of callback slots.  src: reasoned name
struct CallbackTable {
    char pad00[0x18];
    uint64_t count;         // 0x18
    CallbackSlot slots[1];  // 0x20
};

// Fires every registered callback with its value, then clears the value.  src: reasoned name
void CallbackTable_Flush(CallbackTable* self)
{
    for (uint64_t i = 0; i < self->count; ++i) {
        CallbackSlot* slot = &self->slots[i];
        if (slot->callback != NULL)
            slot->callback(slot->value);
        slot->value = NULL;
    }
}
}   // namespace f4m_1425eca10

// 1.10.163: 0x1425eca70
namespace f4m_1425eca70 {
struct CallbackItem_1425eca70
{
    void* arg;
    void (*callback)(void*);
};

struct CallbackQueue_1425eca70
{
    CallbackItem_1425eca70* first;
    CallbackItem_1425eca70* last;
    CallbackItem_1425eca70* endCap;
    uint64_t count;
    CallbackItem_1425eca70 items[1];
};

extern char DAT_142c67f50;
extern void (*DAT_142c17850)(const char*);

void FUN_1425ece70(CallbackQueue_1425eca70* queue, uint64_t size);
void FUN_1425ecf50(CallbackQueue_1425eca70* queue, int flag);

void FUN_1425eca70(CallbackQueue_1425eca70* queue, uint64_t size)
{
    uint64_t capacity = queue->endCap - queue->first;
    if (capacity < size)
    {
        if (size > 0x0fffffffffffffffULL)
        {
            DAT_142c17850(&DAT_142c67f50);
            __assume(0);
        }
        FUN_1425ece70(queue, size);
    }

    for (uint64_t i = 0; i < queue->count; ++i)
    {
        CallbackItem_1425eca70* item = &queue->items[i];
        CallbackItem_1425eca70* last = queue->last;
        if (item < last && queue->first <= item)
        {
            uint64_t index = ((uintptr_t)item - (uintptr_t)queue->first) / sizeof(CallbackItem_1425eca70);
            if (last == queue->endCap)
                FUN_1425ecf50(queue, 1);
            CallbackItem_1425eca70* dst = queue->last;
            CallbackItem_1425eca70* src = queue->first + index;
            if (dst)
            {
                *dst = *src;
                src->arg = 0;
                src->callback = 0;
            }
        }
        else
        {
            if (last == queue->endCap)
                FUN_1425ecf50(queue, 1);
            CallbackItem_1425eca70* dst = queue->last;
            if (dst)
            {
                *dst = *item;
                item->arg = 0;
                item->callback = 0;
            }
        }
        ++queue->last;
    }

    for (uint64_t j = 0; j < queue->count; ++j)
    {
        CallbackItem_1425eca70* item = &queue->items[j];
        if (item->callback)
            item->callback(item->arg);
        item->arg = 0;
    }
}
}   // namespace f4m_1425eca70

// 1.10.163: 0x1425ecbc0
namespace f4m_1425ecbc0 {
struct HandlerEntry {
    void* handler;
    void* context;
};

// A vector that keeps its first elements inline; the heap pointer equals the marker while inline storage is used.
struct HandlerVector {
    HandlerEntry* heapData;
    HandlerEntry* inlineMarker;
    uint64_t capacity;
    uint64_t count;
    HandlerEntry inlineData[1];

    HandlerEntry* begin() { return heapData != inlineMarker ? heapData : inlineData; }
    HandlerEntry* end() { return heapData != inlineMarker ? heapData + count : inlineData + count; }
};

struct HandlerOwner;

void FUN_1425ec710(HandlerOwner* owner);
void FUN_1426427e0(void* handler);

struct HandlerOwner {
    uint8_t pad00[0x20];
    HandlerVector handlers;

    void FUN_1425ecbc0();
};

// Flushes pending work, then notifies every registered handler.
void HandlerOwner::FUN_1425ecbc0() {
    FUN_1425ec710(this);
    HandlerVector& list = handlers;
    for (HandlerEntry* it = list.begin(), *last = list.end(); it != last; ++it) {
        FUN_1426427e0(it->handler);
    }
}
}   // namespace f4m_1425ecbc0

// 1.10.163: 0x1425ecc30
namespace f4m_1425ecc30 {
struct Inner_1425ecc30
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual bool IsReady(); // slot 4
};

struct Object_1425ecc30
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual Inner_1425ecc30* GetInner(); // slot 7

    bool FUN_1425ecc30();

    uint8_t       unk08[8];
    volatile long active;  // 0x10
    uint8_t       unk14[0x24];
    void*         pending; // 0x38
};

bool Object_1425ecc30::FUN_1425ecc30()
{
    if (_InterlockedOr(&active, 0) && !pending && GetInner()->IsReady())
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1425ecc30

// 1.10.163: 0x1425ecc80
namespace f4m_1425ecc80 {
void FUN_1425ec710();

void FUN_1425ecc80(void)
{
    FUN_1425ec710();
    return;
}
}   // namespace f4m_1425ecc80

// 1.10.163: 0x1425ecc90
namespace f4m_1425ecc90 {
// A 16-byte slot.
struct Slot {
    uint64_t unk00;
    uint64_t unk08;
};

// Storage that uses its inline slots when begin equals end.
struct SlotStorage {
    Slot* begin;
    Slot* end;
    uint64_t unk10;
    uint64_t index;
    Slot inlineSlots[1];
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    SlotStorage storage;
};

// FUN_1425ecc90: returns the slot at the storage's current index.  src: reasoned name (placeholder kept)
Slot* FUN_1425ecc90(Owner* self)
{
    SlotStorage* storage = &self->storage;
    if (storage->begin != storage->end)
        return &storage->begin[storage->index];
    return &storage->inlineSlots[storage->index];
}
}   // namespace f4m_1425ecc90

// 1.10.163: 0x1425eccc0
namespace f4m_1425eccc0 {
// Returns its argument unchanged.
void* FUN_1425eccc0(void* object)
{
    return object;
}
}   // namespace f4m_1425eccc0

// 1.10.163: 0x1425eccd0
namespace f4m_1425eccd0 {
// Returns its argument unchanged.
void* FUN_1425eccd0(void* object)
{
    return object;
}
}   // namespace f4m_1425eccd0

// 1.10.163: 0x1425ecce0
namespace f4m_1425ecce0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void FUN_1425ecce0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace f4m_1425ecce0

// 1.10.163: 0x1425eccf0
namespace f4m_1425eccf0 {
struct Object {
    uint8_t pad0[0x10];
    long value;
};

bool FUN_1425eccf0(Object* obj)
{
    return _InterlockedOr(&obj->value, 0) != 0;
}
}   // namespace f4m_1425eccf0

// 1.10.163: 0x1425ecd10
namespace f4m_1425ecd10 {
// Always true (a trivial override).
bool FUN_1425ecd10()
{
    return true;
}
}   // namespace f4m_1425ecd10

// 1.10.163: 0x1425ecd20
namespace f4m_1425ecd20 {
class TESForm {
public:
    bool FUN_1425ecd20();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1425ecd20()
{
    return vtable != unk08;
}
}   // namespace f4m_1425ecd20

// 1.10.163: 0x1425ecd30
namespace f4m_1425ecd30 {
void* FUN_1425ecd30(void* value)
{
    return value;
}
}   // namespace f4m_1425ecd30
