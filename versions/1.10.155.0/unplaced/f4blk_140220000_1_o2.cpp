#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <new>


// 1.10.163: 0x140221be0
namespace f4m_140221be0 {
extern "C" {
    void FUN_1402293a0(void* param_rcx, void* param_rdx);
}

void FUN_140221be0(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        FUN_1402293a0(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace f4m_140221be0

// 1.10.163: 0x140221c10
namespace f4m_140221c10 {
// One entry of the engine's shared string pool.  src: PDB 1.10.155
namespace BSStringPool {
struct Entry;
}

// BSIntrusiveRefCounted  src: PDB 1.10.155
struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
};

namespace BSConnectPoint {
// BSConnectPoint::Parent: one connect-point parent definition; only the name
// fields are read here.  src: PDB 1.10.155
struct Parent : BSIntrusiveRefCounted {
    BSFixedString ParentName;
    BSFixedString Name;
};
}  // namespace BSConnectPoint

// BSTSmartPointer<T>: owning handle to a refcounted object.  src: PDB 1.10.155
template <class T>
struct BSTSmartPointer {
    T* pPtr;
};

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data;
        }
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data + size;
        }
        return p;
    }
};

// WouldSnap's connect-point visitor lambda.  src: PDB 1.10.155
struct ConnectPointVisitor;

// ForEachConnectPoint's filter lambda: captures the parent-name filter and the
// visitor by reference.  src: PDB 1.10.155
struct ParentNameFilterVisitor {
    const BSFixedString** apParentNameFilter;
    const ConnectPointVisitor* arVisitor;
};

// `anonymous namespace'::ConnectPointNamesMatch  // src: PDB 1.10.155
bool FUN_1401fec90(const BSFixedString* a_expected, const BSFixedString* a_actual);

// WouldSnap::__l17::<lambda_9dace97028ed6782c305bf9b35cffcb0>::operator()  // src: PDB 1.10.155
int FUN_1401ff750(const ConnectPointVisitor* visitor,
                  const BSTSmartPointer<BSConnectPoint::Parent>* parent);

// The shared parent-name filter string.  src: STRING "Workshop"
extern BSFixedString DAT_1458e0b10;

// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,
// BSTArrayHeapAllocator>::ForEach<<lambda_a3ebd9f70314a547167d74a7bfd74781> >  // src: PDB 1.10.155
int FUN_140221c10(BSTArray<BSTSmartPointer<BSConnectPoint::Parent>, BSTArrayHeapAllocator>* parents,
                  const ParentNameFilterVisitor* functor)
{
    int cont = 1;
    for (BSTSmartPointer<BSConnectPoint::Parent>* it = parents->begin(),
                                                  *itEnd = parents->end();
         it != itEnd; ++it) {
        auto visit = [&functor](BSTSmartPointer<BSConnectPoint::Parent>* item) -> int {
            int result = 1;
            if ((*functor->apParentNameFilter != nullptr &&
                 item->pPtr->ParentName.pData == DAT_1458e0b10.pData &&
                 FUN_1401fec90(*functor->apParentNameFilter, &item->pPtr->Name)) ||
                *functor->apParentNameFilter == nullptr) {
                result = FUN_1401ff750(functor->arVisitor, item);
            }
            return result;
        };
        cont = visit(it);
        if (cont != 1) {
            break;
        }
    }
    return cont;
}
}   // namespace f4m_140221c10

// 1.10.163: 0x140221ce0
namespace f4m_140221ce0 {
void FUN_140224fd0(void* self, void** value);

void FUN_140221ce0(void* self, void* value)
{
    void* saved = value;
    FUN_140224fd0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140221ce0

// 1.10.163: 0x140221d00
namespace f4m_140221d00 {
extern "C" {
    void FUN_140229450(void* param_rcx, void* param_rdx);
}

void FUN_140221d00(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        FUN_140229450(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace f4m_140221d00

// 1.10.163: 0x140221d30
namespace f4m_140221d30 {
// FUN_140221d30: hands each item of an array that passes the filter to FUN_1402142b0 with the filter's target, stopping
// with that result when it is anything but 1 (continue); 1 otherwise. An item passes when the filter has no name, or
// when the item is of the kind DAT_1458e0da0 and FUN_1401fec90 matches the name against it. The array, its items and
// the filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

class Kind;
class Name;
class Target;

struct ItemKey
{
    uint8_t unknown000[0x8];
};

struct Item
{
    uint8_t unknown000[0x8];
    Kind* kind;
    ItemKey key;
};

extern Kind* DAT_1458e0da0;
bool FUN_1401fec90(Name* name, ItemKey* key);
uint32_t FUN_1402142b0(Target* target, Item** item);

struct NameFilter
{
    bool Matches(Item* const& item) const
    {
        return *name && item->kind == DAT_1458e0da0 && FUN_1401fec90(*name, &item->key);
    }

    uint32_t operator()(Item*& item) const
    {
        uint32_t result = 1;
        if (Matches(item) || !*name)
            result = FUN_1402142b0(target, &item);
        return result;
    }

    Name** name;
    Target* target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    uint32_t FUN_140221d30(NameFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::FUN_140221d30(NameFilter& filter)
{
    uint32_t result = 1;
    for (Item*& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140221d30

// 1.10.163: 0x140221e00
namespace f4m_140221e00 {
void FUN_1402250a0(void* self, void** value);

void FUN_140221e00(void* self, void* value)
{
    void* saved = value;
    FUN_1402250a0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140221e00

// 1.10.163: 0x140221e20
namespace f4m_140221e20 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140221e20Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A connect point's parent; its intrusive reference count at 0x00.  src: PC_PDB_2019 (BSConnectPoint::Parent)
struct Unknown140221e20Parent {
    uint32_t refCount;
    uint32_t unk04;
    uint64_t unk08;
    const char* name;
};

// A BSTSmartPointer<BSConnectPoint::Parent>.  src: PC_PDB_2019 (BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>)
struct Unknown140221e20Ptr {
    Unknown140221e20Ptr(const Unknown140221e20Ptr& rhs)
    {
        pObject = rhs.pObject;
        if (rhs.pObject) {
            _InterlockedIncrement(reinterpret_cast<long*>(&rhs.pObject->refCount));
        }
    }

    Unknown140221e20Parent* pObject;
};

// The snap point name compared against.
extern const char* DAT_1458d5470;

// IsValidSnapPoint (anonymous namespace).  src: PC_PDB_2019 0x1401fc4e0
bool FUN_1401fc4e0(const Unknown140221e20Ptr& arspItemConnectPoint);

// A BSTArray<BSTSmartPointer<BSConnectPoint::Parent> >.
struct Unknown140221e20Array {
    void Add(const Unknown140221e20Ptr& item)
    {
        Unknown140221e20Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140221e20Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown140221e20Ptr*>(allocator.data) + index) Unknown140221e20Ptr(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The object that collects the snap points.
struct Unknown140221e20Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Unknown140221e20Array snapPoints;
};

// The lambda visited on every parent: collects the valid snap points.
struct Unknown140221e20Lambda {
    Unknown140221e20Owner** owner;
};
// The array of parent pointers ForEach walks.  src: PC_PDB_2019 0x140221e20 (BSConnectPoint::Parents::ForEach)
class Unknown140221e20Parents {
public:
    const Unknown140221e20Ptr* begin() const
    {
        const Unknown140221e20Ptr* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown140221e20Ptr*>(data);
        }
        return first;
    }
    const Unknown140221e20Ptr* end() const
    {
        const Unknown140221e20Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown140221e20Ptr*>(data) + size;
        }
        return last;
    }

    // Collects the parents named like the snap point that are valid snap points.  src: PC_PDB_2019 0x140221e20
    BSContainer::ForEachResult FUN_140221e20(const Unknown140221e20Lambda& arFunc) const;

    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

BSContainer::ForEachResult Unknown140221e20Parents::FUN_140221e20(const Unknown140221e20Lambda& arFunc) const
{
    const Unknown140221e20Ptr* item = begin();
    const Unknown140221e20Ptr* last = end();
    for (; item != last; ++item) {
        const Unknown140221e20Ptr& arspParent = *item;
        if (arspParent.pObject->name == DAT_1458d5470) {
            Unknown140221e20Owner** ppOwner = arFunc.owner;
            if (FUN_1401fc4e0(arspParent)) {
                (*ppOwner)->snapPoints.Add(arspParent);
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140221e20

// 1.10.163: 0x140221f20
namespace f4m_140221f20 {
struct Item_FUN_140221f20 {
    char pad[0x10];
    void* tag;
};

struct List_FUN_140221f20 {
    Item_FUN_140221f20** data;   // 0x00
    uint32_t capacity;           // 0x08
    uint32_t pad0c;
    uint32_t size;               // 0x10

    Item_FUN_140221f20** begin() { return size == 0 ? 0 : data; }
    Item_FUN_140221f20** end() { return size == 0 ? 0 : data + size; }
};

extern void* DAT_1458d5470;
int FUN_1402001f0(void* ctx, Item_FUN_140221f20** item);

int FUN_140221f20(List_FUN_140221f20* list, void** ctx)
{
    Item_FUN_140221f20** it = list->begin();
    Item_FUN_140221f20** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        int r = 1;
        if ((*it)->tag == DAT_1458d5470)
            r = FUN_1402001f0(*ctx, it);
        result = r;
        if (r != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140221f20

// 1.10.163: 0x140221fc0
namespace f4m_140221fc0 {
// One slot of the lookup table.  src: reasoned name
struct Entry {
    uint32_t key;     // +0x00
    uint32_t value;   // +0x04
    void* next;       // +0x08
};

// The lookup table.  src: reasoned name
struct EntryTable {
    char pad00[0x0c];
    uint32_t count;   // +0x0c
    char pad10[0x18];
    Entry* data;      // +0x28
};

// The object whose key is looked up.  src: reasoned name
struct LookupKey {
    char pad00[0x14];
    uint32_t key;     // +0x14
};

// The search control block.  src: reasoned name
struct LookupContext {
    LookupKey* key;    // +0x00
    uint8_t* override; // +0x08
    uint8_t* found;    // +0x10
};

// Scans the table for the context's key and records a hit.  src: reasoned name
void FindEntry(EntryTable* self, LookupContext* ctx)
{
    Entry* p = NULL;
    Entry* end = NULL;
    if (self->data != NULL) {
        p = self->data;
        end = p + self->count;
        for (;;) {
            bool stop = p >= end || p->next != NULL;
            if (stop)
                break;
            ++p;
        }
    }

    Entry* limit = self->data != NULL ? self->data + self->count : NULL;

    int keepGoing = 1;
    while (p != limit && keepGoing == 1) {
        if (p->key == ctx->key->key) {
            if (*ctx->override != 0 || p->value != 0)
                *ctx->found = 1;
        }
        keepGoing = (*ctx->found == 0);

        do {
            ++p;
        } while (p < end && p->next == NULL);
    }
}
}   // namespace f4m_140221fc0
