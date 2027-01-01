#include "f4_common.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <vector>
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stdlib.h>
#include "BSScrapArray.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x142934790
// FffTriFileDataS::GetDiffMorph   trifileio.cpp:635
namespace f4m_1429347a0 {
struct Entry_1429347a0 {
    char data[0x38];
};
struct Array_1429347a0 {
    Entry_1429347a0* data;  // 00
    char pad08[8];
    uint32_t count;         // 10
};

// Entry index (relative to null when the array is empty).
Entry_1429347a0* FffTriFileDataS_GetDiffMorph(Array_1429347a0* array, void* unused, uint32_t index)
{
    Entry_1429347a0* data = array->count ? array->data : 0;
    return &data[index];
}
}   // namespace f4m_1429347a0

// @f4 0x1429347c0
// FffTriFileDataS::AccessDMVBuffer   trifileio.cpp:649
namespace f4m_1429347d0 {
struct Entry_1429347d0 {
    char pad00[0x10];
    void* value;   // 10
    char pad18[8];
    int32_t used;  // 20
    char pad24[0x14];
};
struct Object_1429347d0 {
    Entry_1429347d0* entries;  // 00
    char pad08[8];
    uint32_t count;            // 10
};

// The value of entry index, or null when the entry is unused.
void* FffTriFileDataS_AccessDMVBuffer(Object_1429347d0* object, void* unused, uint32_t index)
{
    Entry_1429347d0* entries = object->count ? object->entries : 0;
    Entry_1429347d0* entry = entries + index;
    if (entry && entry->used) {
        return entry->value;
    }
    return 0;
}
}   // namespace f4m_1429347d0

// @f4 0x1429347f0
// FffTriFileDataS::AccessDMRunBuffer   trifileio.cpp:670
namespace f4m_142934800 {
struct Entry_142934800 {
    char pad00[0x10];
    uint16_t* data;   // 10
    char pad18[8];
    int32_t used;     // 20
    char pad24[8];
    uint32_t index;   // 2C
    char pad30[8];
};
struct Object_142934800 {
    Entry_142934800* entries;  // 00
    char pad08[8];
    uint32_t count;            // 10
};

// The 3-element group index of entry index's data, or null when the entry is unused or empty.
uint16_t* FffTriFileDataS_AccessDMRunBuffer(Object_142934800* object, void* unused, uint32_t index)
{
    Entry_142934800* entries = object->count ? object->entries : 0;
    Entry_142934800* entry = entries + index;
    if (entry && entry->used && entry->data) {
        return entry->data + entry->index * 3;
    }
    return 0;
}
}   // namespace f4m_142934800

// @f4 0x142934830
// FffTriFileDataS::GetDMVertexCount   trifileio.cpp:689
namespace f4m_142934840 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct CompactingStore
{
    struct Accessor
    {
        uint8_t unknown000[0x10];
        Accessor();
        ~Accessor();
    };
};

struct VertexRecord
{
    uint8_t unknown000[0x2c];
    uint32_t vertexCount;
    uint8_t unknown030[0x8];
};

struct FffTriFileDataS
{
    const VertexRecord* base;
    uint8_t unknown008[0x8];
    uint32_t count;
};

unsigned int FffTriFileDataS_GetDMVertexCount(const FffTriFileDataS* object, unsigned int index)
{
    CompactingStore::Accessor accessor;
    unsigned int result = 0;
    const VertexRecord* records = object->count != 0 ? object->base : 0;
    uint64_t vertexIndex = index;
    const VertexRecord* record = records + vertexIndex;
    if (record != 0)
        result = record->vertexCount;
    return result;
}
}   // namespace f4m_142934840

// @f4 0x142934890
// FffTriFileDataS::GetDMRunCount   trifileio.cpp:711
namespace f4m_1429348a0 {
extern "C" void CompactingStore_Accessor_ctor(void* self);
extern "C" void CompactingStore_Accessor_dtor(void* self);

struct Accessor {
    Accessor() { CompactingStore_Accessor_ctor(this); }
    ~Accessor() { CompactingStore_Accessor_dtor(this); }
    uint8_t pad[0x10];
};
struct Item { uint8_t pad[0x34]; uint32_t runCount; };
struct CSArray { Item* data; uint8_t pad[8]; uint32_t count; };
struct Store { CSArray diffMorphList; uint8_t rest[0x30]; };

// src: PC_PDB_2019 0x1429348a0
uint32_t FffTriFileDataS_GetDMRunCount(Store* self, uint32_t index)
{
    Accessor acc;
    uint32_t result = 0;
    Item* data = self->diffMorphList.count ? self->diffMorphList.data : 0;
    Item* p = (Item*)((uint8_t*)data + (uint64_t)index * 0x38);
    if (p)
        result = p->runCount;
    return result;
}
}   // namespace f4m_1429348a0

// @f4 0x1429348f0
// FffTriFileDataS::GetDMDestVertexCount   trifileio.cpp:700
namespace f4m_142934900 {
// src: reasoned (a scoped lock on the shared table)
struct TableLock_142934900
{
    uint8_t data[0x10];
};

void CompactingStore_Accessor_ctor(TableLock_142934900* lock) throw(); // locks
void CompactingStore_Accessor_dtor(TableLock_142934900* lock) throw(); // unlocks

// src: reasoned (a 56-byte entry with a value at 0x30)
struct Entry_142934900
{
    uint8_t  unk00[0x30];
    uint32_t value; // 0x30
    uint32_t unk34;
};

// src: reasoned
struct Table_142934900
{
    uint32_t FffTriFileDataS_GetDMDestVertexCount(uint32_t index);

    Entry_142934900* data; // 0x00
    uint64_t         unk08;
    uint32_t         size; // 0x10
};

// The value of the entry at the index, read under the lock (0 when there is no entry).
uint32_t Table_142934900::FffTriFileDataS_GetDMDestVertexCount(uint32_t index)
{
    TableLock_142934900 lock;
    CompactingStore_Accessor_ctor(&lock);
    uint32_t value = 0;
    Entry_142934900* entry = (size ? data : NULL) + index;
    if (entry)
        value = entry->value;
    CompactingStore_Accessor_dtor(&lock);
    return value;
}
}   // namespace f4m_142934900

// @f4 0x142934950
// FffTriFileDataS::GetDMScale   trifileio.cpp:722
namespace f4m_142934960 {
struct ScaledEntry_142934960
{
    uint8_t unk00[0x28];
    float value;
    uint8_t unk2c[0x0c];
};

struct ScaledHolder_142934960
{
    ScaledEntry_142934960* data;
    uint8_t unk08[8];
    uint32_t count;
};

struct ScaleGuard_142934960
{
    uint8_t unk00[16];
};

void CompactingStore_Accessor_ctor(ScaleGuard_142934960* guard);
void CompactingStore_Accessor_dtor(ScaleGuard_142934960* guard);

float FffTriFileDataS_GetDMScale(ScaledHolder_142934960* holder, uint32_t index)
{
    ScaleGuard_142934960 guard;
    CompactingStore_Accessor_ctor(&guard);

    ScaledEntry_142934960* base = holder->count != 0 ? holder->data : 0;
    ScaledEntry_142934960* entry = base + index;

    float result;
    if (entry != 0)
        result = entry->value;
    else
        result = 0.0f;

    CompactingStore_Accessor_dtor(&guard);
    return result;
}
}   // namespace f4m_142934960

// @f4 0x1429349c0
// FffTriFileDataS::GetDMName   trifileio.cpp:733
namespace f4m_1429349d0 {
class BSFixedString;

void BSFixedString_ctor(BSFixedString* str, const char* text);
void atexit_f(void* arg);

extern const char DAT_142c4bb83[];
extern uint8_t QEmptyString_2_destroy_empty;
extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

class BSFixedString
{
public:
    BSFixedString(const char* apText);
    ~BSFixedString();

    void* pData;
};

inline BSFixedString const& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

namespace CompactingStore
{
    struct Accessor
    {
        void* pStoreBlock;
        void* pAddress;
        Accessor();
        ~Accessor();
    };
}

struct FffTriDiffMorphS
{
    BSFixedString name;
    uint8_t pad08[0x30];
};

struct CSArrayFffTriDiffMorphS
{
    FffTriDiffMorphS* data;
    uint8_t pad08[8];
    uint32_t count;
};

class FffTriFileDataS
{
public:
    BSFixedString const& GetDMName(unsigned int auiIndex) const;

    CSArrayFffTriDiffMorphS diffMorphList;
};

// src: PC_PDB_2019 0x1429349d0
BSFixedString const& FffTriFileDataS::GetDMName(unsigned int auiIndex) const
{
    CompactingStore::Accessor mAccess;

    FffTriDiffMorphS* diffMorph = diffMorphList.count ? diffMorphList.data : nullptr;
    BSFixedString* result = &diffMorph[auiIndex].name;

    if (!result) {
        result = const_cast<BSFixedString*>(&BSShaderDataEmptyPath());
    }

    return *result;
}
}   // namespace f4m_1429349d0

// @f4 0x142934a60
// FffTriFileDataS::GetStatMorph   trifileio.cpp:745
namespace f4m_142934a70 {
struct Entry_142934a70 {
    char data[0x30];
};
struct Array_142934a70 {
    char pad00[0x18];
    Entry_142934a70* data;  // 18
    char pad20[8];
    uint32_t count;         // 28
};

// Entry index (relative to null when the array is empty).
Entry_142934a70* FffTriFileDataS_GetStatMorph(Array_142934a70* array, void* unused, uint32_t index)
{
    Entry_142934a70* data = array->count ? array->data : 0;
    return &data[index];
}
}   // namespace f4m_142934a70

// @f4 0x142934a90
// FffTriFileDataS::AccessSMVBuffer   trifileio.cpp:756
namespace f4m_142934aa0 {
struct Entry_142934aa0 {
    char pad00[0x18];
    void* value;   // 18
    char pad20[8];
    int32_t used;  // 28
    char pad2c[4];
};
struct Object_142934aa0 {
    char pad00[0x18];
    Entry_142934aa0* entries;  // 18
    char pad20[8];
    uint32_t count;            // 28
};

// The value of entry index, or null when the entry is unused.
void* FffTriFileDataS_AccessSMVBuffer(Object_142934aa0* object, void* unused, uint32_t index)
{
    Entry_142934aa0* entries = object->count ? object->entries : 0;
    Entry_142934aa0* entry = entries + index;
    if (entry && entry->used) {
        return entry->value;
    }
    return 0;
}
}   // namespace f4m_142934aa0

// @f4 0x142934ad0
// FffTriFileDataS::GetSMVertexCount   trifileio.cpp:775
namespace f4m_142934ae0 {
// src: reasoned name unknown; kept as the placeholder.
// Reads one 32-bit field of an indexed entry while holding a scoped lock.

struct Lock142934ae0
{
    void* unk00;
    void* unk08;
};

void CompactingStore_Accessor_ctor(Lock142934ae0* lock);
void CompactingStore_Accessor_dtor(Lock142934ae0* lock);

struct ScopedLock142934ae0
{
    Lock142934ae0 lock;

    ScopedLock142934ae0() { CompactingStore_Accessor_ctor(&lock); }
    ~ScopedLock142934ae0() { CompactingStore_Accessor_dtor(&lock); }
};

struct Entry142934ae0
{
    uint8_t unk00[0x28];
    uint32_t value;
    uint32_t unk2c;
};

struct Owner142934ae0
{
    uint8_t unk00[0x18];
    Entry142934ae0* entries;
    void* unk20;
    uint32_t count;

    uint32_t FffTriFileDataS_GetSMVertexCount(uint32_t index);
};

uint32_t Owner142934ae0::FffTriFileDataS_GetSMVertexCount(uint32_t index)
{
    ScopedLock142934ae0 guard;
    uint32_t value = 0;
    Entry142934ae0* entry = &(count ? entries : 0)[index];
    if (entry)
        value = entry->value;
    return value;
}
}   // namespace f4m_142934ae0

// @f4 0x142934b30
// FffTriFileDataS::GetSMFirstVertex   trifileio.cpp:787
namespace f4m_142934b40 {
// CompactingStore::Accessor ctor/dtor are out of line in the original unit.
extern "C" void CompactingStore_Accessor_ctor(void* accessor);
extern "C" void CompactingStore_Accessor_dtor(void* accessor);

// Array of stat morph records.  src: PDB 1.10.155 (FffTriFileDataS::statMorphList)
struct MorphArray : BSTArrayHeapAllocator, BSTArrayBase {
};

//  src: PDB 1.10.155 (FffTriFileDataS)
struct FffTriFileDataS {
    MorphArray diffMorphList;
    MorphArray statMorphList;
    MorphArray additionalVertA;
};

//  src: PDB 1.10.155 (FffTriFileDataS::GetSMFirstVertex)
extern "C" __int64 FffTriFileDataS_GetSMFirstVertex(FffTriFileDataS* self, unsigned int index)
{
    void* access[2];
    CompactingStore_Accessor_ctor(access);

    unsigned int result = 0;
    char* pBuffer;
    if (self->statMorphList.size != 0)
        pBuffer = static_cast<char*>(self->statMorphList.data);
    else
        pBuffer = nullptr;

    char* entry = pBuffer + 48 * (unsigned __int64)index;
    if (entry != nullptr)
        result = *reinterpret_cast<unsigned int*>(entry + 0x10);

    CompactingStore_Accessor_dtor(access);
    return result;
}
}   // namespace f4m_142934b40

// @f4 0x142934b90
// FffTriFileDataS::GetSMName   trifileio.cpp:798
namespace f4m_142934ba0 {
// src: PC_PDB_2019 0x142934ba0
namespace CompactingStore
{
    class Accessor
    {
    public:
        Accessor();
        ~Accessor();

    private:
        // src: reasoned from the lifetime and size of the store access record
        void* store;
        Accessor* previous;
        Accessor* next;
    };
}

template <class T>
struct CSArray
{
    T* pData;
    void* allocation;
    unsigned int uiCount;
};

struct FffTriDiffMorphS;
template <class T> struct FR2Vect3TC;

// src: reasoned from the name at the start of each static morph and its record size
struct FffTriStatMorphS
{
    BSFixedString name;
    CSArray<FR2Vect3TC<float> > vertices;
    void* vertexData;
    unsigned int vertexCount;
};

struct FffTriFileDataS
{
    CSArray<FffTriDiffMorphS> diffMorphList;
    CSArray<FffTriStatMorphS> statMorphList;
    CSArray<FR2Vect3TC<float> > AdditionalVertA;

    const BSFixedString& GetSMName(unsigned int auiIndex) const;
};

static_assert(sizeof(FffTriFileDataS) == 72, "three store arrays");
static_assert(offsetof(FffTriFileDataS, statMorphList) == 24, "static morph array");
static_assert(sizeof(FffTriStatMorphS) == 48, "morph record stride");
static_assert(offsetof(FffTriStatMorphS, name) == 0, "name at start of record");
static_assert(sizeof(CompactingStore::Accessor) == 24, "access scope");

// src: PC_PDB_2019 0x1458d4170
extern BSFixedString DAT_1458d4170;
extern "C" void QEmptyString_2_destroy_empty();
extern BSFixedString* BSFixedString_ctor(BSFixedString*, const char*);

// Construct the empty path in its own storage and register its shutdown routine.
// A failed construction must leave initialization available for the next request.
struct EmptyPathRegistration
{
    EmptyPathRegistration()
    {
        BSFixedString_ctor(&DAT_1458d4170, "");
        atexit(QEmptyString_2_destroy_empty);
    }
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static EmptyPathRegistration registration;
    return DAT_1458d4170;
}

// src: PC_PDB_2019 0x142934ba0
const BSFixedString& FffTriFileDataS::GetSMName(unsigned int auiIndex) const
{
    CompactingStore::Accessor mAccess;
    const FffTriStatMorphS* base = statMorphList.uiCount ? statMorphList.pData : 0;
    // The caller supplies a valid index or asks for slot zero of an empty list.
    const FffTriStatMorphS* entry = base + auiIndex;
    return entry ? entry->name : BSShaderDataEmptyPath();
}
}   // namespace f4m_142934ba0

// @f4 0x1429359d0
// BSScrapArray<char>::BSScrapArray<char>   bsscraparray.inl:48
namespace f4m_1429359e0 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1429359e0

// @f4 0x1429359f0
// BSScrapArray<ShortVert>::BSScrapArray<ShortVert>   bsscraparray.inl:48
namespace f4m_142935a00 {
void BSTArray_ctor_2(void* apThis);

void* BSScrapArray_ctor_2(void* apThis)
{
	BSTArray_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_142935a00

// @f4 0x142935a10
// BSScrapArray<FR2Vect3TC<float> >::BSScrapArray<FR2Vect3TC<float> >   bsscraparray.inl:23
namespace f4m_142935a20 {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* BSScrapArray_ctor_3();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
Holder* Holder::BSScrapArray_ctor_3()
{
    first = 0;
    second = 0;
    count = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace f4m_142935a20

// @f4 0x142935ad0
// BSTArray<short,BSTArrayHeapAllocator>::BSTArray<short,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_142935ae0 {
void BSTArrayBase_ctor(void* pThis);
void BSTArrayHeapAllocator_ctor(void* pThis);

// The heap block base of the array, constructed first and destroyed if a later base throws.
template <class Allocator>
struct ArrayHeapGuard : Allocator
{
    __forceinline ArrayHeapGuard() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { BSTArrayBase_ctor(this); }
};

template <class T, class Allocator>
class BSTArray : public ArrayHeapGuard<Allocator>, public ArrayBaseGuard
{
public:
    BSTArray() {}
};

// src: PC_PDB_2019 0x142935ae0
template class BSTArray<short, BSTArrayHeapAllocator>;
}   // namespace f4m_142935ae0

// @f4 0x142935b90
// BSTArray<FR2Vect3TC<float>,BSScrapArrayAllocator>::BSTArray<FR2Vect3TC<float>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_142935ba0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor_3(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_142935ba0

// @f4 0x142935bc0
// CSArray<short>::CSArray<short>
namespace f4m_142935bd0 {
void BSTArrayBase_ctor(void* pThis);
void BSTArrayHeapAllocator_ctor(void* pThis);

// The heap block base of the array, constructed first and destroyed if a later base throws.
struct ArrayHeapGuard : BSTArrayHeapAllocator
{
    __forceinline ArrayHeapGuard() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { BSTArrayBase_ctor(this); }
};

template <class T>
class CSArray : public ArrayHeapGuard, public ArrayBaseGuard
{
public:
    CSArray() {}
};

// src: PC_PDB_2019 0x142935bd0
template class CSArray<unsigned int>;
}   // namespace f4m_142935bd0

// @f4 0x142935bf0
// CSArray<unsigned int>::CSArray<unsigned int>
namespace f4m_142935c00 {
void BSTArrayBase_ctor(void* pThis);
void BSTArrayHeapAllocator_ctor(void* pThis);

// The heap block base of the array, constructed first and destroyed if a later base throws.
struct ArrayHeapGuard : BSTArrayHeapAllocator
{
    __forceinline ArrayHeapGuard() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { BSTArrayBase_ctor(this); }
};

template <class T>
class CSArrayCopy : public ArrayHeapGuard, public ArrayBaseGuard
{
public:
    CSArrayCopy() {}
};

// src: PC_PDB_2019 0x142935c00
template class CSArrayCopy<unsigned int>;
}   // namespace f4m_142935c00

// @f4 0x142935c60
// FffTriDiffMorphS::FffTriDiffMorphS   trifileio.hpp:244
namespace f4m_142935c70 {
// src: PC_PDB_2019 0x142935c70


// Constructor: it runs the shared base constructor, marks the object's state byte, builds the
// element-count and heap allocator of the array member, then clears the state byte.  Neither
// BSTArrayBase constructor is declared in include/BSTArray.h yet, so both are called by
// placeholder, as that header asks.

void BSFixedString_ctor_2(void* apThis);        // shared base constructor

struct BaseCtor_142935c70
{
	void BSFixedString_ctor_2();

	unsigned char m_auPad00[0x08];
	unsigned char m_ucState;      // +0x08
	unsigned char m_auPad09[0x07];

	BaseCtor_142935c70()
	{
		BSFixedString_ctor_2();
		m_ucState = 2;
	}
	~BaseCtor_142935c70();     // the base is destructible, so the object needs a cleanup frame
};

struct ArrayCountCtor_142935c70
{
	void BSTArrayHeapAllocator_ctor();
	int m_iSize;       // +0x00
	int m_iCapacity;   // +0x04
	int m_auPad0[2];   // +0x08
	ArrayCountCtor_142935c70() { BSTArrayHeapAllocator_ctor(); }
	~ArrayCountCtor_142935c70();   // destructible: the array member needs its address for cleanup
};

struct HeapCtor_142935c70
{
	void BSTArrayBase_ctor();
	void*        m_pData;      // +0x00
	unsigned int m_iCapacity;  // +0x08
	unsigned int m_uiPad;      // +0x0c
	HeapCtor_142935c70() { BSTArrayBase_ctor(); }
};

struct ArrayPair_142935c70
{
	ArrayCountCtor_142935c70 m_count;   // +0x00
	HeapCtor_142935c70       m_alloc;   // +0x10
};

class C_142935c70 : public BaseCtor_142935c70
{
public:
	C_142935c70();

	ArrayPair_142935c70 m_arr;        // +0x10
};

C_142935c70::C_142935c70()
{
	m_ucState = 0;
}
}   // namespace f4m_142935c70

// @f4 0x142935cf0
// FffTriMorphS::FffTriMorphS   trifileio.hpp:226
namespace f4m_142935d00 {
struct Object_142935d00 {
    char pad00[8];
    uint8_t kind;  // 08
};
void BSFixedString_ctor_2(Object_142935d00* object);

// Initializes through BSFixedString_ctor_2 and sets the kind at +8 to 2.
Object_142935d00* FffTriMorphS_ctor(Object_142935d00* object)
{
    BSFixedString_ctor_2(object);
    object->kind = 2;
    return object;
}
}   // namespace f4m_142935d00

// @f4 0x142935d10
// FffTriStatMorphS::FffTriStatMorphS   trifileio.hpp:278
namespace f4m_142935d20 {
// src: PC_PDB_2019 0x142935d20


// Constructor: it runs the shared base constructor, marks the object's state byte, builds the
// element-count and heap allocator of the array member, then clears the state byte.  Neither
// BSTArrayBase constructor is declared in include/BSTArray.h yet, so both are called by
// placeholder, as that header asks.

void BSFixedString_ctor_2(void* apThis);        // shared base constructor

struct BaseCtor_142935d20
{
	void BSFixedString_ctor_2();

	unsigned char m_auPad00[0x08];
	unsigned char m_ucState;      // +0x08
	unsigned char m_auPad09[0x0f];

	BaseCtor_142935d20()
	{
		BSFixedString_ctor_2();
		m_ucState = 2;
	}
	~BaseCtor_142935d20();     // the base is destructible, so the object needs a cleanup frame
};

struct ArrayCountCtor_142935d20
{
	void BSTArrayHeapAllocator_ctor();
	int m_iSize;       // +0x00
	int m_iCapacity;   // +0x04
	int m_auPad0[2];   // +0x08
	ArrayCountCtor_142935d20() { BSTArrayHeapAllocator_ctor(); }
	~ArrayCountCtor_142935d20();   // destructible: the array member needs its address for cleanup
};

struct HeapCtor_142935d20
{
	void BSTArrayBase_ctor();
	void*        m_pData;      // +0x00
	unsigned int m_iCapacity;  // +0x08
	unsigned int m_uiPad;      // +0x0c
	HeapCtor_142935d20() { BSTArrayBase_ctor(); }
};

struct ArrayPair_142935d20
{
	ArrayCountCtor_142935d20 m_count;   // +0x00
	HeapCtor_142935d20       m_alloc;   // +0x10
};

class C_142935d20 : public BaseCtor_142935d20
{
public:
	C_142935d20();

	ArrayPair_142935d20 m_arr;        // +0x18
};

C_142935d20::C_142935d20()
{
	m_ucState = 1;
}
}   // namespace f4m_142935d20

// @f4 0x142935d70
// BSScrapArray<ShortVert>::~BSScrapArray<ShortVert>
namespace f4m_142935d80 {
// src: PC_PDB_2019 0x142935d80


// BSScrapArray<FR2Vect3TC<float> >::~BSScrapArray<FR2Vect3TC<float> >()
// TriFileIO.obj
//
// The array's destructor: free the allocator's block (clearing the element count), then run the
// shared BSTArrayBase destructor.  Neither callee is declared in include/BSTArray.h yet, so both are
// called by placeholder, exactly as the header asks.

void BSScrapArrayAllocator_Deallocate(void* apAllocator);   // BSScrapArrayAllocator::Deallocate
void BSTArrayBase_dtor(void* apBase);        // BSTArrayBase destructor

// The element count and the code every element type shares.  Its destructor is declared here and
// defined inline so that the array's own destructor runs it as a subobject destruction.
struct BSTArrayBaseStub
{
	void BSTArrayBase_dtor();   // BSTArrayBase destructor (0x141b10fc0)

	int m_iSize;      // +0x18
	int m_iCapacity;  // +0x1c

	~BSTArrayBaseStub() { BSTArrayBase_dtor(); }
};

class BSScrapArray
{
public:
	~BSScrapArray();

	unsigned char    m_auPad00[0x08];
	void*            m_pBlock;   // +0x08
	unsigned char    m_auPad10[0x08];
	BSTArrayBaseStub m_base;     // +0x18
};

BSScrapArray::~BSScrapArray()
{
	if (m_pBlock)
	{
		BSScrapArrayAllocator_Deallocate(this);
		m_base.m_iSize = 0;
	}
}
}   // namespace f4m_142935d80

// @f4 0x142935db0
// BSScrapArray<FR2Vect3TC<float> >::~BSScrapArray<FR2Vect3TC<float> >
namespace f4m_142935dc0 {
struct BSTArrayBase_FUN_141b10fc0 : BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0();
};

template <class T>
class FR2Vect3TC
{
public:
    T x, y, z;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    ~BSScrapArray();

    BSTArrayBase_FUN_141b10fc0 base;    // 0x18
};

// src: PC_PDB_2019 0x142935dc0
template <>
BSScrapArray<FR2Vect3TC<float> >::~BSScrapArray()
{
    if (data)
    {
        Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_142935dc0

// @f4 0x142935df0
// BSTArray<ShortVert,BSScrapArrayAllocator>::~BSTArray<ShortVert,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142935e00 {
// src: PC_PDB_2019 0x142935e00


// BSScrapArray<FR2Vect3TC<float> >::~BSScrapArray<FR2Vect3TC<float> >() twin at 0x142935e00.
// Frees the allocator's block (clearing the element count), then runs the shared element-count
// destructor.  Neither callee is declared in include/BSTArray.h yet, so both are called by
// placeholder, as that header asks.

void BSScrapArrayAllocator_Deallocate(void* apAllocator);   // BSScrapArrayAllocator::Deallocate

struct BSTArrayBaseStub_142935e00
{
	void BSTArrayBase_dtor();   // BSTArrayBase destructor (0x141b10fc0)

	int m_iSize;      // +0x18
	int m_iCapacity;  // +0x1c

	~BSTArrayBaseStub_142935e00() { BSTArrayBase_dtor(); }
};

class BSScrapArray_142935e00
{
public:
	~BSScrapArray_142935e00();

	unsigned char              m_auPad00[0x08];
	void*                      m_pBlock;   // +0x08
	unsigned char              m_auPad10[0x08];
	BSTArrayBaseStub_142935e00 m_base;     // +0x18
};

BSScrapArray_142935e00::~BSScrapArray_142935e00()
{
	if (m_pBlock)
	{
		BSScrapArrayAllocator_Deallocate(this);
		m_base.m_iSize = 0;
	}
}
}   // namespace f4m_142935e00

// @f4 0x142935ee0
// BSTArray<ShortVert,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142935ef0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142935ef0

// @f4 0x142935f10
// BSTArray<FR2Vect3TC<float>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142935f20 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142935f20

// @f4 0x142935f60
// BSTArray<FffTriDiffMorphS,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_142935f70 {
void BSFixedString_ctor_2(void* name);
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);

// Interned name handle.
struct MorphName {
    MorphName() { BSFixedString_ctor_2(this); }
    void* entry;
};

// Heap block of a morph's vertex array.
struct MorphAllocator : BSTArrayHeapAllocator {
    MorphAllocator() { BSTArrayHeapAllocator_ctor(this); }
    ~MorphAllocator();
};

// Element count of a morph's vertex array.
struct MorphCount : BSTArrayBase {
    MorphCount() { BSTArrayBase_ctor(this); }
    ~MorphCount();
};

// Vertex offsets of one morph.
struct MorphVertexArray : MorphAllocator, MorphCount {
};

// One difference morph read from a tri file.
struct MorphHead {
    MorphHead() : state(2) {}
    ~MorphHead();

    MorphName name;
    uint8_t state;
};

struct FffTriDiffMorphS : MorphHead {
    FffTriDiffMorphS() { state = 0; }

    MorphVertexArray vertices;
    float scale;
    uint32_t vertexCount;
    void* vertexIndices;
};

// Array of difference morphs.
struct FffTriDiffMorphArray : MorphAllocator, MorphCount {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x142935f70
void FffTriDiffMorphArray::ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    FffTriDiffMorphS* ploc = static_cast<FffTriDiffMorphS*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        new (ploc) FffTriDiffMorphS;
        ++ploc;
    }
}
}   // namespace f4m_142935f70

// @f4 0x142936110
// BSTArray<ShortVert,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_142936120 {
// src: PC_PDB_2019 0x142936120
// bool BSTArray<ShortVert,BSScrapArrayAllocator>::InitialReserve(unsigned int aiReserveSize)


// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);

class ShortVert
{
	unsigned char m_storage[6];
};

class BSScrapArrayAllocator
{
public:
	void Deallocate();

	void* data;
	unsigned int capacity;
	unsigned char m_padding[8];
};

template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	bool BSTArray_InitialReserve(unsigned int reserveSize)
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this)
													 + sizeof(BSScrapArrayAllocator)), functor, reserveSize, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template bool BSTArray<ShortVert, BSScrapArrayAllocator>::BSTArray_InitialReserve(unsigned int);
}   // namespace f4m_142936120

// @f4 0x142936150
// BSTArray<char,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_142936160 {
// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope_142936160
{
	FunctorScope_142936160(A* apAllocator) : functor(apAllocator) {}
	~FunctorScope_142936160() { functor.allocator = 0; }
	BSTArrayAllocatorFunctor<A> functor;
};

// src: PC_PDB_2019 0x142936160
// bool BSTArray<char,BSScrapArrayAllocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)


// BSScrapArrayAllocator is not in the shared header. The BSTArrayBase subobject of an array built
// on it is reached with lea rdi, [rcx + 0x18], so the allocator occupies 24 bytes.
class BSScrapArrayAllocator
{
public:
	void Deallocate();

	void* data;
	unsigned int capacity;
	unsigned char m_padding[8];
};

// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);

template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	// the functor is gone before the result is looked at
	__forceinline bool Reserve(BSTArrayBase* base, unsigned int requested)
	{
		FunctorScope_142936160<A> scope(this);
		return BSTArrayBase_InitialReserve(base, scope.functor, requested, sizeof(T));
	}

	bool BSTArray_InitialSetup(unsigned int reserveSize, unsigned int initialSize)
	{
		BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this) + sizeof(A));
		base->size = 0;
		unsigned int requested = reserveSize > initialSize ? reserveSize : initialSize;
		bool reserved = Reserve(base, requested);
		if (reserved && initialSize != 0)
		{
			base->size = initialSize;
		}
		return reserved;
	}
};

template bool BSTArray<char, BSScrapArrayAllocator>::BSTArray_InitialSetup(unsigned int, unsigned int);
}   // namespace f4m_142936160

// @f4 0x1429361c0
// BSTArray<ShortVert,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_1429361d0 {
// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope_1429361d0
{
	FunctorScope_1429361d0(A* apAllocator) : functor(apAllocator) {}
	~FunctorScope_1429361d0() { functor.allocator = 0; }
	BSTArrayAllocatorFunctor<A> functor;
};

// src: PC_PDB_2019 0x1429361d0
// bool BSTArray<ShortVert,BSScrapArrayAllocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)


// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);

class ShortVert
{
	unsigned char m_storage[6];
};

class BSScrapArrayAllocator
{
public:
	void Deallocate();

	void* data;
	unsigned int capacity;
	unsigned char m_padding[8];
};

template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	// the functor is gone before the result is looked at
	__forceinline bool Reserve(BSTArrayBase* base, unsigned int requested)
	{
		FunctorScope_1429361d0<A> scope(this);
		return BSTArrayBase_InitialReserve(base, scope.functor, requested, sizeof(T));
	}

	bool BSTArray_InitialSetup_2(unsigned int reserveSize, unsigned int initialSize)
	{
		BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this) + sizeof(A));
		base->size = 0;
		unsigned int requested = reserveSize > initialSize ? reserveSize : initialSize;
		bool reserved = Reserve(base, requested);
		if (reserved && initialSize != 0)
		{
			base->size = initialSize;
		}
		return reserved;
	}
};

template bool BSTArray<ShortVert, BSScrapArrayAllocator>::BSTArray_InitialSetup_2(unsigned int, unsigned int);
}   // namespace f4m_1429361d0

// @f4 0x1429362b0
// BSTArray<short,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1429362c0 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
                   uint32_t backCount, uint32_t itemSize);

// The engine's dynamic array of 16-bit items, built on the shared allocator and base types.
class WordArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void clear()
    {
        if (data)
            size = 0;
    }

    bool BSTArray_SetSize(uint32_t newSize);
};

// Sets the number of items, growing the block when needed; returns false when it cannot grow.
bool WordArray::BSTArray_SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0)
    {
        clear();
    }
    else if (newSize == size)
    {
        result = true;
    }
    else if (newSize > capacity)
    {
        if (capacity == 0)
            result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(uint16_t));
        else
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(uint16_t));
    }
    if (result)
        size = newSize;
    return result;
}
}   // namespace f4m_1429362c0

// @f4 0x142936340
// BSTArray<FffTriDiffMorphS,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_142936350 {
// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator (shared code, called by placeholder as
// BSTArray.h says)
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    ~BSFixedString();

    const char* pData;
};

// The name as the morph holds it; its destructor only passes on.
struct MorphName {
    BSFixedString sText;

    ~MorphName() {}
};

// The two base destructors of a BSTArray, as real destructors (BSTArray.h does not declare them yet).
struct BSTArrayHeapAllocatorBase : public BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorBase() { BSTArrayHeapAllocator_dtor(this); }
};
struct BSTArrayBaseBase : public BSTArrayBase {
    ~BSTArrayBaseBase() { BSTArrayBase_dtor(this); }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArray2 : public BSTArrayHeapAllocatorBase, public BSTArrayBaseBase {
public:
    ~BSTArray2()
    {
        if (data) {
            BSTArrayHeapAllocator::Deallocate();
            size = 0;
        }
    }
};

// One difference morph of a FaceGen tri file.  src: PC_PDB_2019 (class name).  Reasoned fields.
struct FffTriDiffMorphS {
    MorphName sName;
    float fScale;
    float fData0C;
    BSTArray2<unsigned short> kVertices;
    uint64_t uiData28;
    uint64_t uiData30;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructDefaultItems(unsigned int auiStart, unsigned int auiCount);
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x142936350
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            const unsigned int uiCount = size;
            T* pItem = static_cast<T*>(this->data);
            for (unsigned int i = 0; i < uiCount; ++i) { pItem->~T(); ++pItem; }
            this->size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        else bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        if (bResult) ConstructDefaultItems(size, aiNewSize - size);
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (bResult) size = aiNewSize;
    return bResult;
}

template bool BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace f4m_142936350

// @f4 0x142936470
// BSTArray<FffTriStatMorphS,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_142936480 {
// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator (shared code, called by placeholder as
// BSTArray.h says)
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    ~BSFixedString();

    const char* pData;
};

// The name as the morph holds it; its destructor only passes on.
struct MorphName {
    BSFixedString sText;

    ~MorphName() {}
};

// The two base destructors of a BSTArray, as real destructors (BSTArray.h does not declare them yet).
struct BSTArrayHeapAllocatorBase : public BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorBase() { BSTArrayHeapAllocator_dtor(this); }
};
struct BSTArrayBaseBase : public BSTArrayBase {
    ~BSTArrayBaseBase() { BSTArrayBase_dtor(this); }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArray2 : public BSTArrayHeapAllocatorBase, public BSTArrayBaseBase {
public:
    ~BSTArray2()
    {
        if (data) {
            BSTArrayHeapAllocator::Deallocate();
            size = 0;
        }
    }
};

// One stat morph of a FaceGen tri file.  src: PC_PDB_2019 (class name).  Reasoned fields.
struct FffTriStatMorphS {
    MorphName sName;
    float fScale;
    float fData0C;
    uint64_t uiData10;
    BSTArray2<unsigned short> kVertices;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructDefaultItems(unsigned int auiStart, unsigned int auiCount);
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x142936480
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            {
            const unsigned int uiCount = size;
            T* pItem = static_cast<T*>(this->data);
            for (unsigned int i = 0; i < uiCount; ++i) {
                pItem->~T();
                ++pItem;
              }
            }
            this->size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (!bResult) {
            goto tail_p2;
        }
        ConstructDefaultItems(size, aiNewSize - size);
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    size = aiNewSize;
    tail_p2:
    return bResult;
}

template bool BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace f4m_142936480

// @f4 0x1429365a0
// BSTArray<FR2Vect3TC<float>,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_1429365b0 {
extern "C" bool BSScrapArrayAllocator_Allocate(void* self, uint32_t count, uint32_t elementSize);
extern "C" bool BSScrapArrayAllocator_Reallocate(void* self, uint32_t count, uint32_t oldCount,
                              uint32_t unused4, uint32_t unused5, uint32_t elementSize);

#pragma pack(push, 4)
// One stored element: a pointer and a 32-bit value.
// src: reasoned name
struct Element {
    uint64_t pointer;  // +0x00
    uint32_t value;    // +0x08
};
#pragma pack(pop)

// A growable array of elements, with the buffer at +0x08.
// src: reasoned name
struct ElementArray {
    void* unknown0;     // +0x00
    Element* data;      // +0x08
    uint32_t capacity;  // +0x10
    uint32_t unknown14; // +0x14
    uint32_t count;     // +0x18
};

// Clears the elements in [first, first + difference).
// src: reasoned name
static inline void ZeroElements(Element* item, uint32_t difference)
{
    if (difference == 0)
        return;
    uint64_t remaining = difference;
    do {
        if (item != NULL) {
            item->pointer = 0;
            item->value = 0;
        }
        ++item;
    } while (--remaining);
}

// Resizes the array to the requested element count, clearing the new elements.
// src: reasoned name
bool SetElementCount(ElementArray* self, uint32_t count)
{
    bool result = true;
    if (count == 0) {
        if (self->data)
            self->count = 0;
    } else if (count == self->count) {
        result = true;
    } else if (count > self->capacity) {
        if (self->capacity == 0)
            result = BSScrapArrayAllocator_Allocate(self, count, sizeof(Element));
        else
            result = BSScrapArrayAllocator_Reallocate(self, count, self->count, 0, 0, sizeof(Element));
        if (!result)
            goto finish;
        ZeroElements(&self->data[self->count], count - self->count);
    } else if (count >= self->count) {
        ZeroElements(&self->data[self->count], count - self->count);
    }
    self->count = count;
finish:
    return result;
}
}   // namespace f4m_1429365b0

// @f4 0x1429366a0
// BSTArray<FR2Vect3TC<float>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1429366b0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem_14024cd50 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    Elem_14024cd50() : a(0), b(0), c(0) {}
};

struct Arr_14024cd50 : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem_14024cd50* p = reinterpret_cast<Elem_14024cd50*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_14024cd50();
            ++p;
        }
    }

    bool SetSize_1429366b0(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x1429366b0
bool Arr_14024cd50::SetSize_1429366b0(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (reinterpret_cast<Elem_14024cd50*>(data)) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTArrayHeapAllocator_Allocate(this, auiNewSize, sizeof(Elem_14024cd50));
            } else {
                bResult = BSTArrayHeapAllocator_Reallocate(this, auiNewSize, uiSize, 0, 0, sizeof(Elem_14024cd50));
            }
            if (bResult) {
                ConstructRange(uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            ConstructRange(uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace f4m_1429366b0

// @f4 0x142b50f80
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:627
namespace f4m_142b50f90 {
void destroy_Generic_object();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Generic_object()
{
    atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142b50f90

// @f4 0x142b50f90
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142b50fa0 {
void destroy_Iostream_object();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Iostream_object()
{
    atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142b50fa0

// @f4 0x142b50fa0
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:627
namespace f4m_142b50fb0 {
void destroy_System_object();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_System_object()
{
    atexit_f(destroy_System_object);
}
}   // namespace f4m_142b50fb0

// @f4 0x142b50fb0
// `dynamic initializer for 'std::num_put<char,std::back_insert_iterator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::id''   xmemory0:627
namespace f4m_142b50fc0 {
extern __int64 std_num_put_id;

void init_id()
{
	std_num_put_id = 0;
}
}   // namespace f4m_142b50fc0

// @f4 0x142b50fc0
// `dynamic initializer for 'std::num_put<wchar_t,std::back_insert_iterator<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > > >::id''   xmemory0:627
namespace f4m_142b50fd0 {
extern __int64 std_num_put_id_2;

void init_id_2()
{
	std_num_put_id_2 = 0;
}
}   // namespace f4m_142b50fd0

// @f4 0x142b50fd0
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b50fe0 {
extern float DEG_1_f;
extern float DAT_142c52e94;
extern float DEG_10_f;

void init_DEG_10()
{
	DEG_10_f = DAT_142c52e94 * DEG_1_f;
}
}   // namespace f4m_142b50fe0

// @f4 0x142b50ff0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b51000 {
extern float DEG_1_f;
extern float DAT_142c5617c;
extern float DEG_120_f;

void init_DEG_120()
{
	DEG_120_f = DAT_142c5617c * DEG_1_f;
}
}   // namespace f4m_142b51000

// @f4 0x142b51010
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b51020 {
extern float DEG_1_f;
extern float DAT_142d39f80;
extern float DEG_135_f;

void init_DEG_135()
{
	DEG_135_f = DAT_142d39f80 * DEG_1_f;
}
}   // namespace f4m_142b51020

// @f4 0x142b51030
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b51040 {
extern float DEG_1_f;
extern float DAT_142d2bb88;
extern float DEG_150_f;

void init_DEG_150()
{
	DEG_150_f = DAT_142d2bb88 * DEG_1_f;
}
}   // namespace f4m_142b51040

// @f4 0x142b51050
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b51060 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b51060

// @f4 0x142b51070
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b51080 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142b51080

// @f4 0x142b51090
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b510a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b510a0

// @f4 0x142b510b0
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b510c0 {
extern float DEG_1_f;
extern float DAT_142c97380;
extern float DEG_270_f;

void init_DEG_270()
{
	DEG_270_f = DAT_142c97380 * DEG_1_f;
}
}   // namespace f4m_142b510c0

// @f4 0x142b510d0
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b510e0 {
extern float DEG_1_f;
extern float DAT_142c6756c;
extern float DEG_30_f;

void init_DEG_30()
{
	DEG_30_f = DAT_142c6756c * DEG_1_f;
}
}   // namespace f4m_142b510e0

// @f4 0x142b510f0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b51100 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b51100

// @f4 0x142b51110
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b51120 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142b51120

// @f4 0x142b51130
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b51140 {
extern float DEG_1_f;
extern float DAT_142c4b1b8;
extern float DEG_5_f;

void init_DEG_5()
{
	DEG_5_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142b51140

// @f4 0x142b51150
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b51160 {
extern float DEG_1_f;
extern float DAT_142c4b1c0;
extern float DEG_60_f;

void init_DEG_60()
{
	DEG_60_f = DAT_142c4b1c0 * DEG_1_f;
}
}   // namespace f4m_142b51160

// @f4 0x142b51170
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b51180 {
extern float DEG_1_f;
extern float DAT_142d2bb84;
extern float DEG_75_f;

void init_DEG_75()
{
	DEG_75_f = DAT_142d2bb84 * DEG_1_f;
}
}   // namespace f4m_142b51180

// @f4 0x142b51190
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b511a0 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142b511a0

// @f4 0x142c0bed0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142c0bee0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142c0bee0

// @f4 0x142c0bee0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142c0bef0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142c0bef0

// @f4 0x142c0bef0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142c0bf00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142c0bf00
