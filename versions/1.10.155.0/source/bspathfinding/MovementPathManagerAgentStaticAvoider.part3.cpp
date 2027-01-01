#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"
#include <new>

// @f4 0x14252e9f0
// MovementPathManagerAgentStaticAvoider::AddRestrictionsForRepath   movementpathmanageragentstaticavoider.cpp:315
namespace f4m_14252ea00 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void* Allocate(size_t a_size, unsigned int a_alignment, bool a_aligned);
    void Deallocate(void* a_memory, bool a_aligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* a_storage, unsigned int* a_state);
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_array);
bool BSTArrayBase_SetAllocSize(BSTArrayBase* a_array, const BSTArrayBase::IAllocatorFunctor& a_allocator, unsigned int a_capacity, unsigned int a_count, unsigned int a_itemSize);

class BSPathingAvoidNode {
public:
    float center[3];
    float shapeData[5];
    unsigned int type;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    unsigned int Add(const T& a_item);

    void SetAllocSize(unsigned int a_count)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, a_count, sizeof(T));
    }

    void ReserveAdditional(unsigned int a_count)
    {
        const unsigned int capacity = allocator.capacity;
        const unsigned int required = a_count + base.size;
        const unsigned int reserve = capacity > required ? capacity : required;
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        BSTArrayBase_SetAllocSize(&base, functor, capacity, reserve, sizeof(T));
    }

private:
    Allocator allocator;
    BSTArrayBase base;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArrayRefCounted : public BSTArray<T, Allocator> {
public:
    BSTArrayRefCounted() : refCount(0) {}
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount();

private:
    long refCount;
};

class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode> {
public:
    static void* operator new(size_t a_size) { return MemoryManager::GetSingleton().Allocate(a_size, 0, false); }
    static void operator delete(void* a_memory) { MemoryManager::GetSingleton().Deallocate(a_memory, false); }
};

class BSPathingAvoidNodeArraySmall36 {
public:
    const BSPathingAvoidNode* Data() const { return (capacity & 0x80000000) ? local : heap; }
    const BSPathingAvoidNode& operator[](unsigned int a_index) const { return Data()[a_index]; }
    unsigned int Size() const { return size; }

    void Clear()
    {
        if (Data()) {
            size = 0;
        }
    }

private:
    unsigned int capacity;
    union {
        BSPathingAvoidNode local[1];
        BSPathingAvoidNode* heap;
    };
    unsigned int size;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* a_pointer) { a_pointer->IncRefCount(); }
    template <class T>
    static void Release(T* a_pointer) { a_pointer->DecRefCount(); }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* a_pointer) : ptr(a_pointer)
    {
        if (ptr) {
            RefCount::Acquire(ptr);
        }
    }

    ~BSTSmartPointer()
    {
        if (ptr) {
            RefCount::Release(ptr);
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs)
    {
        T* old = ptr;
        if (old != a_rhs.ptr) {
            if (a_rhs.ptr) {
                RefCount::Acquire(a_rhs.ptr);
            }
            ptr = a_rhs.ptr;
            if (old) {
                RefCount::Release(old);
            }
        }
        return *this;
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class BSPathingRequest {
public:
    char pathData[0x98];
    BSTSmartPointer<BSPathingAvoidNodeArray> avoidNodes;
};

class MovementPathManagerAgentStaticAvoider {
public:
    virtual void AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest>& a_request);

private:
    char agentData[0x58];
    BSPathingAvoidNodeArraySmall36 restrictions;
};

// src: PC_PDB_2019 0x14252ea00
void MovementPathManagerAgentStaticAvoider::AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest>& a_request)
{
    const unsigned int restrictionCount = restrictions.Size();
    if (restrictionCount) {
        BSPathingAvoidNodeArray* nodes = a_request->avoidNodes.get();
        if (!nodes) {
            nodes = new BSPathingAvoidNodeArray;
            nodes->SetAllocSize(restrictions.Size());
            const BSTSmartPointer<BSPathingAvoidNodeArray> newNodes(nodes);
            a_request->avoidNodes = newNodes;
        } else {
            nodes->ReserveAdditional(restrictionCount);
        }
        for (unsigned int index = 0; index < restrictions.Size(); ++index) {
            nodes->Add(restrictions[index]);
        }
        restrictions.Clear();
    }
}
}   // namespace f4m_14252ea00

// @f4 0x142b3bca0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementPathManagerAgentStaticAvoider''   movementpathmanageragentstaticavoider.cpp:51
namespace f4m_142b3bcb0 {
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}

class MovementAgent {
public:
    static void RegisterSaveType(uint8_t saveType, const BSFixedString& name);
};

struct NoOpPreviousValueFunctor {
    uint8_t dummy;
};

struct BSTScatterTable {
    uint8_t pad[0x618];
    void* entries;
};

struct BSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
extern uint32_t DAT_1465949a0;
extern BSFixedString typeString;
extern void* DAT_146594980;
extern const void* DAT_1430325a0;
extern const void* DAT_1430325e0;
void QClassAgentType_2_destroy_typeString();
void destroy_autoRegisterMovementPathManagerAgentStaticAvoider();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance();
bool BSTScatterTableKernel_SetAt(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash(table);
    }
}

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementPathManagerAgentStaticAvoider>.
// src: PC_PDB_2019 0x142b3bcb0
int InitMovementPathManagerAgentStaticAvoiderCreator_142b3bcb0() {
    {
        if ((DAT_1465949a0 & 1) == 0) {
            DAT_1465949a0 |= 1;
            new (&typeString) BSFixedString("Static Avoider");
            atexit(QClassAgentType_2_destroy_typeString);
        }
        DAT_146594980 = const_cast<void*>(static_cast<const void*>(&DAT_1430325a0));
        void* creator = &DAT_146594980;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry(&mgr.table, typeString, creator);
        DAT_146594980 = const_cast<void*>(static_cast<const void*>(&DAT_1430325e0));
        MovementAgent::RegisterSaveType(18, typeString);
    }
    return atexit(destroy_autoRegisterMovementPathManagerAgentStaticAvoider);
}
}   // namespace f4m_142b3bcb0
