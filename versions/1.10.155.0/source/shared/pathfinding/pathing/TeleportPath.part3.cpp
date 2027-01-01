#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <atomic>
#include <stdint.h>
#include <string.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x140780020
// TeleportPath::~TeleportPath   teleportpath.cpp:24
namespace f4m_140780030 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray whose element type needs no destruction.
struct FUN_140780030_Array_140125010_140780030 {
    ~FUN_140780030_Array_140125010_140780030()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Two BSTArrays side by side.
struct FUN_140780030_ArrayPair_140125010_140780030 {
    FUN_140780030_Array_140125010_140780030 first;
    FUN_140780030_Array_140125010_140780030 second;
};

void TeleportPath_dtor(FUN_140780030_ArrayPair_140125010_140780030* pair)
{
    pair->second.~FUN_140780030_Array_140125010_140780030();
    pair->first.~FUN_140780030_Array_140125010_140780030();
}
}   // namespace f4m_140780030

// @f4 0x140780100
// TeleportPath::Clear   teleportpath.cpp:53
namespace f4m_140780110 {
// A BSTArray: allocator then base.
struct Array_140780110
{
    void Free() { if (allocator.data) { allocator.Deallocate(); base.size = 0; } }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

struct Object_140780110
{
    void TeleportPath_Clear(); // clear

    Array_140780110 first;  // 0x00
    Array_140780110 second; // 0x18
    uint8_t         unk30[0x18];
    bool            unk48;  // 0x48
};

void Object_140780110::TeleportPath_Clear()
{
    first.Free();
    second.Free();
    unk48 = false;
}
}   // namespace f4m_140780110

// @f4 0x140780520
// BSTArray<ParentSpaceNode,BSTArrayHeapAllocator>::CopyTo<ParentSpaceNode,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140780530 {
struct ParentSpaceNode
{
    void* pNode;
    void* pParent;
    void* pSpace;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class ParentSpaceNodeArray
{
public:
    uint32_t Add(const ParentSpaceNode& arItem);
    bool SetSize(uint32_t auiSize);
};

template <>
inline uint32_t BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::Add(const ParentSpaceNode& arItem)
{
    return reinterpret_cast<ParentSpaceNodeArray*>(this)->Add(arItem);
}

template <>
inline bool BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::SetSize(uint32_t auiSize)
{
    return reinterpret_cast<ParentSpaceNodeArray*>(this)->SetSize(auiSize);
}

// src: PC_PDB_2019 0x140780530
template <>
template <>
bool BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::CopyTo<ParentSpaceNode, BSTArrayHeapAllocator>(BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(ParentSpaceNode)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140780530

// @f4 0x140780680
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::CopyTo<TeleportLink,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140780690 {
class TESObjectREFR;

// The game's NiPoint3 has its own copy assignment; the shared header leaves it out, so it is written here.
inline void AssignPoint(NiPoint3& arDest, const NiPoint3& arSource)
{
    arDest.x = arSource.x;
    arDest.y = arSource.y;
    arDest.z = arSource.z;
}

struct TeleportLink
{
    TeleportLink& operator=(const TeleportLink& arRhs)
    {
        pDoor = arRhs.pDoor;
        AssignPoint(DoorTeleportLocation, arRhs.DoorTeleportLocation);
        return *this;
    }

    TESObjectREFR* pDoor;
    NiPoint3 DoorTeleportLocation;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apEntry) : pEntry(apEntry) {}

        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }

        const T* pEntry;
    };

    const_iterator begin() const
    {
        const T* first = 0;
        if (size)
            first = static_cast<const T*>(this->data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<const T*>(this->data) + size;
        return const_iterator(last);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140780690
template <>
template <>
bool BSTArray<TeleportLink, BSTArrayHeapAllocator>::CopyTo<TeleportLink, BSTArrayHeapAllocator>(BSTArray<TeleportLink, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (const TeleportLink& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size
            || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(TeleportLink)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (const TeleportLink& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140780690
