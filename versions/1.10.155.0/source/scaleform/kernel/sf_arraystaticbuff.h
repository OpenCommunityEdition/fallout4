#pragma once
#include <string.h>
#include "scaleform/kernel/sf_types.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_allocator.h"

namespace Scaleform {

// An array of plain data that needs no allocation for up to StaticSize elements. Without a heap it allocates where it is itself.
template <typename T, int StaticSize, int StatId = 2>
class ArrayStaticBuffPOD {
public:
    typedef T ValueType;

    ArrayStaticBuffPOD(MemoryHeap *pheap = NULL) : pHeap(pheap), Size(0), Reserved(StaticSize), Data(Static) { }
    ~ArrayStaticBuffPOD() { Clear(); }

    void Clear() {
        if (Data != Static)
            Memory::Free(Data);
        Data = Static;
        Size = 0;
    }

    void PushBack(const T &val) {
        if (Size < StaticSize) {
            Static[Size] = val;
            Size++;
            return;
        }
        if (Size == StaticSize) {
            Reserved *= 2;
            if (pHeap)
                Data = (T *)Memory::AllocInHeap(pHeap, sizeof(T) * Reserved);
            else
                Data = (T *)Memory::AllocAutoHeap(this, sizeof(T) * Reserved);
            for (unsigned i = 0; i < StaticSize; ++i)
                Data[i] = Static[i];
        } else if (Size >= Reserved) {
            Reserved *= 2;
            Data = (T *)Memory::Realloc(Data, sizeof(T) * Reserved);
        }
        Data[Size] = val;
        Size++;
    }

    UPInt GetSize() const { return Size; }

    void CutAt(UPInt newSize) {
        if (newSize < Size)
            Size = newSize;
    }

    const T &operator[](UPInt i) const { return Data[i]; }
    T &operator[](UPInt i) { return Data[i]; }
    const T &At(UPInt i) const { return Data[i]; }
    T &At(UPInt i) { return Data[i]; }
    T ValueAt(UPInt i) const { return Data[i]; }

private:
    ArrayStaticBuffPOD(const ArrayStaticBuffPOD<T, StaticSize, StatId> &);
    const ArrayStaticBuffPOD<T, StaticSize, StatId> &operator=(const ArrayStaticBuffPOD<T, StaticSize, StatId> &);

    MemoryHeap *pHeap;
    UPInt Size;
    UPInt Reserved;
    T Static[StaticSize];
    T *Data;
};

// The same for classes with constructors.
template <typename T, int StaticSize, int StatId = 2>
class ArrayStaticBuff {
public:
    typedef T ValueType;

    ArrayStaticBuff(MemoryHeap *pheap = NULL) : pHeap(pheap), Size(0), Reserved(StaticSize), Data(Static) { }
    ~ArrayStaticBuff() { Clear(); }

    void Clear() {
        if (Data != Static) {
            DestructArray<T>(Data, Reserved);
            Memory::Free(Data);
        } else {
            for (UPInt i = 0; i < Size; ++i)
                Static[i] = T();
        }
        Data = Static;
        Size = 0;
    }

    void PushBack(const T &val) {
        if (Size < StaticSize) {
            Static[Size++] = val;
            return;
        }
        if (Size == StaticSize) {
            Reserved *= 2;
            if (pHeap)
                Data = (T *)Memory::AllocInHeap(pHeap, sizeof(T) * Reserved);
            else
                Data = (T *)Memory::AllocAutoHeap(this, sizeof(T) * Reserved);
            memcpy(Data, Static, sizeof(Static));
            ConstructArray<T>(Data + Size, Reserved - Size);
        } else if (Size >= Reserved) {
            Reserved *= 2;
            Data = (T *)Memory::Realloc(Data, sizeof(T) * Reserved);
            ConstructArray<T>(Data + Size, Reserved - Size);
        }
        Data[Size++] = val;
    }

    UPInt GetSize() const { return Size; }

    const T &operator[](UPInt i) const { return Data[i]; }
    T &operator[](UPInt i) { return Data[i]; }
    const T &At(UPInt i) const { return Data[i]; }
    T &At(UPInt i) { return Data[i]; }
    T ValueAt(UPInt i) const { return Data[i]; }

private:
    ArrayStaticBuff(const ArrayStaticBuff<T, StaticSize, StatId> &);
    const ArrayStaticBuff<T, StaticSize, StatId> &operator=(const ArrayStaticBuff<T, StaticSize, StatId> &);

    MemoryHeap *pHeap;
    UPInt Size;
    UPInt Reserved;
    T Static[StaticSize];
    T *Data;
};

}  // namespace Scaleform
