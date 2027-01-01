#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSFixedString.h"
#include <type_traits>
#include "BSScrapArray.h"
#include <new>

// @f4 0x1424ef7d0
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSScrapArrayAllocator>::AppendTo<BSTTuple<unsigned int,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424ef7e0 {
// src: PC_PDB_2019 0x1424ef7e0
#define BSTARRAY_SPECIAL_MEMBERS

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const BSTTuple& arSource) : first(arSource.first), second(arSource.second) {}

    T1 first;
    T2 second;
};

typedef BSTTuple<unsigned int, unsigned int> IndexPair;

template <class T>
class BSTArrayConstIterator {
public:
    __forceinline BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    __forceinline bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    __forceinline BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    __forceinline const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<IndexPair, BSScrapArrayAllocator>::AppendTo<IndexPair, BSScrapArrayAllocator>(
    BSTArray<IndexPair, BSScrapArrayAllocator>&) const;
}   // namespace f4m_1424ef7e0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424f0c60
// MovementUpdateDataLargeDelta::MovementUpdateDataLargeDelta   movementupdatedata.h:101
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424f0c70 {
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424f0c70 (function name, parameter name)
// src: PDB 1.10.155 (class, member, enumerator and parameter names, the members' constructors, layouts)

class BSFixedString;

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types and its default constructor)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
};

// src: PDB 1.10.155 (members, the update types, the constructor); a private stand-in until include/ has it
struct MovementPathManagerUpdateData
{
    enum UPDATE_TYPE
    {
        SMALL_DELTA_UPDATE = 0,
        LARGE_DELTA_UPDATE = 1
    };

    MovementPathManagerUpdateData(float afTimeDelta, UPDATE_TYPE aeUpdateType)
        : fTimeDelta(afTimeDelta), eUpdateType(aeUpdateType)
    {
    }

    float fTimeDelta;
    UPDATE_TYPE eUpdateType;
};

// src: PDB 1.10.155 (member, the constructor); a private stand-in until include/ has it
struct MovementPlannerUpdateDataLargeDelta
{
    MovementPlannerUpdateDataLargeDelta(float afTimeDelta) : fTimeDelta(afTimeDelta) {}

    float fTimeDelta;
};

// src: PDB 1.10.155 (members, the constructor); a private stand-in until include/ has it
struct MovementHandlerUpdateDataLargeDelta
{
    MovementHandlerUpdateDataLargeDelta(float afTimeDelta)
        : fTimeDelta(afTimeDelta), fMaxAcceleration(0.0f), fMaxDeceleration(0.0f), fMaxRotationSpeed(0.0f)
    {
    }

    float fTimeDelta;
    float fMaxAcceleration;
    float fMaxDeceleration;
    float fMaxRotationSpeed;
};

// src: PDB 1.10.155 (member, the default constructor); a private stand-in until include/ has it
struct MovementHandlerOutputDataLargeDelta
{
    MovementHandlerOutputDataLargeDelta() {}

    BSTArray<BSFixedString, BSTArrayHeapAllocator> EventsA;
};

// src: PDB 1.10.155 (members, the constructor); a private stand-in until include/ has it
struct MovementUpdateDataLargeDelta
{
    MovementUpdateDataLargeDelta(float afTimeDelta);

    MovementPathManagerUpdateData PathManagerUpdateData;
    MovementPlannerUpdateDataLargeDelta PlannerUpdateData;
    MovementHandlerUpdateDataLargeDelta HandlerUpdateData;
    MovementHandlerOutputDataLargeDelta HandlerOutputData;
};

// The update data of one large-delta step: the path manager, planner and handler all get the step's time, the path
// manager a large-delta update, the handler no limits yet, and the handler's output starts with no events.
MovementUpdateDataLargeDelta::MovementUpdateDataLargeDelta(float afTimeDelta)
    : PathManagerUpdateData(afTimeDelta, MovementPathManagerUpdateData::LARGE_DELTA_UPDATE),
      PlannerUpdateData(afTimeDelta),
      HandlerUpdateData(afTimeDelta)
{
}
}   // namespace f4m_1424f0c70
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
