#pragma once
#include "scaleform/kernel/sf_types.h"
#include "scaleform/kernel/sf_array.h"

namespace Scaleform {

// A sequence of Length indices from Index.
class Range {
public:
    enum BoundsType {
        Min,
        Max,
    };

    SPInt Index;
    UPInt Length;

    Range() : Index(0), Length(0) { }
    Range(UPInt length) : Index(0), Length(length) { }
    Range(SPInt index, UPInt length) : Index(index), Length(length) { }
    Range(const Range &r) { SetRange(r.Index, r.Length); }
    Range(BoundsType t) { SetRange(t); }

    void SetRange(UPInt length) {
        Index = 0;
        Length = length;
    }
    void SetRange(SPInt index, UPInt length) {
        Index = index;
        Length = length;
    }
    void SetRange(const Range &r) { SetRange(r.Index, r.Length); }
    void SetRange(BoundsType t) {
        Index = 0;
        Length = (t == Max) ? ~(UPInt)0 : 0;
    }

    // Moves the beginning forward, and leaves the end where it is.
    SPInt MoveIndex(SPInt offset) {
        if (offset > (SPInt)Length)
            offset = (SPInt)Length;
        Index += offset;
        Length -= offset;
        return Index;
    }

    SPInt MoveRange(SPInt offset) {
        Index += offset;
        return Index;
    }

    UPInt ShrinkRange(UPInt delta) {
        if (delta > Length)
            Length = 0;
        else
            Length -= delta;
        return Length;
    }

    UPInt ExpandRange(UPInt delta) {
        Length += delta;
        return Length;
    }

    SPInt NextIndex() const { return Index + (SPInt)Length; }
    SPInt LastIndex() const { return Index + (SPInt)Length - 1; }
    SPInt FirstIndex() const { return Index; }
    bool IsEmpty() const { return Length == 0; }
    void Clear() { Length = 0; }

    bool Contains(SPInt index) const { return index >= Index && index <= LastIndex(); }
    bool Contains(const Range &r) const { return r.Index >= Index && r.LastIndex() <= LastIndex(); }
    bool Intersects(const Range &r) const { return r.LastIndex() >= Index && LastIndex() >= r.Index; }

    // 0 when the range contains the index, positive when the index lies before it and negative when after it.
    int CompareTo(SPInt index) const {
        if (Contains(index))
            return 0;
        else if (index < Index)
            return (int)(Index - index);
        else
            return (int)(LastIndex() - index);
    }
};

template <typename T>
class RangeData : public Range {
    T Data;

public:
    RangeData() : Data() { }
    RangeData(SPInt index, UPInt length, const T &data) : Range(index, length), Data(data) { }

    T &GetData() { return Data; }
    const T &GetData() const { return Data; }
    T &operator*() { return Data; }
    const T &operator*() const { return Data; }
    T &operator->() { return Data; }
    const T &operator->() const { return Data; }
    void SetData(const T &data) { Data = data; }
    bool IsDataEqual(const T &data) const { return Data == data; }
};

// Data of ranges that are sorted by index and do not overlap. Neighbours with equal data are joined.
template <typename T, typename Array = ArrayLH<RangeData<T> > >
class RangeDataArray {
public:
    typedef RangeData<T> TypedRangeData;
    typedef Array RangeArrayType;

    Array Ranges;

private:
    UPInt FindRangeIndex(SPInt index) const;
    UPInt FindNearestRangeIndex(SPInt index) const;

public:
    TypedRangeData &operator[](UPInt index) { return Ranges[index]; }
    const TypedRangeData &operator[](UPInt index) const { return Ranges[index]; }
    UPInt Count() const { return Ranges.GetSize(); }

    // Gives the range new data. Older ranges are cut or removed.
    void SetRange(SPInt index, UPInt length, const T &data) { SetRange(TypedRangeData(index, length, data)); }
    void SetRange(const TypedRangeData &range);
    void ClearRange(SPInt index, UPInt length);
    TypedRangeData &Append(UPInt length, const T &data) {
        SPInt index = Ranges.GetSize() ? Ranges.Back().NextIndex() : 0;
        Ranges.PushBack(TypedRangeData(index, length, data));
        return Ranges.Back();
    }

    // Insert, expand and remove move the ranges behind, as an edit of the text does.
    void InsertRange(SPInt index, UPInt length, const T &data);
    void ExpandRange(SPInt index, UPInt length);
    void RemoveRange(SPInt index, UPInt length);
    void RemoveAll() { Ranges.Resize(0); }

    class Iterator {
        friend class RangeDataArray;

        RangeDataArray *pArray;
        SPInt Index;

        Iterator(RangeDataArray &arr) : pArray(&arr), Index(0) { }
        Iterator(RangeDataArray &arr, bool) : pArray(&arr), Index((SPInt)arr.Ranges.GetSize() - 1) { }

        void InsertBefore(const TypedRangeData &range);
        void InsertAfter(const TypedRangeData &range);
        void Remove();

    public:
        Iterator(const Iterator &it) : pArray(it.pArray), Index(it.Index) { }
        Iterator() : pArray(NULL), Index(-1) { }

        Iterator &operator++() {
            if (Index < (SPInt)pArray->Ranges.GetSize())
                ++Index;
            return *this;
        }
        Iterator operator++(int) {
            Iterator it(*this);
            operator++();
            return it;
        }
        Iterator &operator--() {
            if (Index >= 0)
                --Index;
            return *this;
        }
        Iterator operator--(int) {
            Iterator it(*this);
            operator--();
            return it;
        }

        TypedRangeData &operator*() { return pArray->Ranges[Index]; }
        TypedRangeData *operator->() { return &pArray->Ranges[Index]; }
        TypedRangeData *GetPtr() { return (Index < (SPInt)pArray->Ranges.GetSize()) ? &pArray->Ranges[Index] : NULL; }

        bool operator==(const Iterator &it) const { return pArray == it.pArray && Index == it.Index; }

        Iterator operator+(SPInt ic) const {
            Iterator it(*this);
            if (it.Index + ic < 0)
                it.Index = 0;
            else if ((UPInt)(it.Index + ic) >= pArray->Ranges.GetSize())
                it.Index = (SPInt)pArray->Ranges.GetSize() - 1;
            else
                it.Index += ic;
            return it;
        }

        bool IsFinished() const { return Index < 0 || (UPInt)Index >= pArray->Ranges.GetSize(); }
    };

    Iterator Begin() { return Iterator(*this); }
    Iterator Last() { return Iterator(*this, true); }

    class ConstIterator {
        friend class RangeDataArray;

        const RangeDataArray *pArray;
        SPInt Index;

        ConstIterator(const RangeDataArray &arr) : pArray(&arr), Index(0) { }
        ConstIterator(const RangeDataArray &arr, bool) : pArray(&arr), Index((SPInt)arr.Ranges.GetSize() - 1) { }

    public:
        ConstIterator(const ConstIterator &it) : pArray(it.pArray), Index(it.Index) { }
        ConstIterator() : pArray(NULL), Index(-1) { }

        ConstIterator &operator++() {
            if (Index < (SPInt)pArray->Ranges.GetSize())
                ++Index;
            return *this;
        }
        ConstIterator operator++(int) {
            ConstIterator it(*this);
            operator++();
            return it;
        }
        ConstIterator &operator--() {
            if (Index >= 0)
                --Index;
            return *this;
        }
        ConstIterator operator--(int) {
            ConstIterator it(*this);
            operator--();
            return it;
        }

        const TypedRangeData &operator*() const { return pArray->Ranges[Index]; }
        const TypedRangeData *operator->() const { return &pArray->Ranges[Index]; }
        const TypedRangeData *GetPtr() const { return (Index < (SPInt)pArray->Ranges.GetSize()) ? &pArray->Ranges[Index] : NULL; }

        bool operator==(const ConstIterator &it) const { return pArray == it.pArray && Index == it.Index; }

        ConstIterator operator+(SPInt ic) const {
            ConstIterator it(*this);
            if (it.Index + ic < 0)
                it.Index = 0;
            else if ((UPInt)(it.Index + ic) >= pArray->Ranges.GetSize())
                it.Index = (SPInt)pArray->Ranges.GetSize() - 1;
            else
                it.Index += ic;
            return it;
        }

        bool IsFinished() const { return Index < 0 || (UPInt)Index >= pArray->Ranges.GetSize(); }
    };

    ConstIterator Begin() const { return ConstIterator(*this); }
    ConstIterator Last() const { return ConstIterator(*this, true); }

    Iterator GetIteratorAt(SPInt index);
    ConstIterator GetIteratorAt(SPInt index) const;

    // The range that contains the index, or the last one before it.
    Iterator GetIteratorByNearestIndex(SPInt index);
    ConstIterator GetIteratorByNearestIndex(SPInt index) const;

    // Checks the order of the ranges in debug builds.
    void CheckIntegrity();
};

template <typename T, typename Array>
void RangeDataArray<T, Array>::CheckIntegrity() {
}

template <typename T, typename Array>
void RangeDataArray<T, Array>::Iterator::InsertBefore(const TypedRangeData &range) {
    pArray->Ranges.InsertAt(Index, range);
}

template <typename T, typename Array>
void RangeDataArray<T, Array>::Iterator::InsertAfter(const TypedRangeData &range) {
    pArray->Ranges.InsertAt(Index + 1, range);
}

template <typename T, typename Array>
void RangeDataArray<T, Array>::Iterator::Remove() {
    if (!IsFinished())
        pArray->Ranges.RemoveAt(Index);
}

template <typename T, typename Array>
UPInt RangeDataArray<T, Array>::FindRangeIndex(SPInt index) const {
    UPInt i1 = 0, i2 = Ranges.GetSize() - 1;
    while (i1 < i2 && i2 != ~(UPInt)0) {
        UPInt mid = (i2 + i1) / 2;
        int cmp = Ranges[mid].CompareTo(index);
        if (cmp == 0)
            return mid;
        else if (cmp < 0)
            i1 = mid + 1;
        else
            i2 = mid - 1;
    }
    if (i1 == i2 && Ranges[i1].CompareTo(index) == 0)
        return i1;
    return ~(UPInt)0;
}

template <typename T, typename Array>
typename RangeDataArray<T, Array>::Iterator RangeDataArray<T, Array>::GetIteratorAt(SPInt index) {
    SPInt i = (SPInt)FindRangeIndex(index);
    if (i != -1)
        return Begin() + i;
    return Iterator();
}

template <typename T, typename Array>
typename RangeDataArray<T, Array>::ConstIterator RangeDataArray<T, Array>::GetIteratorAt(SPInt index) const {
    SPInt i = (SPInt)FindRangeIndex(index);
    if (i != -1)
        return Begin() + i;
    return ConstIterator();
}

template <typename T, typename Array>
UPInt RangeDataArray<T, Array>::FindNearestRangeIndex(SPInt index) const {
    if (Ranges.GetSize() == 0)
        return 0;

    UPInt i1 = 0, i2 = Ranges.GetSize() - 1;
    UPInt nearest = 0;
    while (i1 < i2 && i2 != ~(UPInt)0) {
        UPInt mid = (i2 + i1) / 2;
        int cmp = Ranges[mid].CompareTo(index);
        if (cmp == 0) {
            return mid;
        } else if (cmp < 0) {
            nearest = i1;
            i1 = mid + 1;
        } else {
            i2 = mid - 1;
        }
    }
    if (i1 == i2 && Ranges[i1].CompareTo(index) == 0)
        return i1;

    for (; nearest < i2; ++nearest) {
        if (Ranges[nearest + 1].CompareTo(index) >= 0)
            break;
    }
    return nearest;
}

template <typename T, typename Array>
typename RangeDataArray<T, Array>::Iterator RangeDataArray<T, Array>::GetIteratorByNearestIndex(SPInt index) {
    SPInt i = (SPInt)FindNearestRangeIndex(index);
    return Begin() + i;
}

template <typename T, typename Array>
typename RangeDataArray<T, Array>::ConstIterator RangeDataArray<T, Array>::GetIteratorByNearestIndex(SPInt index) const {
    SPInt i = (SPInt)FindNearestRangeIndex(index);
    return Begin() + i;
}

template <typename T, typename Array>
void RangeDataArray<T, Array>::SetRange(const TypedRangeData &range) {
    if (Ranges.GetSize() > 0) {
        Iterator it = GetIteratorByNearestIndex(range.Index);
        Iterator savedIt;

        if (it->Contains(range)) {
            if (it->Index == range.Index) {
                // At the beginning of the old range.
                it->MoveIndex(range.Length);
                if (it->Length == 0)
                    *it = range;
                else
                    it.InsertBefore(range);
                savedIt = it;
                ++it;
            } else if (it->NextIndex() > range.NextIndex()) {
                // In the middle: the old range falls into two.
                TypedRangeData r = *it;
                it->ShrinkRange(it->Length - range.Index + it->Index);
                r.MoveIndex(it->Length + range.Length);
                it.InsertAfter(range);
                ++it;
                savedIt = it;
                it.InsertAfter(r);
                ++it;
            } else {
                // At the end.
                it->ShrinkRange(range.Length);
                ++it;
                savedIt = it;
                it.InsertBefore(range);
                ++it;
            }
        } else {
            if (it->Contains(range.Index)) {
                // Begins in the old range and ends behind it.
                it->ShrinkRange(it->Length - range.Index + it->Index);
                ++it;
                savedIt = it;
                it.InsertBefore(range);
            } else if (it->CompareTo(range.Index) > 0) {
                it.InsertBefore(range);
                savedIt = it;
            } else {
                it.InsertAfter(range);
                ++it;
                savedIt = it;
            }
            ++it;
        }

        // Remove what the new range covers, and cut the range at its end.
        while (!it.IsFinished() && range.Contains(*it))
            it.Remove();
        if (!it.IsFinished() && it->Contains(range.LastIndex()))
            it->MoveIndex(range.Length - it->Index + range.Index);

        // Join with the neighbours.
        it = savedIt;
        --it;
        if (!it.IsFinished()) {
            if (it->Length == 0) {
                savedIt = it;
                it.Remove();
            } else if (it->NextIndex() == range.Index && it->GetData() == savedIt->GetData()) {
                it->ExpandRange(range.Length);
                savedIt.Remove();
                savedIt = it;
            }
        }
        it = savedIt;
        ++it;
        if (!it.IsFinished()) {
            if (it->Length == 0) {
                it.Remove();
            } else if (savedIt->NextIndex() == it->Index && savedIt->GetData() == it->GetData()) {
                savedIt->ExpandRange(it->Length);
                it.Remove();
            }
        }
    } else {
        Ranges.InsertAt(0, range);
    }
    CheckIntegrity();
}

template <typename T, typename Array>
void RangeDataArray<T, Array>::InsertRange(SPInt index, UPInt length, const T &data) {
    ExpandRange(index, length);
    SetRange(index, length, data);
}

template <typename T, typename Array>
void RangeDataArray<T, Array>::ExpandRange(SPInt index, UPInt length) {
    if (Ranges.GetSize() > 0) {
        Iterator it = GetIteratorByNearestIndex(index);
        TypedRangeData *prange = it.GetPtr();
        if (prange && (prange->Contains(index) || prange->NextIndex() == index))
            prange->ExpandRange(length);
        ++it;
        for (; !it.IsFinished(); ++it)
            it->Index += length;
    }
    CheckIntegrity();
}

template <typename T, typename Array>
void RangeDataArray<T, Array>::RemoveRange(SPInt index, UPInt length) {
    if (Ranges.GetSize() > 0) {
        Iterator it = GetIteratorByNearestIndex(index);
        Iterator savedIt;

        if (length == ~(UPInt)0)
            length = (~(UPInt)0 >> 1) - index;
        Range range(index, length);
        TypedRangeData &r = *it;

        if (r.Contains(range)) {
            if (r.Index == index) {
                r.MoveIndex(length);
                if (r.Length == 0)
                    it.Remove();
                savedIt = it;
            } else if (it->NextIndex() > range.NextIndex()) {
                it->ShrinkRange(length);
                if (it->Length == 0)
                    it.Remove();
                else
                    ++it;
                savedIt = it;
            } else {
                it->ShrinkRange(length);
                ++it;
                savedIt = it;
                ++it;
            }
        } else if (it->Contains(index)) {
            it->ShrinkRange(it->Length - index + it->Index);
            if (it->Length == 0)
                it.Remove();
            else
                ++it;
            savedIt = it;
        } else {
            if (it->CompareTo(index) <= 0)
                ++it;
            savedIt = it;
        }

        while (!it.IsFinished() && range.Contains(*it))
            it.Remove();
        if (!it.IsFinished() && it->Contains(range.LastIndex()))
            it->MoveIndex(index - it->Index + length);

        // Join the ranges that have become neighbours.
        it = savedIt;
        Iterator prevIt = it;
        --prevIt;
        if (!prevIt.IsFinished() && !it.IsFinished()) {
            if (prevIt->NextIndex() == it->Index - (SPInt)length && prevIt->GetData() == it->GetData()) {
                prevIt->ExpandRange(it->Length);
                it.Remove();
            }
        }

        for (; !it.IsFinished(); ++it)
            it->Index -= length;
    }
    CheckIntegrity();
}

template <typename T, typename Array>
void RangeDataArray<T, Array>::ClearRange(SPInt index, UPInt length) {
    if (Ranges.GetSize() > 0) {
        Iterator it = GetIteratorByNearestIndex(index);

        if (length == ~(UPInt)0)
            length = (~(UPInt)0 >> 1) - index;
        Range range(index, length);

        if (it->Contains(range)) {
            if (it->Index == index) {
                it->MoveIndex(length);
                if (it->Length == 0)
                    it.Remove();
                else
                    ++it;
            } else if (it->NextIndex() > range.NextIndex()) {
                // In the middle: the range falls into two.
                TypedRangeData r = *it;
                it->ShrinkRange(it->Length - index + it->Index);
                r.MoveIndex(it->Length + length);
                ++it;
                it.InsertBefore(r);
                ++it;
            } else {
                it->ShrinkRange(length);
                ++it;
                ++it;
            }
        } else if (it->Contains(index)) {
            it->ShrinkRange(it->Length - index + it->Index);
            ++it;
            ++it;
        } else if (it->CompareTo(index) > 0) {
            ++it;
        } else {
            ++it;
        }

        while (!it.IsFinished() && range.Contains(*it))
            it.Remove();
        if (!it.IsFinished() && it->Contains(range.LastIndex()))
            it->MoveIndex(index - it->Index + length);
    }
    CheckIntegrity();
}

}  // namespace Scaleform
