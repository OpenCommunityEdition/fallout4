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
