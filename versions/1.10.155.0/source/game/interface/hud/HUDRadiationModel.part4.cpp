#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140aac690
// FindFirstGreaterEqualSorted<float,BSTSmallArrayHeapAllocator<104> >   bstarrayalg.inl:274
namespace f4m_140aac6a0 {
// Heap block that keeps up to N bytes of elements inside the array object.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t uiPad04;
    union
    {
        void* pHeap;
        uint8_t aLocal[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const
    {
        const T* pData = this->bLocal ? reinterpret_cast<const T*>(this->aLocal) : static_cast<const T*>(this->pHeap);
        return pData[auiIndex];
    }
};

template <class T>
struct DefaultCompare
{
    int operator()(const T& arLeft, const T& arRight) const
    {
        if (arLeft > arRight)
            return 1;
        if (arRight <= arLeft)
            return 0;
        return -1;
    }
};

template <class T, class Allocator>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned int uiFound = 0xFFFFFFFFu;
    if (arArray.size == 0)
    {
        uiFound = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu)
        {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = DefaultCompare<T>()(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0)
                iLow = iMid + 1;
            else if (iCmp < 0)
                iHigh = iMid - 1;
            else
                uiFound = static_cast<unsigned int>(iMid);
        }
        if (uiFound == 0xFFFFFFFFu)
            uiFound = static_cast<unsigned int>(iLow);
    }
    return uiFound;
}

// src: PC_PDB_2019 0x140aac6a0
template unsigned int FindFirstGreaterEqualSorted<float, BSTSmallArrayHeapAllocator<104> >(
    const BSTArray<float, BSTSmallArrayHeapAllocator<104> >& arArray, const float& arValue);
}   // namespace f4m_140aac6a0

// @f4 0x140ab0ba0
// BSTValueEventSource<CurrentRadsDisplayMagnitude>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140ab0bb0 {
template <class T>
struct BSTValueOptional {
    bool operator==(const T& a_value) const { return hasValue && value == a_value; }
    BSTValueOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

struct CurrentRadsDisplayMagnitude;

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent() throw();
    bool SetValueIfDifferent(const float& arValue);

    uint64_t unk00;
    BSTValueOptional<float> value;   // +0x08
    BSSpinLock lock;                 // +0x10
};

// src: PC_PDB_2019 0x140ab0bb0
// Stores the new value and broadcasts it when it differs from the current one; returns whether it changed.
template <>
bool BSTValueEventSource<CurrentRadsDisplayMagnitude>::SetValueIfDifferent(const float& arValue)
{
    BSAutoLock<BSSpinLock> guard(lock);
    const bool changed = !(value == arValue);
    if (changed & changed) {
        value = arValue;
        BroadcastEvent();
    }
    return changed;
}
}   // namespace f4m_140ab0bb0

// @f4 0x140ab0c50
// BSTValueEventSource<CurrentRadsPercentOfLethal>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140ab0c60 {
template <class T>
struct BSTValueOptional {
    bool operator==(const T& a_value) const { return hasValue && value == a_value; }
    BSTValueOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

struct CurrentRadsPercentOfLethal;

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent() throw();
    bool SetValueIfDifferent(const float& arValue);

    uint64_t unk00;
    BSTValueOptional<float> value;   // +0x08
    BSSpinLock lock;                 // +0x10
};

// src: PC_PDB_2019 0x140ab0c60
// Stores the new value and broadcasts it when it differs from the current one; returns whether it changed.
template <>
bool BSTValueEventSource<CurrentRadsPercentOfLethal>::SetValueIfDifferent(const float& arValue)
{
    BSAutoLock<BSSpinLock> guard(lock);
    const bool changed = !(value == arValue);
    if (changed & changed) {
        value = arValue;
        BroadcastEvent();
    }
    return changed;
}
}   // namespace f4m_140ab0c60
