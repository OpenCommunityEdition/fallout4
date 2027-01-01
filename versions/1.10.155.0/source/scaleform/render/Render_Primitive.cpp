#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <stddef.h>
#include <intrin.h>
#include <type_traits>
#include <string.h>

// @f4 0x142329500
// Scaleform::HashSet<Scaleform::Render::GradientImage *,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Gradie   sf_hash.h:933
namespace f4m_142329510 {
uint64_t Render_GradientData_GetHashValue(uint64_t, float);
uint64_t Scaleform_HashSetBase_add(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_HashSet_Add(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x30);
    const float value3 = *reinterpret_cast<const float*>(value1 + 0x40);
    const uint64_t callResult1 = Render_GradientData_GetHashValue(value2, value3);
    return Scaleform_HashSetBase_add(arg1, arg1, arg2, callResult1);
}
}   // namespace f4m_142329510

// @f4 0x142329540
// Scaleform::HashSetBase<Scaleform::Render::GradientImage *,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Gr   sf_hash.h:283
namespace f4m_142329550 {
uint64_t Render_GradientData_GetHashValue(uint64_t, float);
uint64_t Scaleform_HashSetBase_add(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_HashSetBase_Add(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x30);
    const float value3 = *reinterpret_cast<const float*>(value1 + 0x40);
    const uint64_t callResult1 = Render_GradientData_GetHashValue(value2, value3);
    return Scaleform_HashSetBase_add(arg1, arg2, arg3, callResult1);
}
}   // namespace f4m_142329550

// @f4 0x142329640
// Scaleform::HashSetBase<Scaleform::Render::GradientImage *,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Gr   sf_hash.h:392
namespace f4m_142329650 {
struct Key { void* value; float weight; };
struct Entry { void* value; void* field08; void* field10; };
struct Storage { void* field00; uint64_t mask; void* field10; void* field18; Entry entries[1]; };
struct Table { Storage* storage; };
uint64_t Render_GradientData_GetHashValue(void*, float);
int64_t Scaleform_HashSetBase_findIndexCore(Table*, Key*, uint64_t);
bool Scaleform_HashSetBase_GetAlt(Table* table, Key* key, void** value)
{
    if (table->storage) {
        uint64_t hash = Render_GradientData_GetHashValue(key->value, key->weight);
        int64_t index = Scaleform_HashSetBase_findIndexCore(table, key, table->storage->mask & hash);
        if (index >= 0) {
            if (value)
                *value = table->storage->entries[index].value;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_142329650

// @f4 0x1423296c0
// Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *,Scaleform::Render::PrimitiveFill::PtrHashFunctor,Scaleform::Render::PrimitiveFill::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Pr   sf_hash.h:392
namespace f4m_1423296d0 {
struct FUN_1423296d0_Key {
    uint32_t first;
    uint32_t second;
    uint8_t lowByte;
    uint8_t highByte;
    char unknown0A[6];
    uint64_t third;
    uint64_t fourth;
    uint32_t* fifth;

    uint64_t Hash() const
    {
        uint32_t bytes = (uint32_t)((highByte << 2) ^ lowByte) << 2;
        return (uint64_t)bytes ^ *fifth ^ (third >> 2) ^ second ^ fourth ^ first;
    }
};

struct FUN_1423296d0_Entry {
    char unknown0[0x10];
    void* value;
};

struct FUN_1423296d0_TableData {
    char unknown0[8];
    uint64_t sizeMask;
    FUN_1423296d0_Entry entries[1];
};

struct FUN_1423296d0_Set {
    FUN_1423296d0_TableData* table;

    int64_t Scaleform_HashSetBase_findIndexCore_2(const FUN_1423296d0_Key& key, uint64_t hash);
    bool Scaleform_HashSetBase_GetAlt_2(const FUN_1423296d0_Key& key, void** out);
};

// Looks the key up in the hash table and stores the entry's value in the output when it is present.
bool FUN_1423296d0_Set::Scaleform_HashSetBase_GetAlt_2(const FUN_1423296d0_Key& key, void** out)
{
    if (table) {
        uint64_t hash = key.Hash();
        hash &= table->sizeMask;
        int64_t index = Scaleform_HashSetBase_findIndexCore_2(key, hash);
        if (index >= 0) {
            if (out) {
                *out = table->entries[index].value;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1423296d0

// @f4 0x142329770
// Scaleform::HashSetBase<Scaleform::Render::GradientImage *,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Gr   sf_hash.h:291
namespace f4m_142329780 {
struct Key_142329780
{
	char pad00[0x30];
	void* source;               // 0x30
	char pad38[0x40 - 0x38];
	float scale;                // 0x40
};

struct Entry_142329780
{
	int64_t next;               // 0x00: -2 = free slot, -1 = end of chain
	uint64_t bucket;            // 0x08
	void* key;                  // 0x10
};

struct Table_142329780
{
	int64_t count;              // 0x00
	uint64_t mask;              // 0x08
	Entry_142329780 entries[1]; // 0x10
};

struct Map_142329780
{
	void Scaleform_HashSetBase_RemoveAlt(Key_142329780** key);

	Table_142329780* table;
};

uint64_t Render_GradientData_GetHashValue(void* source, float scale) throw();

void Map_142329780::Scaleform_HashSetBase_RemoveAlt(Key_142329780** key)
{
	if (table)
	{
		Key_142329780* object = *key;
		void* source0 = object->source;
		float scale = object->scale;
		uint64_t hash = Render_GradientData_GetHashValue(source0, scale);
		Table_142329780* t = table;
		int64_t current = t->mask & hash;
		Entry_142329780* entry = &t->entries[current];
		if (entry->next != -2 && entry->bucket == current)
		{
			uint64_t bucket = current;
			int64_t previous = -1;
			for (;;)
			{
				if (entry->bucket == bucket && entry->key == *key)
				{
					if (bucket == current)
					{
						int64_t next = entry->next;
						if (next != -1)
						{
							entry->next = -2;
							Entry_142329780* source = &t->entries[next];
							entry->next = source->next;
							entry->bucket = source->bucket;
							entry->key = source->key;
							entry = source;
						}
					}
					else
					{
						t->entries[previous].next = entry->next;
					}
					entry->next = -2;
					--table->count;
					return;
				}
				previous = current;
				current = entry->next;
				if (current == -1)
					return;
				entry = &t->entries[current];
			}
		}
	}
}
}   // namespace f4m_142329780

// @f4 0x142329860
// Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *,Scaleform::Render::PrimitiveFill::PtrHashFunctor,Scaleform::Render::PrimitiveFill::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Pr   sf_hash.h:291
namespace f4m_142329870 {
// src: PC_PDB_2019 0x142329870 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (class template, members NextInChain, HashValue, Value)
    template <class ValT, class HashT>
    class HashsetCachedEntry
    {
    public:
        HashsetCachedEntry(const HashsetCachedEntry& src) : NextInChain(src.NextInChain), HashValue(src.HashValue), Value(src.Value) {}

        bool IsEmpty() const { return NextInChain == -2; }
        bool IsEndOfChain() const { return NextInChain == -1; }
        size_t GetCachedHash(size_t) const { return HashValue; }
        void Clear() { NextInChain = -2; }

        ptrdiff_t NextInChain;
        size_t HashValue;
        ValT Value;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (struct, the fill kind and the colour word)
        enum PrimitiveFillType
        {
            PrimFill_None
        };

        // src: PDB 1.10.155 (struct, member Raw)
        struct Color
        {
            unsigned long ToColor32() const { return Raw; }

            unsigned long Raw;
        };

        // src: PDB 1.10.155 (struct, member Fill)
        struct ImageFillMode
        {
            unsigned char Fill;
        };

        // src: PDB 1.10.155 (class, referred to through pointers only)
        class Texture;

        // src: PDB 1.10.155 (class template, member pObject)
        template <class ObjT>
        class Ptr
        {
        public:
            ObjT* GetPtr() const { return pObject; }

            ObjT* pObject;
        };

        // src: PDB 1.10.155 (class, member Size)
        class VertexFormat
        {
        public:
            unsigned Size;
        };

        // src: PDB 1.10.155 (struct, members Type, SolidColor, FillModes, Textures, pFormat and the comparison)
        struct PrimitiveFillData
        {
            size_t GetHashValue() const
            {
                return Type ^ SolidColor.ToColor32() ^
                       (FillModes[0].Fill << 2) ^ (FillModes[1].Fill << 4) ^
                       (((size_t)Textures[0].GetPtr()) >> 2) ^ ((size_t)Textures[1].GetPtr()) ^
                       pFormat->Size;
            }

            PrimitiveFillType Type;
            Color SolidColor;
            ImageFillMode FillModes[2];
            unsigned char unknown00a[6];
            Ptr<Texture> Textures[2];
            const VertexFormat* pFormat;
        };

        // src: PDB 1.10.155 (class, member Data after the reference-counting head, the hash functor)
        class PrimitiveFill
        {
        public:
            struct PtrHashFunctor
            {
                size_t operator()(const PrimitiveFill* fill) const { return fill->GetHashValue(); }
                size_t operator()(const PrimitiveFillData& data) const { return data.GetHashValue(); }
            };

            size_t GetHashValue() const { return Data.GetHashValue(); }
            const PrimitiveFillData& GetData() const { return Data; }

            unsigned char unknown000[0x10];
            PrimitiveFillData Data;
        };

    }

    // src: PDB 1.10.155 (class template, member pTable, the table header)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        template <class KeyT>
        void RemoveAlt(const KeyT& key);

        struct TableType
        {
            size_t EntryCount;
            size_t SizeMask;
        };
        TableType* pTable;

    private:
        EntryT& E(size_t index) { return *(((EntryT*)(pTable + 1)) + index); }
    };

    template <>
    template <>
    void HashSetBase<Render::PrimitiveFill*, Render::PrimitiveFill::PtrHashFunctor, Render::PrimitiveFill::PtrHashFunctor,
        AllocatorLH<Render::PrimitiveFill*, 2>, HashsetCachedEntry<Render::PrimitiveFill*, Render::PrimitiveFill::PtrHashFunctor> >::
        RemoveAlt<Render::PrimitiveFill*>(Render::PrimitiveFill* const& key)
    {
        typedef HashsetCachedEntry<Render::PrimitiveFill*, Render::PrimitiveFill::PtrHashFunctor> Entry;

        if (pTable == 0)
            return;

        size_t hashValue = Render::PrimitiveFill::PtrHashFunctor()(key);
        ptrdiff_t index = hashValue & pTable->SizeMask;

        Entry* entry = &E(index);
        if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != (size_t)index))
            return;

        ptrdiff_t homeIndex = index;
        ptrdiff_t priorIndex = -1;

        while ((entry->GetCachedHash(pTable->SizeMask) != (size_t)homeIndex) || !(entry->Value == key))
        {
            priorIndex = index;
            index = entry->NextInChain;
            if (index == -1)
                return;
            entry = &E(index);
        }

        if (homeIndex == index)
        {
            if (!entry->IsEndOfChain())
            {
                Entry* follower = &E(entry->NextInChain);
                entry->Clear();
                new (entry) Entry(*follower);
                entry = follower;
            }
        }
        else
        {
            E(priorIndex).NextInChain = entry->NextInChain;
        }

        entry->Clear();
        pTable->EntryCount--;
    }
}
}   // namespace f4m_142329870

// @f4 0x142329970
// Scaleform::HashSetBase<Scaleform::Render::GradientImage *,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Gr   sf_hash.h:741
namespace f4m_142329980 {
extern void Scaleform_HashSetBase_setRawCapacity(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {



struct Entry_142329980 {
    intptr_t NextInChain;
    size_t HashValue;
    uint64_t Value;
    Entry_142329980(const Entry_142329980& o) : NextInChain(o.NextInChain), HashValue(o.HashValue), Value(o.Value) {}
    void SetValue(const uint64_t& key) { Value = key; }
};

struct TableType_142329980 {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase_142329980 {
    TableType_142329980* pTable;
    Entry_142329980& E(size_t index) { return ((Entry_142329980*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const uint64_t& key, size_t hashValue);
};

// Inserts an entry into the coalesced Scaleform hash set.
// src: PC_PDB_2019 0x142329980
void HashSetBase_142329980::add(void* pmemAddr, const uint64_t& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142329980* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_142329980* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_142329980(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_142329980* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_142329980(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace f4m_142329980

// @f4 0x142329ac0
// Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *,Scaleform::Render::PrimitiveFill::PtrHashFunctor,Scaleform::Render::PrimitiveFill::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Pr   sf_hash.h:741
namespace f4m_142329ad0 {
extern void Scaleform_HashSetBase_setRawCapacity_2(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {



struct Entry_142329ad0 {
    intptr_t NextInChain;
    size_t HashValue;
    uint64_t Value;
    Entry_142329ad0(const Entry_142329ad0& o) : NextInChain(o.NextInChain), HashValue(o.HashValue), Value(o.Value) {}
    void SetValue(const uint64_t& key) { Value = key; }
};

struct TableType_142329ad0 {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase_142329ad0 {
    TableType_142329ad0* pTable;
    Entry_142329ad0& E(size_t index) { return ((Entry_142329ad0*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const uint64_t& key, size_t hashValue);
};

// Inserts an entry into the coalesced Scaleform hash set.
// src: PC_PDB_2019 0x142329ad0
void HashSetBase_142329ad0::add(void* pmemAddr, const uint64_t& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_2(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_2(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142329ad0* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_142329ad0* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_142329ad0(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_142329ad0* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_142329ad0(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace f4m_142329ad0

// @f4 0x142329c10
// Scaleform::HashSetBase<Scaleform::Render::GradientImage *,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Gr   sf_hash.h:690
namespace f4m_142329c20 {
// A lookup key: an object to identify and a float value.  src: reasoned name
struct LookupKey {
    void* object;   // +0x00
    float value;    // +0x08
};

uint64_t Render_GradientData_GetHashValue(void* object, float value);
int64_t Scaleform_HashSetBase_findIndexCore(void** table, LookupKey* key, uint64_t filter);

// Looks a key up in the table's hash chain.  src: reasoned name
int64_t Scaleform_HashSetBase_findIndexAlt(void** table, LookupKey* key)
{
    if (*table == NULL)
        return -1;

    uint64_t hash = Render_GradientData_GetHashValue(key->object, key->value);
    uint64_t filter = ((uint64_t*)*table)[1];
    return Scaleform_HashSetBase_findIndexCore(table, key, filter & hash);
}
}   // namespace f4m_142329c20

// @f4 0x142329cd0
// Scaleform::HashSetBase<Scaleform::Render::GradientImage *,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Gr   sf_hash.h:700
namespace f4m_142329ce0 {
// src: PC_PDB_2019 0x142329ce0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (class template, members NextInChain, HashValue, Value)
    template <class ValT, class HashT>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        size_t GetCachedHash(size_t) const { return HashValue; }

        ptrdiff_t NextInChain;
        size_t HashValue;
        ValT Value;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class, members pMorphTo and the comparison, a kept copy)
        class GradientData
        {
        public:
            bool operator==(const GradientData& other) const;
            const GradientData* GetMorphTo() const { return pMorphTo; }

            unsigned char unknown000[0x28];
            const GradientData* pMorphTo;
        };

        // src: PDB 1.10.155 (struct, members pData and MorphRatio)
        struct GradientKey
        {
            const GradientData* pData;
            float MorphRatio;
        };

        // src: PDB 1.10.155 (class, members pData and MorphRatio, the hash functor; gaps named by offset)
        class GradientImage
        {
        public:
            struct PtrHashFunctor
            {
                size_t operator()(const GradientImage* image) const;
                size_t operator()(const GradientKey& key) const;
            };

            const GradientData* GetGradientData() const { return pData; }
            float GetMorphRatio() const { return MorphRatio; }

            unsigned char unknown000[0x30];
            const GradientData* pData;
            unsigned char unknown038[8];
            float MorphRatio;
        };

        // The image matches a key when the gradient data match and, if the key's data morphs, the morph ratios match too.
        inline bool operator==(const GradientImage* image, const GradientKey& key)
        {
            return (*image->GetGradientData()) == (*key.pData) &&
                   (key.pData->GetMorphTo() == 0 || image->GetMorphRatio() == key.MorphRatio);
        }
    }

    // src: PDB 1.10.155 (class template, member pTable, the table header)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        template <class KeyT>
        ptrdiff_t findIndexCore(const KeyT& key, size_t hashValue) const;

        struct TableType
        {
            size_t EntryCount;
            size_t SizeMask;
        };
        TableType* pTable;

    private:
        const EntryT& E(size_t index) const { return *(((const EntryT*)(pTable + 1)) + index); }
    };

    template <>
    template <>
    ptrdiff_t HashSetBase<Render::GradientImage*, Render::GradientImage::PtrHashFunctor, Render::GradientImage::PtrHashFunctor,
        AllocatorLH<Render::GradientImage*, 2>, HashsetCachedEntry<Render::GradientImage*, Render::GradientImage::PtrHashFunctor> >::
        findIndexCore<Render::GradientKey>(const Render::GradientKey& key, size_t hashValue) const
    {
        size_t index = hashValue;
        const HashsetCachedEntry<Render::GradientImage*, Render::GradientImage::PtrHashFunctor>* entry = &E(index);

        if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        while (1)
        {
            if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                return index;

            index = entry->NextInChain;
            if (index == (size_t)-1)
                break;

            entry = &E(index);
        }
        return -1;
    }
}
}   // namespace f4m_142329ce0

// @f4 0x142329d90
// Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *,Scaleform::Render::PrimitiveFill::PtrHashFunctor,Scaleform::Render::PrimitiveFill::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Pr   sf_hash.h:700
namespace f4m_142329da0 {
// Scaleform::HashSetBase<PrimitiveFill*, ...>::findIndexCore<PrimitiveFillData>
// Original source: Scaleform/Render/Render_Primitive.cpp (template in Kernel/SF_Hash.h).

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

template <class T>
class Ptr
{
    T* pObject;

public:
    bool operator==(const Ptr& other) const { return pObject == other.pObject; }
};

namespace Render
{
enum PrimitiveFillType : int;

class Color
{
public:
    unsigned int Raw;

    Color() {}
    Color(const Color& c) { Raw = c.Raw; }
    bool operator==(Color c) const { return Raw == c.Raw; }
};

struct ImageFillMode
{
    unsigned char Fill;

    ImageFillMode() {}
    ImageFillMode(const ImageFillMode& src) : Fill(src.Fill) {}
    bool operator==(ImageFillMode other) const { return Fill == other.Fill; }
};

class Texture;
struct VertexFormat;

// VertexFormat::operator== at 0x14232b6a0 (unnamed in the shared symbol map).
bool Render_VertexFormat_op_equals(const VertexFormat* a, const VertexFormat* b);

struct PrimitiveFillData
{
    PrimitiveFillType   Type;
    Color               SolidColor;
    ImageFillMode       FillModes[2];
    Ptr<Texture>        Textures[2];
    const VertexFormat* pFormat;

    bool operator==(const PrimitiveFillData& other) const
    {
        return (Type == other.Type) &&
               (SolidColor == other.SolidColor) &&
               (FillModes[0] == other.FillModes[0]) &&
               (FillModes[1] == other.FillModes[1]) &&
               (Textures[0] == other.Textures[0]) &&
               (Textures[1] == other.Textures[1]) &&
               ((pFormat == other.pFormat) || Render_VertexFormat_op_equals(pFormat, other.pFormat));
    }
};

class PrimitiveFill
{
public:
    struct PtrHashFunctor;

    void*             vfptr;
    unsigned int      RefCount;
    PrimitiveFillData Data;     // +0x10

    const PrimitiveFillData& GetData() const { return Data; }
};
} // namespace Render

template <class T, unsigned LH = 2>
struct AllocatorLH;

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    enum
    {
        FreeMask = -2,
        NullMask = -1
    };

    SPInt NextInChain;
    UPInt HashValue;
    C     Value;

    bool  IsEmpty() const { return NextInChain == FreeMask; }
    UPInt GetCachedHash(UPInt) const { return HashValue; }
};

template <class C, class HashF, class AltHashF = HashF,
          class Allocator = AllocatorLH<C>, class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

private:
    template <class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const; // src: PC_PDB_2019 0x142329da0

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
SPInt HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexCore(const K& key, UPInt hashValue) const
{
    // Q14: In Render_Primitive.cpp, VertexFormat::operator== (0x14232b6a0) is visible in the
    // same TU and read-only, so pTable is kept in rbp across the call without reloading this->pTable.
    const TableType* ptable = pTable;
    UPInt index = hashValue;
    const Entry* e = (const Entry*)(ptable + 1) + index;

    if (e->IsEmpty() || (e->GetCachedHash(ptable->SizeMask) != index))
        return -1;

    for (;;)
    {
        if (e->GetCachedHash(ptable->SizeMask) == hashValue && (e->Value->GetData() == key))
            return (SPInt)index;

        index = (UPInt)e->NextInChain;
        if (index == (UPInt)-1)
            break;

        e = (const Entry*)(ptable + 1) + index;
    }
    return -1;
}

typedef HashSetBase<Render::PrimitiveFill*, Render::PrimitiveFill::PtrHashFunctor> PrimitiveFillSet;
template SPInt PrimitiveFillSet::findIndexCore<Render::PrimitiveFillData>(const Render::PrimitiveFillData& key, UPInt hashValue) const;
} // namespace Scaleform
}   // namespace f4m_142329da0

// @f4 0x14232a170
// Scaleform::Ptr<Scaleform::Render::Mesh>::Ptr<Scaleform::Render::Mesh>   sf_refcount.h:402
namespace f4m_14232a180 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_ctor(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_ctor(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_RefCountImpl_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_14232a180

// @f4 0x14232a1b0
// Scaleform::Ptr<Scaleform::Render::Mesh>::Ptr<Scaleform::Render::Mesh>   sf_refcount.h:397
namespace f4m_14232a1c0 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_ctor_2(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_ctor_2(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    object = other;
    return this;
}
}   // namespace f4m_14232a1c0

// @f4 0x14232a200
// Scaleform::Ptr<Scaleform::Render::MeshProvider>::Ptr<Scaleform::Render::MeshProvider>   sf_refcount.h:397
namespace f4m_14232a210 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* Scaleform_Ptr_ctor_3(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_14232a210

// @f4 0x14232a320
// Scaleform::Render::CacheablePrimitive::CacheablePrimitive   render_primitive.cpp:952
namespace f4m_14232a330 {
extern const unsigned char DAT_142d274a0[];
extern const unsigned char DAT_142eeb118[];
extern const unsigned char DAT_142eeb130[];

namespace Scaleform {

class RefCountImplCore {
public:
    void** vftable;
    volatile int RefCount;
};

namespace Render {

template <class T, int Stat>
class RefCountBaseStatImpl : public RefCountImplCore {};

template <class T, int Stat>
class RefCountBase : public RefCountBaseStatImpl<T, Stat> {};

class RenderTarget {
public:
    void** vftable;
};

template <class T>
struct Ptr_32a330 {
    T* pObject;
};

class RenderQueueItem {
public:
    class Interface {
    public:
        void** vftable;
    };
};

class CacheablePrimitive : public RefCountBase<CacheablePrimitive, 67>, public RenderQueueItem::Interface {
public:
    enum CacheState {
        Cache_Uncached = 0
    };

    CacheState Caching;
    Ptr_32a330<RenderTarget> CacheResults[2];
    void* PrimitiveAreaData;
    int64_t PrimitiveAreaSize;
    int64_t PrimitiveAreaCapacity;
    bool MaskPresent;

    CacheablePrimitive(bool masksPresent);
};

}
}

// src: PC_PDB_2019 0x14232a330
Scaleform::Render::CacheablePrimitive::CacheablePrimitive(bool masksPresent)
{
    RefCountImplCore* core = (RefCountImplCore*)this;
    core->vftable = (void**)DAT_142d274a0;
    core->RefCount = 1;
    core->vftable = (void**)DAT_142eeb118;
    ((RenderQueueItem::Interface*)this)->vftable = (void**)DAT_142eeb130;

    Ptr_32a330<RenderTarget>* pres = CacheResults;
    pres[0].pObject = nullptr;
    pres[1].pObject = nullptr;
    PrimitiveAreaData = nullptr;
    PrimitiveAreaSize = 0;
    PrimitiveAreaCapacity = 0;
    MaskPresent = masksPresent;
    Caching = Cache_Uncached;

    __int64 count = 2;
    while (count != 0) {
        if (pres->pObject != nullptr) {
            ((void(*)(RenderTarget*))pres->pObject->vftable[2])(pres->pObject);
        }
        pres->pObject = nullptr;
        ++pres;
        --count;
    }

    ((void(*)(CacheablePrimitive*, bool))core->vftable[1])(this, false);
}
}   // namespace f4m_14232a330

// @f4 0x14232a3c0
// Scaleform::Render::ComplexMesh::ComplexMesh   render_primitive.cpp:771
namespace f4m_14232a3d0 {
namespace Scaleform { namespace Render {
class Renderer2DImpl;
class MeshProvider;
class PrimitiveFillManager;
template<typename T> class Matrix2x4;

class MeshBase {
public:
    MeshBase(Renderer2DImpl* renderer, MeshProvider* meshProvider, Matrix2x4<float> const& viewMatrix, float morphRatio, unsigned int layer, unsigned int meshGenFlags);
};

class ComplexMesh_32a3d0 : public MeshBase {
public:
    ComplexMesh_32a3d0(Renderer2DImpl* renderer, MeshProvider* meshProvider, PrimitiveFillManager* fillManager, Matrix2x4<float> const& viewMatrix, float morphRatio, unsigned int layer, unsigned int meshGenFlags);
};
}}

extern const void* const DAT_142eeb0f0;
extern const void* const DAT_142eeb100;

struct Matrix2x4f {
    float M[2][4];
    void SetIdentity() {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
};

struct ComplexMeshLayout {
    const void* vtable;
    char pad08[0x08];
    const void* unk10;
    char pad18[0x88];
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    uint8_t unkC0;
    char padC1[0x0f];
    Matrix2x4f VertexMatrix;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
};

// src: PC_PDB_2019 0x14232a3d0
Scaleform::Render::ComplexMesh_32a3d0::ComplexMesh_32a3d0(
    Scaleform::Render::Renderer2DImpl* renderer,
    Scaleform::Render::MeshProvider* meshProvider,
    Scaleform::Render::PrimitiveFillManager* fillManager,
    Scaleform::Render::Matrix2x4<float> const& viewMatrix,
    float morphRatio,
    unsigned int layer,
    unsigned int meshGenFlags)
    : MeshBase(renderer, meshProvider, viewMatrix, morphRatio, layer, meshGenFlags)
{
    ComplexMeshLayout* self = (ComplexMeshLayout*)this;
    self->vtable = &DAT_142eeb0f0;
    self->unk10 = &DAT_142eeb100;
    (&self->unkA0)[0] = 0;
    self->unkA8 = 0;
    self->unkB0 = fillManager;
    self->unkB8 = 0;
    self->unkC0 = 0;
    self->VertexMatrix.SetIdentity();
    self->unkF0 = 0;
    self->unkF8 = 0;
    self->unk100 = 0;
    self->unk108 = 0;
    self->unk110 = 0;
    self->unk118 = 0;
    self->unk120 = 0;
    self->unk128 = 0;
    self->unk130 = 0;
}
}   // namespace f4m_14232a3d0

// @f4 0x14232a4e0
// Scaleform::Render::FillData::FillData   render_primitive.cpp:477
namespace f4m_14232a4f0 {
namespace Scaleform { namespace Render {

class GradientData;
class Image;

class VertexFormat { public: void* pElements; void* pSysFormat; };

extern const VertexFormat Render_VertexXY16iCF32_Format;   // gradient vertex format

enum FillType {};             // 5 = gradient fill
enum PrimitiveFillType {};    // 6 = gradient primitive fill

class ImageFillMode
{
public:
    ImageFillMode() : Fill(0) {}
    explicit ImageFillMode(unsigned char fill) : Fill(fill) {}
    unsigned char Fill;
};

class FillData
{
public:
    FillData(GradientData* p);

    FillType Type;                      // 0x00
    union
    {
        unsigned long Color;            // 0x08
        GradientData* pGradient;
        Image* pImage;
    };
    PrimitiveFillType PrimFill;         // 0x10
    ImageFillMode FillMode;             // 0x14
    const VertexFormat* pVFormat;       // 0x18
};

// src: PC_PDB_2019 0x14232a4f0
FillData::FillData(GradientData* p)
    : Type((FillType)5), pGradient(p), PrimFill((PrimitiveFillType)6), FillMode(3), pVFormat(&Render_VertexXY16iCF32_Format)
{
}

}}
}   // namespace f4m_14232a4f0

// @f4 0x14232a510
// Scaleform::Render::FillData::FillData   render_primitive.cpp:469
namespace f4m_14232a520 {
struct Object;
struct Arg2;

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned char u14;
	char pad15[0x3];
	char* p18;
};

struct Arg2
{
	unsigned char u0;
};

extern char Render_VertexXY16iCF32_Format[];

Object* Render_FillData_ctor(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	apThis->u0 = 4;
	apThis->u8 = auiArg1;
	apThis->u10 = 6;
	apThis->u14 = (unsigned char)apArg2->u0;
	apThis->p18 = Render_VertexXY16iCF32_Format;
	return apThis;
}
}   // namespace f4m_14232a520

// @f4 0x14232a540
// Scaleform::Render::FillData::FillData   render_primitive.cpp:440
namespace f4m_14232a550 {
extern uint8_t Render_VertexXY16iCF32_Format;
extern uint8_t Render_VertexXY16i_Format;

struct Object_14232a550 {
    uint32_t mode;          
    uint32_t unk04;         
    uint32_t unk08;         
    uint32_t unk0c;         
    uint32_t kind;          
    uint8_t flag;           
    uint8_t pad15[3];       
    void* table;            
};

Object_14232a550* Render_FillData_ctor_2(Object_14232a550* self, uint32_t mode)
{
    self->mode = mode;
    self->unk08 = 0;
    self->kind = 4;
    self->flag = 0;
    self->table = &Render_VertexXY16iCF32_Format;

    if (mode == 1) {
        self->kind = mode;
        self->table = &Render_VertexXY16i_Format;
    }

    return self;
}
}   // namespace f4m_14232a550

// @f4 0x14232a580
// Scaleform::Render::ComplexMesh::FillRecord::FillRecord
namespace f4m_14232a590 {
int64_t * ComplexMesh_FillRecord_ctor(int64_t *argument1,int64_t *argument2)



{

  int *destination1;

  

  if (*argument2 != 0) {

    destination1 = (int *)(*argument2 + 8);

    *destination1 = *destination1 + 1;

  }

  *argument1 = *argument2;

  argument1[1] = argument2[1];

  argument1[2] = argument2[2];

  *(int *)(argument1 + 3) = (int)argument2[3];

  *(uint32_t *)((int64_t)argument1 + 0x1c) = *(uint32_t *)((int64_t)argument2 + 0x1c);

  argument1[4] = argument2[4];

  *(int *)(argument1 + 5) = (int)argument2[5];

  *(uint64_t *)((int64_t)argument1 + 0x2c) = *(uint64_t *)((int64_t)argument2 + 0x2c);

  *(uint32_t *)((int64_t)argument1 + 0x34) = *(uint32_t *)((int64_t)argument2 + 0x34);

  return argument1;

}
}   // namespace f4m_14232a590

// @f4 0x14232a5d0
// Scaleform::Render::ComplexMesh::FillRecord::FillRecord
namespace f4m_14232a5e0 {
struct Pointer {
    void* ptr;
};

Pointer* ComplexMesh_FillRecord_ctor_2(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14232a5e0

// @f4 0x14232a5e0
// Scaleform::Render::GradientKey::GradientKey   render_gradients.h:134
namespace f4m_14232a5f0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	float f8;
};



Object* Render_GradientKey_ctor(Object* apThis, unsigned __int64 auiArg1, float afArg2)
{
	apThis->f8 = afArg2;
	apThis->u0 = auiArg1;
	return apThis;
}
}   // namespace f4m_14232a5f0

// @f4 0x14232a5f0
// Scaleform::Render::MatrixPoolImpl::HMatrix::HMatrix   render_matrixpool.h:312
namespace f4m_14232a600 {
extern unsigned char MatrixPoolImpl_HMatrix_NullHandle[];

uint64_t MatrixPoolImpl_HMatrix_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    if (value1 == reinterpret_cast<uintptr_t>(MatrixPoolImpl_HMatrix_NullHandle)) {
        return arg1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint32_t*>(value3 + 0x8) = (*reinterpret_cast<const uint32_t*>(value3 + 0x8) + 1);
    return arg1;
}
}   // namespace f4m_14232a600

// @f4 0x14232a610
// Scaleform::Render::MatrixPoolImpl::HMatrix::HMatrix   render_matrixpool.h:310
namespace f4m_14232a620 {
struct Obj {
    void* m_value;
};

extern "C" char MatrixPoolImpl_HMatrix_NullHandle;
Obj* MatrixPoolImpl_HMatrix_ctor_2(Obj* self) { self->m_value = &MatrixPoolImpl_HMatrix_NullHandle; return self; }
}   // namespace f4m_14232a620

// @f4 0x14232a620
// Scaleform::Render::RenderQueueItem::Interface::Interface
namespace f4m_14232a630 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142eeb0a8;
Obj* RenderQueueItem_Interface_ctor(Obj* self) { self->m_value = &DAT_142eeb0a8; return self; }
}   // namespace f4m_14232a630

// @f4 0x14232a630
// Scaleform::Render::Mesh::Mesh   render_primitive.cpp:36
namespace f4m_14232a640 {
// src: PC_PDB_2019 0x14232a640

extern const void* const DAT_142eeb080[];
extern const void* const DAT_142eeb090[];

namespace Scaleform {
namespace Render {

class Renderer2DImpl;
class MeshProvider;

class Matrix2x4Data {
public:
    float M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data {
public:
    void SetIdentity()
    {
        M[0][0] = 1.0f;
        M[0][1] = 0.0f;
        M[0][2] = 0.0f;
        M[0][3] = 0.0f;
        M[1][0] = 0.0f;
        M[1][1] = 1.0f;
        M[1][2] = 0.0f;
        M[1][3] = 0.0f;
    }
};

class ArrayReserveLH_Mov {
public:
    void* pData;
    uint64_t sizeAndCapacity[3];
};

class MeshBase {
public:
    const void* const* objectDispatch;
    uint32_t referenceCount;
    const void* const* renderDispatch;
    uint64_t baseState[17];

    MeshBase(Renderer2DImpl* prenderer, MeshProvider* provider,
             const Matrix2x4<float>& viewMatrix, float morphRatio,
             unsigned layer, unsigned meshGenFlags);
};

class Mesh : public MeshBase {
public:
    ArrayReserveLH_Mov cacheItems;
    Matrix2x4<float> vertexMatrix;
    bool largeMesh;

    Mesh(Renderer2DImpl* prenderer, MeshProvider* provider,
         const Matrix2x4<float>& viewMatrix, float morphRatio,
         unsigned layer, unsigned meshGenFlags);
};

Mesh::Mesh(Renderer2DImpl* prenderer, MeshProvider* provider,
           const Matrix2x4<float>& viewMatrix, float morphRatio,
           unsigned layer, unsigned meshGenFlags)
    : MeshBase(prenderer, provider, viewMatrix, morphRatio, layer, meshGenFlags)
{
    objectDispatch = DAT_142eeb080;
    renderDispatch = DAT_142eeb090;
    cacheItems.pData = 0;
    vertexMatrix.SetIdentity();
    largeMesh = false;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14232a640

// @f4 0x14232a6c0
// Scaleform::Render::MeshBase::MeshBase   render_primitive.h:279
namespace f4m_14232a6d0 {
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eeb060[];
extern unsigned char DAT_142eeb070[];

struct PrimitiveHead_14232a6d0
{
    void* volatile vptr;
    volatile int refCount;
};

__int64 Render_MeshBase_ctor(__int64 a0, __int64 a1, __int64 a2, __int64 a3, float a4, unsigned int a5, unsigned int a6)
{
    __int64 zero;
    unsigned int v0;
    unsigned int v1;
    unsigned int v2;
    unsigned int v3;
    unsigned int v4;
    unsigned int v5;
    unsigned int v6;
    unsigned int v7;
    float ratio;
    zero = 0;
    ((PrimitiveHead_14232a6d0*)a0)->vptr = (void*)DAT_142d274a0;
    ((PrimitiveHead_14232a6d0*)a0)->refCount = 1;
    *(__int64*)((char*)(a0) + 0x28) = zero;
    *(__int64*)((char*)(a0) + 0x30) = zero;
    *(__int64*)((char*)(a0) + 0x38) = zero;
    *(__int64*)((char*)(a0) + 0x40) = zero;
    *(int*)((char*)(a0) + 0x48) = (int)zero;
    ((PrimitiveHead_14232a6d0*)a0)->vptr = (void*)DAT_142eeb060;
    (&*(void**)((char*)(a0) + 0x50))[0] = (void*)a1;
    (&*(void**)((char*)(a0) + 0x10))[0] = (void*)DAT_142eeb070;
    if (a2 != 0) {
        ((void (*)(__int64))(*(void***)a2)[1])(a2);
    }
    ratio = a4;
    v0 = *(unsigned int*)(a3);
    *(__int64*)((char*)(a0) + 0x58) = a2;
    *(unsigned int*)((char*)(a0) + 0x70) = v0;
    v1 = *(unsigned int*)((char*)(a3) + 4);
    *(__int64*)((char*)(a0) + 0x60) = zero;
    *(unsigned int*)((char*)(a0) + 0x74) = v1;
    v2 = *(unsigned int*)((char*)(a3) + 8);
    *(unsigned int*)((char*)(a0) + 0x78) = v2;
    v3 = *(unsigned int*)((char*)(a3) + 12);
    *(unsigned int*)((char*)(a0) + 0x7c) = v3;
    v4 = *(unsigned int*)((char*)(a3) + 16);
    *(unsigned int*)((char*)(a0) + 0x80) = v4;
    v5 = *(unsigned int*)((char*)(a3) + 20);
    *(unsigned int*)((char*)(a0) + 0x84) = v5;
    v6 = *(unsigned int*)((char*)(a3) + 24);
    *(unsigned int*)((char*)(a0) + 0x88) = v6;
    v7 = *(unsigned int*)((char*)(a3) + 28);
    *(unsigned int*)((char*)(a0) + 0x8c) = v7;
    *(unsigned int*)((char*)(a0) + 0x94) = a5;
    (&*(float*)((char*)(a0) + 0x90))[0] = ratio;
    *(unsigned int*)((char*)(a0) + 0x98) = a6;
    return a0;
}
}   // namespace f4m_14232a6d0

// @f4 0x14232a7b0
// Scaleform::Render::Primitive::MeshEntry::MeshEntry
namespace f4m_14232a7c0 {
// A shared, counted piece of data.
struct SharedData {
    uint64_t unk00;
    int32_t refCount;
};

// The slot through which shared data is reached.
struct SharedSlot {
    SharedData* data;
};

extern SharedSlot MatrixPoolImpl_HMatrix_NullHandle;

// A handle on shared data; the handle on MatrixPoolImpl_HMatrix_NullHandle is the empty one and is not counted.
struct SharedHandle {
    SharedHandle(const SharedHandle& other) : slot(other.slot)
    {
        if (slot != &MatrixPoolImpl_HMatrix_NullHandle) {
            ++slot->data->refCount;
        }
    }

    SharedSlot* slot;
};

// A counted object.
struct Counted {
    void Scaleform_RefCountImpl_AddRef();
};

// A counted pointer.
struct CountedPointer {
    CountedPointer(const CountedPointer& other)
    {
        if (other.object) {
            other.object->Scaleform_RefCountImpl_AddRef();
        }
        object = other.object;
    }

    Counted* object;
};

// A handle together with a counted object.
struct HandleAndObject {
    HandleAndObject(const HandleAndObject& other);

    SharedHandle handle;
    CountedPointer object;
};

// Copies the pair, counting a new reference on both parts.
HandleAndObject::HandleAndObject(const HandleAndObject& other) : handle(other.handle), object(other.object)
{
}
}   // namespace f4m_14232a7c0

// @f4 0x14232a850
// Scaleform::Render::Primitive::Primitive   render_primitive.cpp:490
namespace f4m_14232a860 {
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eeb0d0[];
extern unsigned char DAT_142eeb0d8[];
extern unsigned char Primitive_CreateCount[];
extern unsigned char Primitive_Total[];

struct PrimitiveHead_14232a860
{
    void* volatile vptr; // +0x0
    volatile int refCount; // +0x8
};

__int64 Render_Primitive_ctor(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1001;
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    unsigned int v1006;
    unsigned int v1007;
    unsigned char v1008;
    unsigned char v1009;
    unsigned char v1010;
    __int64 v1011;
    __int64 v1012;
    v1001 = (__int64)((__int64)DAT_142d274a0);
    ((PrimitiveHead_14232a860*)a0)->vptr = (void*)DAT_142d274a0;
    *(__int64*)((char*)((__int64)(a0)) + 24) = (__int64)((__int64)(a1));
    v1002 = (__int64)((__int64)DAT_142eeb0d0);
    ((PrimitiveHead_14232a860*)a0)->refCount = 1;
    ((PrimitiveHead_14232a860*)a0)->vptr = (void*)DAT_142eeb0d0;
    v1003 = (__int64)((__int64)DAT_142eeb0d8);
    *(__int64*)((char*)((__int64)(a0)) + 16) = (__int64)(v1003);
    if ((__int64)(a2) != (__int64)0) {
        *(int*)((char*)((__int64)(a2)) + 8) += (int)1;
    }
    v1004 = (__int64)((__int64)(a0) + (__int64)40);
    *(__int64*)((char*)((__int64)(a0)) + 32) = (__int64)((__int64)(a2));
    *(__int64*)((char*)(v1004)) = (__int64)(v1004);
    *(__int64*)((char*)(v1004) + 8) = (__int64)(v1004);
    v1005 = (unsigned int)(*(int*)((char*)((__int64)(a2)) + 16));
    v1006 = (unsigned int)(v1005 + (unsigned int)(-5));
    if (v1006 <= (unsigned int)5) {
        v1007 = (unsigned int)(v1005 + (unsigned int)(-9));
        v1008 = (unsigned char)(v1007 <= (unsigned int)1);
        v1009 = (unsigned char)(v1008 + (unsigned char)1);
    } else {
        v1009 = (unsigned char)((unsigned char)0);
    }
    *(int*)Primitive_CreateCount = (int)((int)(*(int*)Primitive_CreateCount) + (int)1);
    *(int*)Primitive_Total = (int)((int)(*(int*)Primitive_Total) + (int)1);
    v1010 = (unsigned char)(v1009 + (unsigned char)1);
    *(unsigned char*)((char*)((__int64)(a0)) + 56) = (unsigned char)(v1010);
    v1011 = (unsigned int)((unsigned int)0);
    *(__int64*)((char*)((__int64)(a0)) + 64) = (__int64)(v1011);
    *(__int64*)((char*)((__int64)(a0)) + 72) = (__int64)(v1011);
    *(__int64*)((char*)((__int64)(a0)) + 80) = (__int64)(v1011);
    *(int*)((char*)((__int64)(a0)) + 88) = (int)((unsigned int)(v1011));
    v1012 = (__int64)((__int64)(a0));
    return (__int64)(v1012);
}
}   // namespace f4m_14232a860

// @f4 0x14232a8e0
// Scaleform::Render::PrimitiveFillData::PrimitiveFillData   render_primitive.h:508
namespace f4m_14232a8f0 {
uint32_t * Render_PrimitiveFillData_ctor(uint32_t *argument1,uint32_t argument2,uint64_t argument3)



{

  *argument1 = argument2;

  argument1[1] = 0;

  *(uint16_t *)(argument1 + 2) = 0;

  *(uint64_t *)(argument1 + 4) = 0;

  *(uint64_t *)(argument1 + 6) = 0;

  *(uint64_t *)(argument1 + 8) = argument3;

  return argument1;

}
}   // namespace f4m_14232a8f0

// @f4 0x14232a900
// Scaleform::Render::PrimitiveFillData::PrimitiveFillData   render_primitive.h:516
namespace f4m_14232a910 {
struct RefObj_14232a910;
void Scaleform_RefCountImpl_AddRef(RefObj_14232a910* p);   // add ref
void Scaleform_RefCountImpl_Release(RefObj_14232a910* p);   // release

struct RefPtr_14232a910
{
    RefPtr_14232a910() : ptr(0) {}
    RefPtr_14232a910& operator=(RefObj_14232a910* p)
    {
        if (p)
            Scaleform_RefCountImpl_AddRef(p);
        if (ptr)
            Scaleform_RefCountImpl_Release(ptr);
        ptr = p;
        return *this;
    }
    RefObj_14232a910* ptr;
};

struct Flags_14232a910
{
    Flags_14232a910() : first(0), second(0) {}
    uint8_t first;
    uint8_t second;
};

struct Header_14232a910
{
    explicit Header_14232a910(int32_t id) : id(id), zero(0) {}
    int32_t id;
    int32_t zero;
};

struct Record_FUN_14232a910
{
    Record_FUN_14232a910(int32_t id, uint64_t extra, RefObj_14232a910* a,
                         const uint8_t& firstSrc, RefObj_14232a910* b, const uint8_t& secondSrc);
    Header_14232a910 header;
    Flags_14232a910 flags;
    RefPtr_14232a910 refA;
    RefPtr_14232a910 refB;
    uint64_t extra;
};

Record_FUN_14232a910::Record_FUN_14232a910(int32_t id, uint64_t extra, RefObj_14232a910* a,
                                           const uint8_t& firstSrc, RefObj_14232a910* b, const uint8_t& secondSrc)
: header(id), extra(extra)
{
    flags.first = firstSrc;
    flags.second = secondSrc;
    refA = a;
    refB = b;
}
}   // namespace f4m_14232a910

// @f4 0x14232aa00
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Image>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>,2>,Scaleform::ArrayDefaultPolicy> >::~ArrayBase<Scale
namespace f4m_14232aa10 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GArray {
    struct Item { virtual void fn00(); virtual void fn08(); virtual void Release(); };
    Item** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayBase_dtor(GArray* self) {
    uint64_t n = self->m_size;
    GArray::Item** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            (*p)->Release();
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace f4m_14232aa10

// @f4 0x14232aab0
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Image>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>,2>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::Ptr<Scaleform::Re
namespace f4m_14232aac0 {
// Element: third slot (+0x10) invoked per element.
class Elem114 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
};

// Global dispatch object: 13 slots so Slot12 sits at +0x60.
class Glob114 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12(Elem114**);
};
extern Glob114* Scaleform_Memory_pGlobalHeap;

// Stand-in (Q5 flagged until include/ has the class).
class Cls14232aac0 {
public:
    Elem114** f00;          // +0x00 element array
    uint64_t f08;           // +0x08 count

    void Scaleform_ArrayData_dtor();
};

void Cls14232aac0::Scaleform_ArrayData_dtor()
{
    uint64_t n = f08;
    Elem114** p = f00 + n - 1;
    for (uint64_t i = n; i != 0; --p, --i) {
        Elem114* e = *p;
        if (e) {
            e->Slot2();
        }
    }
    Scaleform_Memory_pGlobalHeap->Slot12(f00);
}
}   // namespace f4m_14232aac0

// @f4 0x14232ab20
// Scaleform::ArrayDataBase<Scaleform::Render::ComplexMesh::FillRecord,Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Rende   sf_array.h:94
namespace f4m_14232ab30 {
// src: PC_PDB_2019 0x14232ab30
// Scaleform::ArrayDataBase<ComplexMesh::FillRecord,AllocatorLH<...,2>,ArrayDefaultPolicy>::~ArrayDataBase

class RefCounted_14232ab30
{
public:
    void Scaleform_RefCountNTSImpl_Release() const throw();     // Release
};

struct FillRecord_14232ab30
{
    ~FillRecord_14232ab30() throw()
    {
        if (texture)
            texture->Scaleform_RefCountNTSImpl_Release();
    }

    RefCounted_14232ab30* texture;          // 0x00
    uint8_t pad08[0x38 - 8];
};

class Heap_14232ab30
{
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Free(void* memory);
};

extern Heap_14232ab30* Scaleform_Memory_pGlobalHeap;

struct ArrayData_14232ab30
{
    FillRecord_14232ab30* data;     // 0x00
    uint64_t size;                  // 0x08

    ~ArrayData_14232ab30() throw();
};

inline void DestructArray_14232ab30(FillRecord_14232ab30* elements, uint64_t count)
{
    elements += count - 1;
    for (uint64_t i = 0; i < count; ++i, --elements)
        elements->~FillRecord_14232ab30();
}

ArrayData_14232ab30::~ArrayData_14232ab30() throw()
{
    DestructArray_14232ab30(data, size);
    Scaleform_Memory_pGlobalHeap->Free(data);
}
}   // namespace f4m_14232ab30

// @f4 0x14232ab90
// Scaleform::ArrayDataBase<Scaleform::Render::Primitive::MeshEntry,Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Render::Pri   sf_array.h:94
namespace f4m_14232aba0 {
struct Allocator_142326900;

struct Sentinel_14232aba0 {
    void* unk00;                      
};

struct Element_14232aba0 {
    Sentinel_14232aba0* unk00;        
    void* unk08;                      
};

struct Holder_14232aba0 {
    Element_14232aba0* data;          
    uint64_t count;                   
};

struct Manager_14232aba0 {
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
    virtual void unk60(Element_14232aba0* data);
};

extern Sentinel_14232aba0 MatrixPoolImpl_HMatrix_NullHandle;
extern Allocator_142326900* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* ptr);
void MatrixPoolImpl_DataHeader_Release(void* ptr);

void Scaleform_ArrayDataBase_dtor(Holder_14232aba0* holder)
{
    uint64_t count = holder->count;
    Element_14232aba0* element = holder->data + count - 1;

    for (; count != 0; --count, --element)
    {
        if (element->unk08 != 0)
            Scaleform_RefCountImpl_Release(element->unk08);

        if (element->unk00 != &MatrixPoolImpl_HMatrix_NullHandle)
            MatrixPoolImpl_DataHeader_Release(element->unk00->unk00);
    }

    (*reinterpret_cast<Manager_14232aba0**>(&Scaleform_Memory_pGlobalHeap))->unk60(holder->data);
}
}   // namespace f4m_14232aba0

// @f4 0x14232ac40
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Image>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Ptr<Scale   sf_array.h:94
namespace f4m_14232ac50 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GArray {
    struct Item { virtual void fn00(); virtual void fn08(); virtual void Release(); };
    Item** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayDataBase_dtor_2(GArray* self) {
    uint64_t n = self->m_size;
    GArray::Item** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            (*p)->Release();
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace f4m_14232ac50

// @f4 0x14232aca0
// Scaleform::ArrayDataBase<Scaleform::Render::MatrixPoolImpl::HMatrix,Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Rende   sf_array.h:94
namespace f4m_14232acb0 {
// Scaleform_ArrayDataBase_dtor_3: releases every live element of a pointer array, then returns the
// array's backing block to the global allocator through a virtual deallocate.

// An element is a reference-counted polymorphic object; slot 0 of its vtable is
// the release hook used below.
struct ArrayElement {
    void* vtable;
};

// Sentinel address that marks a non-owning / null element.
extern ArrayElement MatrixPoolImpl_HMatrix_NullHandle;

extern "C" void MatrixPoolImpl_DataHeader_Release(void* vtable);

// The global allocator singleton.  Its vtable slot 12 frees a data block.
struct Allocator {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void deallocate(void* block) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

struct PointerArray {
    ArrayElement** data;   // +0x00
    uint64_t count;        // +0x08
};

void Scaleform_ArrayDataBase_dtor_3(PointerArray* array)
{
    uint64_t count = array->count;
    ArrayElement** data = array->data;
    ArrayElement** it = data + (count - 1);

    if (count != 0)
    {
        do
        {
            ArrayElement* element = *it;
            if (element != &MatrixPoolImpl_HMatrix_NullHandle)
                MatrixPoolImpl_DataHeader_Release(element->vtable);
            --it;
        } while (--count != 0);
    }

    Scaleform_Memory_pGlobalHeap->deallocate(array->data);
}
}   // namespace f4m_14232acb0

// @f4 0x14232ad50
// Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::Render::Image>,2,Scaleform::ArrayDefaultPolicy>::~ArrayLH<Scaleform::Ptr<Scaleform::Render::Image>,2,Scaleform::ArrayDefaultPolicy>
namespace f4m_14232ad60 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GArray {
    struct Item { virtual void fn00(); virtual void fn08(); virtual void Release(); };
    Item** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayLH_dtor(GArray* self) {
    uint64_t n = self->m_size;
    GArray::Item** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            (*p)->Release();
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace f4m_14232ad60

// @f4 0x14232ae80
// Scaleform::Render::CacheablePrimitive::~CacheablePrimitive   render_primitive.cpp:957
namespace f4m_14232ae90 {
struct StringData;
void MatrixPoolImpl_DataHeader_Release(StringData* data) throw();

struct StringHandle
{
    StringData* data;
};

extern StringHandle MatrixPoolImpl_HMatrix_NullHandle;

struct ScaleformHeap
{
    const void* const* dispatch;

    void Free(void* memory) throw()
    {
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[12])(this, memory);
    }
};

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

struct Resource
{
    virtual ~Resource();
    virtual void AddRef();
    virtual void Release();
};

struct ResourceReference
{
    Resource* resource;

    void Reset()
    {
        if (resource)
            resource->Release();
        resource = 0;
    }

    void Release()
    {
        if (resource)
            resource->Release();
    }
};

struct StringArray
{
    StringHandle** entries;
    size_t count;

    __forceinline void Destroy()
    {
        size_t remaining = count;
        StringHandle** current = entries + remaining - 1;
        if (remaining)
        {
            do
            {
                StringHandle* handle = *current;
                if (handle != &MatrixPoolImpl_HMatrix_NullHandle)
                    MatrixPoolImpl_DataHeader_Release(handle->data);
                --current;
            } while (--remaining);
        }
        Scaleform_Memory_pGlobalHeap->Free(entries);
    }
};

struct ResourceOwner
{
    const void* vtable;
    uintptr_t referenceCount;
    const void* providerVtable;
    void* provider;
    ResourceReference resources[2];
    StringArray names;
};

extern const void* DAT_142eeb118;
extern const void* DAT_142eeb130;
extern const void* DAT_142eeb0a8;
void Scaleform_RefCountImplCore_dtor(ResourceOwner* owner);

void Render_CacheablePrimitive_dtor(ResourceOwner* owner)
{
    owner->vtable = &DAT_142eeb118;
    owner->providerVtable = &DAT_142eeb130;

    ResourceReference* resource = owner->resources;
    size_t remaining = 2;
    do
    {
        resource->Reset();
        ++resource;
    } while (--remaining);

    owner->names.Destroy();

    resource = owner->resources + 2;
    int32_t last = 1;
    do
    {
        (--resource)->Release();
    } while (--last >= 0);

    owner->providerVtable = &DAT_142eeb0a8;
    return Scaleform_RefCountImplCore_dtor(owner);
}
}   // namespace f4m_14232ae90

// @f4 0x14232af70
// Scaleform::Render::ComplexMesh::~ComplexMesh   render_primitive.cpp:774
namespace f4m_14232af80 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ComplexMesh;
struct Object2_14232af80;
struct Object3_14232af80;
struct Object4_14232af80;
struct Object5_14232af80;
struct Object6_14232af80;
struct Object7_14232af80;

struct ComplexMesh
{
    ~ComplexMesh();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x40];
    Object7_14232af80* m58; // +0x58
    void* m60; // +0x60
    uint8_t pad68[0x38];
    Object2_14232af80* ma0; // +0xa0
    Object3_14232af80* ma8; // +0xa8
    uint8_t padb0[0x8];
    void* mb8; // +0xb8
    uint8_t padc0[0x30];
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x17];
    void* m108; // +0x108
    uint8_t pad110[0x10];
    void* m120; // +0x120
    unsigned __int64 m128; // +0x128
};

struct Object2_14232af80
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3_14232af80
{
    void* m0; // +0x0
};

struct Object4_14232af80
{
    Object5_14232af80* m0; // +0x0
};

struct Object5_14232af80
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object6_14232af80
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object7_14232af80
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

extern Object6_14232af80* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eeb040[];
extern unsigned char DAT_142eeb0f0[];
extern unsigned char DAT_142eeb100[];
void Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_ArrayDataBase_dtor_4(void*);
void* Render_MeshCacheItem_NotifyMeshRelease(void*, void*);

// src: PC_PDB_2019 0x14232af80
ComplexMesh::~ComplexMesh()
{
    this->m0 = DAT_142eeb0f0;
    this->m10 = DAT_142eeb100;
    if (this->ma0 != 0)
    {
        this->ma0->m8 = this->ma8;
        this->ma8->m0 = this->ma0;
        (*(__int64*)&this->ma0) = -1;
        (*(__int64*)&this->ma8) = -1;
    }
    if (this->mb8 != 0)
    {
        Render_MeshCacheItem_NotifyMeshRelease(this->mb8, this);
    }
    unsigned __int64 value4 = this->m128;
    void* value6 = (uint8_t*)this->m120 + (this->m128 - 1) * 8;
    Object4_14232af80* cur = (Object4_14232af80*)value6;
    unsigned __int64 cur2 = value4;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            cur->m0->vf2();
        }
        cur = (Object4_14232af80*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(this->m120);
    Scaleform_Memory_pGlobalHeap->vf12(this->m108);
    Scaleform_ArrayDataBase_dtor_4(&this->mf0);
    if (this->m60 != 0)
    {
        Scaleform_RefCountImpl_Release(this->m60);
    }
    if (this->m58 != 0)
    {
        this->m58->vf2();
    }
    this->m10 = DAT_142eeb040;
    Scaleform_RefCountImplCore_dtor(this);
}
}   // namespace f4m_14232af80

// @f4 0x14232b0d0
// Scaleform::Render::Mesh::~Mesh   render_primitive.cpp:40
namespace f4m_14232b0e0 {
struct MeshCacheItem14232b0e0;
struct Mesh14232b0e0;

struct NodeLink14232b0e0
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct RefCountVImpl14232b0e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
};

struct Deallocator14232b0e0
{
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
    virtual void Deallocate(void* data);
};

struct Mesh14232b0e0
{
    void* unk00;
    uint8_t unk08[8];
    void* unk10;
    NodeLink14232b0e0* prev;
    NodeLink14232b0e0* next;
    uint64_t unk28;
    uint8_t unk30[0x28];
    RefCountVImpl14232b0e0* unk58;
    void* unk60;
    uint8_t unk68[0x38];
    uint64_t count;
    void** first;
    void* second;
};

extern unsigned char DAT_142eeb040[];
extern unsigned char DAT_142eeb080[];
extern unsigned char DAT_142eeb090[];
extern Deallocator14232b0e0* Scaleform_Memory_pGlobalHeap;

extern "C" void Render_MeshCacheItem_NotifyMeshRelease(MeshCacheItem14232b0e0* item, Mesh14232b0e0* mesh);
extern "C" void Scaleform_RefCountImpl_Release(void* arg);
extern "C" void Scaleform_RefCountImplCore_dtor(Mesh14232b0e0* mesh);

// src: PC_PDB_2019 0x14232b0e0
void Render_Mesh_dtor(Mesh14232b0e0* obj)
{
    void** items;
    uint64_t count = obj->count;
    Mesh14232b0e0* self = obj;

    obj->unk00 = DAT_142eeb080;
    obj->unk10 = DAT_142eeb090;

    if (count > 2)
        items = obj->first;
    else
        items = (void **)(&obj->first);

    while (count != 0) {
        MeshCacheItem14232b0e0* item = (MeshCacheItem14232b0e0*)*items;
        --count;
        if (item != 0)
            Render_MeshCacheItem_NotifyMeshRelease(item, self);
        ++items;
    }

    if (self->unk28 != 0) {
        self->prev->unk10 = self->next;
        self->next->unk08 = self->prev;
        self->prev = (NodeLink14232b0e0*)(uintptr_t)-1;
        self->next = (NodeLink14232b0e0*)(uintptr_t)-1;
    }

    if (self->count > 2)
        Scaleform_Memory_pGlobalHeap->Deallocate(self->first);

    if (self->unk60 != 0)
        Scaleform_RefCountImpl_Release(self->unk60);

    if (self->unk58 != 0)
        self->unk58->Release();

    self->unk10 = DAT_142eeb040;
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace f4m_14232b0e0

// @f4 0x14232b1d0
// Scaleform::Render::MeshBase::~MeshBase
namespace f4m_14232b1e0 {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* DAT_142eeb040;

struct Cls_14232b1e0 {
    uint8_t unk00[0x10];
    void* vtable10;
    uint8_t unk18[0x40];
    void* ptr58;
    void* ptr60;
};

extern "C" void Render_MeshBase_dtor(Cls_14232b1e0* self)
{
    if (self->ptr60 != nullptr) {
        Scaleform_RefCountImpl_Release(self->ptr60);
    }
    if (self->ptr58 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(self->ptr58);
        reinterpret_cast<void(*)(void*)>(vtbl[2])(self->ptr58);
    }
    self->vtable10 = &DAT_142eeb040;
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace f4m_14232b1e0

// @f4 0x14232b210
// Scaleform::Render::Primitive::MeshEntry::~MeshEntry
namespace f4m_14232b220 {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void MatrixPoolImpl_DataHeader_Release(void* self);
extern "C" void* MatrixPoolImpl_HMatrix_NullHandle;

struct Obj_14232b220 {
    void* unk00;
    void* unk08;
};

extern "C" void Primitive_MeshEntry_dtor(Obj_14232b220* self)
{
    void* p = self->unk08;
    if (p != nullptr) {
        Scaleform_RefCountImpl_Release(p);
    }
    void* q = self->unk00;
    if (q != &MatrixPoolImpl_HMatrix_NullHandle) {
        MatrixPoolImpl_DataHeader_Release(*reinterpret_cast<void**>(q));
    }
}
}   // namespace f4m_14232b220

// @f4 0x14232b260
// Scaleform::Render::Primitive::~Primitive   render_primitive.cpp:497
namespace f4m_14232b270 {
struct EntryLinks
{
    EntryLinks* previous;
    EntryLinks* next;
};

struct LinkedEntry
{
    EntryLinks ownerLinks;
    EntryLinks registrationLinks;
    void* registration;
};

class EntryAllocator
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(LinkedEntry* entry);
};

struct EntryOwner
{
    const void* primaryVtable;
    uintptr_t referenceState;
    const void* secondaryVtable;
    void* ownerContext;
    void* retainedObject;
    EntryLinks entries;
    uintptr_t entryState;
    void* memberStorage;
};

extern int Primitive_Total;
extern const void* const DAT_142eeb0d0[];
extern const void* const DAT_142eeb0d8[];
extern const void* const DAT_142eeb0a8[];
extern EntryAllocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor(void* storage);
void Scaleform_RefCountNTSImpl_Release(void* object);
void Scaleform_RefCountImplCore_dtor(EntryOwner* owner);

// src: reasoned name from the owner and registration lists cleared during teardown
void DestroyLinkedEntryOwner(EntryOwner* owner)
{
    --Primitive_Total;
    owner->primaryVtable = DAT_142eeb0d0;
    EntryLinks* root = &owner->entries;
    owner->secondaryVtable = DAT_142eeb0d8;

    while (root->next != root)
    {
        LinkedEntry* entry = reinterpret_cast<LinkedEntry*>(owner->entries.next);
        EntryLinks* const unlinked = reinterpret_cast<EntryLinks*>(-1);
        entry->ownerLinks.previous->next = entry->ownerLinks.next;
        entry->ownerLinks.next->previous = entry->ownerLinks.previous;
        entry->ownerLinks.previous = unlinked;
        entry->ownerLinks.next = unlinked;

        if (entry->registration)
        {
            entry->registrationLinks.previous->next = entry->registrationLinks.next;
            entry->registrationLinks.next->previous = entry->registrationLinks.previous;
            entry->registrationLinks.previous = unlinked;
            entry->registrationLinks.next = unlinked;
            entry->registration = nullptr;
        }

        Scaleform_Memory_pGlobalHeap->Free(entry);
    }

    Scaleform_ArrayDataBase_dtor(&owner->memberStorage);
    if (owner->retainedObject)
        Scaleform_RefCountNTSImpl_Release(owner->retainedObject);

    owner->secondaryVtable = DAT_142eeb0a8;
    return Scaleform_RefCountImplCore_dtor(owner);
}
}   // namespace f4m_14232b270

// @f4 0x14232b350
// Scaleform::Render::PrimitiveFill::~PrimitiveFill   render_primitive.cpp:149
namespace f4m_14232b360 {
extern uint8_t DAT_142eeb0a0;

void Scaleform_HashSetBase_RemoveAlt_2(void* target, void** context);
void Scaleform_RefCountImpl_Release(void* item);
void Scaleform_RefCountNTSImplCore_dtor(void* obj);

struct Object_14232b360
{
    void* vtable;                  
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    void* items[2];                
    void* unk30;                   
    void* owner;                   
};

void Render_PrimitiveFill_dtor(Object_14232b360* object)
{
    object->vtable = &DAT_142eeb0a0;

    void* owner = object->owner;
    if (owner != 0)
    {
        void* self = object;
        Scaleform_HashSetBase_RemoveAlt_2((char*)owner + 0x18, &self);
    }

    void** item = &object->unk30;
    for (int i = 1; i >= 0; --i)
    {
        void* current = *--item;
        if (current != 0)
            Scaleform_RefCountImpl_Release(current);
    }

    return Scaleform_RefCountNTSImplCore_dtor(object);
}
}   // namespace f4m_14232b360

// @f4 0x14232b3c0
// Scaleform::Render::PrimitiveFillData::~PrimitiveFillData
namespace f4m_14232b3d0 {
struct Self
{
    uint8_t m_auGap00[0x10];
    void*   m_apField10[2];
};

extern "C" void Scaleform_RefCountImpl_Release(void* p);

void Render_PrimitiveFillData_dtor(Self* self)
{
    void** p = self->m_apField10 + 2;
    for (int i = 1; i >= 0; --i)
    {
        void* v = *--p;
        if (v)
            Scaleform_RefCountImpl_Release(v);
    }
}
}   // namespace f4m_14232b3d0

// @f4 0x14232b460
// Scaleform::Ptr<Scaleform::Render::Mesh>::operator=   sf_refcount.h:455
namespace f4m_14232b470 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_14232b470

// @f4 0x14232b4a0
// Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::operator=   sf_refcount.h:462
namespace f4m_14232b4b0 {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign_2(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign_2(Object* other)
{
    if (object)
        Scaleform_RefCountNTSImpl_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_14232b4b0

// @f4 0x14232b4e0
// Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::operator=   sf_refcount.h:447
namespace f4m_14232b4f0 {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* self);

struct RefCounted_142050850 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;
};

extern "C" RefCounted_142050850* Scaleform_Ptr_op_assign_3(RefCounted_142050850** self, RefCounted_142050850** other)
{
    RefCounted_142050850* incoming = *other;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted_142050850* current = *self;
    if (current != nullptr) {
        Scaleform_RefCountNTSImpl_Release(current);
    }
    *self = *other;
    return reinterpret_cast<RefCounted_142050850*>(self);
}
}   // namespace f4m_14232b4f0

// @f4 0x14232b550
// Scaleform::Render::PrimitiveFillData::operator==   render_primitive.h:533
namespace f4m_14232b560 {
// One (key, value) record. The two objects compared below each point at a run of these,
// and the run is walked pair by pair by the helper underneath.
struct KeyedPair
{
    uint32_t key;   // +0x00
    uint32_t value; // +0x04
};

// Start and end of such a run.
struct KeyedPairRun
{
    const KeyedPair* begin; // +0x00
    const KeyedPair* end;   // +0x08
};

// Two identifiers, two one-byte attributes, two 64-bit fields and, at +0x20, a run of
// keyed pairs the object refers to rather than owns.
struct KeyedPairOwner
{
    uint32_t id;             // +0x00
    uint32_t index;          // +0x04
    uint8_t flags;           // +0x08
    uint8_t kind;            // +0x09
    uint16_t reserved0a;     // +0x0a
    uint32_t reserved0c;     // +0x0c
    uint64_t field10;        // +0x10
    uint64_t field18;        // +0x18
    const KeyedPairRun* pairs; // +0x20
};

extern "C" {
// Walks two keyed-pair runs in step and reports whether every pair matches.
bool Render_VertexFormat_op_equals(const KeyedPairRun* lhs, const KeyedPairRun* rhs);
}

// Field-by-field equality for two keyed-pair owners. The run at +0x20 counts as equal when
// both objects point at the same one, and otherwise when it holds the same pairs.
bool Render_PrimitiveFillData_op_equals(const KeyedPairOwner* lhs, const KeyedPairOwner* rhs)
{
    if (lhs->id != rhs->id || lhs->index != rhs->index || lhs->flags != rhs->flags ||
        lhs->kind != rhs->kind || lhs->field10 != rhs->field10 ||
        lhs->field18 != rhs->field18) {
        return false;
    }

    const KeyedPairRun* lhsPairs = lhs->pairs;
    const KeyedPairRun* rhsPairs = rhs->pairs;

    if (lhsPairs != rhsPairs) {
        if (!Render_VertexFormat_op_equals(lhsPairs, rhsPairs)) {
            return false;
        }
    }

    return true;
}
}   // namespace f4m_14232b560

// @f4 0x14232b5b0
// Scaleform::Render::operator==   render_gradients.h:206
namespace f4m_14232b5c0 {
struct Arg1;
struct Type1_0;
struct Object;

struct Arg1
{
	Type1_0* p0;
	float f8;
};

struct Type1_0
{
	char pad00[0x28];
	unsigned __int64 u28;
};

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
	char pad38[0x8];
	float f40;
};

unsigned char Render_GradientData_op_equals(unsigned __int64, Type1_0*);

unsigned char Scaleform_Render_op_equals(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = Render_GradientData_op_equals(apThis->u30, apArg1->p0);
	Type1_0* v2;
	v2 = (Type1_0*)r0;
	if ((unsigned char)r0)
	{
	Type1_0* v0 = (Type1_0*)apArg1->p0;
	float v1 = apThis->f40;
	if (!v0->u28 || v1 == apArg1->f8)
	{
	return 1;
	}
	v2 = (Type1_0*)v0;
	}
	return 0;
}
}   // namespace f4m_14232b5c0

// @f4 0x14232b610
// Scaleform::Render::operator==   render_primitive.h:707
namespace f4m_14232b620 {
extern bool Render_VertexFormat_op_equals(void* object, void* other);

struct Target
{
    uint8_t unknown000[0x10];
    uint32_t first;
    uint32_t second;
    uint8_t third;
    uint8_t fourth;
    uint8_t unknown01a[0x6];
    void* fifth;
    void* sixth;
    void* seventh;
};

struct Source
{
    uint32_t first;
    uint32_t second;
    uint8_t third;
    uint8_t fourth;
    uint8_t unknown00a[0x6];
    void* fifth;
    void* sixth;
    void* seventh;
};

bool Scaleform_Render_op_equals_2(Target* object, Source* source)
{
    if (object->first != source->first ||
        object->second != source->second ||
        object->third != source->third ||
        object->fourth != source->fourth ||
        object->fifth != source->fifth ||
        object->sixth != source->sixth)
    {
        return false;
    }
    if (object->seventh != source->seventh && !Render_VertexFormat_op_equals(object->seventh, source->seventh))
    {
        return false;
    }
    return true;
}
}   // namespace f4m_14232b620

// @f4 0x14232b690
// Scaleform::Render::VertexFormat::operator==   render_vertex.h:176
namespace f4m_14232b6a0 {
// One (key, value) record.
struct KeyedPair
{
    uint32_t key;   // +0x00
    uint32_t value; // +0x04
};

// One side of the comparison: a run of keyed pairs reached through the pointer at +0x08.
// Nothing here reads +0x00, and the run has no end in view - it stops at the first pair
// whose value is zero.
struct KeyedPairList
{
    uint64_t field00;       // +0x00
    const KeyedPair* pairs; // +0x08
};

// Walks two keyed-pair runs in step and reports whether every pair matches. Bits 4-7 of a
// value hold a kind: 0x70 and 0x80 mark a pair that is stepped over on its own side without
// being compared. A value of zero on either side ends the walk, and the last pair still has
// to match.
bool Render_VertexFormat_op_equals(const KeyedPairList* lhs, const KeyedPairList* rhs)
{
    const KeyedPair* left = lhs->pairs;
    const KeyedPair* right = rhs->pairs;

    while (true) {
        // Zero or 0x10 for kinds 0x70 and 0x80.
        uint32_t leftKind = (left->value & 0xf0) - 0x70;
        if (leftKind == 0 || leftKind == 0x10) {
            ++left;
        }

        uint32_t rightKind = (right->value & 0xf0) - 0x70;
        if (rightKind == 0 || rightKind == 0x10) {
            ++right;
        }

        if (left->value == 0 || right->value == 0) {
            break;
        }

        if (left->key != right->key || left->value != right->value) {
            return false;
        }

        ++left;
        ++right;
    }

    return left->key == right->key && left->value == right->value;
}
}   // namespace f4m_14232b6a0

// @f4 0x14232b710
// Scaleform::Ptr<Scaleform::Render::Mesh>::operator!=   sf_refcount.h:431
namespace f4m_14232b720 {
struct Object_14232b720
{
    bool Scaleform_Ptr_op_differs(const void* other) const;

    void* value; // 0x00
};

// Compares the stored pointer.
bool Object_14232b720::Scaleform_Ptr_op_differs(const void* other) const
{
    return value != other;
}
}   // namespace f4m_14232b720

// @f4 0x14232b720
// Scaleform::Render::VertexElement::operator!=   render_vertex.h:151
namespace f4m_14232b730 {
// Reasoned: whether two (a, b) pairs differ.
struct FUN_14232b730_Pair
{
    bool Render_VertexElement_op_differs(const FUN_14232b730_Pair& other) const;
    bool operator==(const FUN_14232b730_Pair& other) const { return a == other.a && b == other.b; }

    uint32_t a;
    uint32_t b;
};

bool FUN_14232b730_Pair::Render_VertexElement_op_differs(const FUN_14232b730_Pair& other) const
{
    return !(*this == other);
}
}   // namespace f4m_14232b730

// @f4 0x14232b740
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexMesh::FillRecord,Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord,2>,Scaleform::ArrayDefaultPolicy> >::operator[]   sf_array.h:487
namespace f4m_14232b750 {
struct Elem_14232b750 { char data[0x38]; };

struct Arr_14232b750 {
    Elem_14232b750* items;
    Elem_14232b750* Scaleform_ArrayBase_op_at(uint64_t index);
};

Elem_14232b750* Arr_14232b750::Scaleform_ArrayBase_op_at(uint64_t index) { return &items[index]; }
}   // namespace f4m_14232b750

// @f4 0x14232b750
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix2x4<float>,Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>,2>,Scaleform::ArrayDefaultPolicy> >::operator[]   sf_array.h:487
namespace f4m_14232b760 {
struct Item_14232b760
{
    uint8_t unk00[0x20];
};

struct Object_14232b760
{
    Item_14232b760* Scaleform_ArrayBase_op_at_2(uint64_t index) const;

    Item_14232b760* items; // 0x00
};

// The address of the item at the index.
Item_14232b760* Object_14232b760::Scaleform_ArrayBase_op_at_2(uint64_t index) const
{
    return &items[index];
}
}   // namespace f4m_14232b760

// @f4 0x14232b760
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::MatrixPoolImpl::HMatrix,Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix,2>,Scaleform::ArrayDefaultPolicy> >::operator[]   sf_array.h:487
namespace f4m_14232b770 {
// src: REASONED returns the indexed address within the referenced array of pointer-sized words.
const uintptr_t* AddressOfIndirectWordSlot(const uintptr_t* const* values, ptrdiff_t index) {
    return *values + index;
}
}   // namespace f4m_14232b770

// @f4 0x14232b770
// Scaleform::Ptr<Scaleform::Render::UserDataState::Data>::operator Scaleform::Render::UserDataState::Data *   sf_refcount.h:534
namespace f4m_14232b780 {
// Record whose first word is the value this accessor returns.
struct Object
{
    void* unk00;   // 0x00
};

// Returns the record's leading word.
void* Render_UserDataState_Data(Object* self)
{
    return self->unk00;
}
}   // namespace f4m_14232b780

// @f4 0x14232b780
// Scaleform::Ptr<Scaleform::Render::Mesh>::operator Scaleform::Render::Mesh *   sf_refcount.h:534
namespace f4m_14232b790 {
__int64 operator_Scaleform_Render_Mesh(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14232b790

// @f4 0x14232b790
// Scaleform::Ptr<Scaleform::Render::MeshProvider>::operator Scaleform::Render::MeshProvider *   sf_refcount.h:534
namespace f4m_14232b7a0 {
struct Object_14232b7a0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t operator_Scaleform_Render_MeshProvider(const Object_14232b7a0* object)
{
    return object->value;
}
}   // namespace f4m_14232b7a0

// @f4 0x14232b7a0
// Scaleform::Ptr<Scaleform::Render::MeshProvider>::operator->   sf_refcount.h:532
namespace f4m_14232b7b0 {
__int64 Scaleform_Ptr_op_arrow(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14232b7b0

// @f4 0x14232b7b0
// Scaleform::Render::GradientImage::PtrHashFunctor::operator()   render_gradients.h:181
namespace f4m_14232b7c0 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	float f8;
};

void Render_GradientData_GetHashValue(unsigned __int64, float);

void GradientImage_PtrHashFunctor_op_call(void*, Arg1* apArg1)
{
	Render_GradientData_GetHashValue(apArg1->u0, apArg1->f8);
}
}   // namespace f4m_14232b7c0

// @f4 0x14232b7c0
// Scaleform::Render::GradientImage::PtrHashFunctor::operator()   render_gradients.h:177
namespace f4m_14232b7d0 {
struct Arg1;

struct Arg1
{
	char pad00[0x30];
	unsigned __int64 u30;
	char pad38[0x8];
	float f40;
};

void Render_GradientData_GetHashValue(unsigned __int64, float);

void GradientImage_PtrHashFunctor_op_call_2(void*, Arg1* apArg1)
{
	Render_GradientData_GetHashValue(apArg1->u30, apArg1->f40);
}
}   // namespace f4m_14232b7d0

// @f4 0x14232b7d0
// Scaleform::Render::PrimitiveFill::PtrHashFunctor::operator()   render_primitive.h:702
namespace f4m_14232b7e0 {
// Layout of the data hashed by PrimitiveFill_PtrHashFunctor_op_call.
struct HashInput {
    uint32_t field0;   // +0x00
    uint32_t field4;   // +0x04
    uint8_t  field8;   // +0x08
    uint8_t  field9;   // +0x09
    uint64_t field10;  // +0x10
    uint64_t field18;  // +0x18
    uint32_t* field20; // +0x20
};

// PrimitiveFill_PtrHashFunctor_op_call: combines several fields of the input into a 64-bit hash.
// The first argument is unused; the input lives in the second argument.
uint64_t PrimitiveFill_PtrHashFunctor_op_call(uint64_t /*unused*/, const HashInput* p)
{
    uint32_t t = ((uint32_t)p->field8 ^ ((uint32_t)p->field9 << 2)) << 2;
    uint64_t r = t;
    r ^= (uint64_t)(uint32_t)*p->field20;
    r ^= p->field10 >> 2;
    r ^= (uint64_t)p->field4;
    r ^= p->field18;
    r ^= (uint64_t)p->field0;
    return r;
}
}   // namespace f4m_14232b7e0

// @f4 0x14232b810
// Scaleform::Render::PrimitiveFill::PtrHashFunctor::operator()   render_primitive.h:700
namespace f4m_14232b820 {
struct HashState_14232b820
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
    uint8_t unk19;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t* unk30;
};

uint64_t PrimitiveFill_PtrHashFunctor_op_call_2(void* unused, const HashState_14232b820* state)
{
    uint32_t mixed = (state->unk19 << 2) ^ state->unk18;
    uint64_t hash = (uint64_t)(mixed << 2);
    hash ^= *state->unk30;
    hash ^= state->unk20 >> 2;
    hash ^= state->unk14;
    uint32_t field10 = (&state->unk10)[0];
    hash ^= (&state->unk28)[0];
    return hash ^ (&field10)[0];
}
}   // namespace f4m_14232b820

// @f4 0x14232b890
// Scaleform::Render::FillData::`default constructor closure'
namespace f4m_14232b8a0 {
struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	unsigned char u14;
	char pad15[0x3];
	void** pVtable18;
};
extern void* Render_VertexXY16iCF32_Format[];

void Render_FillData_default_constructor_closure(Object* apThis)
{
	apThis->u0 = 3;
	apThis->u8 = 0;
	apThis->u10 = 4;
	apThis->u14 = 0;
	apThis->pVtable18 = Render_VertexXY16iCF32_Format;
}
}   // namespace f4m_14232b8a0

// @f4 0x14232b8c0
// Scaleform::Ptr<Scaleform::Render::Image>::`scalar deleting destructor'
namespace f4m_14232b8d0 {
extern "C" void op_delete(void* ptr);

struct Cls_14232b8d0 {
    void* ptr;
};

extern "C" Cls_14232b8d0* Scaleform_Ptr_scalar_deleting_destructor(Cls_14232b8d0* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vtbl[2])(p);
    }
    if (flags & 1) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_14232b8d0

// @f4 0x14232b900
// Scaleform::RefCountBase<Scaleform::Render::CacheablePrimitive,67>::`scalar deleting destructor'
namespace f4m_14232b910 {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232b910

// @f4 0x14232b940
// Scaleform::RefCountBase<Scaleform::Render::MeshBase,68>::`scalar deleting destructor'
namespace f4m_14232b950 {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232b950

// @f4 0x14232b980
// Scaleform::RefCountBase<Scaleform::Render::Primitive,67>::`scalar deleting destructor'
namespace f4m_14232b990 {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_destructor_3(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232b990

// @f4 0x14232b9c0
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,67>::`scalar deleting destructor'
namespace f4m_14232b9d0 {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232b9d0

// @f4 0x14232ba00
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,68>::`scalar deleting destructor'
namespace f4m_14232ba10 {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232ba10

// @f4 0x14232ba40
// Scaleform::Render::CacheablePrimitive::`scalar deleting destructor'
namespace f4m_14232ba50 {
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
void Render_CacheablePrimitive_dtor(void* apThis);

void* Render_CacheablePrimitive_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_CacheablePrimitive_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232ba50

// @f4 0x14232ba80
// Scaleform::Render::ComplexMesh::`scalar deleting destructor'
namespace f4m_14232ba90 {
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
void Render_ComplexMesh_dtor(void* apThis);

void* Render_ComplexMesh_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_ComplexMesh_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232ba90

// @f4 0x14232bac0
// Scaleform::Render::ComplexMesh::FillRecord::`scalar deleting destructor'
namespace f4m_14232bad0 {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* ptr);
extern "C" void op_delete(void* ptr);

struct Cls_142075910 {
    void* unk00;
};

extern "C" Cls_142075910* ComplexMesh_FillRecord_scalar_deleting_destructor(Cls_142075910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        Scaleform_RefCountNTSImpl_Release(self->unk00);
    }
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_14232bad0

// @f4 0x14232bb00
// Scaleform::Render::MatrixPoolImpl::HMatrix::`scalar deleting destructor'
namespace f4m_14232bb10 {
extern "C" void MatrixPoolImpl_DataHeader_Release(void* self);
extern "C" void op_delete(void* ptr);
extern "C" void* MatrixPoolImpl_HMatrix_NullHandle;

extern "C" void* MatrixPoolImpl_HMatrix_scalar_deleting_destructor(void* self, uint32_t flags)
{
    void** obj = reinterpret_cast<void**>(self);
    void* inner = *obj;
    if (inner != &MatrixPoolImpl_HMatrix_NullHandle) {
        MatrixPoolImpl_DataHeader_Release(*reinterpret_cast<void**>(inner));
    }
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_14232bb10

// @f4 0x14232bb50
// Scaleform::Render::RenderQueueItem::Interface::`scalar deleting destructor'
namespace f4m_14232bb60 {
extern void* DAT_142eeb0a8[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** RenderQueueItem_Interface_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeb0a8;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_14232bb60

// @f4 0x14232bb80
// Scaleform::Render::Mesh::`scalar deleting destructor'
namespace f4m_14232bb90 {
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
void Render_Mesh_dtor(void* apThis);

void* Render_Mesh_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_Mesh_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232bb90

// @f4 0x14232bbc0
// Scaleform::Render::MeshBase::`scalar deleting destructor'
namespace f4m_14232bbd0 {
struct Object;
class Type1_58;
class Type_146577eb0;

struct Object
{
	char pad00[0x10];
	char* p10;
	char pad18[0x40];
	Type1_58* p58;
	unsigned __int64 u60;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char DAT_142eeb040[];
extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_RefCountImplCore_dtor(Object*);

Object* Render_MeshBase_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	unsigned __int64 v0 = apThis->u60;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	Type1_58* v1 = apThis->p58;
	if (v1)
	{
	v1->V2();
	}
	apThis->p10 = DAT_142eeb040;
	Scaleform_RefCountImplCore_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_14232bbd0

// @f4 0x14232bc30
// Scaleform::Render::Primitive::MeshEntry::`scalar deleting destructor'
namespace f4m_14232bc40 {
extern "C" void Scaleform_RefCountImpl_Release(void* p);
extern "C" void MatrixPoolImpl_DataHeader_Release(void* p);
extern "C" void op_delete(void* p);
extern "C" void* MatrixPoolImpl_HMatrix_NullHandle;

struct Cls_14232bc40 {
    void** vtable;
    void* unk08;
};

extern "C" Cls_14232bc40* Primitive_MeshEntry_scalar_deleting_destructor(Cls_14232bc40* self, uint32_t flags)
{
    void* p = self->unk08;
    if (p != nullptr) {
        Scaleform_RefCountImpl_Release(p);
    }
    void** vt = self->vtable;
    if (vt != &MatrixPoolImpl_HMatrix_NullHandle) {
        MatrixPoolImpl_DataHeader_Release(vt[0]);
    }
    if (flags & 1) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_14232bc40

// @f4 0x14232bc80
// Scaleform::Render::MeshStagingNode::`scalar deleting destructor'
namespace f4m_14232bc90 {
extern void* DAT_142eeb040[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Render_MeshStagingNode_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeb040;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_14232bc90

// @f4 0x14232bcb0
// Scaleform::Render::Primitive::`scalar deleting destructor'
namespace f4m_14232bcc0 {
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
void Render_Primitive_dtor(void* apThis);

void* Render_Primitive_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_Primitive_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232bcc0

// @f4 0x14232bcf0
// Scaleform::Render::PrimitiveFill::`scalar deleting destructor'
namespace f4m_14232bd00 {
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
void Render_PrimitiveFill_dtor(void* apThis);

void* Render_PrimitiveFill_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_PrimitiveFill_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232bd00

// @f4 0x14232bd50
// Scaleform::Render::PrimitiveBatch::CalcMeshSizes   render_primitive.cpp:745
namespace f4m_14232bd60 {
struct PendingRange
{
    PendingRange* next;
    PendingRange* previous;
    uint8_t rangeState[0x38];
    uint32_t length;
    uint32_t remaining;
};

struct RangeMetrics
{
    uint8_t rangeState[0x44];
    uint32_t visible;
    uint32_t total;
};

struct RangeEntry
{
    void* range;
    RangeMetrics* metrics;
};

struct RangeCache
{
    uint8_t cacheState[0x28];
    PendingRange* next;
    PendingRange* previous;
    uintptr_t entryState;
    RangeEntry* entries;
    uint32_t total;
    uint32_t capacity;
    uintptr_t updateState;
    uint32_t applied;

    void UpdatePendingRanges()
    {
        uint32_t remaining = total;
        if (applied < remaining)
        {
            PendingRange* sentinel = reinterpret_cast<PendingRange*>(&next);
            for (PendingRange* range = next; range != sentinel; range = range->next)
            {
                remaining -= range->length;
                range->remaining = remaining;
                if (remaining < applied)
                {
                    break;
                }
            }
            applied = total;
        }
    }
};

struct RangeView
{
    uint8_t viewState[0x28];
    uint32_t mode;
    uint8_t displayState[0x14];
    RangeCache* cache;
    uint32_t count;
    uint32_t first;
};

void Render_PrimitiveBatch_CalcMeshSizes(RangeView* view, uint32_t* visibleCount, uint32_t* totalCount)
{
    view->cache->UpdatePendingRanges();
    uint32_t count;
    if (view->mode == 2)
    {
        count = 1;
    }
    else
    {
        count = view->count;
    }
    uint32_t visible = 0;
    uint32_t total = 0;
    if (count)
    {
        const RangeCache* cache = view->cache;
        uint32_t index = view->first;
        const RangeEntry* entries = cache->entries;
        size_t remaining = count;
        do
        {
            const RangeMetrics* metrics = entries[index++].metrics;
            visible += metrics->visible;
            total += metrics->total;
        } while (--remaining);
        *visibleCount = visible;
        *totalCount = total;
    }
    else
    {
        *visibleCount = 0;
        *totalCount = 0;
    }
}
}   // namespace f4m_14232bd60

// @f4 0x14232bed0
// Scaleform::Render::PrimitiveFillData::CheckVertexFormat   render_primitive.cpp:101
namespace f4m_14232bee0 {
// src: PC_PDB_2019 0x14232bee0
namespace Scaleform { namespace Render {
enum PrimitiveFillType { PFT_None = 0 };
enum VertexElementType { VET_C=0x200, VET_E=0x1211, VET_U=0x300, VET_W=0x2211 };
struct VertexElement { unsigned int a; unsigned int field; };
struct VertexFormat {
    unsigned int Size; unsigned int pad0; VertexElement* pElements; char pad1[0x10];
    const VertexElement* GetElement(unsigned int, unsigned int) const;
    bool HasUsage(VertexElementType) const;
};
struct PrimitiveFillData { static bool CheckVertexFormat(PrimitiveFillType, const VertexFormat*); };
extern const char* Scaleform_Render_PrimitiveFill_FormatCheck[];
bool PrimitiveFillData::CheckVertexFormat(PrimitiveFillType fill, const VertexFormat* format)
{
    const VertexElement* e = format->pElements;
    unsigned int field = e->field;
    for (; field; ++e, field = e->field) {
        if ((field & 0xf00) == 0x100) goto found;
    }
    return false;
found:
    const char* s = Scaleform_Render_PrimitiveFill_FormatCheck[(int)fill];
    for (; *s; ++s) {
        switch (*s) {
        case 'C': if (!format->HasUsage((VertexElementType)0x200)) return false; break;
        case 'E': if (!format->GetElement((unsigned int)0x1211, (unsigned int)0xffff)) return false; break;
        case 'U': if (!format->HasUsage((VertexElementType)0x300)) return false; break;
        case 'W': if (!format->GetElement((unsigned int)0x2211, (unsigned int)0xffff)) return false; break;
        default: break;
        }
    }
    return true;
}
} }
}   // namespace f4m_14232bee0

// @f4 0x14232bfc0
// Scaleform::HashSetBase<Scaleform::Render::GradientImage *,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Gr   sf_hash.h:236
namespace f4m_14232bfd0 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_14232bfd0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_14232bfd0* data;
};

void Scaleform_HashSetBase_Clear(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_14232bfd0

// @f4 0x14232c020
// Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *,Scaleform::Render::PrimitiveFill::PtrHashFunctor,Scaleform::Render::PrimitiveFill::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Pr   sf_hash.h:236
namespace f4m_14232c030 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_14232c030
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_14232c030* data;
};

void Scaleform_HashSetBase_Clear_2(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_14232c030

// @f4 0x14232c080
// Scaleform::Render::PrimitiveBatch::ClearCacheItem   render_primitive.h:1093
namespace f4m_14232c090 {
struct List_14232c090 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t next;
    uint64_t prev;
    uint64_t count;
};

extern "C" void Render_PrimitiveBatch_ClearCacheItem(List_14232c090* self)
{
    if (self->count != 0) {
        uint64_t next = self->next;
        uint64_t prev = self->prev;
        *reinterpret_cast<uint64_t*>(next + 8) = prev;
        uint64_t prev2 = self->prev;
        uint64_t next2 = self->next;
        *reinterpret_cast<uint64_t*>(prev2) = next2;
        self->next = 0xFFFFFFFFFFFFFFFFULL;
        self->prev = 0xFFFFFFFFFFFFFFFFULL;
        self->count = 0;
    }
}
}   // namespace f4m_14232c090

// @f4 0x14232c0c0
// Scaleform::Render::MeshCacheItemUseNode::ClearMeshItem   render_primitive.h:994
namespace f4m_14232c0d0 {
struct ListNode_14232c0d0
{
    ListNode_14232c0d0* prev;   
    ListNode_14232c0d0* next;   
};

struct ListHead_14232c0d0
{
    ListNode_14232c0d0* head;   
    ListNode_14232c0d0* tail;   
    uint64_t count;   
};

void Render_MeshCacheItemUseNode_ClearMeshItem(ListHead_14232c0d0* list)
{
    if (list->count != 0)
    {
        list->head->next = list->tail;
        list->tail->prev = list->head;
        list->head = (ListNode_14232c0d0*)-1;
        list->tail = (ListNode_14232c0d0*)-1;
        list->count = 0;
    }
}
}   // namespace f4m_14232c0d0

// @f4 0x14232c100
// Scaleform::ConstructorMov<Scaleform::Render::ComplexMesh::FillRecord>::Construct   sf_allocator.h:321
namespace f4m_14232c110 {
// Reasoned: clears a pointer slot (the slot may be NULL).
void Scaleform_ConstructorMov_Construct(void** slot)
{
    if (slot)
        *slot = NULL;
}
}   // namespace f4m_14232c110

// @f4 0x14232c110
// Scaleform::ConstructorMov<Scaleform::Render::ComplexMesh::FillRecord>::Construct   sf_allocator.h:326
namespace f4m_14232c120 {
// Non-thread-safe reference-counted object: count at +8.
struct RefCountNTS
{
    void* vtable;
    int refCount;

    void AddRef() { ++refCount; }
};

template <class C>
struct Ptr
{
    C* pObject;

    Ptr(const Ptr& source)
    {
        if (source.pObject)
            source.pObject->AddRef();
        pObject = source.pObject;
    }
};

struct ValuePair
{
    uint32_t first;
    uint32_t second;
};

struct Entry
{
    Ptr<RefCountNTS> object;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1C;
    void* unk20;
    uint32_t unk28;
    ValuePair unk2C;
    uint32_t unk34;
};

// Copy-constructs an entry in place.
void Scaleform_ConstructorMov_Construct_2(void* memory, const Entry& source)
{
    ::new (memory) Entry(source);
}
}   // namespace f4m_14232c120

// @f4 0x14232c160
// Scaleform::ConstructorMov<Scaleform::Render::Primitive::MeshEntry>::Construct   sf_allocator.h:321
namespace f4m_14232c170 {
extern uint8_t MatrixPoolImpl_HMatrix_NullHandle;

void Scaleform_ConstructorMov_Construct_3(uint64_t* p)
{
    if (p != nullptr)
    {
        *p = (uint64_t)&MatrixPoolImpl_HMatrix_NullHandle;
        p[1] = 0;
    }
}
}   // namespace f4m_14232c170

// @f4 0x14232c240
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Image> >::Construct   sf_allocator.h:326
namespace f4m_14232c250 {
extern "C" void Scaleform_ConstructorMov_Construct_4(void* self, void** src)
{
    if (self == nullptr) {
        return;
    }
    void* value = *src;
    if (value != nullptr) {
        void** vtable = *reinterpret_cast<void***>(value);
        reinterpret_cast<void(*)(void*)>(vtable[1])(value);
    }
    *reinterpret_cast<void**>(self) = *src;
}
}   // namespace f4m_14232c250

// @f4 0x14232c3c0
// Scaleform::Render::PrimitiveBatch::Create   render_primitive.cpp:729
namespace f4m_14232c3d0 {
// src: PC_PDB_2019 0x14232c3d0

struct AllocInterface {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, void* info = 0) = 0;
};

extern "C" AllocInterface* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {

class Primitive;
struct VertexFormat;

typedef struct {
    void* pPrev;
    void* pNext;
    void* pMeshItem;
} MeshCacheItemUseNode;

class PrimitiveBatch {
public:
    enum BatchType {
        Batch_None = 0
    };

    void* pPrev;
    void* pNext;
    MeshCacheItemUseNode MeshNode;
    BatchType Type;
    const VertexFormat* pFormat;
    bool LargeMesh;
    Primitive* pPrimitive;
    unsigned int MeshCount;
    unsigned int MeshIndex;

    static PrimitiveBatch* Create(Primitive* p, BatchType type, unsigned int meshIndex, unsigned int meshCount);
};

PrimitiveBatch* PrimitiveBatch::Create(Primitive* p, BatchType type, unsigned int meshIndex, unsigned int meshCount)
{
    PrimitiveBatch* batch = (PrimitiveBatch*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, sizeof(PrimitiveBatch), 0);
    batch->MeshNode.pMeshItem = 0;
    batch->Type = type;
    batch->pFormat = 0;
    batch->LargeMesh = false;
    batch->pPrimitive = p;
    batch->MeshCount = meshCount;
    batch->MeshIndex = meshIndex;
    return batch;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14232c3d0

// @f4 0x14232c430
// Scaleform::Render::PrimitiveFillManager::CreateFill   render_primitive.cpp:203
namespace f4m_14232c440 {
// src: PC_PDB_2019 0x14232c440 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (slot 0, member)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { ++RefCount; }
    };

    template <class Parent, int Group>
    class RefCountBaseStatImpl : public Parent
    {
    };

    template <class T, int Group>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Group>
    {
    };

    template <class T, int Group>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Group>
    {
    };

    // src: PDB 1.10.155 (member, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Hasher>
    class HashsetCachedEntry
    {
    public:
        HashsetCachedEntry(const T& key, __int64 next) : NextInChain(next), Value(key) {}
        HashsetCachedEntry(const HashsetCachedEntry& other)
            : NextInChain(other.NextInChain), HashValue(other.HashValue), Value(other.Value)
        {
        }

        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
        void SetCachedHash(unsigned __int64 hashValue) { HashValue = hashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, GetAlt, Add, findIndexAlt, findIndexCore, add)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        // finds the entry for a key of another type; copies its value out when asked
        template <class Key>
        bool GetAlt(const Key& key, T* pvalue) const
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
            {
                if (pvalue)
                {
                    *pvalue = E(index).Value;
                }
                return true;
            }
            return false;
        }

        template <class Ref>
        void Add(void* pmemAddr, const Ref& key)
        {
            const unsigned __int64 hashValue = Hasher()(key);
            add(pmemAddr, key, hashValue);
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        EntryType& E(unsigned __int64 index) { return reinterpret_cast<EntryType*>(pTable + 1)[index]; }
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Key>
        __int64 findIndexAlt(const Key& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hashValue = AltHasher()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class Key>
        __int64 findIndexCore(const Key& key, unsigned __int64 hashValue) const;

        void CheckExpand(void* pmemAddr);

        template <class Ref>
        void add(void* pmemAddr, const Ref& key, unsigned __int64 hashValue)
        {
            CheckExpand(pmemAddr);
            hashValue &= pTable->SizeMask;

            pTable->EntryCount++;

            const __int64 index = hashValue;
            EntryType* home = &E(index);

            if (home->IsEmpty())
            {
                ::new (home) EntryType(key, -1);
            }
            else
            {
                // the next free slot after the natural one
                __int64 freeIndex = index;
                do
                {
                    freeIndex = (freeIndex + 1) & pTable->SizeMask;
                } while (!E(freeIndex).IsEmpty());

                EntryType* freeEntry = &E(freeIndex);

                if (home->GetCachedHash(pTable->SizeMask) == (unsigned __int64)index)
                {
                    // the slot heads this key's own chain: its entry moves to the free slot and the new one goes first
                    ::new (freeEntry) EntryType(*home);
                    home->Value = key;
                    home->NextInChain = freeIndex;
                }
                else
                {
                    // the slot holds an entry of another chain: that entry moves to the free slot, its chain relinked
                    __int64 chainIndex = home->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryType* link = &E(chainIndex);
                        if (link->NextInChain == index)
                        {
                            ::new (freeEntry) EntryType(*home);
                            link->NextInChain = freeIndex;
                            break;
                        }
                        chainIndex = link->NextInChain;
                    }

                    home->Value = key;
                    home->NextInChain = -1;
                }
            }

            home->SetCachedHash(hashValue);
        }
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

    // src: PDB 1.10.155 (base)
    template <class T, class Hasher, class AltHasher, int Id, class EntryType>
    class HashSetLH : public HashSet<T, Hasher, AltHasher, AllocatorLH<T, Id>, EntryType>
    {
    };

    namespace Render
    {
        class Texture;
        class PrimitiveFillManager;

        // src: PDB 1.10.155 (enum type)
        enum PrimitiveFillType : int
        {
        };

        // src: PDB 1.10.155 (member, ToColor32); the PDB's two-member union as the used member plus a gap member
        class Color
        {
        public:
            unsigned long ToColor32() const { return Raw; }

            union
            {
                unsigned long Raw;
                uint8_t unknown000[0x4];
            };
        };

        // src: PDB 1.10.155 (member)
        struct ImageFillMode
        {
            unsigned char Fill;
        };

        // src: PDB 1.10.155 (member)
        struct VertexFormat
        {
            unsigned int Size;
            uint8_t unknown004[0x14];
        };

        // src: PDB 1.10.155 (members, GetHashValue)
        struct PrimitiveFillData
        {
            // the type, colour, fill modes, both textures and the vertex size mixed into one key
            unsigned __int64 GetHashValue() const
            {
                return Type ^ SolidColor.ToColor32() ^ (FillModes[0].Fill << 2) ^ (FillModes[1].Fill << 4) ^
                       (reinterpret_cast<unsigned __int64>(Textures[0].GetPtr()) >> 2) ^
                       reinterpret_cast<unsigned __int64>(Textures[1].GetPtr()) ^ pFormat->Size;
            }

            PrimitiveFillType Type;
            Color SolidColor;
            ImageFillMode FillModes[2];
            Ptr<Texture> Textures[2];
            const VertexFormat* pFormat;
        };

        // src: PDB 1.10.155 (base, members, GetHashValue, SetManager, PtrHashFunctor with its operator())
        class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, 71>
        {
        public:
            unsigned __int64 GetHashValue() const { return Data.GetHashValue(); }
            void SetManager(PrimitiveFillManager* manager) { pManager = manager; }

            struct PtrHashFunctor
            {
                unsigned __int64 operator()(const PrimitiveFill* fill) const { return fill->GetHashValue(); }
                unsigned __int64 operator()(const PrimitiveFillData& data) const { return data.GetHashValue(); }
            };

            const PrimitiveFillData Data;
            PrimitiveFillManager* pManager;
        };

        // src: PDB 1.10.155 (base, slot 0, slot 28)
        class HAL : public RefCountBase<HAL, 65>
        {
        public:
            virtual ~HAL();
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
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual PrimitiveFill* CreatePrimitiveFill(const PrimitiveFillData& data);
        };

        // src: PDB 1.10.155 (base, members, CreateFill)
        class PrimitiveFillManager : public RefCountBase<PrimitiveFillManager, 71>
        {
        public:
            PrimitiveFill* CreateFill(const PrimitiveFillData& initdata);

            HAL* pHAL;
            HashSetLH<PrimitiveFill*, PrimitiveFill::PtrHashFunctor, PrimitiveFill::PtrHashFunctor, 2,
                      HashsetCachedEntry<PrimitiveFill*, PrimitiveFill::PtrHashFunctor> >
                FillSet;
            uint8_t unknown020[0x8];
        };

        // an existing fill with the same data is shared; otherwise the HAL makes one and the set keeps it
        PrimitiveFill* PrimitiveFillManager::CreateFill(const PrimitiveFillData& initdata)
        {
            PrimitiveFill* fill = 0;

            if (FillSet.GetAlt(initdata, &fill))
            {
                fill->AddRef();
            }
            else
            {
                fill = pHAL->CreatePrimitiveFill(initdata);
                if (!fill)
                {
                    return 0;
                }
                FillSet.Add(fill);
                fill->SetManager(this);
            }
            return fill;
        }
    }
}
}   // namespace f4m_14232c440

// @f4 0x14232cb90
// Scaleform::ConstructorMov<Scaleform::Render::Primitive::MeshEntry>::Destruct   sf_allocator.h:359
namespace f4m_14232cba0 {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void MatrixPoolImpl_DataHeader_Release(void* self);
extern "C" void* MatrixPoolImpl_HMatrix_NullHandle;

struct Obj_14232b220 {
    void* unk00;
    void* unk08;
};

extern "C" void Scaleform_ConstructorMov_Destruct(Obj_14232b220* self)
{
    void* p = self->unk08;
    if (p != nullptr) {
        Scaleform_RefCountImpl_Release(p);
    }
    void* q = self->unk00;
    if (q != &MatrixPoolImpl_HMatrix_NullHandle) {
        MatrixPoolImpl_DataHeader_Release(*reinterpret_cast<void**>(q));
    }
}
}   // namespace f4m_14232cba0

// @f4 0x14232cc20
// Scaleform::ConstructorMov<Scaleform::Render::ComplexMesh::FillRecord>::DestructArray   sf_allocator.h:365
namespace f4m_14232cc30 {
namespace Scaleform {

struct RefCountNTSImpl {
    void Release() const;
};

namespace Render {

struct PrimitiveFill : RefCountNTSImpl {};

struct VertexFormat {};

namespace ComplexMesh {

struct FillRecord {
    PrimitiveFill* pFill;             // 0
    const VertexFormat* pFormats[2];  // 8
    unsigned int IndexOffset;         // 24
    unsigned int IndexCount;          // 28
    unsigned __int64 VertexByteOffset;// 32
    unsigned int VertexCount;         // 40
    unsigned int FillMatrixIndex[2];  // 44
    unsigned int MergeFlags;          // 52
};

} // namespace ComplexMesh
} // namespace Render

template<class T>
struct ConstructorMov {
    static void DestructArray(T* p, size_t count);
};

// src: PC_PDB_2019 0x14232cc30
void ConstructorMov<Render::ComplexMesh::FillRecord>::DestructArray(
    Render::ComplexMesh::FillRecord* p, size_t count)
{
    size_t i = count;
    Render::ComplexMesh::FillRecord* cur = p + count;
    while (i) {
        if (cur[-1].pFill)
            cur[-1].pFill->Release();
        --cur;
        --i;
    }
}

} // namespace Scaleform
}   // namespace f4m_14232cc30

// @f4 0x14232cc70
// Scaleform::ConstructorMov<Scaleform::Render::Primitive::MeshEntry>::DestructArray   sf_allocator.h:365
namespace f4m_14232cc80 {
// An array of 16-byte entries destroyed from the last to the first: each entry releases its object at +8 (when
// set) and then its shared data block at +0 unless it is the global empty block.
struct SharedData_14232cc80
{
	void* m_payload;
};

void Scaleform_RefCountImpl_Release(void* a_object);
void MatrixPoolImpl_DataHeader_Release(void* a_payload);

extern SharedData_14232cc80 MatrixPoolImpl_HMatrix_NullHandle;

struct Entry_14232cc80
{
	SharedData_14232cc80* m_data;
	void* m_object;

	~Entry_14232cc80()
	{
		if (m_object)
			Scaleform_RefCountImpl_Release(m_object);
		if (m_data != &MatrixPoolImpl_HMatrix_NullHandle)
			MatrixPoolImpl_DataHeader_Release(m_data->m_payload);
	}
};

void Scaleform_ConstructorMov_DestructArray(Entry_14232cc80* a_entries, unsigned long long a_count)
{
	a_entries += a_count - 1;
	for (unsigned long long i = 0; i < a_count; ++i, --a_entries)
		a_entries->~Entry_14232cc80();
}
}   // namespace f4m_14232cc80

// @f4 0x14232ccf0
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Image> >::DestructArray   sf_allocator.h:365
namespace f4m_14232cd00 {
class Releasable {
public:
    virtual void v00();
    virtual void v01();
    virtual void Release();
};

// Releases count objects, last to first.
void Scaleform_ConstructorMov_DestructArray_2(Releasable** objects, size_t count) {
    Releasable** current = objects + count - 1;
    while (count) {
        if (*current) {
            (*current)->Release();
        }
        --current;
        --count;
    }
}
}   // namespace f4m_14232cd00

// @f4 0x14232cd40
// Scaleform::ConstructorMov<Scaleform::Render::MatrixPoolImpl::HMatrix>::DestructArray   sf_allocator.h:365
namespace f4m_14232cd50 {
namespace Scaleform {
namespace Render {
namespace MatrixPoolImpl {

struct DataHeader;

struct EntryHandle {
    DataHeader* pData;
};

struct HMatrix {
    EntryHandle* pHandle;
};

} // namespace MatrixPoolImpl
} // namespace Render
} // namespace Scaleform

using Scaleform::Render::MatrixPoolImpl::DataHeader;
using Scaleform::Render::MatrixPoolImpl::EntryHandle;
using Scaleform::Render::MatrixPoolImpl::HMatrix;

extern EntryHandle MatrixPoolImpl_HMatrix_NullHandle;
void MatrixPoolImpl_DataHeader_Release(DataHeader* p);

// src: PC_PDB_2019 0x14232cd50
void Scaleform_ConstructorMov_DestructArray_3(HMatrix* p, unsigned __int64 count)
{
    HMatrix* it = p + count - 1;
    if (count == 0)
        return;
    unsigned __int64 n = count;
    do {
        EntryHandle* h = it->pHandle;
        if (h != &MatrixPoolImpl_HMatrix_NullHandle)
            MatrixPoolImpl_DataHeader_Release(h->pData);
        --it;
    } while (--n != 0);
}
}   // namespace f4m_14232cd50

// @f4 0x14232cdb0
// Scaleform::Render::BlendPrimitive::EmitToHAL   render_primitive.cpp:1055
namespace f4m_14232cdc0 {
struct Object
{
    uint8_t unknown000[0x40];
    int32_t unknown040;
};

struct Prefix
{
    uint8_t unknown000[0x10];
};

struct Derived : Prefix, Object
{
};

struct Manager
{
    void* unknown000;
    uint8_t unknown008[0x100];
    void* unknown108;
    void* unknown110;
};

struct Handler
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138(Derived* object);
    virtual void unknown140(Object* object);
};

void Render_BlendPrimitive_EmitToHAL(Object* object, Object* other, Manager* manager)
{
    if (other == manager->unknown108)
        return;
    manager->unknown108 = other;
    manager->unknown110 = nullptr;
    if (object->unknown040 < 0x14)
        ((Handler*)manager->unknown000)->unknown138(static_cast<Derived*>(object));
    else
        ((Handler*)manager->unknown000)->unknown140(object);
}
}   // namespace f4m_14232cdc0

// @f4 0x14232ce00
// Scaleform::Render::FilterPrimitive::EmitToHAL   render_primitive.cpp:1010
namespace f4m_14232ce10 {
struct EventPrefix
{
    uint8_t unknown000[0x10];
};

struct EventBody
{
    uint8_t unknown000[0x40];
    uint64_t unknown040;
};

struct Event : EventPrefix, EventBody
{
};

struct Listener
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178(Event* event);
    virtual void unknown180(EventBody* event);
};

struct Manager
{
    Listener* unknown000;
    uint8_t unknown008[0x100];
    void* unknown108;
    uint64_t unknown110;
};

void Render_FilterPrimitive_EmitToHAL(EventBody* event, void* value, Manager* manager)
{
    if (value == manager->unknown108)
        return;
    manager->unknown108 = value;
    manager->unknown110 = 0;
    if (event->unknown040 != 0)
        manager->unknown000->unknown178(static_cast<Event*>(event));
    else
        manager->unknown000->unknown180(event);
}
}   // namespace f4m_14232ce10

// @f4 0x14232ce50
// Scaleform::Render::RenderQueueItem::Interface::EmitToHAL   render_primitive.h:865
namespace f4m_14232ce60 {
// Does nothing (an empty override or callback).
void RenderQueueItem_Interface_EmitToHAL()
{
}
}   // namespace f4m_14232ce60

// @f4 0x14232ce60
// Scaleform::Render::MaskPrimitive::EmitToHAL   render_primitive.cpp:942
namespace f4m_14232ce70 {
class DispatchInterface14232ce70_14 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

void Render_MaskPrimitive_EmitToHAL(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg3 + 0x30);
    if (value1 != 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg3);
    reinterpret_cast<DispatchInterface14232ce70_14*>(value2)->Invoke((arg1 + 0xfffffffffffffff0ULL));
    return;
}
}   // namespace f4m_14232ce70

// @f4 0x14232ce80
// Scaleform::Render::ProjectionMatrix3DPrimitive::EmitToHAL   render_primitive.cpp:1095
namespace f4m_14232ce90 {
// src: reasoned - forwards the current selection to one of two sinks.

struct Self
{
    char m_pad0[0x10];
    char m_inner[0x40];
    bool m_b50;
};

void Render_HAL_PushProj3D(void* sink, void* inner);
void Render_HAL_PopProj3D(void* sink);

void Render_ProjectionMatrix3DPrimitive_EmitToHAL(Self* self, void* unused, void** selection)
{
    if (self->m_b50)
        Render_HAL_PushProj3D(*selection, &self->m_inner);
    else
        Render_HAL_PopProj3D(*selection);
}
}   // namespace f4m_14232ce90

// @f4 0x14232cea0
// Scaleform::Render::UserDataPrimitive::EmitToHAL   render_primitive.cpp:1106
namespace f4m_14232ceb0 {
class FUN_14232ceb0_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();    virtual void Attach(void* value); // 0x240
    virtual void Detach(void* value); // 0x248
};

// Reasoned: attaches the value (0x08) to the target, or detaches when there is none.
struct FUN_14232ceb0_Owner
{
    void Render_UserDataPrimitive_EmitToHAL(void* unused, FUN_14232ceb0_Target** target);

    uint64_t unk00;
    void*    value; // 0x08
};

void FUN_14232ceb0_Owner::Render_UserDataPrimitive_EmitToHAL(void* unused, FUN_14232ceb0_Target** target)
{
    if (value)
        (*target)->Attach(value);
    else
        (*target)->Detach(value);
}
}   // namespace f4m_14232ceb0

// @f4 0x14232cec0
// Scaleform::Render::ViewMatrix3DPrimitive::EmitToHAL   render_primitive.cpp:1084
namespace f4m_14232ced0 {
extern "C" {
    extern void Render_HAL_PushView3D(void* rcx, void* rdx);
    extern void Render_HAL_PopView3D(void* rcx);
}

struct FUN_14232ced0_Target
{
    uint8_t unk00[0x40];
    uint8_t flag_40;
    uint8_t unk41[0x1F];
};

void Render_ViewMatrix3DPrimitive_EmitToHAL(FUN_14232ced0_Target* rcx, void* rdx, void* r8)
{
    if (rcx->flag_40 != 0)
    {
        void* target_rdx = (void*)((uint8_t*)rcx + 0x10);
        void* r8_ptr = *(void**)r8;
        Render_HAL_PushView3D(r8_ptr, target_rdx);
    }
    else
    {
        void* r8_ptr = *(void**)r8;
        Render_HAL_PopView3D(r8_ptr);
    }
}
}   // namespace f4m_14232ced0

// @f4 0x14232cee0
// Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *,2>::GetBuffer   render_containers.h:1301
namespace f4m_14232cef0 {
struct SmallArray_14232cef0
{
    uint64_t count;     // 0x00
    union
    {
        void* heap;     // 0x08
        void* inlineData[2];
    };
};

void* Render_ArrayReserveLH_Mov_GetBuffer(SmallArray_14232cef0* array)
{
    return array->count > 2 ? array->heap : (void*)array->inlineData;
}
}   // namespace f4m_14232cef0

// @f4 0x14232cef0
// Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *,2>::GetBuffer   render_containers.h:1300
namespace f4m_14232cf00 {
// A buffer of pointers kept in place while it holds up to two, on the heap beyond that.
struct SmallPointerBuffer_14232cf00
{
	unsigned __int64 m_capacity;  // 00
	void** m_heap;                // 08 (the first in-place slot when the capacity is two or less)
	void* m_second;               // 10

	void** Render_ArrayReserveLH_Mov_GetBuffer_2();
};

// The start of the storage: the heap block when the capacity exceeds two, else the in-place slots.
void** SmallPointerBuffer_14232cf00::Render_ArrayReserveLH_Mov_GetBuffer_2()
{
	return m_capacity > 2 ? m_heap : reinterpret_cast<void**>(&m_heap);
}
}   // namespace f4m_14232cf00

// @f4 0x14232cf00
// Scaleform::Render::CacheablePrimitive::GetCacheResults   render_primitive.cpp:963
namespace f4m_14232cf10 {
struct Source
{
    uint8_t unknown000[0x20];
    uint64_t unknown020[1];
};

void Render_CacheablePrimitive_GetCacheResults(const Source* source, uint64_t* dest, uint32_t count)
{
    uint32_t index = 0;
    if (count == 0)
        return;

    do
    {
        if (index < count)
            dest[index] = source->unknown020[index];
        else
            dest[index] = 0;
        ++index;
    } while (index < count);
}
}   // namespace f4m_14232cf10

// @f4 0x14232cf30
// Scaleform::HashsetCachedEntry<Scaleform::Render::GradientImage *,Scaleform::Render::GradientImage::PtrHashFunctor>::GetCachedHash   sf_hash.h:162
namespace f4m_14232cf40 {
// Owner of an 8-byte pointer at 0x08; the class is not identified yet.
class Unknown14232cf40 {
public:
    void* unk00;
    void* unk08;

    void* Scaleform_HashsetCachedEntry_GetCachedHash();
};

// Returns the pointer stored at 0x08.
void* Unknown14232cf40::Scaleform_HashsetCachedEntry_GetCachedHash()
{
    return unk08;
}
}   // namespace f4m_14232cf40

// @f4 0x14232cf40
// Scaleform::HashsetCachedEntry<Scaleform::Render::PrimitiveFill *,Scaleform::Render::PrimitiveFill::PtrHashFunctor>::GetCachedHash   sf_hash.h:162
namespace f4m_14232cf50 {
// Scaleform_HashsetCachedEntry_GetCachedHash_2: returns the 64-bit value stored at offset 8 of its argument.
int64_t Scaleform_HashsetCachedEntry_GetCachedHash_2(int64_t* a)
{
    return a[1];
}
}   // namespace f4m_14232cf50

// @f4 0x14232cf50
// Scaleform::ArrayDataBase<Scaleform::Render::ComplexMesh::FillRecord,Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_14232cf60 {
// The object's full layout is not known yet; only the field this accessor
// reads has been identified.
struct Unk14232cf60 {
    void* unk00;
    void* unk08;
    void* unk10;
};

static_assert(offsetof(Unk14232cf60, unk10) == 0x10, "field offset");

// Returns the pointer stored at offset 0x10 of the object.
void* Scaleform_ArrayDataBase_GetCapacity(Unk14232cf60* obj) { return obj->unk10; }
}   // namespace f4m_14232cf60

// @f4 0x14232cf60
// Scaleform::ArrayDataBase<Scaleform::Render::Primitive::MeshEntry,Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_14232cf70 {
// Stand-in for the object this getter reads; only the field it uses is known.
struct Unk14232cf70 {
    void* unk00;
    void* unk08;
    void* unk10;

    void* Scaleform_ArrayDataBase_GetCapacity_2();
};

// Returns the pointer stored at offset 0x10.
void* Unk14232cf70::Scaleform_ArrayDataBase_GetCapacity_2() { return unk10; }
}   // namespace f4m_14232cf70

// @f4 0x14232cf70
// Scaleform::ArrayDataBase<Scaleform::Render::Matrix2x4<float>,Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_14232cf80 {
// Object whose layout is not yet recovered; only the field at offset 0x10 is read here.
struct UnkObject14232cf80
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

// Returns the pointer stored at offset 0x10 of the object.
void* Scaleform_ArrayDataBase_GetCapacity_3(struct UnkObject14232cf80* pObject)
{
    return pObject->unk10;
}
}   // namespace f4m_14232cf80

// @f4 0x14232cf80
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Image>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_14232cf90 {
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNode
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
};

void* Scaleform_ArrayDataBase_GetCapacity_4(LinkedNode* node)
{
    return node->unk10;
}
}   // namespace f4m_14232cf90

// @f4 0x14232cf90
// Scaleform::ArrayDataBase<Scaleform::Render::MatrixPoolImpl::HMatrix,Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix,2>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_14232cfa0 {
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNodeB
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
};

void* Scaleform_ArrayDataBase_GetCapacity_5(LinkedNodeB* node)
{
    return node->unk10;
}
}   // namespace f4m_14232cfa0

// @f4 0x14232cfa0
// Scaleform::Render::PrimitiveFill::GetData   render_primitive.h:690
namespace f4m_14232cfb0 {
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNodeC
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
};

// Returns the address of the third link of the node.
void* Render_PrimitiveFill_GetData(LinkedNodeC* node)
{
    return &node->unk10;
}
}   // namespace f4m_14232cfb0

// @f4 0x14232cfb0
// Scaleform::Render::VertexFormat::GetElement   render_vertex.h:204
namespace f4m_14232cfc0 {
struct Node
{
    uint8_t unknown000[4];
    uint32_t unknown004;
};

struct Object
{
    uint8_t unknown000[8];
    Node* entries;
};

Node* Render_VertexFormat_GetElement(Object* object, uint32_t value, uint32_t mask)
{
    Node* node = object->entries;
    uint32_t flags = node->unknown004;
    while (flags != 0)
    {
        if ((flags & mask) == value)
            return node;
        flags = node[1].unknown004;
        ++node;
    }
    return nullptr;
}
}   // namespace f4m_14232cfc0

// @f4 0x14232cfe0
// Scaleform::Render::RenderQueueProcessor::GetEmitItemBuffer   render_queue.h:219
namespace f4m_14232cff0 {
void *Render_RenderQueueProcessor_GetEmitItemBuffer(void *object) {
  return static_cast<char *>(object) + 0x108;
}
}   // namespace f4m_14232cff0

// @f4 0x14232cff0
// Scaleform::Render::ComplexMesh::GetFillCount   render_primitive.h:1191
namespace f4m_14232d000 {
// Render_ComplexMesh_GetFillCount: calls virtual function 10 of the object held at +0x58.
// src: reasoned (name unknown)
class Inner_14232d000 {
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
    virtual void Unk0A();  // 50
};

struct Object_14232d000 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner_14232d000* inner;  // 58

    void Render_ComplexMesh_GetFillCount();
};

void Object_14232d000::Render_ComplexMesh_GetFillCount()
{
    inner->Unk0A();
}
}   // namespace f4m_14232d000

// @f4 0x14232d000
// Scaleform::Render::GradientImage::GetGradientData   render_gradients.h:170
namespace f4m_14232d010 {
struct Getter14232d010 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* value30;
};

void* Render_GradientImage_GetGradientData(Getter14232d010* self) {
    return self->value30;
}
}   // namespace f4m_14232d010

// @f4 0x14232d010
// Scaleform::Render::RenderQueueProcessor::GetHAL   render_queue.h:200
namespace f4m_14232d020 {
__int64 Render_RenderQueueProcessor_GetHAL(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14232d020

// @f4 0x14232d020
// Scaleform::Render::PrimitiveFill::GetHashValue   render_primitive.h:684
namespace f4m_14232d030 {
// Scaleform::Render::PrimitiveFill::GetHashValue
// v11: read the two adjacent 32-bit fields through a pointer

namespace Scaleform { namespace Render {

struct PrimitiveFill {
    uint64_t field00;        // +0x00
    uint64_t field08;        // +0x08
    uint32_t field10;        // +0x10
    uint32_t field14;        // +0x14
    uint8_t  field18;        // +0x18
    uint8_t  field19;        // +0x19
    uint64_t field20;        // +0x20
    uint64_t field28;        // +0x28
    const uint32_t* field30; // +0x30
    uint64_t GetHashValue() const;
};

uint64_t PrimitiveFill::GetHashValue() const {
    const uint32_t* words = &field10;
    uint64_t result = ((uint32_t)(field18 ^ (field19 << 2)) << 2);
    result ^= *field30;
    result ^= field20 >> 2;
    result ^= words[1];
    result ^= field28;
    result ^= words[0];
    return result;
}

} }
}   // namespace f4m_14232d030

// @f4 0x14232d060
// Scaleform::Render::PrimitiveFillData::GetHashValue   render_primitive.h:571
namespace f4m_14232d070 {
struct FUN_14232d070_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08;
    uint8_t unk09;
    uint16_t unk0a;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" uint64_t Render_PrimitiveFillData_GetHashValue(FUN_14232d070_Struct* self)
{
    uint32_t a = self->unk08;
    uint32_t b = self->unk09;
    uint64_t* p20 = self->unk20;
    uint32_t v20 = *(uint32_t*)p20;
    uint64_t v10 = self->unk10;
    uint32_t v04 = self->unk04;
    uint64_t v = (uint64_t)((a ^ (b << 2)) << 2);
    v ^= (uint64_t)v20;
    v ^= v10 >> 2;
    v ^= v04;
    v ^= self->unk18;
    v ^= self->unk00;
    return v;
}
}   // namespace f4m_14232d070

// @f4 0x14232d0a0
// Scaleform::List<Scaleform::Render::PrimitiveBatch,Scaleform::Render::PrimitiveBatch>::GetLast   sf_list.h:146
namespace f4m_14232d0b0 {
__int64 Scaleform_List_GetLast(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14232d0b0

// @f4 0x14232d0b0
// Scaleform::Render::GetMergedFillType   render_primitive.cpp:331
namespace f4m_14232d0c0 {
// One row of a byte lookup table; a zero key ends the table and holds the default result.
struct ByteLookupEntry {
    uint8_t key;
    uint8_t subKey;
    uint8_t flags;
    uint8_t result;
};

extern ByteLookupEntry FillTypeMergeTable[];

// src: reasoned name (finds the row matching key and flags, the subkey only counting when flag 2 is set)
uint8_t Scaleform_Render_GetMergedFillType(unsigned int key, unsigned int subKey, unsigned int flags)
{
    ByteLookupEntry* entry = FillTypeMergeTable;
    do {
        if (entry->key == key && flags == entry->flags && (entry->subKey == subKey || !(flags & 2)))
            break;
        ++entry;
    } while (entry->key);
    return entry->result;
}
}   // namespace f4m_14232d0c0

// @f4 0x14232d100
// Scaleform::Render::MeshBase::GetMeshGenFlags   render_primitive.h:290
namespace f4m_14232d110 {
struct Obj {
    char m_pad[0x98];
    int m_value;
};

int Render_MeshBase_GetMeshGenFlags(Obj* self) { return self->m_value; }
}   // namespace f4m_14232d110

// @f4 0x14232d110
// Scaleform::Render::GradientImage::GetMorphRatio   render_gradients.h:172
namespace f4m_14232d120 {
struct Obj {
    char m_pad[0x40];
    float m_value;
};

float Render_GradientImage_GetMorphRatio(Obj* self) { return self->m_value; }
}   // namespace f4m_14232d120

// @f4 0x14232d120
// Scaleform::Render::GradientData::GetMorphTo   render_gradients.h:81
namespace f4m_14232d130 {
// Owner of an 8-byte pointer at 0x28; the class is not identified yet.
class Unknown14232d130 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;

    void* Render_GradientData_GetMorphTo();
};

// Returns the pointer stored at 0x28.
void* Unknown14232d130::Render_GradientData_GetMorphTo()
{
    return unk28;
}
}   // namespace f4m_14232d130

// @f4 0x14232d130
// Scaleform::Render::PrimitiveBatch::GetPrev   render_primitive.h:1114
namespace f4m_14232d140 {
struct Object_14232d140
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Render_PrimitiveBatch_GetPrev(const Object_14232d140* object)
{
    return object->value;
}
}   // namespace f4m_14232d140

// @f4 0x14232d140
// Scaleform::Render::ProjectionMatrix3DPrimitive::GetProjectionMatrix3D   render_primitive.h:1402
namespace f4m_14232d150 {
struct Self14232d150 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    char value20;
};

void* Render_ProjectionMatrix3DPrimitive_GetProjectionMatrix3D(Self14232d150* self) {
    return &self->value20;
}
}   // namespace f4m_14232d150

// @f4 0x14232d150
// Scaleform::Render::MeshBase::GetProvider   render_primitive.h:281
namespace f4m_14232d160 {
struct Getter14232d160 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* value58;
};

void* Render_MeshBase_GetProvider(Getter14232d160* self) {
    return self->value58;
}
}   // namespace f4m_14232d160

// @f4 0x14232d160
// Scaleform::Ptr<Scaleform::Render::Texture>::GetPtr   sf_refcount.h:530
namespace f4m_14232d170 {
__int64 Scaleform_Ptr_GetPtr(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14232d170

// @f4 0x14232d170
// Scaleform::Render::RenderQueueProcessor::GetQueueEmitFilter   render_queue.h:215
namespace f4m_14232d180 {
struct Record_14232d180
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
int Render_RenderQueueProcessor_GetQueueEmitFilter(const Record_14232d180* record)
{
    return record->unk30;
}
}   // namespace f4m_14232d180

// @f4 0x14232d180
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Matrix2x4<float>,Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>,2>,Scaleform::ArrayDefaultPolicy> >::GetSize   sf_array.h:451
namespace f4m_14232d190 {
struct Getter14232d190 {
    void* f00;
    void* value08;
};

void* Scaleform_ArrayBase_GetSize(Getter14232d190* self) {
    return self->value08;
}
}   // namespace f4m_14232d190

// @f4 0x14232d190
// Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem *,2>::GetSize   render_containers.h:1299
namespace f4m_14232d1a0 {
__int64 Render_ArrayReserveLH_Mov_GetSize(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14232d1a0

// @f4 0x14232d1a0
// Scaleform::Render::Mesh::GetUseStatus   render_primitive.cpp:63
namespace f4m_14232d1b0 {
struct ShaderPass;
int32_t Render_MeshCacheItem_GetUseStatus(ShaderPass* pass);

struct PassList {
    int32_t Render_Mesh_GetUseStatus();

    uint8_t unk00[0xa0];
    uint64_t count;
    ShaderPass* passes[2];
};

// The highest priority among the passes.
int32_t PassList::Render_Mesh_GetUseStatus() {
    int32_t best = 0;
    uint64_t total = count;
    ShaderPass** items = total > 2 ? *reinterpret_cast<ShaderPass***>(passes) : passes;
    for (uint64_t i = 0; i < total; ++i) {
        int32_t priority = Render_MeshCacheItem_GetUseStatus(items[i]);
        if (priority > best) {
            best = priority;
        }
    }
    return best;
}
}   // namespace f4m_14232d1b0

// @f4 0x14232d270
// Scaleform::Render::VertexFormat::HasUsage   render_vertex.h:215
namespace f4m_14232d280 {
// src: PC_PDB_2019 0x14232d280

namespace Scaleform { namespace Render {

enum VertexElementType : int;

struct VertexElement
{
    uint32_t unk00;
    uint32_t Data;
};

class VertexFormat
{
public:
    uint32_t Size;
    VertexElement* pElements;
    void* pSysFormat;

    bool HasUsage(VertexElementType usage) const;
};

bool VertexFormat::HasUsage(VertexElementType usage) const
{
    VertexElement* e = pElements;
    uint32_t data = e->Data;
    if (data != 0)
    {
loop:
        if ((data & 0xF00) == (uint32_t)usage)
            goto found;
        data = e[1].Data;
        ++e;
        if (data != 0)
            goto loop;
        e = 0;
    }
    else
    {
        e = 0;
    }
found:
    return e != 0;
}

} }
}   // namespace f4m_14232d280

// @f4 0x14232d2a0
// Scaleform::Render::ViewMatrix3DPrimitive::HasViewMatrix3D   render_primitive.h:1376
namespace f4m_14232d2b0 {
struct Getter14232d2b0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    unsigned char value50;
};

unsigned char Render_ViewMatrix3DPrimitive_HasViewMatrix3D(Getter14232d2b0* self) {
    return self->value50;
}
}   // namespace f4m_14232d2b0

// @f4 0x14232d2b0
// Scaleform::Render::PrimitiveBatch::Init   render_primitive.h:1059
namespace f4m_14232d2c0 {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned char u38;
	char pad39[0x7];
	unsigned __int64 u40;
	unsigned int u48;
	unsigned int u4c;
};



void Render_PrimitiveBatch_Init(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	apThis->u28 = (unsigned int)auiArg2;
	apThis->u40 = auiArg1;
	apThis->u20 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u4c = (unsigned int)auiArg3;
	apThis->u48 = (unsigned int)auiArg4;
}
}   // namespace f4m_14232d2c0

// @f4 0x14232d740
// Scaleform::Render::CacheablePrimitive::Insert   render_primitive.cpp:990
namespace f4m_14232d750 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void Scaleform_ArrayBase_InsertAt(void*);

void Render_CacheablePrimitive_Insert(Object* apArg1)
{
    Scaleform_ArrayBase_InsertAt(&apArg1->m30);
}
}   // namespace f4m_14232d750

// @f4 0x14232d750
// Scaleform::Render::MaskPrimitive::Insert   render_primitive.cpp:932
namespace f4m_14232d760 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Scaleform_ArrayBase_InsertAt(void*);

void Render_MaskPrimitive_Insert(Object* apArg1)
{
    Scaleform_ArrayBase_InsertAt(&apArg1->m18);
}
}   // namespace f4m_14232d760

// @f4 0x14232d760
// Scaleform::Render::Primitive::Insert   render_primitive.cpp:506
namespace f4m_14232d770 {
struct Batch {
    __int64 m0; // +0x0
    __int64 m8; // +0x8
    __int64 m10; // +0x10
    __int64 m18; // +0x18
    __int64 m20; // +0x20
    int m28; // +0x28
};
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual __int64 s62();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual __int64 s14(__int64, int, int);
};

extern unsigned char MatrixPoolImpl_HMatrix_NullHandle[];
extern unsigned char Scaleform_Memory_pGlobalHeap[];
extern unsigned char Primitive_Insert[];
void Scaleform_RefCountImpl_AddRef(__int64);
unsigned char Scaleform_RefCountImpl_Release(__int64);
unsigned char Scaleform_ArrayBase_InsertAt_2(__int64, __int64, __int64);
unsigned char MatrixPoolImpl_DataHeader_Release(__int64);

unsigned char Render_Primitive_Insert(__int64 a0, int a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    unsigned int v1016;
    __int64 v1021;
    __int64 v1030;
    __int64 v1031;
    __int64 v1036;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    unsigned int v1048;
    unsigned int v1049;
    unsigned int v1050;
    __int64 v1051;
    unsigned int v1052;
    __int64 v1053;
    __int64 v1054;
    unsigned int v1055;
    __int64 v1060;
    __int64 v1069;
    __int64 v1070;
    __int64 v1071;
    __int64 v1072;
    unsigned int v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1076;
    __int64 v1077;
    __int64 v1078;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1098;
    __int64 v1099;
    __int64 v1100;
    unsigned char v1105;
    __int64 v1114;
    __int64 v1127;
    __int64 v1128;
    unsigned char v1145;
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 48));
    v1009 = (__int64)((__int64)(a0));
    v1010 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 24));
    v1011 = (__int64)(*(__int64*)((char*)(v1010)));
    v1012 = (__int64)((__int64)(a3));
    v1013 = (__int64)((__int64)(a2));
    v1014 = (unsigned int)((unsigned int)(a1));
    v1015 = (unsigned int)((unsigned int)0);
    v1016 = (unsigned int)((unsigned int)0);
    v1021 = (__int64)((vc0*)(v1010))->s62();
    v1030 = (__int64)(v1021 + (__int64)8);
    v1031 = (__int64)(*(__int64*)((char*)(v1021) + 8));
    v1036 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1031) + 16)))((__int64)(v1030));
    v1045 = (__int64)(v1036);
    L14232d7c0:;
    if (v1016 == (unsigned int)(v1014)) {
        if (v1015 != (__int64)0) {
            if ((int)*(int*)((char*)(v1015) + 40) == (int)3) goto L14232d803;
        }
        v1046 = (__int64)(v1009 + (__int64)40);
        if (v1008 == v1046) goto L14232d80b;
        if ((int)*(int*)((char*)(v1008) + 40) != (int)3) goto L14232d80b;
    }
    v1047 = (__int64)(v1009 + (__int64)40);
    if (v1008 == v1047) goto L14232d8c7;
    v1048 = (unsigned int)(*(int*)((char*)(v1008) + 72));
    v1049 = (unsigned int)((unsigned int)(v1014));
    v1050 = (unsigned int)(v1049 - v1016);
    if (v1050 < v1048) goto L14232d868;
    v1015 = (__int64)(v1008);
    v1008 = (__int64)(*(__int64*)((char*)(v1008) + 8));
    v1016 = (unsigned int)(v1016 + v1048);
    goto L14232d7c0;
    L14232d803:;
    *(int*)((char*)(v1015) + 72) += (int)1;
    goto L14232d8c7;
    L14232d80b:;
    v1051 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
    v1052 = (unsigned int)((unsigned int)0);
    v1053 = (__int64)(v1009);
    v1054 = (__int64)(*(__int64*)((char*)(v1051)));
    v1055 = (unsigned int)(v1052 + (unsigned int)80);
    v1060 = (__int64)((vc1*)(v1051))->s14((__int64)(v1053), (int)((int)(v1055)), (int)((int)(v1052)));
    *(__int64*)((char*)(v1060) + 32) = (__int64)((__int64)0);
    *(int*)((char*)(v1060) + 40) = (int)((int)3);
    *(__int64*)((char*)(v1060) + 48) = (__int64)((__int64)0);
    *(unsigned char*)((char*)(v1060) + 56) = (unsigned char)((unsigned char)0);
    *(__int64*)((char*)(v1060) + 64) = (__int64)(v1009);
    *(int*)((char*)(v1060) + 72) = (int)((int)1);
    *(int*)((char*)(v1060) + 76) = (int)(v1016);
    v1069 = (__int64)(*(__int64*)((char*)(v1008) + 8));
    v1070 = (__int64)(*(__int64*)((char*)(v1069)));
    *(__int64*)((char*)(v1060) + 8) = (__int64)(v1070);
    v1071 = (__int64)(*(__int64*)((char*)(v1008)));
    *(__int64*)((char*)(v1060)) = (__int64)(v1071);
    v1072 = (__int64)(*(__int64*)((char*)(v1008)));
    *(__int64*)((char*)(v1072) + 8) = (__int64)(v1060);
    *(__int64*)((char*)(v1008)) = (__int64)(v1060);
    goto L14232d8c7;
    L14232d868:;
    *(int*)((char*)(v1008) + 72) += (int)1;
    v1073 = (unsigned int)(*(int*)((char*)(v1008) + 72));
    if ((int)*(int*)((char*)(v1008) + 40) == (int)2) {
        v1074 = (__int64)(*(__int64*)((char*)(v1009) + 64));
        v1075 = (unsigned int)(v1016);
        v1076 = (__int64)(v1075 + v1075);
        if ((__int64)*(__int64*)((char*)(v1074) + (v1076)*8 + 8) == v1013) {
            if (v1073 <= (unsigned int)*(int*)((char*)(v1045) + 48)) goto L14232d8c7;
        }
    }
    Batch* batch = (Batch*)v1008;
    (&batch->m28)[0] = (int)((int)3);
    if ((&batch->m20)[0] != (__int64)0) {
        v1077 = (__int64)(*(__int64*)((char*)(v1008) + 16));
        v1078 = (__int64)(*(__int64*)((char*)(v1008) + 24));
        *(__int64*)((char*)(v1077) + 8) = (__int64)(v1078);
        v1079 = (__int64)(*(__int64*)((char*)(v1008) + 24));
        v1080 = (__int64)(*(__int64*)((char*)(v1008) + 16));
        *(__int64*)((char*)(v1079)) = (__int64)(v1080);
        *(__int64*)((char*)(v1008) + 16) = (__int64)((__int64)(-1));
        *(__int64*)((char*)(v1008) + 24) = (__int64)((__int64)(-1));
        *(__int64*)((char*)(v1008) + 32) = (__int64)((__int64)0);
    }
    L14232d8c7:;
    v1081 = (__int64)(*(__int64*)((char*)(v1012)));
    v1082 = (__int64)((__int64)MatrixPoolImpl_HMatrix_NullHandle);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1081);
    if (v1081 != v1082) {
        v1083 = (__int64)(*(__int64*)((char*)(v1081)));
        *(int*)((char*)(v1083) + 8) += (int)1;
    }
    if (v1013 != (__int64)0) {
        v1084 = (__int64)(v1013);
        Scaleform_RefCountImpl_AddRef((__int64)(v1084));
    }
    v1098 = (__int64)(v1009 + (__int64)64);
    v1099 = (__int64)((__int64)&lframe);
    v1100 = (__int64)(v1014);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1013);
    v1105 = (unsigned char)Scaleform_ArrayBase_InsertAt_2((__int64)(v1098), (__int64)(v1100), (__int64)(v1099));
    if ((unsigned int)(v1014) < (unsigned int)*(int*)((char*)(v1009) + 88)) {
        *(int*)((char*)(v1009) + 88) = (int)((unsigned int)(v1014));
    }
    v1114 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
    *(int*)Primitive_Insert = (int)((int)(*(int*)Primitive_Insert) + (int)1);
    if (v1114 != (__int64)0) {
        v1105 = (unsigned char)Scaleform_RefCountImpl_Release((__int64)(v1114));
    }
    v1127 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
    if (v1127 != v1082) {
        v1128 = (__int64)(*(__int64*)((char*)(v1127)));
        v1105 = (unsigned char)MatrixPoolImpl_DataHeader_Release((__int64)(v1128));
    }
    v1145 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1145);
}
}   // namespace f4m_14232d770

// @f4 0x14232da30
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::MatrixPoolImpl::HMatrix,Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix,2>,Scaleform::ArrayDefaultPolicy> >::InsertAt   sf_array.h:597
namespace f4m_14232da40 {
struct Counted_14232da40
{
    char pad00[8];
    uint32_t refCount;          // 0x08
};

extern Counted_14232da40* MatrixPoolImpl_HMatrix_NullHandle;    // shared empty handle slot

// Reference-counting handle; points at a slot holding the counted object.
struct Handle_14232da40
{
    Counted_14232da40** slot;

    Handle_14232da40() throw() : slot(&MatrixPoolImpl_HMatrix_NullHandle) {}
    Handle_14232da40(const Handle_14232da40& other) throw() : slot(other.slot)
    {
        if (slot != &MatrixPoolImpl_HMatrix_NullHandle)
            ++(*slot)->refCount;
    }
};

struct HandleArray_14232da40
{
    Handle_14232da40* data;     // 0x00
    size_t size;                // 0x08

    void Scaleform_ArrayBase_InsertAt(size_t index, const Handle_14232da40* value);
};

void* memmove_f(void* dst, const void* src, size_t n);
void Scaleform_ArrayDataBase_ResizeNoConstruct(HandleArray_14232da40* self, HandleArray_14232da40* same, size_t newSize);

// Inserts a copy of the handle at index, growing the array by one.
void HandleArray_14232da40::Scaleform_ArrayBase_InsertAt(size_t index, const Handle_14232da40* value)
{
    size_t oldSize = size;
    Scaleform_ArrayDataBase_ResizeNoConstruct(this, this, oldSize + 1);
    size_t newSize = oldSize + 1;
    if (newSize > oldSize)
    {
        Handle_14232da40* p = data + oldSize;
        for (size_t count = newSize - oldSize; count != 0; --count, ++p)
            new (p) Handle_14232da40();
    }
    size_t last = size - 1;
    if (index < last)
        memmove_f(&data[index + 1], &data[index], (size - index) * sizeof(Handle_14232da40) - sizeof(Handle_14232da40));
    new (&data[index]) Handle_14232da40(*value);
}
}   // namespace f4m_14232da40

// @f4 0x14232db50
// Scaleform::Render::ComplexMesh::IsEvicted   render_primitive.h:1158
namespace f4m_14232db60 {
// Reasoned: whether neither object (0xb8, 0x28) is set.
struct FUN_14232db60_Object
{
    bool Render_ComplexMesh_IsEvicted() const;

    uint8_t unk00[0x28];
    void*   second; // 0x28
    uint8_t unk30[0xb8 - 0x30];
    void*   first;  // 0xb8
};

bool FUN_14232db60_Object::Render_ComplexMesh_IsEvicted() const
{
    if (!first && !second)
        return true;
    return false;
}
}   // namespace f4m_14232db60

// @f4 0x14232db70
// Scaleform::Render::Mesh::IsEvicted   render_primitive.h:418
namespace f4m_14232db80 {
// Reasoned: whether neither object (0xa0, 0x28) is set.
struct FUN_14232db80_Object
{
    bool Render_Mesh_IsEvicted() const;

    uint8_t unk00[0x28];
    void*   second; // 0x28
    uint8_t unk30[0xa0 - 0x30];
    void*   first;  // 0xa0
};

bool FUN_14232db80_Object::Render_Mesh_IsEvicted() const
{
    if (!first && !second)
        return true;
    return false;
}
}   // namespace f4m_14232db80

// @f4 0x14232db90
// Scaleform::Render::MeshBase::IsEvicted   render_primitive.h:295
namespace f4m_14232dba0 {
struct Object_14232dba0
{
    bool Render_MeshBase_IsEvicted() const;

    uint8_t unk00[0x28];
    void* value; // 0x28
};

// Compares the field with zero.
bool Object_14232dba0::Render_MeshBase_IsEvicted() const
{
    return value == NULL;
}
}   // namespace f4m_14232dba0

// @f4 0x14232dba0
// Scaleform::Render::PrimitiveBatch::IsInstanced   render_primitive.h:1098
namespace f4m_14232dbb0 {
bool Render_PrimitiveBatch_IsInstanced(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x28) == 0x2u;
}
}   // namespace f4m_14232dbb0

// @f4 0x14232dbb0
// Scaleform::ConstructorMov<Scaleform::Render::ComplexMesh::FillRecord>::IsMovable   sf_allocator.h:381
namespace f4m_14232dbc0 {
// Always true (a trivial override).
bool Scaleform_ConstructorMov_IsMovable()
{
    return true;
}
}   // namespace f4m_14232dbc0

// @f4 0x14232dbc0
// Scaleform::ConstructorMov<Scaleform::Render::Primitive::MeshEntry>::IsMovable   sf_allocator.h:381
namespace f4m_14232dbd0 {
// Always true (a trivial override).
bool Scaleform_ConstructorMov_IsMovable_2()
{
    return true;
}
}   // namespace f4m_14232dbd0

// @f4 0x14232dbd0
// Scaleform::ConstructorMov<Scaleform::Render::Matrix2x4<float> >::IsMovable   sf_allocator.h:381
namespace f4m_14232dbe0 {
// Always true (a trivial override).
bool Scaleform_ConstructorMov_IsMovable_3()
{
    return true;
}
}   // namespace f4m_14232dbe0

// @f4 0x14232dbe0
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::Render::Image> >::IsMovable   sf_allocator.h:381
namespace f4m_14232dbf0 {
// Always true (a trivial override).
bool Scaleform_ConstructorMov_IsMovable_4()
{
    return true;
}
}   // namespace f4m_14232dbf0

// @f4 0x14232dbf0
// Scaleform::ConstructorMov<Scaleform::Render::MatrixPoolImpl::HMatrix>::IsMovable   sf_allocator.h:381
namespace f4m_14232dc00 {
// Always true (a trivial override).
bool Scaleform_ConstructorMov_IsMovable_5()
{
    return true;
}
}   // namespace f4m_14232dc00

// @f4 0x14232dc00
// Scaleform::List<Scaleform::Render::PrimitiveBatch,Scaleform::Render::PrimitiveBatch>::IsNull   sf_list.h:154
namespace f4m_14232dc10 {
bool Scaleform_List_IsNull(const void* left, const void* right)
{
    return right == left;
}
}   // namespace f4m_14232dc10

// @f4 0x14232dc10
// Scaleform::Render::MatrixPoolImpl::HMatrix::IsNull   render_matrixpool.h:331
namespace f4m_14232dc20 {
extern void* MatrixPoolImpl_HMatrix_NullHandle[]; // a vtable

// Reasoned: whether the object is of the class with this vtable.
struct FUN_14232dc20_Object
{
    void** vtable;
    bool MatrixPoolImpl_HMatrix_IsNull() const;
};

bool FUN_14232dc20_Object::MatrixPoolImpl_HMatrix_IsNull() const
{
    return vtable == MatrixPoolImpl_HMatrix_NullHandle;
}
}   // namespace f4m_14232dc20

// @f4 0x14232dc20
// Scaleform::Render::PrimitiveFill::IsSolid   render_primitive.cpp:157
namespace f4m_14232dc30 {
// src: REASONED checks the unsigned upper bound of two.
bool IsIndexAtMostTwo(uint32_t index) {
    return index <= 2;
}
}   // namespace f4m_14232dc30

// @f4 0x14232dc30
// Scaleform::Render::PrimitiveBatch::IsVirtual   render_primitive.h:1097
namespace f4m_14232dc40 {
bool Render_PrimitiveBatch_IsVirtual(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x28) == 0x3u;
}
}   // namespace f4m_14232dc40

// @f4 0x14232dc40
// Scaleform::Render::MeshBase::OnEvictProviderNotify   render_primitive.h:376
namespace f4m_14232dc50 {
struct FUN_14232dc50_Owner;

class FUN_14232dc50_Listener
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Notify(FUN_14232dc50_Owner* owner); // 0x20
};

// Reasoned: notifies the listener at 0x58, if any.
struct FUN_14232dc50_Owner
{
    void Render_MeshBase_OnEvictProviderNotify();

    uint8_t                  unk00[0x58];
    FUN_14232dc50_Listener* listener; // 0x58
};

void FUN_14232dc50_Owner::Render_MeshBase_OnEvictProviderNotify()
{
    if (listener)
        listener->Notify(this);
}
}   // namespace f4m_14232dc50

// @f4 0x14232dc60
// Scaleform::Render::Mesh::OnStagingNodeEvict   render_primitive.h:411
namespace f4m_14232dc70 {
struct Outer_14232dc70;

// src: reasoned (a listener notified with the owning object, slot 4)
class Listener_14232dc70
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void OnReset(Outer_14232dc70* owner); // slot 4
};

// src: reasoned (the first base of the owner)
struct Head_14232dc70
{
    uint8_t unk00[0x10];
};

// src: reasoned (the second base of the owner, at 0x10)
struct Part_14232dc70
{
    void Render_Mesh_OnStagingNodeEvict();

    uint8_t             unk00[0x18];
    void*               current;  // 0x18
    uint8_t             unk20[0x28];
    Listener_14232dc70* listener; // 0x48
    uint8_t             unk50[0x40];
    void*               pending;  // 0x90
};

// src: reasoned
struct Outer_14232dc70 : Head_14232dc70, Part_14232dc70
{
};

// Clears the current item and, when nothing is pending, tells the listener.
void Part_14232dc70::Render_Mesh_OnStagingNodeEvict()
{
    current = NULL;
    if (!pending)
    {
        Outer_14232dc70* owner = static_cast<Outer_14232dc70*>(this);
        Listener_14232dc70* l = listener;
        if (l)
            l->OnReset(owner);
    }
}
}   // namespace f4m_14232dc70

// @f4 0x14232dc90
// Scaleform::Render::MeshStagingNode::OnStagingNodeEvict   render_primitive.h:133
namespace f4m_14232dca0 {
void Render_MeshStagingNode_OnStagingNodeEvict(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x18) = 0;
}
}   // namespace f4m_14232dca0

// @f4 0x14232dca0
// Scaleform::Render::BlendPrimitive::Prepare   render_primitive.cpp:1069
namespace f4m_14232dcb0 {
bool IsInValueSet2_7_13_14(uint32_t value);

class EventTarget;

class StateWatcher;
class WatchedObject;

// Receives state changes.
class EventTarget {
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
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void OnStateChanged(WatchedObject* object, bool primary);
};

class StateWatcher {
public:
    uint32_t Render_BlendPrimitive_Prepare(void* unused, EventTarget** target);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t state;
};

class WatchedObject {
public:
    uint64_t unk00;
    uint64_t unk08;
};

class WatchedOwner : public WatchedObject, public StateWatcher {
};

// Tells target about the owner when the state is 0x15 (primary) or one of 2, 7, 13, 14.
uint32_t StateWatcher::Render_BlendPrimitive_Prepare(void* unused, EventTarget** target) {
    if (state == 0x15) {
        (*target)->OnStateChanged(static_cast<WatchedOwner*>(this), true);
    } else if (IsInValueSet2_7_13_14(state)) {
        (*target)->OnStateChanged(static_cast<WatchedOwner*>(this), false);
    }
    return 0;
}
}   // namespace f4m_14232dcb0

// @f4 0x14232dcf0
// Scaleform::Render::FilterPrimitive::Prepare   render_primitive.cpp:1024
namespace f4m_14232dd00 {
typedef uint64_t (*MemberCallback14232dd00_1f)(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback14232dd00_3c)(uint64_t, uint64_t, bool);

uint32_t Render_FilterPrimitive_Prepare(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(value181);
    const uint64_t callResult311 = (*reinterpret_cast<const MemberCallback14232dd00_1f*>(value241 + 0x250))(value181, arg1 - 0x10);
    if (!(static_cast<uint8_t>(callResult311) == 0)) {
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg3);
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
        const uint64_t value531 = *reinterpret_cast<const uint64_t*>(value411);
        (*reinterpret_cast<const MemberCallback14232dd00_3c*>(value531 + 0x170))(value411, arg1 - 0x10, value441 == 0);
    }
    return 0;
}
}   // namespace f4m_14232dd00

// @f4 0x14232dd50
// Scaleform::Render::RenderQueueItem::Interface::Prepare   render_primitive.h:861
namespace f4m_14232dd60 {
// Returns zero.
int RenderQueueItem_Interface_Prepare() { return 0; }
}   // namespace f4m_14232dd60

// @f4 0x14232dd60
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Image>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>,2>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_14232dd70 {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_2(void* self, void* a, uint64_t count);

struct Cls_14232dd70 {
    void** data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayBase_PushBack(Cls_14232dd70* self, void** item)
{
    uint64_t count = self->size + 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_2(self, self, count);
    void** slot = self->data + (self->size - 1);
    if (slot != nullptr) {
        void* p = *item;
        if (p != nullptr) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vt[1])(p);
        }
        *slot = *item;
    }
}
}   // namespace f4m_14232dd70

// @f4 0x14232ddc0
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::Render::Image>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_14232ddd0 {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_2(void* self, void* a, uint64_t count);

struct Cls_14232dd70 {
    void** data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayData_PushBack(Cls_14232dd70* self, void** item)
{
    uint64_t count = self->size + 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_2(self, self, count);
    void** slot = self->data + (self->size - 1);
    if (slot != nullptr) {
        void* p = *item;
        if (p != nullptr) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vt[1])(p);
        }
        *slot = *item;
    }
}
}   // namespace f4m_14232ddd0

// @f4 0x14232de30
// Scaleform::Render::CacheablePrimitive::Remove   render_primitive.cpp:996
namespace f4m_14232de40 {
void* memmove_f(void* destination, const void* source, unsigned __int64 size);   // CRT memmove

namespace Scaleform {

template<class T, class A, class P> struct ArrayDataBase;
template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy {};

namespace Render {

namespace MatrixPoolImpl {
class DataHeader
{
public:
    void Release();
};

struct Handle
{
    DataHeader* pHeader;
};

extern Handle MatrixPoolImpl_HMatrix_NullHandle;

class HMatrix
{
public:
    ~HMatrix()
    {
        if (pHandle != &MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->pHeader->Release();
    }
    Handle* pHandle;
};
}

}

template<class T, class A, class P>
struct ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* heap, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    uint64_t Policy;
};

template<class D>
struct ArrayBase
{
public:
    typedef Render::MatrixPoolImpl::HMatrix T;
    void RemoveMultipleAt(uint64_t index, uint64_t num)
    {
        if (Data.Size == num)
        {
            Data.ResizeNoConstruct(&Data, 0);
        }
        else
        {
            T* p = Data.Data + (index + num) - 1;
            if (num)
            {
                uint64_t i = num;
                do
                {
                    p->~T();
                    p--;
                } while (--i);
            }
            memmove_f(Data.Data + index, Data.Data + index + num, (Data.Size - index - num) * sizeof(T));
            Data.Size -= num;
        }
    }
    D Data;
};

namespace Render {

class CacheablePrimitive
{
public:
    virtual void v0();
    virtual void RemoveItem(uint64_t index);
    void Remove(uint64_t index, uint64_t count);

    char pad[0x28];
    ArrayBase<ArrayDataBase<MatrixPoolImpl::HMatrix, AllocatorLH<MatrixPoolImpl::HMatrix, 2>, ArrayDefaultPolicy> > PrimitiveArea;
};

// src: PC_PDB_2019 0x14232de40
void CacheablePrimitive::Remove(uint64_t index, uint64_t count)
{
    for (uint64_t i = index; i < count; i++)
        RemoveItem(i);
    PrimitiveArea.RemoveMultipleAt(index, count);
}

}}
}   // namespace f4m_14232de40

// @f4 0x14232df10
// Scaleform::Render::MaskPrimitive::Remove   render_primitive.cpp:936
namespace f4m_14232df20 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Scaleform_ArrayBase_RemoveMultipleAt(void*);

void Render_MaskPrimitive_Remove(Object* apArg1)
{
    Scaleform_ArrayBase_RemoveMultipleAt(&apArg1->m18);
}
}   // namespace f4m_14232df20

// @f4 0x14232df20
// Scaleform::Render::Primitive::Remove   render_primitive.cpp:588
namespace f4m_14232df30 {
struct SFListNode_14232df30 {
    SFListNode_14232df30* pPrev;
    SFListNode_14232df30* pNext;
};

struct SFBatch_14232df30 {
    SFBatch_14232df30* pPrev;        // +0x00
    SFBatch_14232df30* pNext;        // +0x08
    SFListNode_14232df30 cacheNode;  // +0x10
    void* pCacheItem;                // +0x20
    uint32_t Type;                   // +0x28
    uint8_t pad2C[0x1C];
    uint32_t MeshCount;              // +0x48

    void ClearCacheItem() {
        if (pCacheItem) {
            cacheNode.pPrev->pNext = cacheNode.pNext;
            cacheNode.pNext->pPrev = cacheNode.pPrev;
            cacheNode.pPrev = (SFListNode_14232df30*)-1;
            cacheNode.pNext = (SFListNode_14232df30*)-1;
            pCacheItem = 0;
        }
    }
};

struct SFHeap_14232df30 {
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
    virtual void Free(void* p); // +0x60
};

extern SFHeap_14232df30* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_RemoveMultipleAt_2(void* meshes, uint64_t index, uint64_t count);

struct SFPrimitive_14232df30 {
    uint8_t pad00[0x28];
    SFBatch_14232df30* pPrev; // +0x28 (sentinel head)
    SFBatch_14232df30* pNext; // +0x30
    uint8_t pad38[0x08];
    uint8_t Meshes[0x18];     // +0x40
    uint32_t ModifyIndex;     // +0x58

    void Remove(uint32_t index, uint32_t count);
};

void SFPrimitive_14232df30::Remove(uint32_t index, uint32_t count)
{
    SFBatch_14232df30* b = pNext;
    uint32_t remaining = count;
    uint32_t pos = 0;

    do {
        uint32_t bCount = b->MeshCount;
        if (index - pos < bCount) {
            if (index == pos) {
                if (remaining < bCount) {
                    b->MeshCount -= remaining;
                    if (b->Type != 2) {
                        b->Type = 3;
                        b->ClearCacheItem();
                    }
                    break;
                }
                SFBatch_14232df30* del = b;
                remaining -= bCount;
                b = del->pNext;
                del->pPrev->pNext = del->pNext;
                del->pNext->pPrev = del->pPrev;
                del->pPrev = (SFBatch_14232df30*)-1;
                del->pNext = (SFBatch_14232df30*)-1;
                del->ClearCacheItem();
                Scaleform_Memory_pGlobalHeap->Free(del);
                continue;
            } else {
                uint32_t cut = (remaining > (b->MeshCount - (index - pos))) ? (b->MeshCount - (index - pos)) : remaining;
                b->MeshCount = bCount - cut;
                if (b->Type != 2) {
                    b->Type = 3;
                    b->ClearCacheItem();
                }
                remaining -= cut;
                pos += b->MeshCount;
                b = b->pNext;
            }
        } else {
            pos += bCount;
            b = b->pNext;
        }
    } while (remaining != 0 && b != (SFBatch_14232df30*)&pPrev);

    Scaleform_ArrayBase_RemoveMultipleAt_2(Meshes, index, count);
    if (index < ModifyIndex) {
        ModifyIndex = index;
    }
}
}   // namespace f4m_14232df30

// @f4 0x14232e0d0
// Scaleform::Render::PrimitiveBatch::RemoveAndFree   render_primitive.cpp:737
namespace f4m_14232e0e0 {
struct Allocator_142326900;

struct ListNode_14232e0e0
{
    ListNode_14232e0e0* prev;   
    ListNode_14232e0e0* next;   
};

struct ManagedObject_14232e0e0
{
    ListNode_14232e0e0* headA;  
    ListNode_14232e0e0* tailA;  
    ListNode_14232e0e0* headB;  
    ListNode_14232e0e0* tailB;  
    uint64_t countB;            
};

struct GlobalObject_14232e0e0
{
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
    virtual void unk60(ManagedObject_14232e0e0* object);
};

extern Allocator_142326900* Scaleform_Memory_pGlobalHeap;

static inline void unlinkList_14232e0e0(ListNode_14232e0e0** head, ListNode_14232e0e0** tail)
{
    (*head)->next = *tail;
    (*tail)->prev = *head;
    *head = (ListNode_14232e0e0*)-1;
    *tail = (ListNode_14232e0e0*)-1;
}

void Render_PrimitiveBatch_RemoveAndFree(ManagedObject_14232e0e0* object)
{
    unlinkList_14232e0e0(&object->headA, &object->tailA);

    if (object->countB != 0)
    {
        unlinkList_14232e0e0(&object->headB, &object->tailB);
        object->countB = 0;
    }

    (*reinterpret_cast<GlobalObject_14232e0e0**>(&Scaleform_Memory_pGlobalHeap))->unk60(object);
}
}   // namespace f4m_14232e0e0

// @f4 0x14232e140
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Primitive::MeshEntry,Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry,2>,Scaleform::ArrayDefaultPolicy> >::RemoveMultipleAt   sf_array.h:558
namespace f4m_14232e150 {
extern "C" void *memmove(void *dst, const void *src, size_t count);
extern void Scaleform_ConstructorMov_DestructArray(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_3(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_RemoveMultipleAt_2(int64_t *argument1,int64_t argument2,int64_t argument3)
{
  if (argument1[1] == argument3) {
    Scaleform_ArrayDataBase_ResizeNoConstruct_3((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(0));
    return;
  }
  Scaleform_ConstructorMov_DestructArray((uint64_t)(*argument1 + argument2 * 0x10), (uint64_t)(argument3));
  memmove((void *)(*argument1 + argument2 * 0x10), (const void *)((argument2 + argument3) * 0x10 + *argument1), (size_t)(((argument1[1] - argument2) - argument3) * 0x10));
  argument1[1] -= argument3;
  return;
}
}   // namespace f4m_14232e150

// @f4 0x14232e1e0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::MatrixPoolImpl::HMatrix,Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix,2>,Scaleform::ArrayDefaultPolicy> >::RemoveMultip   sf_array.h:558
namespace f4m_14232e1f0 {
extern "C" void* memmove_f(void* dst, const void* src, size_t size);
extern uint64_t MatrixPoolImpl_HMatrix_NullHandle;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
};

namespace Render {
namespace MatrixPoolImpl {

struct DataHeader
{
    void Release();
};

void MatrixPoolImpl_DataHeader_Release(DataHeader* self);

struct MatrixHeader
{
    DataHeader* pData;
};

class HMatrix
{
public:
    MatrixHeader* pHeader;

    ~HMatrix()
    {
        if (pHeader != reinterpret_cast<MatrixHeader*>(&MatrixPoolImpl_HMatrix_NullHandle))
        {
            MatrixPoolImpl_DataHeader_Release(pHeader->pData);
        }
    }
};

}
}

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    uint64_t Size;
    uint64_t Capacity;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(void* self, const void* pheapAddr, uint64_t newSize);

template <class T, class Allocator, class SizePolicy>
struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
{
};

template <class ArrayDataType>
class ArrayBase
{
public:
    ArrayDataType Data;

    void RemoveMultipleAt(uint64_t index, uint64_t num);
};

// src: PC_PDB_2019 0x14232e1f0
template <>
void ArrayBase<ArrayData<Render::MatrixPoolImpl::HMatrix, AllocatorLH<Render::MatrixPoolImpl::HMatrix, 2>, ArrayDefaultPolicy> >::RemoveMultipleAt(uint64_t index, uint64_t num)
{
    if (Data.Size == num)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct(&Data, &Data, 0);
        return;
    }

    Render::MatrixPoolImpl::HMatrix* p = Data.Data + index + num - 1;
    for (uint64_t i = 0; i < num; ++i, --p)
    {
        p->~HMatrix();
    }

    memmove_f(Data.Data + index, Data.Data + index + num, (Data.Size - index - num) * sizeof(Render::MatrixPoolImpl::HMatrix));
    Data.Size -= num;
}

}
}   // namespace f4m_14232e1f0

// @f4 0x14232e360
// Scaleform::ArrayDataBase<Scaleform::Render::ComplexMesh::FillRecord,Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_14232e370 {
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
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace Render {
class PrimitiveFill;

struct VertexFormat;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
namespace Render {
class ComplexMesh
{
public:
    struct FillRecord
    {
        Scaleform::Ptr<Scaleform::Render::PrimitiveFill> pFill;
        const Scaleform::Render::VertexFormat* pFormats[2];
        unsigned int IndexOffset;
        unsigned int IndexCount;
        unsigned __int64 VertexByteOffset;
        unsigned int VertexCount;
        unsigned int FillMatrixIndex[2];
        unsigned int MergeFlags;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14232e370
template <>
void ArrayDataBase<Scaleform::Render::ComplexMesh::FillRecord, AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2> Allocator;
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
            Data = (Scaleform::Render::ComplexMesh::FillRecord*)Allocator::Realloc(Data, sizeof(Scaleform::Render::ComplexMesh::FillRecord) * newCapacity);
        } else {
            Data = (Scaleform::Render::ComplexMesh::FillRecord*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::ComplexMesh::FillRecord) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14232e370

// @f4 0x14232e400
// Scaleform::ArrayDataBase<Scaleform::Render::Primitive::MeshEntry,Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_14232e410 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace Render { namespace Primitive { struct MeshEntry { char pad[16]; }; }}}
namespace Scaleform {

// src: PC_PDB_2019 0x14232e410
template void ArrayDataBase<Render::Primitive::MeshEntry, AllocatorLH<Render::Primitive::MeshEntry, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_14232e410

// @f4 0x14232e4a0
// Scaleform::ArrayDataBase<Scaleform::Render::Matrix2x4<float>,Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_14232e4b0 {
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

	namespace Render { template <class T> struct Matrix2x4 { char data[32]; }; }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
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

	// src: PC_PDB_2019 0x14232e4b0
	template <>
	void ArrayDataBase<Render::Matrix2x4<float>, AllocatorLH<Render::Matrix2x4<float>, 2>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<Render::Matrix2x4<float>, 2> Alloc;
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
				Data = (Render::Matrix2x4<float>*)Alloc::Realloc(Data, sizeof(Render::Matrix2x4<float>) * capacity);
			else
				Data = (Render::Matrix2x4<float>*)Alloc::Alloc(pheapAddr, sizeof(Render::Matrix2x4<float>) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_14232e4b0

// @f4 0x14232e540
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Image>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_14232e550 {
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
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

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
namespace Render {
class Image;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14232e550
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Image>, AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2> Allocator;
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
            Data = (Scaleform::Ptr<Scaleform::Render::Image>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::Render::Image>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::Render::Image>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::Render::Image>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14232e550

// @f4 0x14232e5e0
// Scaleform::ArrayDataBase<Scaleform::Render::MatrixPoolImpl::HMatrix,Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_14232e5f0 {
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
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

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
namespace Render {
class MatrixPoolImpl
{
public:
    struct EntryHandle;

    class HMatrix
    {
        EntryHandle* pHandle;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14232e5f0
template <>
void ArrayDataBase<Scaleform::Render::MatrixPoolImpl::HMatrix, AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2> Allocator;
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
            Data = (Scaleform::Render::MatrixPoolImpl::HMatrix*)Allocator::Realloc(Data, sizeof(Scaleform::Render::MatrixPoolImpl::HMatrix) * newCapacity);
        } else {
            Data = (Scaleform::Render::MatrixPoolImpl::HMatrix*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::MatrixPoolImpl::HMatrix) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14232e5f0

// @f4 0x14232e680
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::ComplexMesh::FillRecord,Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord,2>,Scaleform::ArrayDefaultPolicy> >::Resize   sf_array.h:458
namespace f4m_14232e690 {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_4(void* self, void* a, uint64_t count);

struct Cls_14232e690 {
    uint8_t* data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayBase_Resize(Cls_14232e690* self, uint64_t newSize)
{
    uint64_t oldSize = self->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_4(self, self, newSize);
    if (newSize > oldSize) {
        uint8_t* p = self->data + oldSize * 0x38;
        uint64_t count = newSize - oldSize;
        if (count != 0) {
            do {
                if (p != nullptr) {
                    *reinterpret_cast<uint64_t*>(p) = 0;
                }
                p += 0x38;
            } while (--count);
        }
    }
}
}   // namespace f4m_14232e690

// @f4 0x14232e700
// Scaleform::ArrayData<Scaleform::Render::ComplexMesh::FillRecord,Scaleform::AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_14232e710 {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_4(void* self, void* a, uint64_t count);

struct Cls_14232e690 {
    uint8_t* data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayData_Resize(Cls_14232e690* self, uint64_t newSize)
{
    uint64_t oldSize = self->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_4(self, self, newSize);
    if (newSize > oldSize) {
        uint8_t* p = self->data + oldSize * 0x38;
        uint64_t count = newSize - oldSize;
        if (count != 0) {
            do {
                if (p != nullptr) {
                    *reinterpret_cast<uint64_t*>(p) = 0;
                }
                p += 0x38;
            } while (--count);
        }
    }
}
}   // namespace f4m_14232e710

// @f4 0x14232e770
// Scaleform::ArrayData<Scaleform::Render::Primitive::MeshEntry,Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_14232e780 {
struct Entry
{
    void* unknown000;
    uint64_t unknown008;
};

struct Object
{
    Entry* entries;
    uint64_t count;
};

extern unsigned char MatrixPoolImpl_HMatrix_NullHandle[];

void Scaleform_ArrayDataBase_ResizeNoConstruct_3(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_2(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_3(object, object, count);
    if (count > oldCount)
    {
        Entry* entry = object->entries + oldCount;
        count -= oldCount;
        while (count != 0)
        {
            if (entry)
            {
                entry->unknown000 = &MatrixPoolImpl_HMatrix_NullHandle;
                entry->unknown008 = 0;
            }
            ++entry;
            --count;
        }
    }
}
}   // namespace f4m_14232e780

// @f4 0x14232e7e0
// Scaleform::ArrayData<Scaleform::Render::Matrix2x4<float>,Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_14232e7f0 {
namespace Scaleform {
namespace Render {

// src: PDB 1.10.155 (Scaleform::Render::Matrix2x4<float>)
template <class T>
class Matrix2x4 {
public:
    Matrix2x4() {
        m[0][0] = 1.0f;
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[0][3] = 0.0f;
        m[1][0] = 0.0f;
        m[1][1] = 1.0f;
        m[1][2] = 0.0f;
        m[1][3] = 0.0f;
    }
    T m[2][4];
};

} // namespace Render

// src: PDB 1.10.155
template <class T, int N>
struct AllocatorLH {
};

// src: PDB 1.10.155
struct ArrayDefaultPolicy {
};

// src: PDB 1.10.155 (Scaleform::ArrayDataBase)
template <class T, class A, class P>
class ArrayDataBase {
public:
    void Reserve(const void* p, size_t n);

    void* data;
    size_t size;
    size_t capacity;
};

} // namespace Scaleform

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

// src: PDB 1.10.155
void Scaleform_ArrayData_Resize_3(Scaleform::ArrayDataBase<
                       Scaleform::Render::Matrix2x4<float>,
                       Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>,
                       Scaleform::ArrayDefaultPolicy>* self,
                   size_t newSize)
{
    typedef Scaleform::Render::Matrix2x4<float> Matrix;

    size_t oldSize = self->size;
    if (newSize < oldSize) {
        if (newSize < self->capacity / 2)
            self->Reserve(self, newSize);
    } else {
        if (newSize > self->capacity)
            self->Reserve(self, newSize + newSize / 4);
    }

    self->size = newSize;

    if (newSize > oldSize) {
        Matrix* p = static_cast<Matrix*>(self->data) + oldSize;
        size_t count = newSize - oldSize;
        for (size_t i = 0; i < count; ++i) {
            if (p)
                new (p) Matrix();
            ++p;
        }
    }
}
}   // namespace f4m_14232e7f0

// @f4 0x14232e880
// Scaleform::ArrayData<Scaleform::Render::MatrixPoolImpl::HMatrix,Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_14232e890 {
struct ScriptValue;
extern ScriptValue MatrixPoolImpl_HMatrix_NullHandle;

struct ScriptValueArray
{
    ScriptValue** values;
    size_t count;
    size_t capacity;

    void Scaleform_ArrayData_Resize_4(size_t newCount);
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(ScriptValueArray* array, ScriptValueArray* storage, size_t count);

void ScriptValueArray::Scaleform_ArrayData_Resize_4(size_t newCount)
{
    size_t oldCount = count;
    Scaleform_ArrayDataBase_ResizeNoConstruct(this, this, newCount);
    if (newCount > oldCount)
    {
        ScriptValue** slot = values + oldCount;
        for (size_t remaining = newCount - oldCount; remaining; --remaining, ++slot)
        {
            new (slot) ScriptValue*(&MatrixPoolImpl_HMatrix_NullHandle);
        }
    }
}
}   // namespace f4m_14232e890

// @f4 0x14232e9b0
// Scaleform::ArrayDataBase<Scaleform::Render::Primitive::MeshEntry,Scaleform::AllocatorLH<Scaleform::Render::Primitive::MeshEntry,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_14232e9c0 {
uint64_t Scaleform_ArrayDataBase_Reserve(uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_ConstructorMov_DestructArray(uint64_t, uint64_t);

void Scaleform_ArrayDataBase_ResizeNoConstruct_3(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(arg3 >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult1 = Scaleform_ConstructorMov_DestructArray(((arg3 << 4) + value2), (value1 - arg3));
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(arg3 >= (value4 >> 1))) {
            Scaleform_ArrayDataBase_Reserve(arg1, arg2, arg3);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
            return;
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(arg3 <= value2)) {
        const uint64_t callResult1 = Scaleform_ArrayDataBase_Reserve(arg1, arg2, ((arg3 >> 2) + arg3));
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    return;
}
}   // namespace f4m_14232e9c0

// @f4 0x14232ea50
// Scaleform::ArrayDataBase<Scaleform::Render::Matrix2x4<float>,Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_14232ea60 {
// The storage of a growable array: its elements, their count and the capacity.
struct ArrayData {
    void Scaleform_ArrayDataBase_Reserve_2(const void* heapAddress, size_t newCapacity);
    void Scaleform_ArrayDataBase_ResizeNoConstruct_5(const void* heapAddress, size_t newSize);

    void* data;
    size_t size;
    size_t capacity;
};

// Changes the element count without building or destroying elements. Shrinking below half the capacity gives the
// spare storage back; growing past the capacity reserves a quarter more than asked for.
void ArrayData::Scaleform_ArrayDataBase_ResizeNoConstruct_5(const void* heapAddress, size_t newSize)
{
    if (newSize < size) {
        if (newSize < (capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_2(heapAddress, newSize);
        }
    } else if (newSize > capacity) {
        Scaleform_ArrayDataBase_Reserve_2(heapAddress, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_14232ea60

// @f4 0x14232eab0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Image>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_14232eac0 {
// Scaleform array storage (SF_Array.h): resizing an array without constructing new elements; shrinking destroys
// the dropped elements (last first) and may release memory, growing reserves 25% extra.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Render {
class Image
{
public:
    virtual void vf00();
    virtual void AddRef();
    virtual void Release();
};
}

// src: PC_PDB_2019 0x14232eac0
template void ArrayDataBase<Ptr<Render::Image>, AllocatorLH<Ptr<Render::Image>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace f4m_14232eac0

// @f4 0x14232eb60
// Scaleform::ArrayDataBase<Scaleform::Render::MatrixPoolImpl::HMatrix,Scaleform::AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_14232eb70 {
namespace Scaleform {

template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace Render {
namespace MatrixPoolImpl {

class DataHeader
{
public:
    void Release() throw();
};

struct EntryHandle
{
    DataHeader* pHeader;
};

}
}

extern Render::MatrixPoolImpl::EntryHandle MatrixPoolImpl_HMatrix_NullHandle;      // null handle

namespace Render {
namespace MatrixPoolImpl {

class HMatrix
{
public:
    ~HMatrix() throw()
    {
        if (pHandle != &Scaleform::MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->pHeader->Release();
    }
    EntryHandle* pHandle;
};

}
}

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x14232eb70
template<>
void ArrayDataBase<Render::MatrixPoolImpl::HMatrix, AllocatorLH<Render::MatrixPoolImpl::HMatrix, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw()
{
    if (newSize < Size)
    {
        uint64_t count = Size - newSize;
        Render::MatrixPoolImpl::HMatrix* p = Data + newSize - 1 + count;
        for (uint64_t n = count; n != 0; --n)
        {
            p->~HMatrix();
            --p;
        }
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace f4m_14232eb70

// @f4 0x14232ec30
// Scaleform::Render::CacheablePrimitive::SetCacheResults   render_primitive.cpp:974
namespace f4m_14232ec40 {
struct Resource
{
    virtual ~Resource();
    virtual void Retain();
    virtual void Release();
};

struct ResourceSlot
{
    Resource* resource;

    void Replace(Resource* incoming)
    {
        if (incoming)
            incoming->Retain();
        if (resource)
            resource->Release();
        resource = incoming;
    }

    void Reset()
    {
        if (resource)
            resource->Release();
        resource = 0;
    }
};

struct ResourceOwner
{
    virtual ~ResourceOwner();
    virtual void ResetState(uint32_t flags);

    uint64_t ownerState[2];
    uint32_t mode;
    ResourceSlot slots[2];

    void Render_CacheablePrimitive_SetCacheResults(uint32_t newMode, const ResourceSlot* source, uint32_t count);
};

void ResourceOwner::Render_CacheablePrimitive_SetCacheResults(uint32_t newMode, const ResourceSlot* source, uint32_t count)
{
    mode = newMode;
    for (uint32_t index = 0; index < 2; ++index)
    {
        if (index < count && source)
            slots[index].Replace(source[index].resource);
        else
            slots[index].Reset();
    }

    if (newMode == 0)
        return ResetState(0);
}
}   // namespace f4m_14232ec40

// @f4 0x14232ed40
// Scaleform::Render::Primitive::SetMesh   render_primitive.cpp:662
namespace f4m_14232ed50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Primitive.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14232ed50
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
    void    RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    Scaleform_RefCountImpl_AddRef();
     void    Scaleform_RefCountImpl_Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->Scaleform_RefCountImpl_AddRef();
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
        pObject = psrc;
        return *this;
    }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
};
class HMatrix : public HMatrixConstants
{
};
}}}
namespace Scaleform { namespace Render {
class HAL;
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
struct AttributeType
{
};
struct VertexElement
{
};
struct VertexFormat
{
};
}}
namespace Scaleform { namespace Render {
class MeshCacheItem;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
class Mesh : public MeshBase
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class RenderQueueProcessor;
class RenderQueueItem
{
public:
    class Interface
    {
    public:
        virtual void             EmitToHAL(RenderQueueItem&, RenderQueueProcessor&) ;
    };
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
    friend class PrimitiveBatch;
public:
    HAL*                    pHAL;
    Ptr<PrimitiveFill>      pFill;
    List<PrimitiveBatch>    Batches;
    const UByte             MatricesPerMesh;
    struct MeshEntry
    {
        HMatrix   M;
        Ptr<Mesh> pMesh;
    };
    ArrayLH<MeshEntry> Meshes;
    void        SetMesh(unsigned index, Mesh* pmesh);
};
struct MeshCacheItemUseNode : public ListNode<MeshCacheItemUseNode>
{
    MeshCacheItem* pMeshItem;
    void        ClearMeshItem()
    {
        if (pMeshItem)
        {
            RemoveNode();
            pMeshItem = 0;
        }
    }
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
    friend class Primitive;
public:
    enum BatchType
    {
        DP_Single,
        DP_Batch,
        DP_Instanced,
        DP_Virtual,
        DP_Failed,
        DP_None,
        DP_DrawableCount = DP_Instanced+1,
    };
    MeshCacheItemUseNode MeshNode;
    BatchType            Type;
    const VertexFormat*  pFormat;
    bool                 LargeMesh;
protected:
    Primitive*  pPrimitive;
    unsigned    MeshCount;
public:
    void        ClearCacheItem()                { MeshNode.ClearMeshItem(); }
    PrimitiveBatch* GetNext()                { return pNext; }
};
}}
namespace Scaleform { namespace Render {
void Primitive::SetMesh(unsigned index, Mesh* pmesh)
{
    if (Meshes[index].pMesh == pmesh)
        return;
    Meshes[index].pMesh = pmesh;
    PrimitiveBatch *pbatch = Batches.GetFirst();
    unsigned        i = 0;
    while(index >= (i + pbatch->MeshCount))
    {
        i += pbatch->MeshCount;
        pbatch = pbatch->GetNext();
    }
    pbatch->Type = PrimitiveBatch::DP_Virtual;
    pbatch->ClearCacheItem();
}
}}
}   // namespace f4m_14232ed50

// @f4 0x14232ef80
// Scaleform::Render::CacheablePrimitive::isExemptFromCaching   render_primitive.h:1300
namespace f4m_14232ef90 {
// Always false (a trivial override).
bool Render_CacheablePrimitive_isExemptFromCaching()
{
    return false;
}
}   // namespace f4m_14232ef90

// @f4 0x14232ef90
// Scaleform::Render::PrimitiveFillManager::removeFill   render_primitive.cpp:176
namespace f4m_14232efa0 {
struct Member14232efa0 {
    uint64_t value;
};
struct Owner14232efa0 {
    uint8_t pad00[0x18];
    Member14232efa0 member;   // 0x18
};
void Scaleform_HashSetBase_RemoveAlt_2(Member14232efa0* member, void* const* item);

void Render_PrimitiveFillManager_removeFill(Owner14232efa0* owner, void* item)
{
    Scaleform_HashSetBase_RemoveAlt_2(&owner->member, &item);
}
}   // namespace f4m_14232efa0

// @f4 0x14232efb0
// Scaleform::Render::PrimitiveFillManager::removeGradient   render_primitive.cpp:181
namespace f4m_14232efc0 {
struct Member14232efc0 {
    uint64_t value;
};
struct Owner14232efc0 {
    uint8_t pad00[0x20];
    Member14232efc0 member;   // 0x20
};
void Scaleform_HashSetBase_RemoveAlt(Member14232efc0* member, void* const* item);

void Render_PrimitiveFillManager_removeGradient(Owner14232efc0* owner, void* item)
{
    Scaleform_HashSetBase_RemoveAlt(&owner->member, &item);
}
}   // namespace f4m_14232efc0

// @f4 0x14232efd0
// Scaleform::HashSetBase<Scaleform::Render::GradientImage *,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::Render::GradientImage::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Gr   sf_hash.h:829
namespace f4m_14232efe0 {
// Scaleform-style open hash set resize: allocates a table of the next power of two
// on the UI heap, marks every slot empty, moves the used slots across, frees the old table.

struct AllocInfo
{
	AllocInfo(uint32_t a_statId) : statId(a_statId) {}
	uint32_t statId;
};

class MemoryHeap
{
public:
	virtual void V00();
	virtual void V08();
	virtual void V10();
	virtual void V18();
	virtual void V20();
	virtual void V28();
	virtual void V30();
	virtual void V38();
	virtual void V40();
	virtual void V48();
	virtual void V50();
	virtual void* Realloc(void* a_old, size_t a_size);
	virtual void Free(void* a_mem);
	virtual void V68();
	virtual void* AllocAutoHeap(const void* a_heapAddr, size_t a_size, const AllocInfo* a_info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct HashEntry
{
	int64_t next;
	uint64_t hash;
	void* value;
};

struct HashTable
{
	uint64_t entryCount;
	uint64_t sizeMask;
	HashEntry entries[1];
};

struct HashSet
{
	HashTable* pTable;

	void Scaleform_HashSetBase_setRawCapacity(const void* a_heapAddr, size_t a_newSize);
};

int Scaleform_Alg_UpperBit(size_t a_value);
void Scaleform_HashSetBase_Clear(HashSet* a_set);
void Scaleform_HashSetBase_Add(HashSet* a_set, const void* a_heapAddr, void** a_value);

void HashSet::Scaleform_HashSetBase_setRawCapacity(const void* a_heapAddr, size_t a_newSize)
{
	if (a_newSize == 0) {
		Scaleform_HashSetBase_Clear(this);
		return;
	}

	size_t count;
	if (a_newSize < 8)
		count = 8;
	else
		count = (size_t)1 << (Scaleform_Alg_UpperBit(a_newSize - 1) + 1);

	HashSet newSet;
	AllocInfo info(2);
	newSet.pTable = 0;
	newSet.pTable = (HashTable*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(a_heapAddr, count * sizeof(HashEntry) + 0x10, &info);
	newSet.pTable->entryCount = 0;
	newSet.pTable->sizeMask = count - 1;
	for (size_t i = 0; i < count; ++i)
		newSet.pTable->entries[i].next = -2;

	if (pTable) {
		size_t mask = pTable->sizeMask;
		for (size_t i = 0; i <= mask; ++i) {
			HashEntry* e = &pTable->entries[i];
			if (e->next != -2) {
				Scaleform_HashSetBase_Add(&newSet, a_heapAddr, &e->value);
				e->next = -2;
			}
		}
		Scaleform_Memory_pGlobalHeap->Free(pTable);
	}
	pTable = newSet.pTable;
}
}   // namespace f4m_14232efe0

// @f4 0x14232f100
// Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *,Scaleform::Render::PrimitiveFill::PtrHashFunctor,Scaleform::Render::PrimitiveFill::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Pr   sf_hash.h:829
namespace f4m_14232f110 {
// src: PC_PDB_2019 0x14232f110
// Scaleform::HashSetBase<PrimitiveFill*, PtrHashFunctor, PtrHashFunctor, AllocatorLH<PrimitiveFill*, 2>,
//                        HashsetCachedEntry<PrimitiveFill*, PtrHashFunctor> >::setRawCapacity

namespace Scaleform
{
    class MemoryHeap
    {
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
        virtual void v11();
        virtual void Free(void* ptr);                                              // +0x60
        virtual void v13();
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const void* info); // +0x70
    };

    struct AllocInfo
    {
        unsigned int StatId;
        AllocInfo(unsigned int statId) : StatId(statId) {}
    };

    struct VertexFormat;

    struct PrimitiveFillData
    {
        int Type;
        const VertexFormat* pFormat;

        size_t GetHashValue() const;
    };

    struct RefCountImplCore
    {
        void* vtable;
        volatile int RefCount;
    };

    struct PrimitiveFill
    {
        RefCountImplCore base;
        PrimitiveFillData Data; // +0x10
    };

    struct FillEntry
    {
        intptr_t NextInChain;
        size_t HashValue;
        PrimitiveFill* Value;

        bool IsEmpty() const { return NextInChain == -2; }
        void Clear() { NextInChain = -2; }
    };

    struct FillTable
    {
        size_t EntryCount;
        size_t SizeMask;
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

unsigned char Scaleform_Alg_UpperBit(uint64_t value);
size_t Render_PrimitiveFillData_GetHashValue(const Scaleform::PrimitiveFillData* data);
void Scaleform_HashSetBase_Clear_2(void* set);

struct PrimitiveFillHashSet
{
    Scaleform::FillTable* pTable;

    Scaleform::FillEntry& E(size_t index)
    {
        return reinterpret_cast<Scaleform::FillEntry*>(pTable + 1)[index];
    }

    void Scaleform_HashSetBase_add_2(void* pheapAddr, Scaleform::PrimitiveFill* const& key, size_t hashValue);
    void Scaleform_HashSetBase_setRawCapacity_2(void* pheapAddr, size_t newSize);
};

void PrimitiveFillHashSet::Scaleform_HashSetBase_setRawCapacity_2(void* pheapAddr, size_t newSize)
{
    if (newSize == 0)
    {
        Scaleform_HashSetBase_Clear_2(this);
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform_Alg_UpperBit(newSize - 1) + 1;
        newSize = size_t(1) << bits;
    }

    PrimitiveFillHashSet newHash;
    newHash.pTable = 0;
    Scaleform::AllocInfo info(2);
    newHash.pTable = static_cast<Scaleform::FillTable*>(
        Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(Scaleform::FillTable) + sizeof(Scaleform::FillEntry) * newSize,
                                     &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    size_t i, n;
    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            Scaleform::FillEntry* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Scaleform_HashSetBase_add_2(pheapAddr, e->Value, Render_PrimitiveFillData_GetHashValue(&e->Value->Data));
                e->Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }

    pTable = newHash.pTable;
}
}   // namespace f4m_14232f110

// @f4 0x14232f250
// Scaleform::Render::CacheablePrimitive::uncachePrimitive   render_primitive.h:1295
namespace f4m_14232f260 {
// Does nothing (an empty override or callback).
void Render_CacheablePrimitive_uncachePrimitive()
{
}
}   // namespace f4m_14232f260

// @f4 0x14232f730
// Scaleform::Render::Primitive::updateMeshIndicies_Impl   render_primitive.cpp:701
namespace f4m_14232f740 {
void Render_Primitive_updateMeshIndicies_Impl(int64_t argument1)



{

  uint64_t *value1;

  uint32_t value2;

  

  value2 = *(uint32_t *)(argument1 + 0x48);

  if (*(uint32_t *)(argument1 + 0x58) < value2) {

    for (value1 = *(uint64_t **)(argument1 + 0x28); value1 != (uint64_t *)(argument1 + 0x28);

        value1 = (uint64_t *)*value1) {

      value2 = value2 - *(int *)(value1 + 9);

      *(uint32_t *)((int64_t)value1 + 0x4c) = value2;

      if (value2 < *(uint32_t *)(argument1 + 0x58)) break;

    }

    *(uint32_t *)(argument1 + 0x58) = *(uint32_t *)(argument1 + 0x48);

  }

  return;

}
}   // namespace f4m_14232f740

// @f4 0x142b24910
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_refcount.h:402
namespace f4m_142b24920 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24920
