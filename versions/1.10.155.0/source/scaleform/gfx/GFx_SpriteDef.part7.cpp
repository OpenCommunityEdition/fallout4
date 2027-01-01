#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>

// @f4 0x142314020
// Scaleform::Ptr<Scaleform::Render::FilterSet>::Ptr<Scaleform::Render::FilterSet><Scaleform::Render::FilterSet>   sf_refcount.h:409
namespace f4m_142314030 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142314030

// @f4 0x142314170
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:374
namespace f4m_142314180 {
// src: PC_PDB_2019 0x142314180
// Scaleform HashSetBase<StringLH_HashNode<unsigned int, NoCaseHashFunctor>>::GetAlt<String> (const): hashes the
// key case-insensitively and returns the matching node, or null when the table is empty or the key is absent.

namespace Scaleform
{
class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile int RefCount;
        char Data[1];
    };

    struct NoCaseHashFunctor
    {
        unsigned __int64 operator()(const String& data) const
        {
            unsigned __int64 size = data.GetSize();
            const char* chr = data.ToCStr();
            return String::BernsteinHashFunctionCIS(chr, size);
        }
    };

    static unsigned __int64 BernsteinHashFunctionCIS(const void* pdataIn, unsigned __int64 size,
                                                     unsigned __int64 seed = 5381);

    DataDesc* GetData() const { return (DataDesc*)(pData & ~(unsigned __int64)3); }
    unsigned __int64 GetSize() const { return GetData()->Size & 0x7FFFFFFFFFFFFFFF; }
    const char* ToCStr() const { return GetData()->Data; }

    unsigned __int64 pData;
};

class StringLH : public String
{
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    const C* GetAlt(const K& key) const;

private:
    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> ClassNode;
typedef HashsetCachedNodeEntry<ClassNode, ClassNode::NodeHashF> ClassEntry;

template <>
template <>
const ClassNode* HashSetBase<ClassNode, ClassNode::NodeHashF, ClassNode::NodeAltHashF, AllocatorLH<unsigned int, 2>,
                             ClassEntry>::GetAlt<String>(const String& key) const
{
    if (pTable)
    {
        const unsigned __int64 hashValue = ClassNode::NodeAltHashF()(key);
        const TableType* ptable = pTable;
        __int64 index = findIndexCore(key, hashValue & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const ClassEntry*>(ptable + 1)[index].Value;
    }
    return 0;
}
}
}   // namespace f4m_142314180

// @f4 0x142314200
// Scaleform::StringHashLH<unsigned int,2,Scaleform::String::NoCaseHashFunctor,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashsetCachedNodeEntry<Scaleform:   sf_stringhash.h:245
namespace f4m_142314210 {
extern "C" void* Scaleform_HashSetBase_GetAlt(void* self, void* arg2);

// src: reasoned name
struct Result
{
    uint8_t  m_auGap00[8];
    uint32_t m_uField8;  // 0x08
};

// src: reasoned name — copies the found value into the optional out parameter.
bool Scaleform_StringHashLH_GetAlt(void* self, void* arg2, uint32_t* out)
{
    Result* result = (Result*)Scaleform_HashSetBase_GetAlt(self, arg2);
    if (result)
    {
        if (out)
            *out = result->m_uField8;
        return true;
    }

    return false;
}
}   // namespace f4m_142314210

// @f4 0x142314240
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:263
namespace f4m_142314250 {
// src: PC_PDB_2019 0x142314250 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; names of the library's hash table templates)
namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class ValT, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (class String: the data word, the string data header, the size, the hash function)
    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            int RefCount;
            char Data[1];

            static UPInt GetLengthFlagBit() { return UPInt(1) << 63; }
            UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
        };

        DataDesc* GetData() const
        {
            union DataWord
            {
                DataDesc* pData;
                UPInt HeapTypeBits;
            } word;
            word.pData = pData;
            word.HeapTypeBits = word.HeapTypeBits & ~(UPInt)3;
            return word.pData;
        }
        UPInt GetSize() const { return GetData()->GetSize(); }
        operator const char*() const { return GetData()->Data; }

        void operator=(const String& src);
        bool operator==(const String& other) const { return strcmp(GetData()->Data, other.GetData()->Data) == 0; }

        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

        // src: PDB 1.10.155 (struct, the case-insensitive hash functor)
        struct NoCaseHashFunctor
        {
            UPInt operator()(const String& data) const
            {
                UPInt size = data.GetSize();
                return String::BernsteinHashFunctionCIS((const char*)data, size);
            }
        };

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class StringLH: assignment forwards to the base)
    class StringLH : public String
    {
    public:
        void operator=(const String& src) { String::operator=(src); }
    };

    // src: PDB 1.10.155 (struct template of the library's string hash node, its nested reference and functors)
    template <class ValT, class HashT>
    struct StringLH_HashNode
    {
        StringLH First;
        ValT Second;

        struct NodeRef
        {
            const String* pFirst;
            const ValT* pSecond;

            NodeRef(const String& f, const ValT& s) : pFirst(&f), pSecond(&s) {}

            UPInt GetHash() const { return HashT()(*pFirst); }
            operator const String&() const { return *pFirst; }
        };

        template <class QueryT>
        bool operator==(const QueryT& src) const { return First == src; }

        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        template <class QueryT>
        static UPInt CalcHash(const QueryT& data) { return HashT()(data); }
        UPInt GetHash() const { return HashT()(First); }

        struct NodeHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return data.GetHash(); }
        };
        struct NodeAltHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return StringLH_HashNode<ValT, HashT>::CalcHash(data); }
        };
    };

    // src: PDB 1.10.155 (class template, the chained table entry that caches the hash)
    template <class ValT, class HashT>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }

        SPInt NextInChain;
        UPInt HashValue;
        ValT Value;
    };

    // src: PDB 1.10.155 (class template, members pTable, Set, findIndexCore, add)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        EntryT& E(UPInt index) const
        {
            return *(((EntryT*)(pTable + 1)) + index);
        }

    private:
        template <class QueryT>
        SPInt findIndexCore(const QueryT& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const EntryT* e = &E(index);

            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;

            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;

                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;

                e = &E(index);
            }
            return -1;
        }

        template <class QueryT>
        void add(void* pmemAddr, const QueryT& key, UPInt hashValue);

    public:
        template <class RefT>
        void Set(void* pmemAddr, const RefT& key)
        {
            UPInt hashValue = HashT()(key);
            SPInt index = (SPInt)-1;

            if (pTable != 0)
                index = findIndexCore(key, hashValue & pTable->SizeMask);

            if (index >= 0)
            {
                E(index).Value = key;
            }
            else
            {
                add(pmemAddr, key, hashValue);
            }
        }

        TableType* pTable;
    };

    typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NoCaseNode;
    typedef HashSetBase<NoCaseNode, NoCaseNode::NodeHashF, NoCaseNode::NodeAltHashF,
        AllocatorLH<unsigned int, 2>, HashsetCachedNodeEntry<NoCaseNode, NoCaseNode::NodeHashF> > NoCaseSetBase;

    template void NoCaseSetBase::Set<NoCaseNode::NodeRef>(void*, const NoCaseNode::NodeRef&);
}
}   // namespace f4m_142314250

// @f4 0x142314300
// Scaleform::Alg::UpperBound<Scaleform::ArrayDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *,2,Scaleform::ArrayDefaultPolicy>,int,int (__cdecl*)(int,Scaleform::GFx::TimelineSnapshot::Snapshot   sf_alg.h:635
namespace f4m_142314310 {
struct Object
{
    uint8_t unknown000[8];
    void* unknown008;
};

void Scaleform_Alg_UpperBoundSliced(void* object, void* reserved, void* data, void* source, void* context);

void Scaleform_Alg_UpperBound(Object* object, void* source, void* context)
{
    Scaleform_Alg_UpperBoundSliced(object, 0, object->unknown008, source, context);
}
}   // namespace f4m_142314310

// @f4 0x142314320
// Scaleform::Alg::UpperBoundSliced<Scaleform::ArrayDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *,2,Scaleform::ArrayDefaultPolicy>,int,int (__cdecl*)(int,Scaleform::GFx::TimelineSnapshot::Sn   sf_alg.h:586
namespace f4m_142314330 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

struct ArrayDefaultPolicy {};

template <class T, int SID, class SizePolicy>
class ArrayDH_POD
{
public:
    const T& operator[](UPInt index) const { return Data.Data[index]; }

    struct ArrayDataType
    {
        T* Data;
        UPInt Size;
        SizePolicy Policy;
    } Data;
};

namespace GFx { namespace TimelineSnapshot { struct SnapshotElement; } }

namespace Alg {

template <class Array, class Value, class Less>
UPInt UpperBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less);

// src: PC_PDB_2019 0x142314330
template <>
UPInt UpperBoundSliced(const ArrayDH_POD<GFx::TimelineSnapshot::SnapshotElement*, 2, ArrayDefaultPolicy>& arr, UPInt start, UPInt end,
    const int& val, int (*less)(int, const GFx::TimelineSnapshot::SnapshotElement*))
{
    SPInt first = (SPInt)start;
    SPInt len = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (less(val, arr[middle]))
        {
            len = half;
        }
        else
        {
            first = middle + 1;
            len = len - half - 1;
        }
    }
    return (UPInt)first;
}

} }
}   // namespace f4m_142314330

// @f4 0x1423143c0
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:690
namespace f4m_1423143d0 {
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_HashSetBase_findIndexCore(uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_HashSetBase_findIndexAlt(int64_t *argument1,uint64_t *argument2)
{
  uint64_t value1;
  uint64_t value2;

  if (*argument1 == 0) {
    return 0xffffffffffffffff;
  }
  value1 = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*argument2 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument2 & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  value2 = Scaleform_HashSetBase_findIndexCore((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(*argument1 + 8) & value1));
  return value2;
}
}   // namespace f4m_1423143d0

// @f4 0x142314430
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:700
namespace f4m_142314440 {
// Scaleform::String: tagged pointer to the shared data block (low two bits = heap type).
struct StringData_142314440
{
    uint64_t size;          // 0x00
    int32_t refCount;       // 0x08
    char data[1];           // 0x0c
};

struct String_142314440
{
    const char* ToCStr() const { return ((StringData_142314440*)(heapTypeBits & ~(uintptr_t)3))->data; }

    uintptr_t heapTypeBits;
};

struct StringKey_142314440
{
    const String_142314440* string;
};

inline bool operator==(const String_142314440& value, const StringKey_142314440& key)
{
    return strcmp(value.ToCStr(), key.string->ToCStr()) == 0;
}

struct Entry_142314440
{
    bool IsEmpty() const { return nextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return hashValue; }

    int64_t nextInChain;            // 0x00: -2 empty, -1 end of chain
    uint64_t hashValue;             // 0x08
    String_142314440 value;         // 0x10
    void* data;                     // 0x18
};

struct TableType_142314440
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry_142314440 entries[1];     // 0x10
};

// Scaleform HashSetBase::findIndexCore over a string-keyed set.
struct HashSet_142314440
{
    Entry_142314440& E(uint64_t index) const { return pTable->entries[index]; }

    int64_t Scaleform_HashSetBase_findIndexCore_2(const StringKey_142314440& key, uint64_t hashValue) const;

    TableType_142314440* pTable;
};

int64_t HashSet_142314440::Scaleform_HashSetBase_findIndexCore_2(const StringKey_142314440& key, uint64_t hashValue) const
{
    uint64_t index = hashValue;
    const Entry_142314440* e = &E(index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->sizeMask) != index)
        return -1;
    for (;;)
    {
        if (e->GetCachedHash(pTable->sizeMask) == hashValue && e->value == key)
            return index;
        index = e->nextInChain;
        if (index == (uint64_t)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}   // namespace f4m_142314440

// @f4 0x1423144d0
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:700
namespace f4m_1423144e0 {
// One slot of a chained name table: the next slot of its chain (-1 ends it, -2 marks a free slot), the chain's
// home index, and a tagged pointer to the name.
struct NameSlot {
    int64_t next;
    int64_t home;
    uintptr_t name;
    uint64_t value;
};

// A name table: a header, then its slots.
struct NameTable {
    uint64_t unk00;
    uint64_t unk08;
    NameSlot slots[1];
};

// The text of a tagged name pointer.
inline const char* GetText(uintptr_t name) {
    return reinterpret_cast<const char*>(name & ~static_cast<uintptr_t>(3)) + 0xC;
}

struct NameTableRef {
    NameTable* table;
};

// Returns the slot that holds name in the chain starting at home, or -1.
int64_t Scaleform_HashSetBase_findIndexCore(NameTableRef* ref, const uintptr_t* name, int64_t home) {
    NameTable* table = ref->table;
    NameSlot* slot = &table->slots[home];
    int64_t index = home;
    if (slot->next == -2 || slot->home != home) {
        return -1;
    }
    for (;;) {
        if (slot->home == home && strcmp(GetText(slot->name), GetText(*name)) == 0) {
            return index;
        }
        index = slot->next;
        if (index == -1) {
            return -1;
        }
        slot = &table->slots[index];
    }
}
}   // namespace f4m_1423144e0

// @f4 0x142314990
// Scaleform::GFx::SpriteDef::`scalar deleting destructor'
namespace f4m_1423149a0 {
// The global memory heap interface.
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct HeapObject;
void GFx_SpriteDef_dtor(HeapObject* object);

// Object allocated from the global heap.
struct HeapObject
{
    HeapObject* GFx_SpriteDef_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: destroys the object, then returns it to the global heap when asked to.
HeapObject* HeapObject::GFx_SpriteDef_scalar_deleting_destructor(uint32_t flags)
{
    GFx_SpriteDef_dtor(this);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace f4m_1423149a0

// @f4 0x142315740
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *,Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *,2>,Scaleform::ArrayDefaul   sf_array.h:457
namespace f4m_142315750 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_142315750

// @f4 0x142315890
// Scaleform::GFx::TimelineSnapshot::DepthLess   gfx_spritedef.h:302
namespace f4m_1423158a0 {
struct Obj_1423158a0 {
    char pad[0x14];
    int value;
};

int GFx_TimelineSnapshot_DepthLess(int x, const Obj_1423158a0* o) {
    return x < o->value;
}
}   // namespace f4m_1423158a0

// @f4 0x1423158a0
// Scaleform::ConstructorPOD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *>::Destruct   sf_allocator.h:295
namespace f4m_1423158b0 {
// Does nothing (an empty override or callback).
void Scaleform_ConstructorPOD_Destruct()
{
}
}   // namespace f4m_1423158b0

// @f4 0x142316590
// Scaleform::GFx::SpriteDef::GetFrameCount   gfx_spritedef.h:110
namespace f4m_1423165a0 {
struct Record_1423165a0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int GFx_SpriteDef_GetFrameCount(const Record_1423165a0* record)
{
    return record->unk30;
}
}   // namespace f4m_1423165a0

// @f4 0x1423165a0
// Scaleform::GFx::SpriteDef::GetFrameLabel   gfx_spritedef.h:127
namespace f4m_1423165b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void GFx_MovieDataDef_TranslateNumberToFrameString(void*);

void GFx_SpriteDef_GetFrameLabel(Object* apArg1)
{
    GFx_MovieDataDef_TranslateNumberToFrameString(&apArg1->m28);
}
}   // namespace f4m_1423165b0

// @f4 0x142316730
// Scaleform::GFx::SpriteDef::GetHeight   gfx_spritedef.h:107
namespace f4m_142316740 {
float GFx_SpriteDef_GetHeight()
{
    return 1.0f;
}
}   // namespace f4m_142316740

// @f4 0x142316740
// Scaleform::GFx::SpriteDef::GetInitActions   gfx_spritedef.h:158
namespace f4m_142316750 {
// Always false (a trivial override).
bool GFx_SpriteDef_GetInitActions()
{
    return false;
}
}   // namespace f4m_142316750

// @f4 0x142316750
// Scaleform::GFx::SpriteDef::GetLabeledFrame   gfx_spritedef.h:123
namespace f4m_142316760 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void GFx_MovieDataDef_TranslateFrameString(void*);

void GFx_SpriteDef_GetLabeledFrame(Object* apArg1)
{
    GFx_MovieDataDef_TranslateFrameString(&apArg1->m28);
}
}   // namespace f4m_142316760

// @f4 0x142316760
// Scaleform::GFx::SpriteDef::GetLoadingFrame   gfx_spritedef.h:113
namespace f4m_142316770 {
struct Record_142316770
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
};
int GFx_SpriteDef_GetLoadingFrame(const Record_142316770* record)
{
    return record->unk34;
}
}   // namespace f4m_142316770

// @f4 0x142316770
// Scaleform::List<Scaleform::GFx::TimelineSnapshot::SnapshotElement,Scaleform::GFx::TimelineSnapshot::SnapshotElement>::GetNext   sf_list.h:157
namespace f4m_142316780 {
// Scaleform_List_GetNext: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct Self142316780 {
    long long unk00;
    long long value;
};

long long Scaleform_List_GetNext(Self142316780* self)
{
    return self->value;
}
}   // namespace f4m_142316780

// @f4 0x142316800
// Scaleform::GFx::SpriteDef::GetResourceTypeCode   gfx_spritedef.h:173
namespace f4m_142316810 {
int GFx_SpriteDef_GetResourceTypeCode(void* self) { return 33792; }
}   // namespace f4m_142316810

// @f4 0x142316820
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::TimelineDef::Frame,Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame,264>,Scaleform::ArrayDefaultPolicy> >::GetSize   sf_array.h:451
namespace f4m_142316830 {
// Scaleform_ArrayBase_GetSize: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct Self142316830 {
    long long unk00;
    long long value;
};

long long Scaleform_ArrayBase_GetSize(Self142316830* self)
{
    return self->value;
}
}   // namespace f4m_142316830

// @f4 0x142316830
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *,Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *,2>,Scaleform::ArrayDefaul   sf_array.h:451
namespace f4m_142316840 {
// Scaleform_ArrayBase_GetSize_2: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct Self142316840 {
    long long unk00;
    long long value;
};

long long Scaleform_ArrayBase_GetSize_2(Self142316840* self)
{
    return self->value;
}
}   // namespace f4m_142316840

// @f4 0x142316840
// Scaleform::GFx::SpriteDef::GetTagCount   gfx_spritedef.h:116
namespace f4m_142316850 {
// Returns zero.
int GFx_SpriteDef_GetTagCount() { return 0; }
}   // namespace f4m_142316850

// @f4 0x142316850
// Scaleform::GFx::SpriteDef::GetType   gfx_spritedef.h:98
namespace f4m_142316860 {
int GFx_SpriteDef_GetType(void* self) { return 3; }
}   // namespace f4m_142316860

// @f4 0x142316870
// Scaleform::GFx::SpriteDef::GetWidth   gfx_spritedef.h:106
namespace f4m_142316880 {
float GFx_SpriteDef_GetWidth()
{
    return 1.0f;
}
}   // namespace f4m_142316880

// @f4 0x142316880
// Scaleform::GFx::CharPosInfoFlags::HasCharacterId   gfx_charposinfo.h:69
namespace f4m_142316890 {
// src: reasoned - extracts bit one from a 16-bit flag value.
unsigned int GetWordSecondFlag(const unsigned short* flags)
{
    return (*flags >> 1) & 1;
}
}   // namespace f4m_142316890

// @f4 0x142316890
// Scaleform::GFx::CharPosInfoFlags::HasClipDepth   gfx_charposinfo.h:67
namespace f4m_1423168a0 {
struct Object;

struct Object
{
	unsigned short u0;
};



unsigned int GFx_CharPosInfoFlags_HasClipDepth(Object* apThis)
{

	return (apThis->u0 >> 6) & 1;
}
}   // namespace f4m_1423168a0

// @f4 0x1423168a0
// Scaleform::GFx::CharPosInfoFlags::HasDepth   gfx_charposinfo.h:66
namespace f4m_1423168b0 {
unsigned int GFx_CharPosInfoFlags_HasDepth(const unsigned short* value)
{
    return static_cast<unsigned int>(*value) & 0x1u;
}
}   // namespace f4m_1423168b0

// @f4 0x142316960
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *,Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *,2>,Scaleform::ArrayDefaul   sf_array.h:597
namespace f4m_142316970 {
// The executable's own statically linked memmove (not the DLL import).
void* memmove_f(void* destination, const void* source, size_t size);

struct PointerVector;
void Scaleform_ArrayDataDH_Resize(PointerVector* vector, size_t size);

struct PointerVector {
    void** data;
    size_t size;
};

// Inserts item at index, shifting the tail up by one.
void Scaleform_ArrayBase_InsertAt(PointerVector* vector, size_t index, void* const& item) {
    Scaleform_ArrayDataDH_Resize(vector, vector->size + 1);
    size_t size = vector->size;
    if (index < size - 1) {
        memmove_f(&vector->data[index + 1], &vector->data[index], (size - index - 1) * sizeof(void*));
    }
    vector->data[index] = item;
}
}   // namespace f4m_142316970

// @f4 0x142317100
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *,Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *,2>,Scaleform::ArrayDefaul   sf_array.h:578
namespace f4m_142317110 {
struct ArrayData
{
    uint64_t* elements;
    uint64_t count;
    uint64_t unknown010;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;
extern void* memmove_f(void* destination, const void* source, uint64_t size);

void Scaleform_ArrayBase_RemoveAt(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                Allocator* allocator = Scaleform_Memory_pGlobalHeap;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        memmove_f(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace f4m_142317110

// @f4 0x1423171d0
// Scaleform::ArrayDataBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement *,Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1423171e0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
class TimelineSnapshot
{
public:
    struct SnapshotElement;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1423171e0
template <>
void ArrayDataBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement*, AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::TimelineSnapshot::SnapshotElement**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::TimelineSnapshot::SnapshotElement*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::TimelineSnapshot::SnapshotElement**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::TimelineSnapshot::SnapshotElement*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1423171e0

// @f4 0x142317280
// Scaleform::ArrayDataBase<Scaleform::GFx::TimelineDef::Frame,Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame,264>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_142317290 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace GFx { namespace TimelineDef { struct Frame { char data[16]; }; } }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return false; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x142317290
	template <>
	void ArrayDataBase<GFx::TimelineDef::Frame, AllocatorLH<GFx::TimelineDef::Frame, 264>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<GFx::TimelineDef::Frame, 264> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (GFx::TimelineDef::Frame*)Alloc::Realloc(Data, sizeof(GFx::TimelineDef::Frame) * capacity);
			else
				Data = (GFx::TimelineDef::Frame*)Alloc::Alloc(pheapAddr, sizeof(GFx::TimelineDef::Frame) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_142317290

// @f4 0x1423173c0
// Scaleform::ArrayDataDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement *,Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:298
namespace f4m_1423173d0 {
uint64_t Scaleform_ArrayDataBase_Reserve_2(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_Resize(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(arg2 >= value2)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(arg2 >= (value3 >> 1))) {
            const uint64_t callResult1 = Scaleform_ArrayDataBase_Reserve_2(arg1, value1, arg2);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
            return;
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(arg2 <= value3)) {
        const uint64_t callResult1 = Scaleform_ArrayDataBase_Reserve_2(arg1, value1, ((arg2 >> 2) + arg2));
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    return;
}
}   // namespace f4m_1423173d0

// @f4 0x142317430
// Scaleform::ArrayDataBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement *,Scaleform::AllocatorDH_POD<Scaleform::GFx::TimelineSnapshot::SnapshotElement *,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoC   sf_array.h:176
namespace f4m_142317440 {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer_142317440
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void Scaleform_ArrayDataBase_Reserve_2(GrowBuffer_142317440* buffer, void* context, unsigned long long newCapacity);

void Scaleform_ArrayDataBase_ResizeNoConstruct(GrowBuffer_142317440* buffer, void* context, unsigned long long count)
{
    if (count < buffer->size) {
        if (count < (buffer->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_2(buffer, context, count);
        }
    } else if (count > buffer->capacity) {
        Scaleform_ArrayDataBase_Reserve_2(buffer, context, count + (count >> 2));
    }
    buffer->size = count;
}
}   // namespace f4m_142317440

// @f4 0x142317490
// Scaleform::ArrayDataBase<Scaleform::GFx::TimelineDef::Frame,Scaleform::AllocatorLH<Scaleform::GFx::TimelineDef::Frame,264>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1423174a0 {
// Container of 0x10-byte items: the item block at +0, the item count at +8 and the
// allocated capacity (in items, rounded up to a multiple of four by the allocator)
// at +0x10.
struct Container {
    void* data;         // +0x00
    uint64_t size;      // +0x08
    uint64_t capacity;  // +0x10
};

// Grows or frees the item block to hold `count` items.
void Scaleform_ArrayDataBase_Reserve(Container* self, void* allocator, uint64_t count);

// Sets the item count, reallocating the block when the new count leaves too little
// room (below half the capacity) or does not fit (above the capacity; the block then
// grows by 25%).
void Scaleform_ArrayDataBase_ResizeNoConstruct_2(Container* self, void* allocator, uint64_t newSize)
{
    if (newSize < self->size) {
        if (newSize < (self->capacity >> 1))
            Scaleform_ArrayDataBase_Reserve(self, allocator, newSize);
    } else if (newSize > self->capacity) {
        Scaleform_ArrayDataBase_Reserve(self, allocator, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_1423174a0

// @f4 0x142317500
// Scaleform::StringHashLH<unsigned int,2,Scaleform::String::NoCaseHashFunctor,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashsetCachedNodeEntry<Scaleform:   sf_stringhash.h:207
namespace f4m_142317510 {
void Scaleform_HashSetBase_Set(uint64_t* object, uint64_t* other, uint64_t* values);

void Scaleform_StringHashLH_Set(uint64_t* object, uint64_t first, uint64_t second)
{
    uint64_t values[2] = { first, second };
    Scaleform_HashSetBase_Set(object, object, values);
}
}   // namespace f4m_142317510

// @f4 0x1423185e0
// Scaleform::ListAllocBase<Scaleform::GFx::TimelineSnapshot::SnapshotElement,50,Scaleform::AllocatorDH<Scaleform::GFx::TimelineSnapshot::SnapshotElement,2> >::allocate   sf_listalloc.h:156
namespace f4m_1423185f0 {
struct AllocInfo
{
	AllocInfo(uint32_t a_statId) : statId(a_statId) {}

	uint32_t statId;  // 00
};

class MemoryHeap
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void* Alloc(size_t a_size, const AllocInfo* a_info);  // 50

	void* AllocWithInfo(size_t a_size, uint32_t a_statId) { AllocInfo info(a_statId); return Alloc(a_size, &info); }
};

struct PoolElement
{
	uint8_t data[0x70];
};

struct PoolPage
{
	PoolElement elements[50];  // 0000
	PoolPage*   next;          // 15E0
};

struct PagedPool
{
	PoolElement* Scaleform_ListAllocBase_allocate();

	PoolPage*    firstPage;          // 00
	PoolPage*    lastPage;           // 08
	uint32_t     numElementsInPage;  // 10
	uint32_t     pad14;              // 14
	PoolElement* freeList;           // 18
	MemoryHeap*  heap;               // 20
};

PoolElement* PagedPool::Scaleform_ListAllocBase_allocate()
{
	PoolElement* element = freeList;
	if (element) {
		freeList = *reinterpret_cast<PoolElement**>(element);
		return element;
	}
	if (numElementsInPage < 50)
		return &lastPage->elements[numElementsInPage++];

	PoolPage* page = static_cast<PoolPage*>(heap->AllocWithInfo(sizeof(PoolPage), 2));
	page->next = 0;
	if (lastPage)
		lastPage->next = page;
	else
		firstPage = page;
	lastPage = page;
	numElementsInPage = 1;
	return page->elements;
}
}   // namespace f4m_1423185f0
