// @f4 0x1427111d0
// <lambda_c8deec35c37a34d7ea8ed1e1fdaf9c1b>::operator()   bsscriptutilities.cpp:741
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

class ScrapHeap {
public:
    void* Allocate(uint64_t size, uint64_t alignment);
    void Deallocate(void* memory);
};

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    explicit BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    BSStringPool::Entry* pData;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

extern "C" unsigned int DAT_1458d4178;
extern "C" BSFixedString DAT_1458d4170;
extern "C" const char DAT_142c4bb83[];
extern "C" void QEmptyString_2_destroy_empty();

inline const BSFixedString& EmptyTypeName()
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

template <class T>
inline void Swap(T& left, T& right)
{
    T saved = right;
    right = left;
    left = saved;
}

class PropertyTable : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~PropertyTable()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    void SwapWith(PropertyTable& other)
    {
        Swap(other.size, size);
        Swap(other.heap, heap);
        Swap(other.data, data);
        Swap(other.capacity, capacity);
    }
};

namespace BSScript {
namespace Internal {
class ReadableTypeTable {
public:
    class SaveTypeInfo {
        struct ScrapHeader {
            ScrapHeap* heap;
        };

    public:
        SaveTypeInfo() : refCount(0) {}

        static void* operator new(size_t size, ScrapHeap* heap) throw()
        {
            void* memory = heap->Allocate(sizeof(ScrapHeader) + size, __alignof(SaveTypeInfo));
            if (memory) {
                ScrapHeader* block = static_cast<ScrapHeader*>(memory);
                block->heap = heap;
                memory = block + 1;
            }
            return memory;
        }

        static void operator delete(void* memory)
        {
            ScrapHeader* block = static_cast<ScrapHeader*>(memory) - 1;
            block->heap->Deallocate(block);
        }

        static void operator delete(void* memory, ScrapHeap*)
        {
            operator delete(memory);
        }

        long refCount;
        BSFixedString parentName;
        PropertyTable properties;
    };
};
}
}

typedef BSScript::Internal::ReadableTypeTable::SaveTypeInfo SaveTypeInfo;

class SaveTypeInfoOwner {
public:
    explicit SaveTypeInfoOwner(SaveTypeInfo* const& object) : object(object) {}

    ~SaveTypeInfoOwner()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

private:
    SaveTypeInfo* const object;
};

struct SaveTypeInfoPtr {
    explicit SaveTypeInfoPtr(SaveTypeInfo* const& object) : object(object)
    {
        if (this->object)
            _InterlockedIncrement(&this->object->refCount);
    }

    SaveTypeInfo* object;
};

struct TypeEntry;
struct PreviousValueFunctor {};

struct TypeMap {
    uint32_t capacity;
    uint32_t freeCount;
    TypeEntry* freeEntry;
    TypeEntry* sentinel;
    ScrapHeap* heap;
    TypeEntry* entries;
};

struct CapturedTypeTable {
    void* owner;
    TypeMap types;
};

struct SaveTypeVisitor {
    CapturedTypeTable& table;
    const BSFixedString& name;
};

extern "C" bool BSTScatterTableKernel_SetAt(
    TypeMap* table, TypeEntry* entries, uint32_t hash, const BSFixedString& name,
    const SaveTypeInfoPtr& info, PreviousValueFunctor& previous);
extern "C" void BSTScatterTableBase_Rehash(TypeMap* table);

inline uint32_t HashTypeName(const BSFixedString& name)
{
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(name.pData), 0);
    return crc;
}

inline void InsertType(TypeMap& types, const BSFixedString& name, const SaveTypeInfoPtr& info)
{
    PreviousValueFunctor previous;
    const uint32_t hash = HashTypeName(name);
    if (!BSTScatterTableKernel_SetAt(&types, types.entries, hash, name, info, previous)) {
        do {
            BSTScatterTableBase_Rehash(&types);
        } while (!BSTScatterTableKernel_SetAt(&types, types.entries, hash, name, info, previous));
    }
}

// src: PC_PDB_2019 0x1427111e0
extern "C" void lambda_c8deec35_op_call(const SaveTypeVisitor& visitor, PropertyTable& arTable)
{
    ScrapHeap* heap = MemoryManager::Instance().GetThreadScrapHeap();
    SaveTypeInfo* typeInfo = new (heap) SaveTypeInfo;
    const SaveTypeInfoPtr ptypeInfo(typeInfo);
    SaveTypeInfoOwner owner(typeInfo);

    const BSFixedString& empty = EmptyTypeName();
    typeInfo->parentName = empty;
    typeInfo->properties.SwapWith(arTable);

    InsertType(visitor.table.types, visitor.name, ptypeInfo);
}
