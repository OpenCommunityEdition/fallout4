#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"


// 1.10.163: 0x140ca8420
namespace f4m_140ca8420 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool FUN_1401a6c20(Element* element, int flags);
extern int FUN_140ca9a60(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (FUN_1401a6c20(element, 0)) {
        return FUN_140ca9a60(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int FUN_140ca8420(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140ca8420

// 1.10.163: 0x140ca84b0
namespace f4m_140ca84b0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140ca84b0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140ca84b0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140ca84b0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140ca84b0 {
    explicit ReadLockGuard140ca84b0(ReadWriteLock140ca84b0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140ca84b0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140ca84b0* lock;
};

struct Collection140ca84b0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140ca84b0 lock;  // 78

    void FUN_140ca84b0(void* argument);
};
// Work on the items with `argument`.
void FUN_140ca8420(void* items, void* argument) throw();

// Run FUN_140ca8420 on the items under the read lock.
void Collection140ca84b0::FUN_140ca84b0(void* argument)
{
    ReadLockGuard140ca84b0 guard(&lock);
    FUN_140ca8420(items, argument);
}
}   // namespace f4m_140ca84b0

// 1.10.163: 0x140ca8500
namespace f4m_140ca8500 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool FUN_1401a6c20(Element* element, int flags);
extern int FUN_140ca7670(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (FUN_1401a6c20(element, 0)) {
        return FUN_140ca7670(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int FUN_140ca8500(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140ca8500

// 1.10.163: 0x140ca8590
namespace f4m_140ca8590 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140ca8590 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140ca8590* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140ca8590* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140ca8590 {
    explicit ReadLockGuard140ca8590(ReadWriteLock140ca8590* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140ca8590() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140ca8590* lock;
};

struct Collection140ca8590 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140ca8590 lock;  // 78

    void FUN_140ca8590(void* argument);
};
// Work on the items with `argument`.
void FUN_140ca8500(void* items, void* argument) throw();

// Run FUN_140ca8500 on the items under the read lock.
void Collection140ca8590::FUN_140ca8590(void* argument)
{
    ReadLockGuard140ca8590 guard(&lock);
    FUN_140ca8500(items, argument);
}
}   // namespace f4m_140ca8590

// 1.10.163: 0x140ca85e0
namespace f4m_140ca85e0 {
// src: PC_PDB_2019 0x140ca85e0

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

extern "C" void FUN_140ca8d60(void* a, void* b);

bool HasIndexedStackActivity(void const*, unsigned int);

class TBO_InstanceData {
public:
    char pad[0x30];
    void* pair;
};

struct ItemVTable {
    char pad[0x2b8];
    TBO_InstanceData* (*getInst)(void* self);
};

class TESBoundObject {
public:
    ItemVTable* vt;
    char pad[0x12];
    unsigned char type;
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
    void* stackData;
    TBO_InstanceData* GetInstanceData(unsigned int) const;
};

class Functor {
public:
    void* target;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? nullptr : (T*)data; }
    T* end() const { return size == 0 ? nullptr : (T*)data + size; }
};

BSContainer::ForEachResult FUN_140ca85e0(BSTArrayT<BGSInventoryItem, BSTArrayHeapAllocator> const* self, Functor const& functor)
{
    BGSInventoryItem* it = self->begin();
    BGSInventoryItem* last = self->end();
    for (; it != last; ++it) {
        if (HasIndexedStackActivity(it, 0)) {
            TESBoundObject* obj = it->object;
            void* target = functor.target;
            if (obj && obj->type == 0x1d) {
                TBO_InstanceData* data = it->GetInstanceData(0);
                if (!data) {
                    data = ((ItemVTable*)obj->vt)->getInst(obj);
                }
                if (data) {
                    FUN_140ca8d60(target, data->pair);
                }
            }
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace f4m_140ca85e0
