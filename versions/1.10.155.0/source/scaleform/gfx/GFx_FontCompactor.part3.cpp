#include "f4_common.h"
#include <f4_common.h>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include <new>
#include <stddef.h>
#include <string.h>

// @f4 0x142423e70
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::AllocatorGH<Scaleform::GFx::   sf_hash.h:355
namespace f4m_142423e80 {
struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010[0x10];
};

struct Object
{
    Element* unknown000;
};

struct Source
{
    uint8_t unknown000[8];
    uint32_t unknown008;
};

int64_t Scaleform_HashSetBase_findIndexCore(Object* object, const Source* source, uint64_t mask);

Element* Scaleform_HashSetBase_Get_2(Object* object, const Source* source)
{
    if (object->unknown000)
    {
        uint64_t mask = source->unknown008 & object->unknown000->unknown008;
        int64_t index = Scaleform_HashSetBase_findIndexCore(object, source, mask);
        if (index >= 0)
            return &object->unknown000[index + 1];
    }
    return nullptr;
}
}   // namespace f4m_142423e80

// @f4 0x142423eb0
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::AllocatorGH<Scaleform::GFx::FontCo   sf_hash.h:355
namespace f4m_142423ec0 {
struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010[0x10];
};

struct Object
{
    Element* unknown000;
};

struct Source
{
    uint8_t unknown000[8];
    uint32_t unknown008;
};

int64_t Scaleform_HashSetBase_findIndexCore_2(Object* object, const Source* source, uint64_t mask);

Element* Scaleform_HashSetBase_Get_3(Object* object, const Source* source)
{
    if (object->unknown000)
    {
        uint64_t mask = source->unknown008 & object->unknown000->unknown008;
        int64_t index = Scaleform_HashSetBase_findIndexCore_2(object, source, mask);
        if (index >= 0)
            return &object->unknown000[index + 1];
    }
    return nullptr;
}
}   // namespace f4m_142423ec0

// @f4 0x142424860
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::AllocatorGH<Scaleform::GFx::   sf_hash.h:681
namespace f4m_142424870 {
struct Holder
{
    uint8_t unknown000[0x8];
    uint64_t mask;
};

struct Argument
{
    uint8_t unknown000[0x8];
    uint32_t value;
};

struct Object
{
    Holder* holder;
};

int64_t Scaleform_HashSetBase_findIndexCore(Object* object, Argument* argument, uint64_t masked);

int64_t Scaleform_HashSetBase_findIndex_2(Object* object, Argument* argument)
{
    Holder* holder = object->holder;
    if (holder == 0)
        return -1;
    uint64_t masked = argument->value & holder->mask;
    return Scaleform_HashSetBase_findIndexCore(object, argument, masked);
}
}   // namespace f4m_142424870

// @f4 0x142424880
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::AllocatorGH<Scaleform::GFx::FontCo   sf_hash.h:681
namespace f4m_142424890 {
struct Holder
{
    uint8_t unknown000[0x8];
    uint64_t mask;
};

struct Argument
{
    uint8_t unknown000[0x8];
    uint32_t value;
};

struct Object
{
    Holder* holder;
};

int64_t Scaleform_HashSetBase_findIndexCore_2(Object* object, Argument* argument, uint64_t masked);

int64_t Scaleform_HashSetBase_findIndex_3(Object* object, Argument* argument)
{
    Holder* holder = object->holder;
    if (holder == 0)
        return -1;
    uint64_t masked = argument->value & holder->mask;
    return Scaleform_HashSetBase_findIndexCore_2(object, argument, masked);
}
}   // namespace f4m_142424890

// @f4 0x1424248f0
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::AllocatorGH<Scaleform::GFx::   sf_hash.h:700
namespace f4m_142424900 {
// Scaleform_HashSetBase_findIndexCore: finds the index of a key in a chained hash set, starting at the slot of the given hash value. An
// empty slot (next index -2) or a slot that holds another chain's entry answers -1; otherwise the chain is followed
// (next index -1 ends it) until an entry with the same hash value and an equal key (GFx_FontCompactor_PathsEqual compares the two
// texts with their lengths) is found, whose index is the answer. The set, its entries and the key are private
// stand-ins in own words.

bool GFx_FontCompactor_PathsEqual(const char* text, uint32_t length, const char* otherText, uint32_t otherLength);

struct TextKey
{
    const char* text;
    uint8_t unknown008[0x4];
    uint32_t length;
};

inline bool operator==(const TextKey& key, const TextKey& other)
{
    return GFx_FontCompactor_PathsEqual(key.text, key.length, other.text, other.length);
}

struct HashEntry
{
    bool IsEmpty() const { return next == -2; }

    intptr_t next;   // the next entry of the chain, -1 at its end, -2 when the slot is empty
    uintptr_t hash;
    TextKey value;
};

struct HashTable
{
    uint8_t unknown000[0x10];
    HashEntry entries[1];
};

class HashSet
{
public:
    intptr_t Scaleform_HashSetBase_findIndexCore(const TextKey& key, uintptr_t hash) const;

    HashTable* table;
};

intptr_t HashSet::Scaleform_HashSetBase_findIndexCore(const TextKey& key, uintptr_t hash) const
{
    intptr_t index = hash;
    const HashEntry* entry = &table->entries[index];
    if (entry->IsEmpty() || entry->hash != static_cast<uintptr_t>(index))
        return -1;
    for (;;)
    {
        if (entry->hash == hash && entry->value == key)
            return index;
        index = entry->next;
        if (index == -1)
            break;
        entry = &table->entries[index];
    }
    return -1;
}
}   // namespace f4m_142424900

// @f4 0x142424990
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::AllocatorGH<Scaleform::GFx::FontCo   sf_hash.h:700
namespace f4m_1424249a0 {
// src: PDB 1.10.155
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::AllocatorGH<Scaleform::GFx::FontCompactor::ContourKeyType,261>,Scaleform::HashsetCachedEntry<Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType> >::findIndexCore<Scaleform::GFx::FontCompactor::GlyphKeyType>

struct FUN_1424249a0_TableType
{
	unsigned __int64 EntryCount;
	unsigned __int64 SizeMask;
};

struct FUN_1424249a0_HashSetBase
{
	FUN_1424249a0_TableType* pTable;
};

struct FUN_1424249a0_GlyphKeyType
{
	void* pFont;
	unsigned int pad8;
	unsigned int DataStart;
};

extern "C" bool GFx_FontCompactor_GlyphsEqual(void* fontCompactor, unsigned int glyphIndex, void* pFont, unsigned int dataStart);

unsigned __int64 Scaleform_HashSetBase_findIndexCore_2(FUN_1424249a0_HashSetBase* thisPtr, const FUN_1424249a0_GlyphKeyType* key, unsigned __int64 hashValue)
{
	FUN_1424249a0_TableType* entry = &thisPtr->pTable[2 * hashValue + 1];
	unsigned __int64 entryCount = hashValue;

	if (entry->EntryCount == (unsigned __int64)-2 || entry->SizeMask != hashValue)
	{
		return (unsigned __int64)-1;
	}

	while (entry->SizeMask != hashValue ||
		!GFx_FontCompactor_GlyphsEqual((void*)entry[1].EntryCount, ((unsigned int*)&entry[1].SizeMask)[1], key->pFont, key->DataStart))
	{
		entryCount = entry->EntryCount;
		if (entry->EntryCount == (unsigned __int64)-1)
		{
			return (unsigned __int64)-1;
		}
		entry = &thisPtr->pTable[2 * entryCount + 1];
	}

	return entryCount;
}
}   // namespace f4m_1424249a0

// @f4 0x142424cb0
// Scaleform::GFx::FontCompactor::FontCompactor   gfx_fontcompactor.cpp:32
namespace f4m_142424cc0 {
// src: PC_PDB_2019 0x142424cc0
//
// Scaleform::GFx::FontCompactor::FontCompactor: builds a font compactor around
// the path data array the caller owns. The encoder and the decoder both work on
// that array; every table the compactor keeps starts out empty.

// The compactor's virtual table in the game image.
extern void* DAT_142f1ae58;

namespace Scaleform {

// Array whose elements are grouped in pages of PageSize, allocated on demand.
template <class T, int PageShift, int PageSize, int Stat>
class ArrayPagedPOD
{
public:
    ArrayPagedPOD() : Size(0), PageCount(0), Reserved(0), pPages(0) {}

private:
    void*    pAllocator;   // 0x00
    uint64_t Size;         // 0x08
    uint64_t PageCount;    // 0x10
    uint64_t Reserved;     // 0x18
    T**      pPages;       // 0x20
};

// Paged array the compacted path data is written to.
template <class T, int PageShift, int PageSize, int Stat>
class ArrayPagedLH_POD
{
public:
    void Clear() { Size = 0; }

private:
    void*    pAllocator;   // 0x00
    uint64_t Size;         // 0x08
};

// Writes path data into the array it is bound to.
template <class Array>
class PathDataEncoder
{
public:
    PathDataEncoder(Array* data) : pData(data) {}

private:
    Array* pData;          // 0x00
};

// Reads path data back from the array it is bound to.
template <class Array>
class PathDataDecoder
{
public:
    PathDataDecoder(Array* data) : pData(data) {}

private:
    Array* pData;          // 0x00
};

// A hash set of one table; a set with no table is empty.
class HashSet
{
public:
    HashSet() : pTable(0) {}

private:
    void* pTable;          // 0x00
};

namespace GFx {

struct VertexType { short x; short y; };
struct ContourType { unsigned int DataStart; unsigned int DataSize; };
struct GlyphInfoType { unsigned int Data[4]; };
struct KerningPairType { unsigned short First; unsigned short Second; short Adjust; };

// The reference-counted base of game objects: the object's virtual table
// pointer followed by its reference count.
template <class C, int Stat>
class RefCountBaseNTS
{
public:
    explicit RefCountBaseNTS(void* vtable) : RefCount(1) { pVTable = vtable; }

protected:
    void* pVTable;           // 0x00
private:
    unsigned int RefCount;   // 0x08
};

class FontCompactor : public RefCountBaseNTS<FontCompactor, 261>
{
public:
    FontCompactor(ArrayPagedLH_POD<unsigned char, 12, 256, 261>& data);

private:
    PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Encoder;   // 0x10
    PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Decoder;   // 0x18
    HashSet ContourHash;                                          // 0x20
    HashSet GlyphHash;                                            // 0x28
    ArrayPagedPOD<VertexType, 5, 64, 261>      TmpVertices;       // 0x30
    ArrayPagedPOD<ContourType, 5, 64, 261>     TmpContours;       // 0x58
    ArrayPagedPOD<VertexType, 5, 64, 261>      TmpContour;        // 0x80
    HashSet GlyphCodes;                                           // 0xa8
    ArrayPagedPOD<GlyphInfoType, 5, 64, 261>   GlyphInfoTable;    // 0xb0
    ArrayPagedPOD<KerningPairType, 5, 64, 261> KerningTable;      // 0xd8
    unsigned int FontMetricsPos;       // 0x100
    unsigned int FontNumGlyphs;        // 0x104
    unsigned int FontTotalGlyphBytes;  // 0x108
    unsigned int FontStartGlyphs;      // 0x10c
};

FontCompactor::FontCompactor(ArrayPagedLH_POD<unsigned char, 12, 256, 261>& data)
    : RefCountBaseNTS<FontCompactor, 261>(&DAT_142f1ae58), Encoder(&data), Decoder(&data)
{
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142424cc0

// @f4 0x142424d60
// Scaleform::GFx::FontCompactor::GlyphKeyType::GlyphKeyType   gfx_fontcompactor.h:577
namespace f4m_142424d70 {
// A record of a pointer and two 32-bit values.
struct PointerAndPair_142424d70
{
	void* m_pointer;        // 00
	unsigned int m_first;   // 08
	unsigned int m_second;  // 0C

	PointerAndPair_142424d70* FontCompactor_GlyphKeyType_ctor(void* a_pointer, unsigned int a_first, unsigned int a_second);
};

// Sets the pointer and both values; returns this record.
PointerAndPair_142424d70* PointerAndPair_142424d70::FontCompactor_GlyphKeyType_ctor(void* a_pointer, unsigned int a_first, unsigned int a_second)
{
	m_pointer = a_pointer;
	m_first = a_first;
	m_second = a_second;
	return this;
}
}   // namespace f4m_142424d70

// @f4 0x142424d70
// Scaleform::GFx::FontCompactor::GlyphKeyType::GlyphKeyType   gfx_fontcompactor.h:575
namespace f4m_142424d80 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FontCompactor_GlyphKeyType_ctor_2(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_142424d80

// @f4 0x142424dc0
// Scaleform::ArrayPagedPOD<Scaleform::GFx::FontCompactor::ContourType,6,64,261>::~ArrayPagedPOD<Scaleform::GFx::FontCompactor::ContourType,6,64,261>
namespace f4m_142424dd0 {
void Scaleform_ArrayPagedBase_ClearAndRelease();

void Scaleform_ArrayPagedPOD_dtor(void)
{
    Scaleform_ArrayPagedBase_ClearAndRelease();
    return;
}
}   // namespace f4m_142424dd0

// @f4 0x142424dd0
// Scaleform::ArrayPagedPOD<Scaleform::GFx::FontCompactor::GlyphInfoType,6,64,261>::~ArrayPagedPOD<Scaleform::GFx::FontCompactor::GlyphInfoType,6,64,261>
namespace f4m_142424de0 {
void Scaleform_ArrayPagedBase_ClearAndRelease_2();

void Scaleform_ArrayPagedPOD_dtor_2(void)
{
    Scaleform_ArrayPagedBase_ClearAndRelease_2();
    return;
}
}   // namespace f4m_142424de0

// @f4 0x142424de0
// Scaleform::ArrayPagedPOD<Scaleform::GFx::FontCompactor::KerningPairType,6,64,261>::~ArrayPagedPOD<Scaleform::GFx::FontCompactor::KerningPairType,6,64,261>
namespace f4m_142424df0 {
void Scaleform_ArrayPagedBase_ClearAndRelease_3();

void Scaleform_ArrayPagedPOD_dtor_3(void)
{
    Scaleform_ArrayPagedBase_ClearAndRelease_3();
    return;
}
}   // namespace f4m_142424df0

// @f4 0x142424df0
// Scaleform::ArrayPagedPOD<Scaleform::GFx::FontCompactor::VertexType,6,64,261>::~ArrayPagedPOD<Scaleform::GFx::FontCompactor::VertexType,6,64,261>
namespace f4m_142424e00 {
void Scaleform_ArrayPagedBase_ClearAndRelease_4();

void Scaleform_ArrayPagedPOD_dtor_4(void)
{
    Scaleform_ArrayPagedBase_ClearAndRelease_4();
    return;
}
}   // namespace f4m_142424e00

// @f4 0x142425050
// Scaleform::GFx::FontCompactor::~FontCompactor   gfx_fontcompactor.cpp:37
namespace f4m_142425060 {
class Manager_142425060
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern const char DAT_142f1ae58;
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct TableHeader_142425060
{
    uint64_t entryCount;
    uint64_t sizeMask;
};

struct TableEntry18_142425060
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
};

struct TableEntry20_142425060
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table18_142425060
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry18_142425060 entries[1];
};

struct Table20_142425060
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry20_142425060 entries[1];
};

struct TableRef18_142425060
{
    TableHeader_142425060* table;

    void Clear()
    {
        if (table)
        {
            uint64_t last = table->sizeMask;
            for (uint64_t index = 0; index <= last; ++index)
            {
                TableEntry18_142425060* e = (TableEntry18_142425060*)(table + 1) + index;
                if (e->key != -2)
                    e->key = -2;
            }
            if (table)
            {
                Manager_142425060* manager = (Manager_142425060*)Scaleform_Memory_pGlobalHeap;
                manager->unk60(table);
            }
            table = 0;
        }
    }
};

struct TableRef20_142425060
{
    TableHeader_142425060* table;

    void Clear()
    {
        if (table)
        {
            uint64_t last = table->sizeMask;
            for (uint64_t index = 0; index <= last; ++index)
            {
                TableEntry20_142425060* base = (TableEntry20_142425060*)(table + 1);
                if (base[index].key != -2)
                    base[index].key = -2;
            }
            if (table)
            {
                Manager_142425060* manager = (Manager_142425060*)Scaleform_Memory_pGlobalHeap;
                manager->unk60(table);
            }
            table = 0;
        }
    }
};

extern "C" void Scaleform_ArrayPagedBase_ClearAndRelease_3(void* member);
extern "C" void Scaleform_ArrayPagedBase_ClearAndRelease_2(void* field);
extern "C" void Scaleform_ArrayPagedBase_ClearAndRelease_4(void* field);
extern "C" void Scaleform_ArrayPagedBase_ClearAndRelease(void* field);
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void* object);

struct Object_142425060
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TableRef20_142425060 first;
    TableRef20_142425060 second;
    uint8_t member30[0x28];
    uint8_t member58[0x28];
    uint8_t member80[0x28];
    TableRef18_142425060 third;
    uint8_t memberB0[0x28];
    uint64_t memberD8;
};

// src: PC_PDB_2019 0x142425060
void GFx_FontCompactor_dtor(Object_142425060* object)
{
    object->vtable = &DAT_142f1ae58;
    Scaleform_ArrayPagedBase_ClearAndRelease_3(&object->memberD8);
    Scaleform_ArrayPagedBase_ClearAndRelease_2(&object->memberB0);
    object->third.Clear();
    Scaleform_ArrayPagedBase_ClearAndRelease_4(&object->member80);
    Scaleform_ArrayPagedBase_ClearAndRelease(&object->member58);
    Scaleform_ArrayPagedBase_ClearAndRelease_4(&object->member30);
    object->second.Clear();
    object->first.Clear();
    Scaleform_RefCountNTSImplCore_dtor(object);
}
}   // namespace f4m_142425060

// @f4 0x1424252f0
// Scaleform::GFx::FontCompactor::ContourKeyType::operator()   gfx_fontcompactor.h:559
namespace f4m_142425300 {
struct Record_142425300
{
    int unk00;
    int unk04;
    int unk08;
};
int FontCompactor_ContourKeyType_op_call(const void* context, const Record_142425300* record)
{
    return record->unk08;
}
}   // namespace f4m_142425300

// @f4 0x142425300
// Scaleform::GFx::FontCompactor::GlyphKeyType::operator()   gfx_fontcompactor.h:580
namespace f4m_142425310 {
struct Record_142425310
{
    int unk00;
    int unk04;
    int unk08;
};
int FontCompactor_GlyphKeyType_op_call(const void* context, const Record_142425310* record)
{
    return record->unk08;
}
}   // namespace f4m_142425310

// @f4 0x142425350
// Scaleform::GFx::FontCompactor::`scalar deleting destructor'
namespace f4m_142425360 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void GFx_FontCompactor_dtor(void* apThis);

void* GFx_FontCompactor_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	GFx_FontCompactor_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142425360

// @f4 0x142425390
// Scaleform::GFx::FontCompactor::AddKerningPair   gfx_fontcompactor.cpp:568
namespace f4m_1424253a0 {
// src: PC_PDB_2019 0x1424253a0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    template <int Id>
    class AllocatorBaseGH
    {
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
    };

    template <class T>
    class ConstructorPagedPOD : public ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorPagedGH_POD : AllocatorBaseGH<Id>, ConstructorPagedPOD<T>
    {
    };

    // src: PDB 1.10.155 (base, members, PushBack, acquireDataPtr, allocatePage)
    template <class T, int Shift, int PoolGrowth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        void PushBack(const T& value)
        {
            Allocation::Construct(acquireDataPtr(), value);
            ++Size;
        }

    private:
        // the slot for the next element, adding a page when the last one is full
        T* acquireDataPtr()
        {
            unsigned __int64 page = Size >> Shift;
            if (page >= NumPages)
            {
                allocatePage(page);
            }
            return Pages[page] + (Size & ((1 << Shift) - 1));
        }

        void allocatePage(unsigned __int64 page);

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Shift, int PoolGrowth, int Id>
    class ArrayPagedPOD : public ArrayPagedBase<T, Shift, PoolGrowth, AllocatorPagedGH_POD<T, Id> >
    {
    };

    // src: PDB 1.10.155 (SDBM_Hash, operator())
    template <class Elem>
    class FixedSizeHash
    {
    public:
        static unsigned __int64 SDBM_Hash(const void* buffer, unsigned __int64 size, unsigned __int64 seed = 5381)
        {
            // the bytes from last to first, each step hash * 65599 + byte
            const unsigned char* bytes = static_cast<const unsigned char*>(buffer);
            unsigned __int64 hash = seed;
            while (size > 0)
            {
                size--;
                hash = hash * 65599 + bytes[size];
            }
            return hash;
        }

        unsigned __int64 operator()(const Elem& data) const { return SDBM_Hash(&data, sizeof(Elem)); }
    };

    template <class Elem, int Id>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash)
    template <class Elem, class Hashing>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Elem Value;
    };

    // src: PDB 1.10.155 (member, TableType, Get, E, findIndex, findIndexCore)
    template <class Elem, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        template <class Arg>
        const Elem* Get(const Arg& key) const
        {
            __int64 index = findIndex(key);
            if (index >= 0)
            {
                return &E(index).Value;
            }
            return 0;
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Arg>
        __int64 findIndexCore(const Arg& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 index = hashValue;
            const EntryType* entry = &E(index);

            // an empty slot, or one taken by another chain, means the key is not there
            if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != index)
            {
                return -1;
            }

            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                {
                    return index;
                }

                index = entry->NextInChain;
                if (index == (unsigned __int64)-1)
                {
                    break;
                }

                entry = &E(index);
            }
            return -1;
        }

        template <class Arg>
        __int64 findIndex(const Arg& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hashValue = Hasher()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }
    };

    // src: PDB 1.10.155 (base)
    template <class Elem, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSet : public HashSetBase<Elem, Hasher, AltHasher, Allocation, EntryType>
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, KerningPairType, AddKerningPair)
        class FontCompactor
        {
        public:
            struct KerningPairType
            {
                unsigned short Char1;
                unsigned short Char2;
                int Adjustment;
            };

            void AddKerningPair(unsigned char1, unsigned char2, int adjustment);

            uint8_t unknown000[0xa8];
            HashSet<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>, AllocatorGH<unsigned short, 2>,
                    HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > > GlyphCodes;
            uint8_t unknown0b0[0x28];
            ArrayPagedPOD<KerningPairType, 6, 64, 261> KerningTable;
        };

        void FontCompactor::AddKerningPair(unsigned char1, unsigned char2, int adjustment)
        {
            // Keep the pair only when the font has both glyphs.
            if (GlyphCodes.Get((unsigned short)char1) && GlyphCodes.Get((unsigned short)char2))
            {
                KerningPairType kp;
                kp.Char1 = (unsigned short)char1;
                kp.Char2 = (unsigned short)char2;
                kp.Adjustment = adjustment;
                KerningTable.PushBack(kp);
            }
        }
    }
}
}   // namespace f4m_1424253a0

// @f4 0x142425590
// Scaleform::GFx::FontCompactor::AssignGlyphAdvance   gfx_fontcompactor.cpp:552
namespace f4m_1424255a0 {
void GFx_FontCompactor_AssignGlyphAdvance(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xb8);
    if (!(static_cast<uint64_t>(static_cast<uint32_t>(arg2)) >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0xd0);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) >> 6) * 8));
        *reinterpret_cast<uint16_t*>(value3 + (static_cast<uint64_t>((static_cast<uint32_t>(arg2) & 0x3f)) * 8) + 0x2) = static_cast<uint16_t>(arg3);
    }
}
}   // namespace f4m_1424255a0

// @f4 0x1424255c0
// Scaleform::GFx::FontCompactor::AssignGlyphCode   gfx_fontcompactor.cpp:541
namespace f4m_1424255d0 {
// src: PC_PDB_2019 0x1424255d0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    template <class Item> class FixedSizeHash;
    template <class Item, int Id> struct AllocatorGH;
    template <class Item, class Hasher> class HashsetCachedEntry;
    template <class Item, class Hasher, class AltHasher, class Heap, class Slot> class HashSetBase;
    template <class Item, class Hasher, class AltHasher, class Heap, class Slot> class HashSet;

    // src: PDB 1.10.155 (SDBM_Hash, operator())
    template <>
    class FixedSizeHash<unsigned short>
    {
    public:
        static unsigned __int64 SDBM_Hash(const void* data, unsigned __int64 size, unsigned __int64 seed)
        {
            const unsigned char* bytes = static_cast<const unsigned char*>(data);
            unsigned __int64 hash = seed;
            while (size > 0)
            {
                --size;
                hash = (hash << 16) + (hash << 6) - hash + bytes[size];
            }
            return hash;
        }

        unsigned __int64 operator()(const unsigned short& data) const
        {
            return SDBM_Hash(&data, sizeof(data), 5381);
        }
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash)
    template <>
    class HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> >
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        unsigned short Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, findIndex, findIndexCore, Add, add)
    template <>
    class HashSetBase<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>,
                      AllocatorGH<unsigned short, 2>, HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >
    {
    public:
        typedef HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > Element;

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        Element& E(unsigned __int64 index) const { return reinterpret_cast<Element*>(pTable + 1)[index]; }

        unsigned short* Get(const unsigned short& key)
        {
            __int64 index = findIndex(key);
            if (index >= 0)
            {
                return &E(index).Value;
            }
            return 0;
        }

        __int64 findIndex(const unsigned short& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hashValue = FixedSizeHash<unsigned short>()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        __int64 findIndexCore(const unsigned short& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 index = hashValue;
            const Element* entry = &E(index);
            if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != index)
            {
                return -1;
            }
            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                {
                    return index;
                }
                index = entry->NextInChain;
                if (index == (unsigned __int64)-1)
                {
                    break;
                }
                entry = &E(index);
            }
            return -1;
        }

        void Add(void* heapAddr, const unsigned short& key)
        {
            unsigned __int64 hashValue = FixedSizeHash<unsigned short>()(key);
            add(heapAddr, key, hashValue);
        }

        TableType* pTable;

    private:
        template <class Ref>
        void add(void* heapAddr, const Ref& key, unsigned __int64 hashValue);
    };

    // src: PDB 1.10.155 (base, Add)
    template <>
    class HashSet<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>,
                  AllocatorGH<unsigned short, 2>, HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >
        : public HashSetBase<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>,
                             AllocatorGH<unsigned short, 2>, HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >
    {
    public:
        void Add(const unsigned short& key) { HashSetBase::Add(this, key); }
    };

    // src: PDB 1.10.155 (empty bases)
    template <int Id> struct AllocatorBaseGH
    {
    };

    template <class Item> struct ConstructorPagedPOD
    {
    };

    template <class Item, int Id>
    struct AllocatorPagedGH_POD : public AllocatorBaseGH<Id>, public ConstructorPagedPOD<Item>
    {
    };

    // src: PDB 1.10.155 (base, members, GetSize, operator[])
    template <class Item, int Shift, int PoolStep, class Heap>
    class ArrayPagedBase : public Heap
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        Item& operator[](unsigned __int64 index)
        {
            // pages hold 64 items each
            return Pages[index >> Shift][index & ((1 << Shift) - 1)];
        }

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        Item** Pages;
    };

    template <class Item, int Shift, int PoolStep, int Id>
    class ArrayPagedPOD : public ArrayPagedBase<Item, Shift, PoolStep, AllocatorPagedGH_POD<Item, Id> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members up to GlyphInfoTable, nested type, AssignGlyphCode)
        class FontCompactor
        {
        public:
            struct GlyphInfoType
            {
                unsigned short GlyphCode;
                short AdvanceX;
                unsigned int GlobalOffset;
            };

            void AssignGlyphCode(unsigned int glyphIndex, unsigned int glyphCode);

        private:
            uint8_t unknown000[0xa8];
            HashSet<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>, AllocatorGH<unsigned short, 2>,
                    HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >
                GlyphCodes;
            ArrayPagedPOD<GlyphInfoType, 6, 64, 261> GlyphInfoTable;
        };

        void FontCompactor::AssignGlyphCode(unsigned int glyphIndex, unsigned int glyphCode)
        {
            if (glyphIndex < GlyphInfoTable.GetSize())
            {
                GlyphInfoTable[glyphIndex].GlyphCode = (unsigned short)glyphCode;
                // remember each code once
                if (GlyphCodes.Get((unsigned short)glyphCode) == 0)
                {
                    GlyphCodes.Add((unsigned short)glyphCode);
                }
            }
        }
    }
}
}   // namespace f4m_1424255d0

// @f4 0x1424256f0
// Scaleform::GFx::FontCompactor::AssignGlyphInfo   gfx_fontcompactor.cpp:528
namespace f4m_142425700 {
// src: PC_PDB_2019 0x142425700 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (operator())
    template <class T>
    class FixedSizeHash
    {
    public:
        // multiplicative hash over the value's bytes, last byte first
        unsigned __int64 operator()(const T& value) const
        {
            const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&value);
            unsigned __int64 remaining = sizeof(T);
            unsigned __int64 hash = 5381;
            while (remaining > 0)
            {
                remaining--;
                hash = hash * 65599 + bytes[remaining];
            }
            return hash;
        }
    };

    template <class T, int Id>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash)
    template <class T, class Hasher>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, Get, Add, findIndex, findIndexCore, add)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        template <class Key>
        T* Get(const Key& key)
        {
            __int64 found = findIndex(key);
            if (found >= 0)
            {
                return &E(found).Value;
            }
            return 0;
        }

        template <class Ref>
        void Add(void* pmemAddr, const Ref& key)
        {
            add(pmemAddr, key, Hasher()(key));
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        EntryType& E(unsigned __int64 index) { return reinterpret_cast<EntryType*>(pTable + 1)[index]; }
        const EntryType& E(unsigned __int64 index) const
        {
            return reinterpret_cast<const EntryType*>(pTable + 1)[index];
        }

        template <class Key>
        __int64 findIndex(const Key& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            return findIndexCore(key, Hasher()(key) & pTable->SizeMask);
        }

        // walks the chain that starts at the key's natural slot
        template <class Key>
        __int64 findIndexCore(const Key& key, unsigned __int64 home) const
        {
            unsigned __int64 slot = home;
            const EntryType* entry = &E(slot);
            if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != slot)
            {
                return -1;
            }
            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == home && entry->Value == key)
                {
                    return slot;
                }
                slot = entry->NextInChain;
                if (slot == static_cast<unsigned __int64>(-1))
                {
                    return -1;
                }
                entry = &E(slot);
            }
        }

        template <class Ref>
        void add(void* pmemAddr, const Ref& key, unsigned __int64 hash);
    };

    // src: PDB 1.10.155 (base, Add)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>
    {
    public:
        template <class Ref>
        void Add(const Ref& key)
        {
            HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>::Add(this, key);
        }
    };

    template <class T, int Id>
    struct AllocatorPagedGH_POD
    {
    };

    // src: PDB 1.10.155 (base, members, GetSize, operator[])
    template <class T, int Shift, int PoolGrowth, class Allocator>
    class ArrayPagedBase : public Allocator
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index)
        {
            return Pages[index >> Shift][index & ((1 << Shift) - 1)];
        }

        uint8_t unknown000[0x8];
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Shift, int PoolGrowth, int Id>
    class ArrayPagedPOD : public ArrayPagedBase<T, Shift, PoolGrowth, AllocatorPagedGH_POD<T, Id> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, GlyphInfoType, AssignGlyphInfo)
        class FontCompactor
        {
        public:
            // src: PDB 1.10.155 (members)
            struct GlyphInfoType
            {
                unsigned short GlyphCode;
                short AdvanceX;
                unsigned int GlobalOffset;
            };

            void AssignGlyphInfo(unsigned int glyphIndex, unsigned int glyphCode, int advanceX);

            uint8_t unknown000[0xa8];
            HashSet<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>,
                    AllocatorGH<unsigned short, 2>, HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >
                GlyphCodes;
            ArrayPagedPOD<GlyphInfoType, 6, 64, 261> GlyphInfoTable;
            uint8_t unknown0d8[0x38];
        };

        void FontCompactor::AssignGlyphInfo(unsigned int glyphIndex, unsigned int glyphCode, int advanceX)
        {
            if (glyphIndex >= GlyphInfoTable.GetSize())
            {
                return;
            }

            GlyphInfoType& info = GlyphInfoTable[glyphIndex];
            info.GlyphCode = static_cast<unsigned short>(glyphCode);
            info.AdvanceX = static_cast<short>(advanceX);

            // remember each glyph code once
            if (!GlyphCodes.Get(static_cast<unsigned short>(glyphCode)))
            {
                GlyphCodes.Add(static_cast<unsigned short>(glyphCode));
            }
        }
    }
}
}   // namespace f4m_142425700

// @f4 0x142425b60
// Scaleform::GFx::FontCompactor::Clear   gfx_fontcompactor.cpp:42
namespace f4m_142425b70 {
struct Entry_142425b70 {
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
};

struct Table_142425b70 {
    uint64_t unk00;
    uint64_t lastIndex;
    Entry_142425b70 entries[1];
};

struct Inner_142425b70 {
    uint64_t unk00;
    uint64_t value;
};

class Manager_142425b70 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

class HandleManager_142425b70;
extern HandleManager_142425b70* Scaleform_Memory_pGlobalHeap;

struct Object_142425b70 {
    uint64_t unk00;
    uint64_t unk08;
    Inner_142425b70* inner;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t field38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t field60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    Table_142425b70* table;
    uint64_t unkb0;
    uint64_t fieldB8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t fieldE0;
};

void GFx_FontCompactor_Clear(Object_142425b70* object)
{
    object->inner->value = 0;
    object->field38 = 0;
    (&object->field60)[0] = 0;

    if (object->table)
    {
        uint64_t last = object->table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index)
        {
            Table_142425b70* table = object->table;
            if (table->entries[index].key != -2)
                table->entries[index].key = -2;
        }
        if (object->table)
        {
            HandleManager_142425b70* manager = Scaleform_Memory_pGlobalHeap;
            ((Manager_142425b70*)manager)->unk60(object->table);
        }
        object->table = 0;
    }

    object->fieldB8 = 0;
    object->fieldE0 = 0;
}
}   // namespace f4m_142425b70

// @f4 0x142425e20
// Scaleform::GFx::FontCompactor::ComputeGlyphHash   gfx_fontcompactor.cpp:323
namespace f4m_142425e30 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;
    typedef unsigned __int64 UPInt;

    template <class T, int SH, int PtrPoolInc, int SID>
    class ArrayPagedLH_POD
    {
    public:
        enum { PageShift = SH, PageSize = 1 << SH, PageMask = PageSize - 1 };

        const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }

        char pad00[0x20];
        T** Pages;              // 0x20
    };

    namespace GFx
    {
        template <class ContainerType>
        class PathDataDecoder
        {
        public:
            const ContainerType* Data;
        };

        typedef ArrayPagedLH_POD<UByte, 12, 256, 261> ContainerType;

        class FontCompactor
        {
        public:
            unsigned long ComputeGlyphHash(unsigned pos) const;

        private:
            unsigned navigateToEndGlyph(unsigned pos) const;

        public:
            char pad00[0x10];
            void* Encoder;                              // 0x10
            PathDataDecoder<ContainerType> Decoder;     // 0x18
        };
    }
}

// src: PC_PDB_2019 0x142425e30
unsigned long Scaleform::GFx::FontCompactor::ComputeGlyphHash(unsigned pos) const
{
    unsigned long hash = 0;
    unsigned endGlyph = navigateToEndGlyph(pos);
    for (; pos < endGlyph; ++pos)
        hash = (hash * 33) ^ (*Decoder.Data)[pos];
    return hash;
}
}   // namespace f4m_142425e30

// @f4 0x142426130
// Scaleform::GFx::FontCompactor::EndFont   gfx_fontcompactor.cpp:595
namespace f4m_142426140 {
// src: PC_PDB_2019 0x142426140 (function name, class names)
// src: PDB 1.10.155 (member names, layouts, template arguments, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Elem, int PageBits, int PoolGrowth, int HeapId>
    class ArrayPagedPOD
    {
    public:
        unsigned __int64 GetSize() const { return Size; }

        // the page from the high bits of the index, the slot from the low ones
        Elem& operator[](unsigned __int64 index) { return Pages[index >> PageBits][index & ((1 << PageBits) - 1)]; }

        uint8_t unknown000[0x8];
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        Elem** Pages;
    };

    template <class Elem, int PageBits, int PoolGrowth, int HeapId>
    class ArrayPagedLH_POD
    {
    };

    namespace Alg
    {
        template <class Seq, class Pred>
        void QuickSortSliced(Seq& items, unsigned __int64 first, unsigned __int64 last, Pred before);

        // src: PDB 1.10.155 (QuickSort: the whole range)
        template <class Seq, class Pred>
        void QuickSort(Seq& items, Pred before)
        {
            QuickSortSliced(items, 0, items.GetSize(), before);
        }
    }

    namespace GFx
    {
        template <class Store> class PathDataEncoder;

        // src: PDB 1.10.155 (writers)
        template <>
        class PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >
        {
        public:
            void WriteUInt16fixlen(unsigned int v);
            void WriteSInt16fixlen(int v);
            void WriteUInt32fixlen(unsigned int v);
            unsigned int WriteUInt30(unsigned int v);

            ArrayPagedLH_POD<unsigned char, 12, 256, 261>* Data;
        };

        // src: PDB 1.10.155 (members, GlyphInfoType, KerningPairType, EndFont)
        class FontCompactor
        {
        public:
            struct GlyphInfoType
            {
                unsigned short GlyphCode;
                short AdvanceX;
                unsigned int GlobalOffset;
            };

            struct KerningPairType
            {
                unsigned short Char1;
                unsigned short Char2;
                int Adjustment;
            };

            void EndFont();

            uint8_t unknown000[0x10];
            PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Encoder;
            uint8_t unknown018[0x98];
            ArrayPagedPOD<GlyphInfoType, 6, 64, 261> GlyphInfoTable;
            ArrayPagedPOD<KerningPairType, 6, 64, 261> KerningTable;
            unsigned int FontMetricsPos;
            unsigned int FontNumGlyphs;
            unsigned int FontTotalGlyphBytes;
            unsigned int FontStartGlyphs;
        };

        // the kerning pairs' sort order (the map has no name at this address)
        bool GFx_FontCompactor_cmpKerningPairs(const FontCompactor::KerningPairType& a, const FontCompactor::KerningPairType& b);

        void FontCompactor::EndFont()
        {
            unsigned int n;

            for (n = 0; n < GlyphInfoTable.GetSize(); ++n)
            {
                const GlyphInfoType& glyph = GlyphInfoTable[n];
                Encoder.WriteUInt16fixlen(glyph.GlyphCode);
                Encoder.WriteSInt16fixlen(glyph.AdvanceX);
                Encoder.WriteUInt32fixlen(glyph.GlobalOffset);
            }

            // the kerning table goes out sorted, after its length
            Alg::QuickSort(KerningTable, GFx_FontCompactor_cmpKerningPairs);
            Encoder.WriteUInt30((unsigned int)KerningTable.GetSize());
            for (n = 0; n < KerningTable.GetSize(); ++n)
            {
                const KerningPairType& pair = KerningTable[n];
                Encoder.WriteUInt16fixlen(pair.Char1);
                Encoder.WriteUInt16fixlen(pair.Char2);
                Encoder.WriteSInt16fixlen(pair.Adjustment);
            }
        }
    }
}
}   // namespace f4m_142426140

// @f4 0x142426260
// Scaleform::GFx::FontCompactor::EndGlyph   gfx_fontcompactor.cpp:561
namespace f4m_142426270 {
struct Object;

struct Object
{
	char pad00[0xb8];
	unsigned int ub8;
};

void GFx_FontCompactor_EndGlyph(Object*, unsigned int);
void GFx_FontCompactor_AssignGlyphInfo(Object*, unsigned int, unsigned int, unsigned int);

void GFx_FontCompactor_EndGlyph_2(Object* apThis, unsigned int auiArg1, unsigned int auiArg2, unsigned char auiArg3)
{
	GFx_FontCompactor_EndGlyph(apThis, (unsigned char)auiArg3);
	GFx_FontCompactor_AssignGlyphInfo(apThis, apThis->ub8 - 1, (unsigned int)auiArg1, (unsigned int)auiArg2);
}
}   // namespace f4m_142426270

// @f4 0x1424262b0
// Scaleform::GFx::FontCompactor::EndGlyph   gfx_fontcompactor.cpp:407
namespace f4m_1424262c0 {
namespace Scaleform {
extern void Scaleform_ArrayPagedBase_allocatePage(void *, size_t);
template <class T, unsigned Shift> struct PagedArray {
    void *heap;
    size_t Size, NumPages, MaxPages;
    T **Pages;
    void pushBack(const T &item) {
        size_t page = Size >> Shift;
        if (page >= NumPages)
            Scaleform_ArrayPagedBase_allocatePage(this, page);
        Pages[page][Size & ((1u << Shift) - 1)] = item;
        ++Size;
    }
    T &operator[](size_t i) const { return Pages[i >> Shift][i & ((1u << Shift) - 1)]; }
};

template <class T, unsigned Shift, unsigned PageCount, unsigned Stat>
class ArrayPagedLH_POD : public PagedArray<T, Shift> {};

namespace GFx {
template <class Buffer> class PathDataEncoder {
public:
    Buffer *bytes;
    unsigned WriteSInt15(int v);
    unsigned WriteUInt15(unsigned v);
    unsigned WriteUInt30(unsigned v);
    unsigned WriteQuad(int cx, int cy, int ax, int ay);
    unsigned WriteVLine(int y);
    unsigned WriteHLine(int x);
    unsigned WriteLine(int x, int y);

    void cutAt(size_t pos) {
        if (pos < bytes->Size)
            bytes->Size = pos;
    }
    void updateUInt32(unsigned pos, unsigned value) {
        (*bytes)[pos] = static_cast<unsigned char>(value);
        (*bytes)[pos + 1] = static_cast<unsigned char>(value >> 8);
        (*bytes)[pos + 2] = static_cast<unsigned char>(value >> 16);
        (*bytes)[pos + 3] = static_cast<unsigned char>(value >> 24);
    }
};

class FontCompactor {
    // The low bit of x marks a quadratic control point.
    struct VertexType {
        short x, y;
        int getX() const { return x >> 1; }
        bool isControl() const { return (x & 1) != 0; }
    };
    struct ContourType {
        unsigned Start, Count;
    };
    struct GlyphInfoType {
        unsigned short GlyphCode;
        short Advance;
        unsigned GlobalOffset;
    };
    struct Key {
        const FontCompactor *font;
        unsigned hash, pos;
    };
    struct Entry {
        ptrdiff_t next;
        size_t bucket;
        Key key;
    };
    struct Table {
        size_t count, mask;
        Entry entries[1];
    };
    struct Hash {
        Table *table;
    };
    virtual ~FontCompactor();
    unsigned RefCount;
    PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261>> Encoder;
    const void *Decoder;
    Hash ContourHash, GlyphHash;
    PagedArray<VertexType, 6> TmpVertices;
    PagedArray<ContourType, 6> TmpContours;
    PagedArray<VertexType, 6> TmpContour;
    void *GlyphCodes;
    PagedArray<GlyphInfoType, 6> GlyphInfoTable;
    struct KerningPairType;
    PagedArray<KerningPairType, 6> KerningTable;
    unsigned FontMetricsPos, FontNumGlyphs, FontTotalGlyphBytes, FontStartGlyphs;

    void normalizeLastContour();
    void computeBounds(int *, int *, int *, int *) const;

public:
    unsigned long ComputePathHash(unsigned) const;
    unsigned long ComputeGlyphHash(unsigned) const;
    bool PathsEqual(unsigned, const FontCompactor &, unsigned) const;
    void EndGlyph(bool mergeContours);

private:
    __forceinline const Key *findPath(unsigned hash, unsigned pos) const {
        if (!ContourHash.table)
            return 0;
        size_t bucket = hash & ContourHash.table->mask;
        ptrdiff_t index = bucket;
        const Entry *entry = &ContourHash.table->entries[index];
        if (entry->next == -2 || entry->bucket != bucket)
            return 0;
        for (;;) {
            if (entry->bucket == bucket && entry->key.font->PathsEqual(entry->key.pos, *this, pos))
                break;
            index = entry->next;
            if (index == -1)
                return 0;
            entry = &ContourHash.table->entries[index];
        }
        return index < 0 ? 0 : &ContourHash.table->entries[index].key;
    }
};

extern ptrdiff_t Scaleform_HashSetBase_findIndexCore_2(void *self, void *key, size_t hashValue);
extern void Scaleform_HashSetBase_add(void *self, void *pmemAddr, void *key, size_t hashValue);
extern void Scaleform_HashSetBase_add_2(void *self, void *pmemAddr, void *key, size_t hashValue);

// src: PC_PDB_2019 0x1424262c0
void FontCompactor::EndGlyph(bool mergeContours) {
    GlyphInfoType glyphInfo;
    glyphInfo.GlyphCode = static_cast<unsigned short>(FontNumGlyphs);
    glyphInfo.Advance = 0;
    unsigned start = static_cast<unsigned>(Encoder.bytes->Size);
    glyphInfo.GlobalOffset = start;
    if (TmpContours.Size)
        normalizeLastContour();
    {
        int x1, y1, x2, y2;
        computeBounds(&x1, &y1, &x2, &y2);
        Encoder.WriteSInt15(x1);
        Encoder.WriteSInt15(y1);
        Encoder.WriteSInt15(x2);
        Encoder.WriteSInt15(y2);
    }
    Encoder.WriteUInt15(static_cast<unsigned>(TmpContours.Size));

    bool newContour = false;
    if (TmpContours.Size) {
        for (unsigned i = 0; i < TmpContours.Size; ++i) {
            const ContourType &contour = TmpContours[i];
            unsigned edges = 0;
            for (unsigned j = 1; j < contour.Count; ++j) {
                ++edges;
                if (TmpVertices[contour.Start + j].isControl())
                    ++j;
            }
            const VertexType &first = TmpVertices[contour.Start];
            int x = first.getX(), y = first.y;
            Encoder.WriteSInt15(x);
            Encoder.WriteSInt15(y);
            unsigned pos = static_cast<unsigned>(Encoder.bytes->Size);
            Encoder.WriteUInt30(edges << 1);
            for (unsigned j = 1; j < contour.Count; ++j) {
                const VertexType &vertex = TmpVertices[contour.Start + j];
                const short encodedX = vertex.x;
                if (encodedX & 1) {
                    const VertexType &anchor = TmpVertices[contour.Start + ++j];
                    int cx = encodedX >> 1;
                    int cy = vertex.y;
                    int ax = anchor.getX();
                    int ay = anchor.y;
                    Encoder.WriteQuad(cx - x, cy - y, ax - cx, ay - cy);
                    x = ax;
                    y = ay;
                } else {
                    int ax = encodedX >> 1, ay = vertex.y;
                    if (ax == x)
                        Encoder.WriteVLine(ay - y);
                    else if (ay == y)
                        Encoder.WriteHLine(ax - x);
                    else
                        Encoder.WriteLine(ax - x, ay - y);
                    x = ax;
                    y = ay;
                }
            }
            if (mergeContours) {
                Key key;
                key.font = this;
                unsigned hash = ComputePathHash(pos);
                key.hash = hash;
                key.pos = pos;
                const Key *found = findPath(hash, pos);
                if (found) {
                    Encoder.cutAt(pos);
                    Encoder.WriteUInt30((found->pos << 1) | 1);
                } else {
                    Scaleform_HashSetBase_add(&ContourHash, &ContourHash, &key, hash);
                    newContour = true;
                }
            }
        }
    }

    ++FontNumGlyphs;
    if (mergeContours && !newContour) {
        Key key;
        key.font = this;
        unsigned hash = ComputeGlyphHash(start);
        key.hash = hash;
        key.pos = start;
        ptrdiff_t index =
            GlyphHash.table ? Scaleform_HashSetBase_findIndexCore_2(&GlyphHash, &key, hash & GlyphHash.table->mask) : -1;
        const Key *found = index < 0 ? 0 : &GlyphHash.table->entries[index].key;
        if (found) {
            Encoder.cutAt(start);
            glyphInfo.GlobalOffset = found->pos;
        } else
            Scaleform_HashSetBase_add_2(&GlyphHash, &GlyphHash, &key, hash);
    }

    FontTotalGlyphBytes += static_cast<unsigned>(Encoder.bytes->Size) - start;
    Encoder.updateUInt32(FontStartGlyphs, FontNumGlyphs);
    Encoder.updateUInt32(FontStartGlyphs + 4, FontTotalGlyphBytes);
    GlyphInfoTable.pushBack(glyphInfo);
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1424262c0

// @f4 0x142426990
// Scaleform::GFx::FontCompactor::GlyphsEqual   gfx_fontcompactor.cpp:335
namespace f4m_1424269a0 {
namespace Scaleform {
namespace GFx {

class FontCompactor
{
public:
    bool GlyphsEqual(unsigned int pos, const FontCompactor& cmpFont, unsigned int cmpPos) const;

private:
    unsigned int navigateToEndGlyph(unsigned int pos) const;

    struct PathDataStorage
    {
        size_t Size;
        size_t NumPages;
        size_t MaxPages;
        void* Heap;
        unsigned char** Pages;
    };

    struct PathDataDecoder
    {
        PathDataStorage* Data;

        unsigned char ReadByte(unsigned int index) const
        {
            return Data->Pages[index >> 12][index & 0xFFF];
        }
    };

    void* Vtable;
    int32_t RefCount;
    void* Encoder;
    PathDataDecoder Decoder;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1424269a0
bool Scaleform::GFx::FontCompactor::GlyphsEqual(
    unsigned int pos,
    const Scaleform::GFx::FontCompactor& cmpFont,
    unsigned int cmpPos) const
{
    unsigned int endPos = navigateToEndGlyph(pos);
    unsigned int cmpEndPos = cmpFont.navigateToEndGlyph(cmpPos);

    if (endPos - pos != cmpEndPos - cmpPos)
    {
        return false;
    }

    if (pos < endPos)
    {
        const PathDataStorage* const& data = Decoder.Data;

        while (pos < endPos)
        {
            unsigned char cmpByte = cmpFont.Decoder.Data->Pages[cmpPos >> 12][cmpPos & 0xFFF];
            if (data->Pages[pos >> 12][pos & 0xFFF] != cmpByte)
            {
                return false;
            }
            ++pos;
            ++cmpPos;
        }
    }

    return true;
}
}   // namespace f4m_1424269a0

// @f4 0x142426a80
// Scaleform::GFx::FontCompactor::LineTo   gfx_fontcompactor.cpp:249
namespace f4m_142426a90 {
// src: PC_PDB_2019 0x142426a90

extern "C" void Scaleform_ArrayPagedBase_allocatePage_2(void* array, uint64_t page);

namespace Scaleform
{

// Paged array of POD elements: PageSize elements per page, pages allocated on demand.
template <class T, int PageShift, int PageSize>
class ArrayPagedPOD
{
public:
    T& operator[](uint64_t index)
    {
        return pPages[index >> PageShift][index & (PageSize - 1)];
    }

    uint64_t GetSize() const { return Size; }

    T& Back() { return (*this)[Size - 1]; }

    void PushBack(const T& value)
    {
        uint64_t page = Size >> PageShift;
        if (page >= PageCount)
            Scaleform_ArrayPagedBase_allocatePage_2(this, page);
        pPages[page][Size & (PageSize - 1)] = value;
        Size++;
    }

private:
    void*    pAllocator;   // 0x00
    uint64_t Size;         // 0x08
    uint64_t PageCount;    // 0x10
    uint64_t Reserved;     // 0x18
    T**      pPages;       // 0x20
};

namespace GFx
{

struct VertexType
{
    short x;
    short y;
};

struct ContourType
{
    unsigned int DataStart;
    unsigned int DataSize;
};

class FontCompactor
{
public:
    void LineTo(short x, short y);

private:
    uint8_t Base[16];                                  // 0x00 RefCountBaseNTS state
    void*   Encoder;                                   // 0x10
    void*   Decoder;                                   // 0x18
    void*   ContourHash;                               // 0x20
    void*   GlyphHash;                                 // 0x28
    ArrayPagedPOD<VertexType, 6, 64>  TmpVertices;     // 0x30
    ArrayPagedPOD<ContourType, 6, 64> TmpContours;     // 0x58
};

// Appends the vertex of a line segment to the contour being built. A segment
// that repeats the previous vertex is dropped.
void FontCompactor::LineTo(short x, short y)
{
    VertexType v;
    if (TmpContours.Back().DataSize != 0)
    {
        v = TmpVertices.Back();
        if (x == (v.x >> 1) && y == v.y)
            return;
    }
    v.y = y;
    v.x = (short)(x * 2);
    TmpVertices.PushBack(v);
    TmpContours.Back().DataSize++;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142426a90

// @f4 0x142426b60
// Scaleform::GFx::FontCompactor::MoveTo   gfx_fontcompactor.cpp:232
namespace f4m_142426b70 {
// A deque of 64-element blocks: a block table and an element count.
template <class T>
struct BlockQueue {
    uint64_t unk00;
    size_t count;
    size_t blockCapacity;
    uint64_t unk18;
    T** blocks;
};

struct DrawRange {
    uint32_t start;
    uint32_t count;
};

struct DrawCommand {
    uint16_t offset;
    uint16_t value;
};

void Scaleform_ArrayPagedBase_allocatePage_3(BlockQueue<DrawRange>* queue, size_t block);
void Scaleform_ArrayPagedBase_allocatePage_2(BlockQueue<DrawCommand>* queue, size_t block);

inline void PushBack(BlockQueue<DrawRange>* queue, const DrawRange& item) {
    size_t block = queue->count >> 6;
    if (block >= queue->blockCapacity) {
        Scaleform_ArrayPagedBase_allocatePage_3(queue, block);
    }
    queue->blocks[block][queue->count & 0x3f] = item;
    ++queue->count;
}

inline void PushBack(BlockQueue<DrawCommand>* queue, const DrawCommand& item) {
    size_t block = queue->count >> 6;
    if (block >= queue->blockCapacity) {
        Scaleform_ArrayPagedBase_allocatePage_2(queue, block);
    }
    queue->blocks[block][queue->count & 0x3f] = item;
    ++queue->count;
}

struct DrawList {
    uint8_t unk00[0x30];
    BlockQueue<DrawCommand> commands;
    BlockQueue<DrawRange> ranges;
};

void GFx_FontCompactor_normalizeLastContour(DrawList* list);

// Starts a new range at the current command and appends the command (offset doubled).
void GFx_FontCompactor_MoveTo(DrawList* list, uint16_t offset, uint16_t value) {
    if (list->ranges.count) {
        GFx_FontCompactor_normalizeLastContour(list);
    }
    DrawRange range;
    range.start = static_cast<uint32_t>(list->commands.count);
    range.count = 1;
    PushBack(&list->ranges, range);
    DrawCommand command;
    command.offset = offset * 2;
    command.value = value;
    PushBack(&list->commands, command);
}
}   // namespace f4m_142426b70

// @f4 0x142426fe0
// Scaleform::GFx::FontCompactor::QuadTo   gfx_fontcompactor.cpp:268
namespace f4m_142426ff0 {
// src: PC_PDB_2019 0x142426ff0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    template <int Id>
    class AllocatorBaseGH
    {
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
    };

    template <class T>
    class ConstructorPagedPOD : public ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorPagedGH_POD : AllocatorBaseGH<Id>, ConstructorPagedPOD<T>
    {
    };

    // src: PDB 1.10.155 (base, members, PushBack, Back, acquireDataPtr, allocatePage)
    template <class T, int Shift, int PoolGrowth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        void PushBack(const T& value)
        {
            Allocation::Construct(acquireDataPtr(), value);
            ++Size;
        }

        T& Back()
        {
            unsigned __int64 last = Size - 1;
            return Pages[last >> Shift][last & ((1 << Shift) - 1)];
        }

    private:
        // the slot for the next element, adding a page when the last one is full
        T* acquireDataPtr()
        {
            unsigned __int64 page = Size >> Shift;
            if (page >= NumPages)
            {
                allocatePage(page);
            }
            return Pages[page] + (Size & ((1 << Shift) - 1));
        }

        void allocatePage(unsigned __int64 page);

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Shift, int PoolGrowth, int Id>
    class ArrayPagedPOD : public ArrayPagedBase<T, Shift, PoolGrowth, AllocatorPagedGH_POD<T, Id> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members used here; the reference-count base, encoder, decoder and hash sets as an offset gap)
        class FontCompactor
        {
        public:
            struct VertexType
            {
                short x;
                short y;
            };

            struct ContourType
            {
                unsigned int DataStart;
                unsigned int DataSize;
            };

            void LineTo(short x, short y);
            void QuadTo(short cx, short cy, short ax, short ay);

            uint8_t unknown000[0x30];
            ArrayPagedPOD<VertexType, 6, 64, 261> TmpVertices;
            ArrayPagedPOD<ContourType, 6, 64, 261> TmpContours;
        };

        void FontCompactor::QuadTo(short cx, short cy, short ax, short ay)
        {
            ContourType& contour = TmpContours.Back();
            VertexType v;
            if (contour.DataSize)
            {
                // a curve whose control point is almost on the chord from the last point is stored as a line
                v = TmpVertices.Back();
                v.x >>= 1;
                int cross = int(cx - ax) * int(ay - v.y) - int(cy - ay) * int(ax - v.x);
                if (cross < 0)
                    cross = -cross;
                if (cross <= 5)
                {
                    LineTo(ax, ay);
                    return;
                }
            }
            // curve points carry a set low bit in x
            v.x = (cx << 1) | 1;
            v.y = cy;
            TmpVertices.PushBack(v);
            v.x = (ax << 1) | 1;
            v.y = ay;
            TmpVertices.PushBack(v);
            TmpContours.Back().DataSize += 2;
        }
    }
}
}   // namespace f4m_142426ff0

// @f4 0x1424271e0
// Scaleform::GFx::FontCompactor::StartFont   gfx_fontcompactor.cpp:202
namespace f4m_1424271f0 {
// src: PC_PDB_2019 0x1424271f0
// Scaleform::GFx::FontCompactor::StartFont

// Callees (bound by address from the pack's symbol map).
extern "C" void GFx_PathDataEncoder_WriteSInt16fixlen(void* self, int v);              // WriteSInt16fixlen
extern "C" void GFx_PathDataEncoder_WriteUInt16fixlen(void* self, unsigned v);         // WriteUInt16fixlen
extern "C" void GFx_PathDataEncoder_WriteUInt32fixlen(void* self, unsigned v);         // WriteUInt32fixlen
extern "C" void Scaleform_ArrayPagedBase_allocatePage_4(void* self, unsigned long long nb); // allocatePage

extern "C" void* Scaleform_Memory_pGlobalHeap;  // global heap object

namespace Scaleform { namespace GFx {

// Paged byte container. Size/NumPages/MaxPages/Pages as the build lays them out.
struct Container {
    unsigned long long _prefix;    // 0x00
    unsigned long long Size;       // 0x08
    unsigned long long NumPages;   // 0x10
    unsigned long long MaxPages;   // 0x18
    void**             Pages;      // 0x20

    void PushBack(unsigned char v) {
        unsigned long long np = Size >> 12;
        if (np >= NumPages)
            Scaleform_ArrayPagedBase_allocatePage_4(this, np);
        ((unsigned char*)Pages[np])[Size & 0xFFF] = v;
        ++Size;
    }
};

struct PathDataEncoder {
    Container* Data;
};

class FontCompactor {
public:
    char            _base[16];          // 0x00 RefCountBaseNTS
    PathDataEncoder Encoder;            // 0x10
    PathDataEncoder Decoder;            // 0x18
    void*           ContourHash;        // 0x20
    void*           GlyphHash;          // 0x28
    char            TmpVertices[40];    // 0x30
    char            TmpContours[40];    // 0x58
    char            TmpContour[40];     // 0x80
    void*           GlyphCodes;         // 0xa8
    Container       GlyphInfoTable;     // 0xb0
    Container       KerningTable;       // 0xd8
    unsigned        FontMetricsPos;     // 0x100
    unsigned        FontNumGlyphs;      // 0x104
    unsigned        FontTotalGlyphBytes;// 0x108
    unsigned        FontStartGlyphs;    // 0x10c

    void StartFont(const char* name, unsigned flags, unsigned nominalSize,
                   int ascent, int descent, int leading);
};

void FontCompactor::StartFont(const char* name, unsigned flags, unsigned nominalSize,
                              int ascent, int descent, int leading)
{
    while (*name)
        Encoder.Data->PushBack((unsigned char)*name++);
    Encoder.Data->PushBack(0);
    FontMetricsPos = (unsigned)Encoder.Data->Size;
    GFx_PathDataEncoder_WriteUInt16fixlen(&Encoder, flags);
    GFx_PathDataEncoder_WriteUInt16fixlen(&Encoder, nominalSize);
    GFx_PathDataEncoder_WriteSInt16fixlen(&Encoder, ascent);
    GFx_PathDataEncoder_WriteSInt16fixlen(&Encoder, descent);
    GFx_PathDataEncoder_WriteSInt16fixlen(&Encoder, leading);
    FontNumGlyphs       = 0;
    FontTotalGlyphBytes = 0;
    FontStartGlyphs     = (unsigned)Encoder.Data->Size;
    GFx_PathDataEncoder_WriteUInt32fixlen(&Encoder, 0);
    GFx_PathDataEncoder_WriteUInt32fixlen(&Encoder, 0);

    // GlyphCodes.Clear()
    if (GlyphCodes) {
        for (unsigned long long i = 0, n = ((unsigned long long*)GlyphCodes)[1]; i <= n; ++i) {
            unsigned long long* e = (unsigned long long*)((char*)GlyphCodes + 16 + i * 24);
            if (*e != (unsigned long long)-2)
                *e = (unsigned long long)-2;
        }
        if (GlyphCodes) {
            void* heap = Scaleform_Memory_pGlobalHeap;
            void** vptr = *(void***)heap;
            ((void (*)(void*, void*))vptr[12])(heap, GlyphCodes);
        }
        GlyphCodes = 0;
    }
    GlyphInfoTable.Size = 0;
    KerningTable.Size   = 0;
}

}} // Scaleform::GFx
}   // namespace f4m_1424271f0

// @f4 0x1424273a0
// Scaleform::GFx::FontCompactor::StartGlyph   gfx_fontcompactor.cpp:225
namespace f4m_1424273b0 {
struct Object_1424273b0
{
    void GFx_FontCompactor_StartGlyph();

    uint8_t unk00[0x38];
    void* first; // 0x38
    uint8_t unk40[0x20];
    void* second; // 0x60
};

// Clears both pointers.
void Object_1424273b0::GFx_FontCompactor_StartGlyph()
{
    first = NULL;
    second = NULL;
}
}   // namespace f4m_1424273b0

// @f4 0x1424273b0
// Scaleform::GFx::FontCompactor::UpdateFlags   gfx_fontcompactor.cpp:581
namespace f4m_1424273c0 {
// src: reasoned (a buffer of 4 KB pages)
struct PagedData_1424273c0
{
    uint8_t   unk00[0x20];
    uint8_t** pages; // 0x20
};

// src: reasoned
struct PagedBuffer_1424273c0
{
    uint8_t& At(uint32_t offset) { return data->pages[offset >> 12][offset & 0xFFF]; }
    void     GFx_FontCompactor_UpdateFlags(int32_t value);

    uint8_t              unk00[0x10];
    PagedData_1424273c0* data;     // 0x10
    uint8_t              unk18[0xE8];
    uint32_t             position; // 0x100
};

// Writes a 16-bit value (little endian) at the current position, without moving it.
void PagedBuffer_1424273c0::GFx_FontCompactor_UpdateFlags(int32_t value)
{
    uint32_t p = position;
    At(p) = (uint8_t)value;
    At(p + 1) = (uint8_t)(value >> 8);
}
}   // namespace f4m_1424273c0

// @f4 0x142427410
// Scaleform::GFx::FontCompactor::UpdateMetrics   gfx_fontcompactor.cpp:587
namespace f4m_142427420 {
struct PagedBuffer_142427420 {
    char unk00[0x20];
    unsigned char** m_pages;
};

struct FontCompactor_142427420 {
    char unk00[0x10];
    PagedBuffer_142427420* m_buf;
    char unk18[0xe8];
    unsigned int m_pos;

    void WriteByte(unsigned int idx, unsigned char v) {
        m_buf->m_pages[idx >> 12][idx & 0xfff] = v;
    }

    void UpdateMetrics(int a1, int a2, int a3);
};

// src: PC_PDB_2019 0x142427420
void FontCompactor_142427420::UpdateMetrics(int a1, int a2, int a3) {
    unsigned int p = m_pos + 4;
    WriteByte(p, (unsigned char)a1);
    WriteByte(p + 1, (unsigned char)(a1 >> 8));
    unsigned int p2 = m_pos + 6;
    WriteByte(p2, (unsigned char)a2);
    WriteByte(p2 + 1, (unsigned char)(a2 >> 8));
    unsigned int p3 = m_pos + 8;
    WriteByte(p3, (unsigned char)a3);
    WriteByte(p3 + 1, (unsigned char)(a3 >> 8));
}
}   // namespace f4m_142427420

// @f4 0x142427580
// Scaleform::GFx::PathDataEncoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::UpdateUInt32fixlen   gfx_pathdatastorage.h:303
namespace f4m_142427590 {
void GFx_PathDataEncoder_UpdateUInt32fixlen(uint64_t arg1, uint32_t arg2, uint32_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x20);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + ((static_cast<uint64_t>(arg2) >> 12) * 8));
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>((arg2 & 0xfff)) + value3) = static_cast<uint8_t>(arg3);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x20);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + ((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint64_t>(arg2) + 0x1)) >> 12) * 8));
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(arg2) + 0x1) & 0xfff)) + value7) = static_cast<uint8_t>((arg3 >> 8));
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value9 + 0x20);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value10 + ((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint64_t>(arg2) + 0x2)) >> 12) * 8));
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(arg2) + 0x2) & 0xfff)) + value11) = static_cast<uint8_t>((arg3 >> 16));
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(value13 + 0x20);
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(value14 + ((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint64_t>(arg2) + 0x3)) >> 12) * 8));
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(arg2) + 0x3) & 0xfff)) + value15) = static_cast<uint8_t>((arg3 >> 0x18));
    return;
}
}   // namespace f4m_142427590

// @f4 0x142427640
// Scaleform::GFx::PathDataEncoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::WriteChar   gfx_pathdatastorage.h:173
namespace f4m_142427650 {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_4(void* self, uint64_t index);

struct Cls_142427650 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void GFx_PathDataEncoder_WriteChar(Cls_142427650* self, uint8_t value)
{
    Cls_142427650* obj = static_cast<Cls_142427650*>(self->unk00);
    uint64_t index = obj->unk08 >> 12;
    if (index >= obj->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_4(obj, index);
    }
    uint32_t offset = static_cast<uint32_t>(obj->unk08) & 0xFFF;
    uint8_t* block = static_cast<uint8_t*>(obj->unk20);
    uint8_t* slot = *reinterpret_cast<uint8_t**>(block + index * 8);
    slot[offset] = value;
    ++obj->unk08;
}
}   // namespace f4m_142427650

// @f4 0x1424276a0
// Scaleform::GFx::PathDataEncoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::WriteHLine   gfx_pathdatastorage.h:418
namespace f4m_1424276b0 {
// src: PC_PDB_2019 0x1424276b0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
    };

    template <class T>
    class ConstructorPagedPOD : public ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorPagedLH_POD : AllocatorBaseLH<Id>, ConstructorPagedPOD<T>
    {
    };

    // src: PDB 1.10.155 (base, members, PushBack, acquireDataPtr, allocatePage)
    template <class T, int Shift, int PoolGrowth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        void PushBack(const T& value)
        {
            Allocation::Construct(acquireDataPtr(), value);
            ++Size;
        }

    private:
        // the slot for the next element, adding a page when the last one is full
        T* acquireDataPtr()
        {
            unsigned __int64 page = Size >> Shift;
            if (page >= NumPages)
            {
                allocatePage(page);
            }
            return Pages[page] + (Size & ((1 << Shift) - 1));
        }

        void allocatePage(unsigned __int64 page);

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Shift, int PoolGrowth, int Id>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, Shift, PoolGrowth, AllocatorPagedLH_POD<T, Id> >
    {
    };

    namespace GFx
    {
        struct PathDataTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteHLine)
        template <>
        class PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > : public PathDataTypes
        {
        public:
            unsigned int WriteHLine(int x);

            ArrayPagedLH_POD<unsigned char, 12, 256, 261>* Data;
        };

        unsigned int PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::WriteHLine(int x)
        {
            // a signed 12-bit offset fits the two-byte form (edge type 0), otherwise the three-byte form (type 1)
            if (x >= -2048 && x <= 2047)
            {
                Data->PushBack((unsigned char)(x << 4));
                Data->PushBack((unsigned char)(x >> 4));
                return 2;
            }
            Data->PushBack((unsigned char)((x << 4) | 1));
            Data->PushBack((unsigned char)(x >> 4));
            Data->PushBack((unsigned char)(x >> 12));
            return 3;
        }
    }
}
}   // namespace f4m_1424276b0

// @f4 0x142427810
// Scaleform::GFx::PathDataEncoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::WriteLine   gfx_pathdatastorage.h:450
namespace f4m_142427820 {
struct PagedBytes;
void Scaleform_ArrayPagedBase_allocatePage_4(PagedBytes* bytes, size_t page);

struct PagedBytes {
    void* allocator;
    size_t size, pageCount, pageCapacity;
    uint8_t** pages;

    void Put(const uint8_t& byte) {
        size_t page = size >> 12;
        if (page >= pageCount)
            Scaleform_ArrayPagedBase_allocatePage_4(this, page);
        pages[page][size & 0xfff] = byte;
        ++size;
    }
};
struct EdgeEncoder { PagedBytes* output; };
// Write a straight edge using the smallest signed coordinate width that fits both deltas.
uint32_t GFx_PathDataEncoder_WriteLine(EdgeEncoder* encoder, int32_t dx, int32_t dy) {
    if (dx >= -32 && dx <= 31 && dy >= -32 && dy <= 31) {
        encoder->output->Put(uint8_t(4 | (uint8_t(dx) << 4)));
        encoder->output->Put(uint8_t(((dx >> 4) & 3) | (uint8_t(dy) << 2)));
        return 2;
    }
    if (dx >= -512 && dx <= 511 && dy >= -512 && dy <= 511) {
        encoder->output->Put(uint8_t(5 | (uint8_t(dx) << 4)));
        encoder->output->Put(uint8_t(((dx >> 4) & 63) | (uint8_t(dy) << 6)));
        encoder->output->Put(uint8_t(dy >> 2));
        return 3;
    }
    if (dx >= -8192 && dx <= 8191 && dy >= -8192 && dy <= 8191) {
        encoder->output->Put(uint8_t(6 | (uint8_t(dx) << 4)));
        encoder->output->Put(uint8_t(dx >> 4));
        encoder->output->Put(uint8_t(((dx >> 12) & 3) | (uint8_t(dy) << 2)));
        encoder->output->Put(uint8_t(dy >> 6));
        return 4;
    }
    encoder->output->Put(uint8_t(7 | (uint8_t(dx) << 4)));
    encoder->output->Put(uint8_t(dx >> 4));
    encoder->output->Put(uint8_t(((dx >> 12) & 63) | (uint8_t(dy) << 6)));
    encoder->output->Put(uint8_t(dy >> 2));
    encoder->output->Put(uint8_t(dy >> 10));
    return 5;
}
}   // namespace f4m_142427820

// @f4 0x142427c30
// Scaleform::GFx::PathDataEncoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::WriteQuad   gfx_pathdatastorage.h:485
namespace f4m_142427c40 {
namespace Scaleform {
    template <typename T, int SID>
    struct AllocatorPagedLH_POD {};

    template <typename T, int N, int M, typename Allocator>
    class ArrayPagedBase {
    public:
        enum {
            PageShift = N,
            PageSize = 1 << PageShift,
            PageMask = PageSize - 1
        };

        void* pHeap;
        size_t Size;
        size_t NumPages;
        size_t MaxPages;
        T** Pages;

    private:
        void allocatePage(size_t nb);

    public:
        __forceinline void PushBack(const T& val) {
            size_t nb = Size >> PageShift;
            if (nb >= NumPages) {
                allocatePage(nb);
            }
            Pages[nb][Size & PageMask] = val;
            ++Size;
        }
    };

    template <typename T, int N, int M, int SID>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, N, M, AllocatorPagedLH_POD<T, SID> > {};

    namespace GFx {
        template <typename Container>
        class PathDataEncoder {
        public:
            Container* Data;

            unsigned int WriteQuad(int cx, int cy, int ax, int ay);
        };
    }
}

// src: PC_PDB_2019 0x142427c40
template <>
unsigned int Scaleform::GFx::PathDataEncoder<Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::WriteQuad(
    int cx, int cy, int ax, int ay) {
    int minV = cx;
    int maxV = cx;
    if (cy < minV) minV = cy;
    if (cy > maxV) maxV = cy;
    if (ax < minV) minV = ax;
    if (ax > maxV) maxV = ax;
    if (ay < minV) minV = ay;
    if (ay > maxV) maxV = ay;

    if (minV >= -16 && maxV <= 15) {
        Data->PushBack(static_cast<uint8_t>((cx << 4) | 8));
        Data->PushBack(static_cast<uint8_t>(((((cx >> 4) & 1) | (cy << 1)) & 0x3f) | (ax << 6)));
        Data->PushBack(static_cast<uint8_t>(((ax >> 2) & 7) | (ay << 3)));
        return 3;
    }

    if (minV >= -64 && maxV <= 63) {
        Data->PushBack(static_cast<uint8_t>((cx << 4) | 9));
        Data->PushBack(static_cast<uint8_t>(((cx >> 4) & 7) | (cy << 3)));
        Data->PushBack(static_cast<uint8_t>(((cy >> 5) & 3) | (ax << 2)));
        Data->PushBack(static_cast<uint8_t>(((ax >> 6) & 1) | (ay << 1)));
        return 4;
    }

    if (minV >= -256 && maxV <= 255) {
        Data->PushBack(static_cast<uint8_t>((cx << 4) | 10));
        Data->PushBack(static_cast<uint8_t>(((cx >> 4) & 0x1f) | (cy << 5)));
        Data->PushBack(static_cast<uint8_t>(((cy >> 3) & 0x3f) | (ax << 6)));
        Data->PushBack(static_cast<uint8_t>(((ax >> 2) & 0x7f) | (ay << 7)));
        Data->PushBack(static_cast<uint8_t>(ay >> 1));
        return 5;
    }

    if (minV >= -1024 && maxV <= 1023) {
        Data->PushBack(static_cast<uint8_t>((cx << 4) | 11));
        Data->PushBack(static_cast<uint8_t>(((cx >> 4) & 0x7f) | (cy << 7)));
        Data->PushBack(static_cast<uint8_t>(cy >> 1));
        Data->PushBack(static_cast<uint8_t>(((cy >> 9) & 3) | (ax << 2)));
        Data->PushBack(static_cast<uint8_t>(((ax >> 6) & 0x1f) | (ay << 5)));
        Data->PushBack(static_cast<uint8_t>(ay >> 3));
        return 6;
    }

    if (minV >= -4096 && maxV <= 4095) {
        Data->PushBack(static_cast<uint8_t>((cx << 4) | 12));
        Data->PushBack(static_cast<uint8_t>(cx >> 4));
        Data->PushBack(static_cast<uint8_t>(((cx >> 12) & 1) | (cy << 1)));
        Data->PushBack(static_cast<uint8_t>(((cy >> 7) & 0x3f) | (ax << 6)));
        Data->PushBack(static_cast<uint8_t>(ax >> 2));
        Data->PushBack(static_cast<uint8_t>(((ax >> 10) & 7) | (ay << 3)));
        Data->PushBack(static_cast<uint8_t>(ay >> 5));
        return 7;
    }

    if (minV >= -16384 && maxV <= 16383) {
        Data->PushBack(static_cast<uint8_t>((cx << 4) | 13));
        Data->PushBack(static_cast<uint8_t>(cx >> 4));
        Data->PushBack(static_cast<uint8_t>(((cx >> 12) & 7) | (cy << 3)));
        Data->PushBack(static_cast<uint8_t>(cy >> 5));
        Data->PushBack(static_cast<uint8_t>(((cy >> 13) & 3) | (ax << 2)));
        Data->PushBack(static_cast<uint8_t>(ax >> 6));
        Data->PushBack(static_cast<uint8_t>(((ax >> 14) & 1) | (ay << 1)));
        Data->PushBack(static_cast<uint8_t>(ay >> 7));
        return 8;
    }

    if (minV >= -65536 && maxV <= 65535) {
        Data->PushBack(static_cast<uint8_t>((cx << 4) | 14));
        Data->PushBack(static_cast<uint8_t>(cx >> 4));
        Data->PushBack(static_cast<uint8_t>(((cx >> 12) & 0x1f) | (cy << 5)));
        Data->PushBack(static_cast<uint8_t>(cy >> 3));
        Data->PushBack(static_cast<uint8_t>(((cy >> 11) & 0x3f) | (ax << 6)));
        Data->PushBack(static_cast<uint8_t>(ax >> 2));
        Data->PushBack(static_cast<uint8_t>(((ax >> 10) & 0x7f) | (ay << 7)));
        Data->PushBack(static_cast<uint8_t>(ay >> 1));
        Data->PushBack(static_cast<uint8_t>(ay >> 9));
        return 9;
    }

    Data->PushBack(static_cast<uint8_t>((cx << 4) | 15));
    Data->PushBack(static_cast<uint8_t>(cx >> 4));
    Data->PushBack(static_cast<uint8_t>(((cx >> 12) & 0x7f) | (cy << 7)));
    Data->PushBack(static_cast<uint8_t>(cy >> 1));
    Data->PushBack(static_cast<uint8_t>(cy >> 9));
    Data->PushBack(static_cast<uint8_t>(((cy >> 17) & 3) | (ax << 2)));
    Data->PushBack(static_cast<uint8_t>(ax >> 6));
    Data->PushBack(static_cast<uint8_t>(((ax >> 14) & 0x1f) | (ay << 5)));
    Data->PushBack(static_cast<uint8_t>(ay >> 3));
    Data->PushBack(static_cast<uint8_t>(ay >> 11));
    return 10;
}
}   // namespace f4m_142427c40

// @f4 0x142428a80
// Scaleform::GFx::PathDataEncoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::WriteSInt15   gfx_pathdatastorage.h:345
namespace f4m_142428a90 {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_4(void* data, uint64_t pageIndex);

namespace Scaleform
{
    template<class T, int A, int B, int C> class ArrayPagedLH_POD
    {
    public:
        uint64_t unk00;
        uint64_t Size;
        uint64_t NumPages;
        uint64_t unk18;
        T** Pages;
    };

    namespace GFx
    {
        template<class DataType> class PathDataEncoder
        {
        public:
            DataType* Data;
            unsigned int WriteSInt15(int v);
        };
    }
}

typedef Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> PagedBytes;

unsigned int Scaleform::GFx::PathDataEncoder<PagedBytes>::WriteSInt15(int v)  // src: PC_PDB_2019 0x142428a90
{
    PagedBytes* data = this->Data;
    unsigned int result;

    if ((unsigned int)(v + 64) <= 0x7F)
    {
        uint64_t pageIndex = data->Size >> 12;
        unsigned char encoded = (unsigned char)(v << 1);
        if (pageIndex >= data->NumPages)
            Scaleform_ArrayPagedBase_allocatePage_4(data, pageIndex);
        data->Pages[pageIndex][data->Size & 0xFFF] = encoded;
        result = 1;
    }
    else
    {
        uint64_t pageIndex = data->Size >> 12;
        unsigned char first = (unsigned char)((v << 1) | 1);
        if (pageIndex >= data->NumPages)
            Scaleform_ArrayPagedBase_allocatePage_4(data, pageIndex);
        data->Pages[pageIndex][data->Size & 0xFFF] = first;
        int second = v >> 7;
        ++data->Size;

        data = this->Data;
        uint64_t nextIndex = data->Size >> 12;
        if (nextIndex >= data->NumPages)
            Scaleform_ArrayPagedBase_allocatePage_4(data, nextIndex);
        data->Pages[nextIndex][data->Size & 0xFFF] = (unsigned char)second;
        result = 2;
    }
    ++data->Size;
    return result;
}
}   // namespace f4m_142428a90

// @f4 0x142428b70
// Scaleform::GFx::PathDataEncoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::WriteSInt16fixlen   gfx_pathdatastorage.h:277
namespace f4m_142428b80 {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_4(void* self, uint64_t index);

struct Cls_142428b80 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[8];
    void** unk20;
};

extern "C" void GFx_PathDataEncoder_WriteSInt16fixlen(Cls_142428b80** self, uint32_t value)
{
    Cls_142428b80* b = *self;
    uint64_t idx = b->unk08 >> 0xc;
    if (idx >= b->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_4(b, idx);
    }
    uint32_t ecx = static_cast<uint32_t>(b->unk08) & 0xfff;
    uint8_t* rax = static_cast<uint8_t*>(b->unk20[idx]);
    rax[ecx] = static_cast<uint8_t>(value);
    ++b->unk08;

    Cls_142428b80* b2 = *self;
    uint64_t idx2 = b2->unk08 >> 0xc;
    int32_t shifted = static_cast<int32_t>(value) >> 8;
    if (idx2 >= b2->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_4(b2, idx2);
    }
    uint32_t ecx2 = static_cast<uint32_t>(b2->unk08) & 0xfff;
    uint8_t* rax2 = static_cast<uint8_t*>(b2->unk20[idx2]);
    rax2[ecx2] = static_cast<uint8_t>(shifted);
    ++b2->unk08;
}
}   // namespace f4m_142428b80

// @f4 0x142428c10
// Scaleform::GFx::PathDataEncoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::WriteUInt15   gfx_pathdatastorage.h:331
namespace f4m_142428c20 {
struct ArrayPagedBytes  // src: PDB 1.10.155
{
    void* pAllocator;
    unsigned __int64 Size;
    unsigned __int64 NumPages;
    unsigned __int64 MaxPages;
    unsigned char** Pages;
};

struct PathDataEncoder  // src: PDB 1.10.155
{
    ArrayPagedBytes* Data;
};

void Scaleform_ArrayPagedBase_allocatePage_4(ArrayPagedBytes* pages, unsigned __int64 pageIndex);

unsigned __int64 GFx_PathDataEncoder_WriteUInt15(PathDataEncoder* encoder, unsigned int v)
{
    ArrayPagedBytes* data = encoder->Data;
    unsigned __int64 written;
    if (v <= 0x7F)
    {
        unsigned __int64 page = data->Size >> 12;
        unsigned char value = (unsigned char)(2 * v);
        if (page >= data->NumPages)
            Scaleform_ArrayPagedBase_allocatePage_4(data, page);
        data->Pages[page][data->Size & 0xFFF] = value;
        written = 1;
    }
    else
    {
        unsigned __int64 page = data->Size >> 12;
        unsigned char low = (unsigned char)((2 * v) | 1);
        if (page >= data->NumPages)
            Scaleform_ArrayPagedBase_allocatePage_4(data, page);
        unsigned int high = v >> 7;
        data->Pages[page][data->Size & 0xFFF] = low;
        ++data->Size;
        data = encoder->Data;
        unsigned __int64 page2 = encoder->Data->Size >> 12;
        if (page2 >= encoder->Data->NumPages)
            Scaleform_ArrayPagedBase_allocatePage_4(encoder->Data, encoder->Data->Size >> 12);
        data->Pages[page2][data->Size & 0xFFF] = (unsigned char)high;
        written = 2;
    }
    ++data->Size;
    return written;
}
}   // namespace f4m_142428c20

// @f4 0x142428d00
// Scaleform::GFx::PathDataEncoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::WriteUInt16fixlen   gfx_pathdatastorage.h:259
namespace f4m_142428d10 {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_4(void* self, uint64_t index);

struct Cls_142428d10 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[8];
    uint8_t** unk20;
};

extern "C" void GFx_PathDataEncoder_WriteUInt16fixlen(Cls_142428d10** self, uint32_t value)
{
    Cls_142428d10* b = *self;
    uint64_t idx = b->unk08 >> 0xc;
    if (idx >= b->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_4(b, idx);
    }
    uint32_t off = static_cast<uint32_t>(b->unk08) & 0xfff;
    b->unk20[idx][off] = static_cast<uint8_t>(value);
    ++b->unk08;

    Cls_142428d10* b2 = *self;
    uint64_t idx2 = b2->unk08 >> 0xc;
    uint32_t v = value >> 8;
    if (idx2 >= b2->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_4(b2, idx2);
    }
    uint32_t off2 = static_cast<uint32_t>(b2->unk08) & 0xfff;
    b2->unk20[idx2][off2] = static_cast<uint8_t>(v);
    ++b2->unk08;
}
}   // namespace f4m_142428d10

// @f4 0x142428da0
// Scaleform::GFx::PathDataEncoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::WriteUInt30   gfx_pathdatastorage.h:359
namespace f4m_142428db0 {
namespace Scaleform
{
typedef size_t UPInt;
typedef uint8_t UInt8;

template <int SID>
class AllocatorBaseLH
{
public:
    enum { StatId = SID };
};

template <class T>
class ConstructorPOD
{
public:
    static void Construct(void* p, const T& source) { *(T*)p = source; }
};

template <class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
};

template <class T, int SID>
struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T>
{
};

template <class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    enum PageConsts
    {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    void PushBack(const T& v)
    {
        UPInt pageIdx = Size >> PageShift;
        if (pageIdx >= NumPages)
            allocatePage(pageIdx);
        Allocator::Construct(Pages[pageIdx] + (Size & PageMask), v);
        ++Size;
    }

private:
    void allocatePage(UPInt nb);

    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

template <class T, int PageSh, int PtrPoolInc, int SID>
class ArrayPagedLH_POD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};

namespace GFx
{
template <class ContainerType>
class PathDataEncoder
{
public:
    PathDataEncoder(ContainerType& data) : Data(data) {}

    unsigned WriteUInt30(unsigned v);

private:
    ContainerType& Data;
};

// src: PC_PDB_2019 0x142428db0
template <class ContainerType>
unsigned PathDataEncoder<ContainerType>::WriteUInt30(unsigned v)
{
    if (v <= 0x3F) {
        Data.PushBack(UInt8(v << 2));
        return 1;
    }
    if (v <= 0x3FFF) {
        Data.PushBack(UInt8((v << 2) | 1));
        Data.PushBack(UInt8(v >> 6));
        return 2;
    }
    if (v <= 0x3FFFFF) {
        Data.PushBack(UInt8((v << 2) | 2));
        Data.PushBack(UInt8(v >> 6));
        Data.PushBack(UInt8(v >> 14));
        return 3;
    }
    Data.PushBack(UInt8((v << 2) | 3));
    Data.PushBack(UInt8(v >> 6));
    Data.PushBack(UInt8(v >> 14));
    Data.PushBack(UInt8(v >> 22));
    return 4;
}

template unsigned PathDataEncoder<ArrayPagedLH_POD<UInt8, 12, 256, 261> >::WriteUInt30(unsigned);

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142428db0

// @f4 0x142429040
// Scaleform::GFx::PathDataEncoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::WriteUInt32fixlen   gfx_pathdatastorage.h:267
namespace f4m_142429050 {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_4(void* self, uint64_t index);

struct Cls_142429050 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[8];
    void** unk20;
};

extern "C" void GFx_PathDataEncoder_WriteUInt32fixlen(Cls_142429050** self, uint32_t value)
{
    Cls_142429050* obj = *self;
    uint64_t idx = obj->unk08 >> 12;
    if (idx >= obj->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_4(obj, idx);
    }
    uint32_t off = static_cast<uint32_t>(obj->unk08) & 0xfff;
    uint8_t* base = static_cast<uint8_t*>(obj->unk20[idx]);
    base[off] = static_cast<uint8_t>(value);
    ++obj->unk08;

    uint32_t v = value >> 8;
    obj = *self;
    idx = obj->unk08 >> 12;
    if (idx >= obj->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_4(obj, idx);
    }
    off = static_cast<uint32_t>(obj->unk08) & 0xfff;
    base = static_cast<uint8_t*>(obj->unk20[idx]);
    base[off] = static_cast<uint8_t>(v);
    ++obj->unk08;

    v = value >> 16;
    obj = *self;
    idx = obj->unk08 >> 12;
    if (idx >= obj->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_4(obj, idx);
    }
    off = static_cast<uint32_t>(obj->unk08) & 0xfff;
    base = static_cast<uint8_t*>(obj->unk20[idx]);
    base[off] = static_cast<uint8_t>(v);
    ++obj->unk08;

    v = value >> 24;
    obj = *self;
    idx = obj->unk08 >> 12;
    if (idx >= obj->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_4(obj, idx);
    }
    off = static_cast<uint32_t>(obj->unk08) & 0xfff;
    base = static_cast<uint8_t*>(obj->unk20[idx]);
    base[off] = static_cast<uint8_t>(v);
    ++obj->unk08;
}
}   // namespace f4m_142429050

// @f4 0x142429160
// Scaleform::GFx::PathDataEncoder<Scaleform::ArrayPagedLH_POD<unsigned char,12,256,261> >::WriteVLine   gfx_pathdatastorage.h:434
namespace f4m_142429170 {
// src: PC_PDB_2019 0x142429170 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
    };

    template <class T>
    class ConstructorPagedPOD : public ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorPagedLH_POD : AllocatorBaseLH<Id>, ConstructorPagedPOD<T>
    {
    };

    // src: PDB 1.10.155 (base, members, PushBack, acquireDataPtr, allocatePage)
    template <class T, int Shift, int PoolGrowth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        void PushBack(const T& value)
        {
            Allocation::Construct(acquireDataPtr(), value);
            ++Size;
        }

    private:
        // the slot for the next element, adding a page when the last one is full
        T* acquireDataPtr()
        {
            unsigned __int64 page = Size >> Shift;
            if (page >= NumPages)
            {
                allocatePage(page);
            }
            return Pages[page] + (Size & ((1 << Shift) - 1));
        }

        void allocatePage(unsigned __int64 page);

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Shift, int PoolGrowth, int Id>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, Shift, PoolGrowth, AllocatorPagedLH_POD<T, Id> >
    {
    };

    namespace GFx
    {
        struct PathDataTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteVLine)
        template <>
        class PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > : public PathDataTypes
        {
        public:
            unsigned int WriteVLine(int y);

            ArrayPagedLH_POD<unsigned char, 12, 256, 261>* Data;
        };

        unsigned int PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::WriteVLine(int y)
        {
            // a signed 12-bit offset fits the two-byte form (edge type 2), otherwise the three-byte form (type 3)
            if (y >= -2048 && y <= 2047)
            {
                Data->PushBack((unsigned char)((y << 4) | 2));
                Data->PushBack((unsigned char)(y >> 4));
                return 2;
            }
            Data->PushBack((unsigned char)((y << 4) | 3));
            Data->PushBack((unsigned char)(y >> 4));
            Data->PushBack((unsigned char)(y >> 12));
            return 3;
        }
    }
}
}   // namespace f4m_142429170

// @f4 0x1424296f0
// Scaleform::GFx::FontCompactor::cmpKerningPairs   gfx_fontcompactor.h:602
namespace f4m_142429700 {
namespace Scaleform { namespace GFx {

class FontCompactor
{
public:
    struct KerningPairType
    {
        uint16_t char1;
        uint16_t char2;
        int16_t adjustment;
    };
};

// src: reasoned name (the order in which FontCompactor::EndFont sorts the kerning pairs)
bool KerningPairLess(const FontCompactor::KerningPairType& a, const FontCompactor::KerningPairType& b)
{
    if (a.char1 != b.char1)
        return a.char1 < b.char1;
    return a.char2 < b.char2;
}

} }
}   // namespace f4m_142429700

// @f4 0x142429710
// Scaleform::GFx::FontCompactor::computeBounds   gfx_fontcompactor.cpp:149
namespace f4m_142429720 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontCompactor.cpp, FontCompactor::computeBounds
// src: PC_PDB_2019 0x142429720

extern "C" float floorf(float);

namespace Scaleform {
typedef size_t UPInt;
typedef short SInt16;

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e { PageShift = PageSh, PageSize = 1 << PageShift, PageMask = PageSize - 1 };
    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
private:
    void*       pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

namespace Render { namespace Math2D {
typedef float CoordType;
inline void PointOnQuadCurve(CoordType x1, CoordType y1,
                             CoordType x2, CoordType y2,
                             CoordType x3, CoordType y3,
                             CoordType t,
                             CoordType* x, CoordType* y)
{
    CoordType x12  = x1  + t*(x2  - x1);
    CoordType y12  = y1  + t*(y2  - y1);
    CoordType x23  = x2  + t*(x3  - x2);
    CoordType y23  = y2  + t*(y3  - y2);
                *x = x12 + t*(x23 - x12);
                *y = y12 + t*(y23 - y12);
}
inline CoordType QuadCurveExtremum(CoordType x1, CoordType x2, CoordType x3)
{
    CoordType dx = 2 * x2 - x1 - x3;
    return (dx == 0) ? -1 : (x2 - x1) / dx;
}
}}

namespace GFx {

class FontCompactor
{
public:
    void computeBounds(int* x1, int* y1, int* x2, int* y2) const;
private:
    struct VertexType { SInt16 x, y; };
    struct ContourType { unsigned DataStart; unsigned DataSize; };
    static inline void extendBounds(int* x1, int* y1, int* x2, int* y2, int x, int y);

    char pad0[48];
    ArrayPaged<VertexType, 6, 64>  TmpVertices;
    ArrayPaged<ContourType, 6, 64> TmpContours;
    ArrayPaged<VertexType, 6, 64>  TmpContour;
    char pad1[144];
};

inline void FontCompactor::extendBounds(int* x1, int* y1, int* x2, int* y2,
                                        int x, int y)
{
    if (x < *x1) *x1 = x;
    if (y < *y1) *y1 = y;
    if (x > *x2) *x2 = x;
    if (y > *y2) *y2 = y;
}

void FontCompactor::computeBounds(int* x1, int* y1, int* x2, int* y2) const
{
    *x1 =  16383;
    *y1 =  16383;
    *x2 = -16383;
    *y2 = -16383;

    unsigned i, j;
    for (i = 0; i < TmpContours.GetSize(); ++i)
    {
        const ContourType& c = TmpContours[i];
        VertexType v1 = TmpVertices[c.DataStart];
        v1.x >>= 1;
        extendBounds(x1, y1, x2, y2, v1.x, v1.y);
        for (j = 1; j < c.DataSize; ++j)
        {
            const VertexType& v2 = TmpVertices[c.DataStart + j];
            if(v2.x & 1)
            {
                const VertexType& v3 = TmpVertices[++j + c.DataStart];

                float t, x, y;
                t = Render::Math2D::QuadCurveExtremum(float(v1.x), float(v2.x >> 1), float(v3.x >> 1));
                if (t > 0 && t < 1)
                {
                    Render::Math2D::PointOnQuadCurve(float(v1.x),      float(v1.y),
                                                  float(v2.x >> 1), float(v2.y),
                                                  float(v3.x >> 1), float(v3.y),
                                                  t, &x, &y);
                    extendBounds(x1, y1, x2, y2, int(floorf(x) + 0.5f), int(floorf(y) + 0.5f));
                }
                t = Render::Math2D::QuadCurveExtremum(float(v1.y), float(v2.y), float(v3.y));
                if (t > 0 && t < 1)
                {
                    Render::Math2D::PointOnQuadCurve(float(v1.x),      float(v1.y),
                                                  float(v2.x >> 1), float(v2.y),
                                                  float(v3.x >> 1), float(v3.y),
                                                  t, &x, &y);
                    extendBounds(x1, y1, x2, y2, int(floorf(x) + 0.5f), int(floorf(y) + 0.5f));
                }
                v1 = v3;
            }
            else
                v1 = v2;

            v1.x >>= 1;
            extendBounds(x1, y1, x2, y2, v1.x, v1.y);
        }
    }
}
}}
}   // namespace f4m_142429720

// @f4 0x142429e40
// Scaleform::GFx::FontCompactor::normalizeLastContour   gfx_fontcompactor.cpp:53
namespace f4m_142429e50 {
namespace Scaleform {
namespace Render {

struct AllocInfo {
    uint32_t StatId;
    explicit AllocInfo(uint32_t statId) : StatId(statId) {}
};

class MemoryHeap {
public:
    virtual void vfunc0() = 0;
    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual void vfunc5() = 0;
    virtual void vfunc6() = 0;
    virtual void vfunc7() = 0;
    virtual void vfunc8() = 0;
    virtual void vfunc9() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
    virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
};

struct PackedVertex {
    int16_t x;
    int16_t y;

    bool operator==(const PackedVertex& other) const {
        return x == other.x && y == other.y;
    }
};

struct PackedContour {
    uint32_t StartVertex;
    uint32_t NumVertices;
};

template <class T>
struct PagedArray64;

}  // namespace Render
}  // namespace Scaleform

extern Scaleform::Render::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void Scaleform_ArrayPagedBase_allocatePage_2(Scaleform::Render::PagedArray64<Scaleform::Render::PackedVertex>* arr, size_t pageIdx);

namespace Scaleform {
namespace Render {

// Paged array with 64 elements per page (PageShift = 6) and pointer-pool growth of 64 pages.
template <class T>
struct PagedArray64 {
    void* Allocator;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;

    const T& operator[](size_t i) const {
        return Pages[i >> 6][i & 0x3f];
    }

    T& operator[](size_t i) {
        return Pages[i >> 6][i & 0x3f];
    }

    const T& Last() const {
        return (*this)[Size - 1];
    }

    T& Last() {
        return (*this)[Size - 1];
    }

    void CutAt(size_t size) {
        if (size < Size) {
            Size = size;
        }
    }

    void PopBack() {
        if (Size) {
            --Size;
        }
    }

    void Clear() {
        Size = 0;
    }

    void WriteAtEnd(size_t pageIdx, const T& val) {
        Pages[pageIdx][Size & 0x3f] = val;
        ++Size;
    }

    void PushBack(const T& val) {
        size_t pageIdx = Size >> 6;
        if (pageIdx >= NumPages) {
            Scaleform_ArrayPagedBase_allocatePage_2(this, pageIdx);
        }
        WriteAtEnd(pageIdx, val);
    }

    // Inlined page allocation used when appending normalized vertices back into the contour buffer.
    void AllocPageInline(size_t pageIdx) {
        if (pageIdx >= MaxPages) {
            if (Pages) {
                Pages = (T**)Scaleform_Memory_pGlobalHeap->Realloc(Pages, (MaxPages + 64) * sizeof(T*));
            } else {
                AllocInfo info(0x105);
                Pages = (T**)Scaleform_Memory_pGlobalHeap->Alloc(64 * sizeof(T*), &info);
            }
            MaxPages += 64;
        }
        AllocInfo info(0x105);
        Pages[pageIdx] = (T*)Scaleform_Memory_pGlobalHeap->Alloc(64 * sizeof(T), &info);
        ++NumPages;
    }

    void PushBackDirect(const T& val) {
        size_t pageIdx = Size >> 6;
        if (pageIdx >= NumPages) {
            AllocPageInline(pageIdx);
        }
        WriteAtEnd(pageIdx, val);
    }
};

class ShapePathPacker {
public:
    size_t unk00;
    size_t unk08;
    size_t unk10;
    size_t unk18;
    size_t unk20;
    size_t unk28;
    PagedArray64<PackedVertex> Vertices;
    PagedArray64<PackedContour> Contours;
    PagedArray64<PackedVertex> TempVertices;

    void CloseLastContour();
};

// Close and normalize the current contour: drop a duplicate closing vertex, discard contours
// with fewer than 3 vertices, or rotate so the contour begins at its lexicographically minimum vertex.
void ShapePathPacker::CloseLastContour() {  // src: reasoned
    PackedVertex v;
    PackedContour& contour = Contours.Last();
    PackedVertex lastVertex = Vertices.Last();
    if ((lastVertex.x & 1) == 0) {
        v = Vertices[contour.StartVertex];
        if (v == lastVertex) {
            --contour.NumVertices;
            Vertices.PopBack();
        }
    }

    if (contour.NumVertices < 3) {
        Vertices.CutAt(contour.StartVertex);
        Contours.PopBack();
        return;
    }

    int minX = Vertices[contour.StartVertex].x >> 1;
    int minY = Vertices[contour.StartVertex].y;
    uint32_t minIdx = 0;

    for (uint32_t i = 1; i < contour.NumVertices; ++i) {
        v = Vertices[contour.StartVertex + i];
        if (v.x & 1) {
            ++i;
            continue;
        }
        if (v.y < minY) {
            minY = v.y;
            minIdx = i;
        } else if (v.y == minY) {
            if ((v.x >> 1) < minX) {
                minX = v.x;
                minIdx = i;
            }
        }
    }

    if (minIdx == 0) {
        return;
    }

    TempVertices.Clear();
    v = Vertices[contour.StartVertex + minIdx];
    v.x &= ~1;
    TempVertices.PushBack(v);

    uint32_t pos = minIdx;
    for (uint32_t i = 1; i < contour.NumVertices; ++i) {
        ++pos;
        v = Vertices[contour.StartVertex + (pos % contour.NumVertices)];
        if (v.x & 1) {
            ++i;
            ++pos;
            PackedVertex vNext = Vertices[contour.StartVertex + (pos % contour.NumVertices)];
            TempVertices.PushBack(v);
            TempVertices.PushBack(vNext);
        } else {
            if ((TempVertices.Last().x >> 1) != (v.x >> 1) || v.y != TempVertices.Last().y) {
                TempVertices.PushBack(v);
            }
        }
    }

    Vertices.CutAt(contour.StartVertex);
    for (uint32_t i = 0; i < TempVertices.Size; ++i) {
        Vertices.PushBackDirect(TempVertices[i]);
    }
    contour.NumVertices = (uint32_t)TempVertices.Size;
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142429e50

// @f4 0x14242a2b0
// Scaleform::HashSetBase<unsigned short,Scaleform::FixedSizeHash<unsigned short>,Scaleform::FixedSizeHash<unsigned short>,Scaleform::AllocatorGH<unsigned short,2>,Scaleform::HashsetCachedEntry<unsigned    sf_hash.h:829
namespace f4m_14242a2c0 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

typedef uint16_t ValT;
typedef FixedSizeHash<uint16_t> HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x14242a2c0
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    TargetHashSet newHash;
    {
        AllocInfo info;
        info.StatId = 2;
        newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    }
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_14242a2c0

// @f4 0x14242a400
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::GFx::FontCompactor::ContourKeyType,Scaleform::AllocatorGH<Scaleform::GFx::   sf_hash.h:829
namespace f4m_14242a410 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

namespace GFx {
class FontCompactor {
public:
    struct ContourKeyType {
        uint64_t unk00;
        uint32_t HashValue;
        uint32_t unk0c;
        __forceinline uint64_t operator()(const ContourKeyType& data) const {
            return data.HashValue;
        }
    };
};
}

typedef GFx::FontCompactor::ContourKeyType ValT;
typedef HashsetCachedEntry<ValT, ValT> EntryT;
typedef HashSetBase<ValT, ValT, ValT, AllocatorGH<ValT, 0x105>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x14242a410
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 0x105;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_14242a410

// @f4 0x14242a530
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::AllocatorGH<Scaleform::GFx::FontCo   sf_hash.h:829
namespace f4m_14242a540 {
struct AllocInfo_14242a540
{
    uint32_t statId;
    AllocInfo_14242a540(uint32_t id) : statId(id) {}
};

class MemoryHeap_14242a540
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void* Alloc(uint64_t size, const AllocInfo_14242a540* info);    // +0x50
    virtual void v0b();
    virtual void Free(void* p);                                            // +0x60
};

extern MemoryHeap_14242a540* Scaleform_Memory_pGlobalHeap;

struct Value_14242a540
{
    void* key;
    uint32_t hash;
};

struct Entry_14242a540
{
    int64_t nextInChain;        // 0x00
    uint64_t pad08;             // 0x08
    Value_14242a540 value;      // 0x10

    bool IsEmpty() const { return nextInChain == -2; }
    void Clear() { nextInChain = -2; }
};

struct Table_14242a540
{
    uint64_t entryCount;        // 0x00
    uint64_t sizeMask;          // 0x08
};

uint64_t Scaleform_Alg_UpperBit(uint64_t value);

struct HashSet_14242a540
{
    Table_14242a540* table;

    HashSet_14242a540() : table(0) {}

    Entry_14242a540& E(uint64_t index)
    {
        return ((Entry_14242a540*)(table + 1))[index];
    }

    void Scaleform_HashSetBase_Clear_3();
    void Scaleform_HashSetBase_add_2(void* heap, const Value_14242a540& value, uint64_t hash);
    void Scaleform_HashSetBase_setRawCapacity_2(void* heap, uint64_t newSize);
    void Add(void* heap, const Value_14242a540& value)
    {
        uint64_t hash = value.hash;
        Scaleform_HashSetBase_add_2(heap, value, hash);
    }
};

void HashSet_14242a540::Scaleform_HashSetBase_setRawCapacity_2(void* heap, uint64_t newSize)
{
    if (newSize == 0)
    {
        Scaleform_HashSetBase_Clear_3();
        return;
    }
    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = (int)Scaleform_Alg_UpperBit(newSize - 1) + 1;
        newSize = (uint64_t)1 << bits;
    }

    HashSet_14242a540 newHash;
    AllocInfo_14242a540 info(0x105);
    newHash.table = (Table_14242a540*)Scaleform_Memory_pGlobalHeap->Alloc(sizeof(Table_14242a540) + sizeof(Entry_14242a540) * newSize, &info);
    newHash.table->entryCount = 0;
    newHash.table->sizeMask = newSize - 1;
    for (uint64_t i = 0; i < newSize; ++i)
        newHash.E(i).nextInChain = -2;

    if (table)
    {
        for (uint64_t i = 0, n = table->sizeMask; i <= n; ++i)
        {
            Entry_14242a540* e = &E(i);
            if (!e->IsEmpty())
            {
                newHash.Add(heap, e->value);
                e->Clear();
            }
        }
        if (table)
            Scaleform_Memory_pGlobalHeap->Free(table);
    }
    table = newHash.table;
    newHash.table = 0;
}
}   // namespace f4m_14242a540
