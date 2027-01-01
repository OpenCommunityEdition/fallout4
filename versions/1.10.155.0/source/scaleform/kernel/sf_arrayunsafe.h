#pragma once
#include <string.h>
#include "scaleform/kernel/sf_types.h"
#include "scaleform/kernel/sf_allocator.h"

namespace Scaleform {

// An array for speed: PushBack does not check the capacity, Reserve loses the elements, and nothing is constructed.
template <class T, class Allocator>
class ArrayUnsafeBase {
public:
    typedef ArrayUnsafeBase<T, Allocator> SelfType;
    typedef T ValueType;
    typedef Allocator AllocatorType;

    ~ArrayUnsafeBase() {
        if (Data)
            Allocator::Free(Data);
    }

    ArrayUnsafeBase() : Data(0), Size(0), Capacity(0) { }
    ArrayUnsafeBase(UPInt capacity)
        : Data(capacity ? (T *)Allocator::Alloc(this, capacity * sizeof(T), __FILE__, __LINE__) : 0), Size(0), Capacity(capacity) { }
    ArrayUnsafeBase(const SelfType &a)
        : Data(a.Capacity ? (T *)Allocator::Alloc(this, a.Capacity * sizeof(T), __FILE__, __LINE__) : 0), Size(a.Size),
          Capacity(a.Capacity) {
        memcpy(Data, a.Data, a.Size * sizeof(T));
    }

    void Clear() { Size = 0; }

    void ClearAndRelease() {
        if (Data)
            Allocator::Free(Data);
        Data = 0;
        Size = 0;
        Capacity = 0;
    }

    void CutAt(UPInt newSize) {
        if (newSize < Size)
            Size = newSize;
    }

    void Reserve(UPInt newCapacity, UPInt extraTail = 0) {
        if (newCapacity > Capacity) {
            if (Data)
                Allocator::Free(Data);
            Capacity = newCapacity + extraTail;
            Data = Capacity ? (T *)Allocator::Alloc(this, Capacity * sizeof(T), __FILE__, __LINE__) : 0;
        }
        Size = 0;
    }

    UPInt GetCapacity() const { return Capacity; }
    UPInt GetNumBytes() const { return Capacity * sizeof(T); }

    void Resize(UPInt newSize, UPInt extraTail = 0) {
        Reserve(newSize, extraTail);
        Size = newSize;
    }

    void Zero() { memset(Data, 0, sizeof(T) * Size); }

    void PushBack(const ValueType &v) { Data[Size++] = v; }

    void InsertAt(UPInt pos, const ValueType &val) {
        if (pos >= Size) {
            Data[Size] = val;
        } else {
            memmove(Data + pos + 1, Data + pos, (Size - pos) * sizeof(T));
            Data[pos] = val;
        }
        ++Size;
    }

    void RemoveAt(UPInt pos) {
        memmove(Data + pos, Data + pos + 1, (Size - pos - 1) * sizeof(T));
        --Size;
    }

    UPInt GetSize() const { return Size; }

    const SelfType &operator=(const SelfType &v) {
        if (&v != this) {
            Resize(v.Size);
            if (v.Size)
                memcpy(Data, v.Data, sizeof(T) * v.Size);
        }
        return *this;
    }

    const ValueType &operator[](UPInt i) const { return Data[i]; }
    ValueType &operator[](UPInt i) { return Data[i]; }
    const ValueType &At(UPInt i) const { return Data[i]; }
    ValueType &At(UPInt i) { return Data[i]; }
    ValueType ValueAt(UPInt i) const { return Data[i]; }

    const ValueType *GetDataPtr() const { return Data; }
    ValueType *GetDataPtr() { return Data; }

private:
    T *Data;
    UPInt Size;
    UPInt Capacity;
};

template <class T, int SID = 2>
class ArrayUnsafePOD : public ArrayUnsafeBase<T, AllocatorGH_POD<T, SID> > {
public:
    typedef T ValueType;
    typedef AllocatorGH_POD<T, SID> AllocatorType;
    typedef ArrayUnsafeBase<T, AllocatorGH_POD<T, SID> > BaseType;
    typedef ArrayUnsafePOD<T, SID> SelfType;

    ArrayUnsafePOD() : BaseType() { }
    ArrayUnsafePOD(UPInt capacity) : BaseType(capacity) { }
    ArrayUnsafePOD(const SelfType &a) : BaseType(a) { }

    const SelfType &operator=(const SelfType &a) {
        BaseType::operator=(a);
        return *this;
    }
};

template <class T, int SID = 2>
class ArrayUnsafe : public ArrayUnsafeBase<T, AllocatorGH<T, SID> > {
public:
    typedef T ValueType;
    typedef AllocatorGH<T, SID> AllocatorType;
    typedef ArrayUnsafeBase<T, AllocatorGH<T, SID> > BaseType;
    typedef ArrayUnsafe<T, SID> SelfType;

    ArrayUnsafe() : BaseType() { }
    ArrayUnsafe(UPInt capacity) : BaseType(capacity) { }
    ArrayUnsafe(const SelfType &a) : BaseType(a) { }

    const SelfType &operator=(const SelfType &a) {
        BaseType::operator=(a);
        return *this;
    }
};

template <class T, int SID = 2>
class ArrayUnsafeLH_POD : public ArrayUnsafeBase<T, AllocatorLH_POD<T, SID> > {
public:
    typedef T ValueType;
    typedef AllocatorLH_POD<T, SID> AllocatorType;
    typedef ArrayUnsafeBase<T, AllocatorLH_POD<T, SID> > BaseType;
    typedef ArrayUnsafeLH_POD<T, SID> SelfType;

    ArrayUnsafeLH_POD() : BaseType() { }
    ArrayUnsafeLH_POD(UPInt capacity) : BaseType(capacity) { }
    ArrayUnsafeLH_POD(const SelfType &a) : BaseType(a) { }

    const SelfType &operator=(const SelfType &a) {
        BaseType::operator=(a);
        return *this;
    }
};

}  // namespace Scaleform
