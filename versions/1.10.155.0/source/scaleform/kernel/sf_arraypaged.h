#pragma once
#include "scaleform/kernel/sf_types.h"
#include "scaleform/kernel/sf_allocator.h"

namespace Scaleform {

// Construction of the elements from start to end that are spread over pages.
template <class T>
class ConstructorPagedPOD : public ConstructorPOD<T> {
public:
    static void ConstructArrayPaged(T **, UPInt, UPInt, UPInt, UPInt) { }
    static void DestructArrayPaged(T **, UPInt, UPInt, UPInt, UPInt) { }
};

template <class T>
class ConstructorPagedMovCC : public ConstructorMov<T> {
public:
    // Defined by the array that holds the value.
    const T &GetDefaultValue() const;

    static void ConstructArrayPaged(T **pages, UPInt start, UPInt end, UPInt pageShift, UPInt pageMask) {
        for (UPInt i = start; i < end; ++i)
            ConstructorMov<T>::Construct(pages[i >> pageShift] + (i & pageMask));
    }
    static void DestructArrayPaged(T **pages, UPInt start, UPInt end, UPInt pageShift, UPInt pageMask) {
        for (UPInt i = start; i < end; ++i)
            ConstructorMov<T>::Destruct(pages[i >> pageShift] + (i & pageMask));
    }
};

template <class T, int SID = 2>
struct AllocatorPagedGH_POD : public AllocatorBaseGH<SID>, public ConstructorPagedPOD<T> { };

template <class T, int SID = 2>
struct AllocatorPagedLH_POD : public AllocatorBaseLH<SID>, public ConstructorPagedPOD<T> { };

template <class T, int SID = 2>
struct AllocatorPagedCC : public AllocatorBaseLH<SID>, public ConstructorPagedMovCC<T> { };

// An array in pages of 2^PageSh elements, which never moves its elements. PtrPoolInc is the growth of the table of pages.
template <class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator {
public:
    enum PageConsts {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1,
    };

    typedef ArrayPagedBase<T, PageSh, PtrPoolInc, Allocator> SelfType;
    typedef T ValueType;
    typedef Allocator AllocatorType;

    ~ArrayPagedBase() { ClearAndRelease(); }
    ArrayPagedBase() : Size(0), NumPages(0), MaxPages(0), Pages(0) { }

    void ClearAndRelease() {
        if (NumPages) {
            Allocator::DestructArrayPaged(Pages, 0, Size, PageShift, PageMask);
            T **blk = Pages + NumPages - 1;
            while (NumPages--) {
                Allocator::Free(*blk);
                --blk;
            }
            Allocator::Free(Pages);
        }
        Size = NumPages = MaxPages = 0;
        Pages = 0;
    }

    void Clear() {
        Allocator::DestructArrayPaged(Pages, 0, Size, PageShift, PageMask);
        Size = 0;
    }

    void PushBack(const ValueType &v) {
        Allocator::Construct(acquireDataPtr(), v);
        ++Size;
    }

    bool PushBackSafe(const ValueType &v) {
        T *p = acquireDataPtrSafe();
        if (p) {
            Allocator::Construct(p, v);
            ++Size;
            return true;
        }
        return false;
    }

    void PopBack() {
        if (Size) {
            Allocator::Destruct(&Back());
            --Size;
        }
    }

    void PopBack(UPInt count) { CutAt(Size - count); }

    ValueType &PushDefault() {
        PushBack(ValueType());
        return Back();
    }

    ValueType Pop() {
        ValueType t = Back();
        PopBack();
        return t;
    }

    UPInt GetCapacity() const { return NumPages * PageSize; }
    UPInt GetNumBytes() const { return GetCapacity() * sizeof(T) + MaxPages * sizeof(T *); }

    void Reserve(UPInt newCapacity) {
        if (newCapacity > GetCapacity()) {
            UPInt newNumPages = (newCapacity + PageMask) >> PageShift;
            for (UPInt i = NumPages; i < newNumPages; ++i)
                allocatePage(i);
        }
    }

    void Resize(UPInt newSize) {
        if (newSize > Size) {
            Reserve(newSize);
            Allocator::ConstructArrayPaged(Pages, Size, newSize, PageShift, PageMask);
            Size = newSize;
        } else {
            CutAt(newSize);
        }
    }

    void CutAt(UPInt newSize) {
        if (newSize < Size) {
            Allocator::DestructArrayPaged(Pages, newSize, Size, PageShift, PageMask);
            Size = newSize;
        }
    }

    void InsertAt(UPInt pos, const ValueType &val) {
        if (pos >= Size) {
            PushBack(val);
        } else {
            PushBack(Back());
            for (UPInt i = Size - 2; i > pos; --i)
                At(i) = At(i - 1);
            At(pos) = val;
        }
    }

    void RemoveAt(UPInt pos) {
        if (Size) {
            for (++pos; pos < Size; pos++)
                At(pos - 1) = At(pos);
            PopBack();
        }
    }

    UPInt GetSize() const { return Size; }

    const ValueType &operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    ValueType &operator[](UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
    const ValueType &At(UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    ValueType &At(UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
    ValueType ValueAt(UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }

    const ValueType &Front() const { return Pages[0][0]; }
    ValueType &Front() { return Pages[0][0]; }
    const ValueType &Back() const { return At(Size - 1); }
    ValueType &Back() { return At(Size - 1); }

private:
    ArrayPagedBase(const SelfType &);
    const SelfType &operator=(const SelfType &);

    void allocatePage(UPInt nb) {
        if (nb >= MaxPages) {
            if (Pages) {
                Pages = (T **)Allocator::Realloc(Pages, (MaxPages + PtrPoolInc) * sizeof(T *), __FILE__, __LINE__);
            } else {
                Pages = (T **)Allocator::Alloc(this, PtrPoolInc * sizeof(T *), __FILE__, __LINE__);
            }
            MaxPages += PtrPoolInc;
        }
        Pages[nb] = (T *)Allocator::Alloc(this, PageSize * sizeof(T), __FILE__, __LINE__);
        NumPages++;
    }

    ValueType *acquireDataPtr() {
        UPInt np = Size >> PageShift;
        if (np >= NumPages)
            allocatePage(np);
        return Pages[np] + (Size & PageMask);
    }

    bool allocatePageSafe(UPInt nb) {
        if (nb >= MaxPages) {
            T **newPages;
            if (Pages)
                newPages = (T **)Allocator::Realloc(Pages, (MaxPages + PtrPoolInc) * sizeof(T *), __FILE__, __LINE__);
            else
                newPages = (T **)Allocator::Alloc(this, PtrPoolInc * sizeof(T *), __FILE__, __LINE__);
            if (!newPages)
                return false;
            Pages = newPages;
            MaxPages += PtrPoolInc;
        }
        Pages[nb] = (T *)Allocator::Alloc(this, PageSize * sizeof(T), __FILE__, __LINE__);
        if (!Pages[nb])
            return false;
        NumPages++;
        return true;
    }

    ValueType *acquireDataPtrSafe() {
        UPInt np = Size >> PageShift;
        if (np >= NumPages && !allocatePageSafe(np))
            return 0;
        return Pages[np] + (Size & PageMask);
    }

    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T **Pages;
};

template <class T, int PageSh = 6, int PtrPoolInc = 64, int SID = 2>
class ArrayPagedPOD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedGH_POD<T, SID> > {
public:
    typedef ArrayPagedPOD<T, PageSh, PtrPoolInc, SID> SelfType;
    typedef T ValueType;
    typedef AllocatorPagedGH_POD<T, SID> AllocatorType;
};

template <class T, int PageSh = 6, int PtrPoolInc = 64, int SID = 2>
class ArrayPagedLH_POD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> > {
public:
    typedef ArrayPagedLH_POD<T, PageSh, PtrPoolInc, SID> SelfType;
    typedef T ValueType;
    typedef AllocatorPagedLH_POD<T, SID> AllocatorType;
};

// A paged array with a default value for new elements.
template <class T, int PageSh = 6, int PtrPoolInc = 64, int SID = 2>
class ArrayPagedCC : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> > {
public:
    typedef ArrayPagedCC<T, PageSh, PtrPoolInc, SID> SelfType;
    typedef T ValueType;
    typedef AllocatorPagedCC<T, SID> AllocatorType;

    ArrayPagedCC(const ValueType &defval) : DefaultValue(defval) { }
    const ValueType &GetDefaultValue() const { return DefaultValue; }

private:
    ValueType DefaultValue;
};

}  // namespace Scaleform
