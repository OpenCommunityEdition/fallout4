#pragma once
#include <string.h>
#include "scaleform/kernel/sf_types.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_allocator.h"

namespace Scaleform {
namespace Render {

// A heap for temporary data: it only grows, and all of its memory is released at once.
class LinearHeap {
    enum { PagePoolSize = 64 };

public:
    struct PageType {
        UByte *pStart;
        UByte *pEnd;
        UByte *pFree;
    };

    LinearHeap(MemoryHeap *heap, UPInt granularity = 8 * 1024)
        : pHeap(heap), Granularity(granularity), pPagePool(0), pLastPage(0), MaxPages(0) { }
    ~LinearHeap() { ClearAndRelease(); }

    // Keeps the pages for the next use.
    void Clear() {
        for (UPInt i = 0; i < MaxPages; ++i)
            pPagePool[i].pFree = pPagePool[i].pStart;
        pLastPage = pPagePool;
    }

    void ClearAndRelease() {
        if (MaxPages) {
            PageType *page = pPagePool + MaxPages - 1;
            while (MaxPages--) {
                if (page->pStart)
                    pHeap->Free(page->pStart);
                --page;
            }
            pHeap->Free(pPagePool);
        }
        pPagePool = pLastPage = 0;
        MaxPages = 0;
    }

    UPInt GetFootprint() const {
        UPInt bytes = MaxPages * sizeof(PageType);
        for (UPInt i = 0; i < MaxPages; ++i)
            bytes += pPagePool[i].pEnd - pPagePool[i].pStart;
        return bytes;
    }

    void *Alloc(UPInt bytes) {
        bytes = (bytes + 7) & ~UPInt(7);
        if (pLastPage) {
            void *ptr = allocFromLastPage(bytes);
            if (ptr)
                return ptr;
            pLastPage++;
        } else {
            pPagePool = pLastPage = (PageType *)pHeap->Alloc(sizeof(PageType) * PagePoolSize);
            memset(pPagePool, 0, sizeof(PageType) * PagePoolSize);
            MaxPages = PagePoolSize;
        }
        SPInt pos = pLastPage - pPagePool;
        if (pos >= (SPInt)MaxPages) {
            PageType *newPages = (PageType *)pHeap->Alloc(sizeof(PageType) * MaxPages * 2);
            memcpy(newPages, pPagePool, sizeof(PageType) * MaxPages);
            memset(newPages + MaxPages, 0, sizeof(PageType) * MaxPages);
            pHeap->Free(pPagePool);
            pPagePool = newPages;
            MaxPages *= 2;
            pLastPage = newPages + pos;
        }
        return allocFromLastPage(bytes);
    }

    MemoryHeap *GetMemoryHeap() { return pHeap; }

private:
    // Returns null when the page is used and has no room. A page that is still empty gets as much memory as is needed.
    void *allocFromLastPage(UPInt bytes) {
        SPInt tail = pLastPage->pEnd - pLastPage->pFree;
        if (tail >= (SPInt)bytes) {
            pLastPage->pFree += bytes;
            return pLastPage->pFree - bytes;
        }
        if (pLastPage->pFree == pLastPage->pStart) {
            if (tail < (SPInt)bytes)
                allocPage(bytes);
            pLastPage->pFree += bytes;
            return pLastPage->pStart;
        }
        return 0;
    }

    void allocPage(UPInt bytes) {
        if (pLastPage->pStart)
            pHeap->Free(pLastPage->pStart);
        UPInt pageSize = (bytes + Granularity - 1) / Granularity * Granularity;
        pLastPage->pStart = pLastPage->pFree = (UByte *)pHeap->Alloc(pageSize);
        pLastPage->pEnd = pLastPage->pStart + pageSize;
    }

    MemoryHeap *pHeap;
    UPInt Granularity;
    PageType *pPagePool;
    PageType *pLastPage;
    UPInt MaxPages;
};

// The containers below take their memory from a LinearHeap and never give it back. They are for plain data.

// An array in pages of 2^PageSh elements.
template <class T, int PageSh = 4, int PtrPoolInc = 16>
class ArrayPaged {
public:
    enum PageScale_e {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1,
    };
    typedef T ValueType;

    ArrayPaged(LinearHeap *heap) : pHeap(heap), Size(0), NumPages(0), MaxPages(0), Pages(0) { }

    void Clear() { Size = 0; }

    void ClearAndRelease() {
        Size = NumPages = MaxPages = 0;
        Pages = 0;
    }

    void PushBack(const T &val) {
        *dataPtr() = val;
        ++Size;
    }

    void PopBack() {
        if (Size)
            --Size;
    }

    void CutAt(UPInt newSize) {
        if (newSize < Size)
            Size = newSize;
    }

    UPInt GetSize() const { return Size; }

    const T &operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T &operator[](UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
    const T &Back() const { return (*this)[Size - 1]; }
    T &Back() { return (*this)[Size - 1]; }

private:
    ArrayPaged(const ArrayPaged<T, PageSh, PtrPoolInc> &);
    const ArrayPaged<T, PageSh, PtrPoolInc> &operator=(const ArrayPaged<T, PageSh, PtrPoolInc> &);

    void allocPage(UPInt nb) {
        if (nb >= MaxPages) {
            if (Pages) {
                T **newPages = (T **)pHeap->Alloc(MaxPages * 2 * sizeof(T *));
                memcpy(newPages, Pages, NumPages * sizeof(T *));
                Pages = newPages;
                MaxPages *= 2;
            } else {
                MaxPages = PtrPoolInc;
                Pages = (T **)pHeap->Alloc(PtrPoolInc * sizeof(T *));
            }
        }
        Pages[nb] = (T *)pHeap->Alloc(PageSize * sizeof(T));
        NumPages++;
    }

    T *dataPtr() {
        UPInt np = Size >> PageShift;
        if (np >= NumPages)
            allocPage(np);
        return Pages[np] + (Size & PageMask);
    }

    LinearHeap *pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T **Pages;
};

// An array of paged arrays of different sizes.
template <class T, int PageSh = 4, int PtrPoolInc = 16>
class ArrayJagged {
public:
    enum PageScale_e {
        ArrayInc = 16,
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1,
    };

    struct ArrayType {
        UPInt Size;
        UPInt NumPages;
        UPInt MaxPages;
        T **Pages;
    };

    // One of the arrays, for the functions of Alg.
    class ArrayAdaptor {
    public:
        typedef T ValueType;

        ArrayAdaptor(UPInt size, T **pages) : Size(size), Pages(pages) { }
        UPInt GetSize() const { return Size; }
        const T &operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
        T &operator[](UPInt i) { return Pages[i >> PageShift][i & PageMask]; }

    private:
        UPInt Size;
        T **Pages;
    };

    typedef T ValueType;

    ArrayJagged(LinearHeap *heap) : pHeap(heap), Arrays(0), NumArrays(0), MaxArrays(0) { }

    void ClearAndRelease() {
        Arrays = 0;
        NumArrays = MaxArrays = 0;
    }

    void AddArray() {
        if (NumArrays >= MaxArrays) {
            if (NumArrays) {
                ArrayType *newArrays = (ArrayType *)pHeap->Alloc(MaxArrays * 2 * sizeof(ArrayType));
                memcpy(newArrays, Arrays, NumArrays * sizeof(ArrayType));
                Arrays = newArrays;
                MaxArrays *= 2;
            } else {
                MaxArrays = ArrayInc;
                Arrays = (ArrayType *)pHeap->Alloc(ArrayInc * sizeof(ArrayType));
            }
        }
        memset(&Arrays[NumArrays], 0, sizeof(ArrayType));
        NumArrays++;
    }

    ArrayAdaptor GetArrayAdaptor(UPInt ai) { return ArrayAdaptor(Arrays[ai].Size, Arrays[ai].Pages); }

    UPInt GetArrayCount() const { return NumArrays; }
    UPInt GetSize(UPInt ai) const { return Arrays[ai].Size; }

    void PushBack(UPInt ai, const T &val) {
        *dataPtr(ai) = val;
        ++Arrays[ai].Size;
    }

    void PopBack(UPInt ai) {
        if (Arrays[ai].Size)
            --Arrays[ai].Size;
    }

    void CutAt(UPInt ai, UPInt newSize) {
        if (newSize < Arrays[ai].Size)
            Arrays[ai].Size = newSize;
    }

    const T &At(UPInt ai, UPInt i) const { return Arrays[ai].Pages[i >> PageShift][i & PageMask]; }
    T &At(UPInt ai, UPInt i) { return Arrays[ai].Pages[i >> PageShift][i & PageMask]; }
    const T &Back(UPInt ai) const { return At(ai, Arrays[ai].Size - 1); }
    T &Back(UPInt ai) { return At(ai, Arrays[ai].Size - 1); }

    UPInt GetPageCount(UPInt ai) const { return (Arrays[ai].Size + PageMask) >> PageShift; }
    const T *GetPage(UPInt ai, UPInt pi) const { return Arrays[ai].Pages[pi]; }

    // Makes a new array of the elements from the page of pos to the end.
    bool Split(UPInt ai, UPInt pos) {
        UPInt size = Arrays[ai].Size;
        if (pos >= size)
            return false;

        UPInt pageNum = pos >> PageShift;
        UPInt newSize = pageNum << PageShift;
        UPInt numPages = Arrays[ai].NumPages - pageNum;
        UPInt maxPages = Arrays[ai].MaxPages - pageNum;
        T **pages = Arrays[ai].Pages + pageNum;

        AddArray();
        Arrays[ai].NumPages = pageNum;
        Arrays[ai].MaxPages = pageNum;
        Arrays[ai].Size = newSize;

        UPInt last = NumArrays - 1;
        Arrays[last].NumPages = numPages;
        Arrays[last].MaxPages = maxPages;
        Arrays[last].Size = size - newSize;
        Arrays[last].Pages = pages;
        return true;
    }

private:
    ArrayJagged(const ArrayJagged<T, PageSh, PtrPoolInc> &);
    const ArrayJagged<T, PageSh, PtrPoolInc> &operator=(const ArrayJagged<T, PageSh, PtrPoolInc> &);

    void allocPage(ArrayType *array, UPInt nb) {
        if (nb >= array->MaxPages) {
            if (array->Pages) {
                T **newPages = (T **)pHeap->Alloc(array->MaxPages * 2 * sizeof(T *));
                memcpy(newPages, array->Pages, array->NumPages * sizeof(T *));
                array->Pages = newPages;
                array->MaxPages *= 2;
            } else {
                array->MaxPages = PtrPoolInc;
                array->Pages = (T **)pHeap->Alloc(PtrPoolInc * sizeof(T *));
            }
        }
        array->Pages[nb] = (T *)pHeap->Alloc(PageSize * sizeof(T));
        array->NumPages++;
    }

    T *dataPtr(UPInt ai) {
        ArrayType &array = Arrays[ai];
        UPInt np = array.Size >> PageShift;
        if (np >= array.NumPages)
            allocPage(&array, np);
        return array.Pages[np] + (array.Size & PageMask);
    }

    LinearHeap *pHeap;
    ArrayType *Arrays;
    UPInt NumArrays;
    UPInt MaxArrays;
};

// A plain array without checks.
template <class T>
class ArrayUnsafe {
public:
    typedef T ValueType;

    ArrayUnsafe(LinearHeap *heap) : pHeap(heap), Size(0), Array(0) { }

    void ClearAndRelease() {
        Size = 0;
        Array = 0;
    }

    // New elements are zero.
    void Resize(UPInt size) {
        if (size > Size) {
            T *newArray = (T *)pHeap->Alloc(size * sizeof(T));
            memset(newArray, 0, size * sizeof(T));
            if (Array && Size)
                memcpy(newArray, Array, Size * sizeof(T));
            Array = newArray;
        }
        Size = size;
    }

    void Zero() { memset(Array, 0, Size * sizeof(T)); }

    UPInt GetSize() const { return Size; }

    const T &operator[](UPInt i) const { return Array[i]; }
    T &operator[](UPInt i) { return Array[i]; }

private:
    ArrayUnsafe(const ArrayUnsafe<T> &);
    const ArrayUnsafe<T> &operator=(const ArrayUnsafe<T> &);

    LinearHeap *pHeap;
    UPInt Size;
    T *Array;
};

// A square matrix. All bits of its elements are set at first.
template <class T>
class ArrayMatrix {
public:
    typedef T ValueType;

    ArrayMatrix(LinearHeap *heap) : pHeap(heap), Size(0), Array(0) { }

    void ClearAndRelease() {
        Size = 0;
        Array = 0;
    }

    void Resize(UPInt size) {
        Size = size;
        Array = (T *)pHeap->Alloc(size * size * sizeof(T));
        memset(Array, 0xFF, size * size * sizeof(T));
    }

    const T &At(UPInt x, UPInt y) const { return Array[x * Size + y]; }
    T &At(UPInt x, UPInt y) { return Array[x * Size + y]; }
    T ValueAt(UPInt x, UPInt y) const { return Array[x * Size + y]; }

private:
    LinearHeap *pHeap;
    UPInt Size;
    T *Array;
};

// A list of pages with room for ItemCount items each.
template <class T, int ItemCount>
class PagedItemBuffer {
public:
    struct Page {
        Page *pNext;
        unsigned Count;
        T Items[ItemCount];

        Page *GetNextPage() const { return pNext; }
        unsigned GetSize() const { return Count; }
        T &GetItem(unsigned i) { return Items[i]; }
    };

    class Iterator {
        Page *pPage;
        unsigned Index;

    public:
        Iterator(Page *ppage = 0) : pPage(ppage), Index(0) { }

        T &operator*() { return pPage->Items[Index]; }
        T *operator->() { return &pPage->Items[Index]; }

        void operator++(int) { operator++(); }
        void operator++() {
            Index++;
            if (Index >= pPage->Count) {
                pPage = pPage->pNext;
                Index = 0;
            }
        }

        bool IsFinished() const { return !pPage || Index >= pPage->Count; }
    };

private:
    Page *pPages;
    Page *pLast;

    void ensureCountAvailable(unsigned count) {
        if (!pLast) {
            pLast = pPages = (Page *)Memory::AllocAutoHeap(this, sizeof(Page));
        } else if (pLast->Count + count > ItemCount) {
            Page *ppage = pLast;
            pLast = (Page *)Memory::AllocAutoHeap(this, sizeof(Page));
            ppage->pNext = pLast;
        } else {
            return;
        }
        pLast->pNext = 0;
        pLast->Count = 0;
    }

    // keepPage leaves one page for the next use.
    void freePages(bool keepPage) {
        Page *ppage = pPages;
        Page *pprev = 0;
        while (ppage) {
            for (unsigned i = 0; i < ppage->Count; i++)
                Destruct<T>(&ppage->Items[i]);
            if (pprev)
                Memory::Free(pprev);
            pprev = ppage;
            ppage = ppage->pNext;
        }
        if (pprev) {
            if (keepPage) {
                pprev->Count = 0;
            } else {
                Memory::Free(pprev);
                pprev = 0;
            }
        }
        pLast = pPages = pprev;
    }

public:
    PagedItemBuffer() : pPages(0), pLast(0) { }
    ~PagedItemBuffer() { freePages(false); }

    T *AddItem() {
        ensureCountAvailable(1);
        T *pitem = Construct<T>(pLast->Items + pLast->Count);
        pLast->Count++;
        return pitem;
    }

    // The items of one call are always in one page.
    T *AddItems(unsigned count) {
        ensureCountAvailable(count);
        T *pitems = pLast->Items + pLast->Count;
        ConstructArray<T>(pitems, count);
        pLast->Count += count;
        return pitems;
    }

    T *AddItems(T *psource, unsigned count) {
        ensureCountAvailable(count);
        T *pitems = pLast->Items + pLast->Count;
        for (unsigned i = 0; i < count; i++)
            Construct<T>(pitems + i, psource[i]);
        pLast->Count += count;
        return pitems;
    }

    void Clear(bool keepPage = false) { freePages(keepPage); }

    bool IsEmpty() const { return !pPages || pPages->Count == 0; }
    Page *GetFirstPage() const { return pPages; }
    Iterator GetFirst() const { return Iterator(pPages); }
};

// Values by tree depth. All depths that have not been set have NullValue.
template <class T>
class DepthUpdateArrayPOD {
    enum { ReserveSize = 32 };

    T *pDepth;
    unsigned DepthUsed;
    unsigned DepthAvailable;
    MemoryHeap *pHeap;
    T NullValue;
    T ArrayReserve[ReserveSize];

    bool grow(unsigned newSize) {
        unsigned allocSize = (newSize + ReserveSize - 1) & ~(ReserveSize - 1);
        T *pnew = (T *)pHeap->Alloc(sizeof(T) * allocSize);
        if (!pnew)
            return false;

        memcpy(pnew, pDepth, sizeof(T) * DepthUsed);
        for (unsigned i = 0; i < allocSize - DepthUsed; i++)
            pnew[DepthUsed + i] = NullValue;
        if (pDepth != ArrayReserve)
            Memory::Free(pDepth);
        pDepth = pnew;
        DepthAvailable = newSize;
        return true;
    }

public:
    DepthUpdateArrayPOD(MemoryHeap *pheap, T nullValue = T(0))
        : pDepth(ArrayReserve), DepthUsed(0), DepthAvailable(ReserveSize), pHeap(pheap), NullValue(nullValue) {
        for (unsigned i = 0; i < ReserveSize; i++)
            ArrayReserve[i] = NullValue;
    }
    ~DepthUpdateArrayPOD() {
        if (pDepth != ArrayReserve)
            Memory::Free(pDepth);
    }

    unsigned GetDepthUsed() const { return DepthUsed; }
    T Get(unsigned depth) const { return pDepth[depth]; }

    void Set(unsigned depth, T value) {
        if (depth >= DepthAvailable) {
            if (!grow(depth + 1))
                return;
        }
        pDepth[depth] = value;
        if (DepthUsed < depth + 1)
            DepthUsed = depth + 1;
    }

    // Puts value at the head of the list of the depth. pnext is the link of value.
    void Link(unsigned depth, T *pnext, T value) {
        if (depth >= DepthAvailable) {
            if (!grow(depth + 1))
                return;
        }
        *pnext = pDepth[depth];
        pDepth[depth] = value;
        if (DepthUsed < depth + 1)
            DepthUsed = depth + 1;
    }

    void Clear() {
        for (unsigned i = 0; i < DepthUsed; i++)
            pDepth[i] = NullValue;
        DepthUsed = 0;
    }
};

// An array of movable objects that keeps up to ReserveSize of them in itself. Growing reports the lack of memory.
template <class T, int ReserveSize>
class ArrayReserveLH_Mov {
public:
    struct AllocData {
        T *pData;
        UPInt Reserve;
    };

private:
    enum { AllocGranularity = 4 };

    UPInt Size;
    union {
        AllocData AD;
        UByte Raw[ReserveSize * sizeof(T)];
    };

    static UPInt GetAllocSize(UPInt size) { return (size + AllocGranularity - 1) & ~(AllocGranularity - 1); }

    // Copies the data to new memory and leaves a hole at index.
    T *allocInsertCopy(UPInt index, T *psource, UPInt originalSize, UPInt allocSize) {
        T *pnew = (T *)Memory::AllocAutoHeap(this, sizeof(T) * allocSize);
        if (pnew) {
            if (index)
                memcpy(pnew, psource, sizeof(T) * index);
            if (index < originalSize)
                memcpy(pnew + index + 1, psource + index, sizeof(T) * (originalSize - index));
        }
        return pnew;
    }

    void insertMemorySpot(UPInt index, T *pdata, UPInt originalSize) {
        if (index < originalSize)
            memmove(pdata + index + 1, pdata + index, sizeof(T) * (originalSize - index));
    }

    // Makes room for an element at index. Returns null when there is no memory.
    T *insertSpot(UPInt index) {
        T *p;
        if (Size < ReserveSize) {
            insertMemorySpot(index, (T *)Raw, Size);
            p = ((T *)Raw) + index;
        } else if (Size == ReserveSize) {
            UPInt allocSize = GetAllocSize(ReserveSize + 1);
            T *pnew = allocInsertCopy(index, (T *)Raw, ReserveSize, allocSize);
            if (!pnew)
                return 0;
            p = pnew + index;
            AD.pData = pnew;
            AD.Reserve = allocSize;
        } else if (Size < AD.Reserve) {
            insertMemorySpot(index, AD.pData, Size);
            p = AD.pData + index;
        } else {
            UPInt allocSize = GetAllocSize(Size + 1);
            T *pnew = allocInsertCopy(index, AD.pData, Size, allocSize);
            if (!pnew)
                return 0;
            p = pnew + index;
            Memory::Free(AD.pData);
            AD.pData = pnew;
            AD.Reserve = allocSize;
        }
        Size++;
        return p;
    }

public:
    ArrayReserveLH_Mov() : Size(0) { }
    ArrayReserveLH_Mov(const T &val) : Size(0) { Add(val); }
    ~ArrayReserveLH_Mov() {
        DestructArray<T>(GetBuffer(), Size);
        if (Size > ReserveSize)
            Memory::Free(AD.pData);
    }

    bool Add(const T &val) { return InsertAt(Size, val); }

    bool InsertAt(UPInt index, const T &val) {
        T *p = insertSpot(index);
        if (!p)
            return false;
        Construct<T>(p, val);
        return true;
    }

    bool Add_NoDuplicate(const T &val) {
        T *pdata = GetBuffer();
        for (UPInt i = 0; i < Size; i++) {
            if (pdata[i] == val)
                return false;
        }
        return Add(val);
    }

    void RemoveAt(UPInt index) {
        T *pdata = GetBuffer();
        Destruct<T>(pdata + index);
        memmove(pdata + index, pdata + index + 1, sizeof(T) * (Size - index - 1));
        Size--;
        if (Size == ReserveSize) {
            // The data fits into the object again.
            T *pold = AD.pData;
            memcpy(Raw, pold, sizeof(Raw));
            Memory::Free(pold);
        }
    }

    void Remove(const T &val) {
        T *pdata = GetBuffer();
        for (UPInt i = 0; i < Size; i++) {
            if (pdata[i] == val) {
                RemoveAt(i);
                break;
            }
        }
    }

    void Clear() {
        DestructArray<T>(GetBuffer(), Size);
        if (Size > ReserveSize)
            Memory::Free(AD.pData);
        Size = 0;
    }

    UPInt GetSize() const { return Size; }
    const T *GetBuffer() const { return (Size > ReserveSize) ? AD.pData : (const T *)Raw; }
    T *GetBuffer() { return (Size > ReserveSize) ? AD.pData : (T *)Raw; }

    const T &operator[](UPInt index) const { return GetBuffer()[index]; }
    T &operator[](UPInt index) { return GetBuffer()[index]; }
};

// A set of bits that grows. The first 32 need no memory.
class BitSet {
public:
    BitSet(MemoryHeap *pheap) : Size(32), Local(0), pData(&Local), pHeap(pheap) { }
    ~BitSet() {
        if (pData != &Local)
            pHeap->Free(pData);
    }

    void Clear() {
        if (pData != &Local)
            pHeap->Free(pData);
        pData = &Local;
        Local = 0;
        Size = 32;
    }

    unsigned GetSize() const { return Size; }

    void Set(unsigned i) {
        if (i >= Size)
            resize(i + 1);
        pData[i >> 5] |= 1 << (i & 31);
    }

    void Clr(unsigned i) {
        if (i >= Size)
            resize(i + 1);
        pData[i >> 5] &= ~(1 << (i & 31));
    }

    UInt32 operator[](unsigned i) const {
        if (i >= Size)
            return 0;
        return pData[i >> 5] & (1 << (i & 31));
    }

    // The index of the first bit from i on that is set, or the size.
    unsigned SkipZeros(unsigned i) const {
        while (i < Size && !(*this)[i])
            i++;
        return i;
    }

    unsigned CountBits() const {
        unsigned count = 0;
        for (unsigned i = 0; i < (Size + 31) >> 5; i++) {
            for (UInt32 word = pData[i]; word; word &= word - 1)
                count++;
        }
        return count;
    }

private:
    void resize(unsigned newsize) {
        unsigned oldWords = (Size + 31) >> 5;
        unsigned newWords = (newsize + 31) >> 5;
        if (newWords < oldWords * 2)
            newWords = oldWords * 2;
        if (newWords > oldWords) {
            if (pData == &Local) {
                pData = (UInt32 *)pHeap->Alloc(newWords * sizeof(UInt32));
                pData[0] = Local;
            } else {
                pData = (UInt32 *)pHeap->Realloc(pData, newWords * sizeof(UInt32));
            }
            memset(pData + oldWords, 0, (newWords - oldWords) * sizeof(UInt32));
        }
        Size = newWords << 5;
    }

    unsigned Size;
    UInt32 Local;
    UInt32 *pData;
    MemoryHeap *pHeap;
};

// A view of members in an array of larger elements.
template <class T>
class StrideArray {
public:
    StrideArray(T *pdata, UPInt size, UPInt stride = sizeof(T)) : pData(pdata), Size(size), StrideSize(stride) { }
    StrideArray(const StrideArray &src) : pData(src.pData), Size(src.Size), StrideSize(src.StrideSize) { }
    StrideArray(const StrideArray &src, UPInt index, UPInt size)
        : pData((T *)(((UByte *)src.pData) + src.StrideSize * index)), Size(size), StrideSize(src.StrideSize) { }

    T *GetDataStart() const { return pData; }
    UPInt GetSize() const { return Size; }
    UPInt GetStride() const { return StrideSize; }

    T &operator[](UPInt index) { return *(T *)(((UByte *)pData) + StrideSize * index); }
    const T &operator[](UPInt index) const { return *(const T *)(((const UByte *)pData) + StrideSize * index); }

private:
    T *pData;
    UPInt Size;
    UPInt StrideSize;
};

// Values by keys that are sequences of Key. Nothing is removed from it but all at once.
template <class Key, class ValueType, int KeyPageCount, int ValuePageCount>
class MultiKeyCollection {
public:
    struct ValueItem {
        Key *pKey;
        unsigned KeyCount;
        ValueType Value;
    };
    typedef PagedItemBuffer<Key, KeyPageCount> KeyBufferType;
    typedef PagedItemBuffer<ValueItem, ValuePageCount> ValueBufferType;

    MultiKeyCollection() { }
    ~MultiKeyCollection() { }

    ValueType *Find(Key *pkey, unsigned keyCount) {
        typename ValueBufferType::Page *ppage = ValueBuffer.GetFirstPage();
        while (ppage) {
            unsigned count = ppage->GetSize();
            for (unsigned i = 0; i < count; i++) {
                ValueItem &item = ppage->GetItem(i);
                if (item.KeyCount == keyCount) {
                    unsigned k;
                    for (k = 0; k < keyCount; k++) {
                        if (!(item.pKey[k] == pkey[k]))
                            break;
                    }
                    if (k == keyCount)
                        return &item.Value;
                }
            }
            ppage = ppage->GetNextPage();
        }
        return 0;
    }

    ValueType *Add(Key *pkey, unsigned keyCount) {
        Key *pstoredKey;
        return Add(&pstoredKey, pkey, keyCount);
    }

    // The new value is for the caller to fill in. *pstoredKey gets the copy of the key.
    ValueType *Add(Key **pstoredKey, Key *pkey, unsigned keyCount) {
        *pstoredKey = KeyBuffer.AddItems(pkey, keyCount);
        ValueItem *pitem = ValueBuffer.AddItem();
        if (!*pstoredKey || !pitem)
            return 0;
        pitem->pKey = *pstoredKey;
        pitem->KeyCount = keyCount;
        return &pitem->Value;
    }

    void Clear() {
        KeyBuffer.Clear();
        ValueBuffer.Clear();
    }

private:
    KeyBufferType KeyBuffer;
    ValueBufferType ValueBuffer;
};

}  // namespace Render
}  // namespace Scaleform
