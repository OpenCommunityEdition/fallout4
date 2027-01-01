#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"


// 1.10.163: 0x140c94340
namespace f4m_140c94340 {
struct TESObjectREFR;
struct HandleManager;

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {}
};

extern "C" bool FUN_14000ab60(unsigned int& aHandle, NiPointer<TESObjectREFR>& aOut) throw();
extern "C" void FUN_140412cb0(TESObjectREFR* aRef, unsigned char aMarker, bool aFirst) throw();

static inline void releaseRef(TESObjectREFR* p) throw()
{
    BSHandleRefObject* rc = (BSHandleRefObject*)((char*)p + 0x20);
    long previous = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((previous - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T>
struct BSTScatterTableEntry {
    unsigned int key;
    unsigned int value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableTraits {
    typedef Entry EntryType;
};

template <class T> struct FWrap { T value; };

struct ParentMarkerFunctor {
    void* m_parent;

    void operator()(unsigned int const& aKey, unsigned int const&) const throw()
    {
        unsigned int key = aKey;
        void* parent = m_parent;
        NiPointer<TESObjectREFR> sp;
        FUN_14000ab60(key, sp);
        FWrap<TESObjectREFR*> ref = { sp.m_pObject };
        if (ref.value) {
            void* vtable = *(void**)parent;
            unsigned char marker = *(unsigned char*)vtable;
            FUN_140412cb0(ref.value, marker, false);
            releaseRef(ref.value);
        }
    }
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::EntryType Entry;
    unsigned char pad0[4];
    unsigned int uiSize;
    unsigned char pad1[0x18];
    Entry* pTable;

    template <class F>
    void ForEachImpl(F const& aFunctor) const
    {
        Entry* p = 0;
        Entry* end1 = 0;
        if (pTable) {
            end1 = pTable + uiSize;
            p = pTable;
            bool done = false;
            do {
                if (p >= end1) { done = true; break; }
                if (p->next != 0) { done = true; break; }
                p += 1;
            } while (!done);
        }
        Entry* end2 = pTable ? pTable + uiSize : 0;
        if (p != end2) {
            do {
                aFunctor(p->key, p->value);
                do { p += 1; } while (p < end1 && p->next == 0);
            } while (p != end2);
        }
    }
};

typedef BSTScatterTableEntry<ParentMarkerFunctor> TargetEntry;
typedef BSTScatterTableTraits<TargetEntry> TargetTraits;

// src: PC_PDB_2019 0x140c94340
template void BSTScatterTableBase<TargetTraits>::ForEachImpl<ParentMarkerFunctor>(
    ParentMarkerFunctor const& aFunctor) const;
}   // namespace f4m_140c94340

// 1.10.163: 0x140c94430
namespace f4m_140c94430 {
// src: PC_PDB_2019 0x140c94430
// Iterates occupied TESObjectREFR pointer handles in a set and disables parented audio markers.

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t pad00;
    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    BSHandleRefObject refCountObj;
};

struct ObjectRefHandle
{
    uint32_t uiHandle;
};

struct ObjectRefPtr
{
    TESObjectREFR* ptr;

    ObjectRefPtr() : ptr(0) {}
};

extern bool FUN_14000ab60(ObjectRefHandle& handle, ObjectRefPtr& outPtr);
extern void FUN_140412cb0(TESObjectREFR& refr, bool enable, bool stop);

struct ObjectRefHolder
{
    TESObjectREFR* ptr;

    void Release()
    {
        if (ptr)
            ptr->refCountObj.DecRefCount();
    }
};

struct AudioMarkerFunctor
{
    void operator()(ObjectRefHandle handle) const
    {
        ObjectRefPtr refPtr;
        FUN_14000ab60(handle, refPtr);
        ObjectRefHolder holder = { refPtr.ptr };
        if (holder.ptr)
        {
            FUN_140412cb0(*holder.ptr, false, true);
            holder.Release();
        }
    }
};

struct RefHandleSetEntry
{
    ObjectRefHandle key;
    RefHandleSetEntry* next;
};

struct RefHandleScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RefHandleSetEntry* sentinel;
    uint64_t pad18;
    RefHandleSetEntry* entries;

    struct Iterator
    {
        RefHandleSetEntry* current;
        RefHandleSetEntry* end;

        Iterator() : current(0), end(0) {}

        void Start(RefHandleSetEntry* first, RefHandleSetEntry* last)
        {
            current = first;
            end = last;
            bool found = false;
            while (!found && current < end)
            {
                if (current->next)
                    found = true;
                else
                    ++current;
            }
        }

        void Advance()
        {
            do
                ++current;
            while (current < end && !current->next);
        }
    };

    void FUN_140c94430(const AudioMarkerFunctor& aFunctor) const;
};

void RefHandleScatterTable::FUN_140c94430(const AudioMarkerFunctor& aFunctor) const
{
    Iterator it;
    if (entries)
        it.Start(entries, entries + capacity);
    RefHandleSetEntry* stop = entries ? (entries + capacity) : 0;
    for (; it.current != stop; it.Advance())
        aFunctor(it.current->key);
}
}   // namespace f4m_140c94430

// 1.10.163: 0x140c94510
namespace f4m_140c94510 {
// Pauses or unpauses every sound category kept in a hash table.

class BSISoundCategory;

// src: PC_PDB_2019 0x141aee0e0
class BSSoundCategoryHandle {
public:
    BSSoundCategoryHandle(BSISoundCategory* category);
    void Pause(bool immediate, uint16_t fadeMs);
    void Unpause(bool immediate, uint16_t fadeMs);

    BSISoundCategory* category;
};

// The form part that comes before the sound category interface.  src: reasoned name
class SoundCategoryFormPart_140c94510 {
public:
    virtual ~SoundCategoryFormPart_140c94510();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};

// src: RTTI
class BGSSoundCategory : public SoundCategoryFormPart_140c94510, public BSISoundCategory {
};

// One slot of the table; `next` is null while the slot is free.
struct Entry_140c94510 {
    BGSSoundCategory* value;
    Entry_140c94510* next;
};

// Walks the used slots of the table.
struct Iterator_140c94510 {
    Iterator_140c94510(Entry_140c94510* first, uint32_t count) : current(0), end(0)
    {
        if (first) {
            current = first;
            end = first + count;
            SkipFree();
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }
    void SkipFree()
    {
        while (OnFreeSlot()) {
            ++current;
        }
    }
    Iterator_140c94510& operator++()
    {
        do {
            ++current;
        } while (OnFreeSlot());
        return *this;
    }

    Entry_140c94510* current;
    Entry_140c94510* end;
};

class CategoryTable_140c94510 {
public:
    Iterator_140c94510 begin() { return Iterator_140c94510(entries, capacity); }
    Entry_140c94510* end() { return entries ? entries + capacity : 0; }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Entry_140c94510* entries;
};

// What the walk applies: the pause flag it reads.  src: reasoned name
struct PauseVisitor_140c94510 {
    static void Apply(BSISoundCategory* category, const bool* pause)
    {
        bool shouldPause = *pause;
        if (category) {
            BSSoundCategoryHandle handle(category);
            if (shouldPause) {
                handle.Pause(true, 0);
            } else {
                handle.Unpause(true, 0);
            }
        }
    }

    void operator()(BGSSoundCategory* form) const { const bool* p = pause; Apply(form, p); }

    bool* pause;
};
void FUN_140c94510(CategoryTable_140c94510* table, PauseVisitor_140c94510* visitor)
{
    Iterator_140c94510 it = table->begin();
    Entry_140c94510* last = table->end();
    for (; it.current != last; ++it) {
        (*visitor)(it.current->value);
    }
}
}   // namespace f4m_140c94510
