#pragma once
#include "scaleform/render/render_tessellator.h"

namespace Scaleform { class MemoryHeap; }
namespace Scaleform { namespace Render { class LinearHeap; struct VertexElement; struct VertexFormat; template <class T, int U, int V> class ArrayJagged; template <class T, int U, int V> class ArrayPaged; template <class T, int U> class PagedItemBuffer; template <class T> class ArrayUnsafe; template <class T> class StrideArray; }}

namespace Scaleform {

namespace Render {

class LinearHeap {
public:
    struct PageType {
        unsigned char * pStart;  // 0x0
        unsigned char * pEnd;  // 0x8
        unsigned char * pFree;  // 0x10
    };
    LinearHeap(Scaleform::MemoryHeap *, unsigned __int64);
    ~LinearHeap();
    void Clear();
    void ClearAndRelease();
    unsigned __int64 GetFootprint() const;
    void * Alloc(unsigned __int64);
    Scaleform::MemoryHeap * GetMemoryHeap();
private:
    void * allocFromLastPage(unsigned __int64);
    void allocPage(unsigned __int64);
    Scaleform::MemoryHeap * pHeap;  // 0x0
    unsigned __int64 Granularity;  // 0x8
    Scaleform::Render::LinearHeap::PageType * pPagePool;  // 0x10
    Scaleform::Render::LinearHeap::PageType * pLastPage;  // 0x18
    unsigned __int64 MaxPages;  // 0x20
};

template <class T, int U, int V>
class ArrayPaged {
public:
    enum PageScale_e {
        PageShift = 2,
        PageSize = 4,
        PageMask = 3,
    };
    typedef T ValueType;
private:
    ArrayPaged(const Scaleform::Render::ArrayPaged<T, U, V> &);
public:
    ArrayPaged(Scaleform::Render::LinearHeap *);
    void Clear();
    void ClearAndRelease();
    void PushBack(const T &);
    void PopBack();
    void CutAt(unsigned __int64);
    unsigned __int64 GetSize() const;
    T & operator[](unsigned __int64);
    const T & operator[](unsigned __int64) const;
    T & Back();
    const T & Back() const;
private:
    const Scaleform::Render::ArrayPaged<T, U, V> & operator=(const Scaleform::Render::ArrayPaged<T, U, V> &);
    void allocPage(unsigned __int64);
    T * dataPtr();
    Scaleform::Render::LinearHeap * pHeap;
    unsigned __int64 Size;
    unsigned __int64 NumPages;
    unsigned __int64 MaxPages;
    T ** Pages;
};

template <class T, int U, int V>
class ArrayJagged {
public:
    enum PageScale_e {
        ArrayInc = 16,
        PageShift = 4,
        PageSize = 16,
        PageMask = 15,
    };
    struct ArrayType {
        // TODO Size: its type differs between instantiations, such as unsigned __int64
        // TODO NumPages: its type differs between instantiations, such as unsigned __int64
        // TODO MaxPages: its type differs between instantiations, such as unsigned __int64
        T ** Pages;
    };
    class ArrayAdaptor {
    public:
        typedef T ValueType;
        // TODO ArrayAdaptor: DEPENDENT ArrayAdaptor(DEPENDENT, T **)
        // TODO GetSize: DEPENDENT GetSize()
        // TODO operator[]: T & operator[](DEPENDENT)
        // TODO operator[]: const T & operator[](DEPENDENT)
        // TODO Size: its type differs between instantiations, such as unsigned __int64
    private:
        T ** Pages;
    };
    typedef T ValueType;
    // TODO ArrayJagged: DEPENDENT ArrayJagged(const Scaleform::Render::ArrayJagged<T, U, V> &)
    // TODO ArrayJagged: DEPENDENT ArrayJagged(Scaleform::Render::LinearHeap *)
    // TODO ClearAndRelease: DEPENDENT ClearAndRelease()
    // TODO AddArray: DEPENDENT AddArray()
    // TODO GetArrayAdaptor: Scaleform::Render::ArrayJagged<Scaleform::Render::Tessellator::TriangleType, 4, 16>::ArrayAdaptor GetArrayAdaptor(DEPENDENT)
    // TODO GetArrayCount: DEPENDENT GetArrayCount()
    // TODO GetSize: DEPENDENT GetSize(DEPENDENT)
    // TODO PushBack: DEPENDENT PushBack(DEPENDENT, const T &)
    // TODO PopBack: DEPENDENT PopBack(DEPENDENT)
    // TODO CutAt: DEPENDENT CutAt(DEPENDENT, DEPENDENT)
    // TODO At: T & At(DEPENDENT, DEPENDENT)
    // TODO At: const T & At(DEPENDENT, DEPENDENT)
    // TODO Back: T & Back(DEPENDENT)
    // TODO Back: const T & Back(DEPENDENT)
    // TODO GetPageCount: DEPENDENT GetPageCount(DEPENDENT)
    // TODO GetPage: const T * GetPage(DEPENDENT, DEPENDENT)
    // TODO Split: DEPENDENT Split(DEPENDENT, DEPENDENT)
private:
    const Scaleform::Render::ArrayJagged<T, U, V> & operator=(const Scaleform::Render::ArrayJagged<T, U, V> &);
    // TODO allocPage: DEPENDENT allocPage(Scaleform::Render::ArrayJagged<Scaleform::Render::Tessellator::TriangleType, 4, 16>::ArrayType *, DEPENDENT)
    // TODO dataPtr: T * dataPtr(DEPENDENT)
    // TODO NumArrays: its type differs between instantiations, such as unsigned __int64
    // TODO MaxArrays: its type differs between instantiations, such as unsigned __int64
    Scaleform::Render::LinearHeap * pHeap;
    Scaleform::Render::ArrayJagged<Scaleform::Render::Tessellator::TriangleType, 4, 16>::ArrayType * Arrays;
};

template <class T>
class ArrayUnsafe {
public:
    typedef T ValueType;
private:
    ArrayUnsafe(const Scaleform::Render::ArrayUnsafe<T> &);
public:
    ArrayUnsafe(Scaleform::Render::LinearHeap *);
    void ClearAndRelease();
    void Resize(unsigned __int64);
    void Zero();
    unsigned __int64 GetSize() const;
    T & operator[](unsigned __int64);
    const T & operator[](unsigned __int64) const;
private:
    const Scaleform::Render::ArrayUnsafe<T> & operator=(const Scaleform::Render::ArrayUnsafe<T> &);
    Scaleform::Render::LinearHeap * pHeap;
    unsigned __int64 Size;
    T * Array;
};

template <class T>
class ArrayMatrix {
public:
    typedef T ValueType;
    // TODO ArrayMatrix: DEPENDENT ArrayMatrix(Scaleform::Render::LinearHeap *)
    // TODO ClearAndRelease: DEPENDENT ClearAndRelease()
    // TODO Resize: DEPENDENT Resize(DEPENDENT)
    // TODO At: T & At(DEPENDENT, DEPENDENT)
    // TODO At: const T & At(DEPENDENT, DEPENDENT)
    // TODO ValueAt: T ValueAt(DEPENDENT, DEPENDENT)
    // TODO Size: its type differs between instantiations, such as unsigned __int64
private:
    Scaleform::Render::LinearHeap * pHeap;
    T * Array;
};

template <class T, int U>
class PagedItemBuffer {
public:
    struct Page {
        typename Scaleform::Render::PagedItemBuffer<T, U>::Page * GetNextPage() const;
        unsigned int GetSize() const;
        T & GetItem(unsigned int);
        typename Scaleform::Render::PagedItemBuffer<T, U>::Page * pNext;
        unsigned int Count;
        T Items[U];
    };
private:
    void ensureCountAvailable(unsigned int);
    void freePages(bool);
public:
    PagedItemBuffer();
    ~PagedItemBuffer();
    T * AddItem();
    T * AddItems(T *, unsigned int);
    T * AddItems(unsigned int);
    void Clear(bool);
    bool IsEmpty() const;
    typename Scaleform::Render::PagedItemBuffer<T, U>::Page * GetFirstPage() const;
    typename Scaleform::Render::PagedItemBuffer<T, U>::Iterator GetFirst() const;
private:
    typename Scaleform::Render::PagedItemBuffer<T, U>::Page * pPages;
    typename Scaleform::Render::PagedItemBuffer<T, U>::Page * pLast;
};

template <class T>
class DepthUpdateArrayPOD {
    bool grow(unsigned int);
public:
    DepthUpdateArrayPOD(Scaleform::MemoryHeap *, T);
    ~DepthUpdateArrayPOD();
    unsigned int GetDepthUsed() const;
    T Get(unsigned int) const;
    void Set(unsigned int, T);
    void Link(unsigned int, T *, T);
    void Clear();
private:
    T * pDepth;
    unsigned int DepthUsed;
    unsigned int DepthAvailable;
    Scaleform::MemoryHeap * pHeap;
    T NullValue;
    T ArrayReserve[32];
};

template <class T, int U>
class ArrayReserveLH_Mov {
public:
    struct AllocData {
        T * pData;
        unsigned __int64 Reserve;
    };
private:
    static unsigned __int64 GetAllocSize(unsigned __int64);
    T * allocInsertCopy(unsigned __int64, T *, unsigned __int64, unsigned __int64);
    void insertMemorySpot(unsigned __int64, T *, unsigned __int64);
    T * insertSpot(unsigned __int64);
public:
    ArrayReserveLH_Mov(const T &);
    ArrayReserveLH_Mov();
    ~ArrayReserveLH_Mov();
    bool Add(const T &);
    bool InsertAt(unsigned __int64, const T &);
    bool Add_NoDuplicate(const T &);
    void RemoveAt(unsigned __int64);
    void Remove(const T &);
    void Clear();
    unsigned __int64 GetSize() const;
    T * GetBuffer();
    const T * GetBuffer() const;
    T & operator[](unsigned __int64);
    const T & operator[](unsigned __int64) const;
private:
    unsigned __int64 Size;
    union {
        typename Scaleform::Render::ArrayReserveLH_Mov<T, 2>::AllocData AD;
        unsigned char Raw[16];
    };
};

class BitSet {
public:
    BitSet(Scaleform::MemoryHeap *);
    ~BitSet();
    void Clear();
    unsigned int GetSize() const;
    void Set(unsigned int);
    void Clr(unsigned int);
    unsigned long operator[](unsigned int) const;
    unsigned int SkipZeros(unsigned int) const;
    unsigned int CountBits() const;
private:
    void resize(unsigned int);
    unsigned int Size;  // 0x0
    unsigned long Local;  // 0x4
    unsigned long * pData;  // 0x8
    Scaleform::MemoryHeap * pHeap;  // 0x10
};

template <class T>
class StrideArray {
public:
    StrideArray(const Scaleform::Render::StrideArray<T> &, unsigned __int64, unsigned __int64);
    StrideArray(const Scaleform::Render::StrideArray<T> &);
    StrideArray(T *, unsigned __int64, unsigned __int64);
    T * GetDataStart() const;
    unsigned __int64 GetSize() const;
    unsigned __int64 GetStride() const;
    const T & operator[](unsigned __int64) const;
    T & operator[](unsigned __int64);
private:
    T * pData;
    unsigned __int64 Size;
    unsigned __int64 StrideSize;
};

template <class T, class U, int V, int W>
class MultiKeyCollection {
public:
    struct ValueItem {
        // TODO KeyCount: its type differs between instantiations, such as unsigned int
        T * pKey;
        U Value;
    };
    typedef Scaleform::Render::PagedItemBuffer<T, V> KeyBufferType;
    typedef Scaleform::Render::PagedItemBuffer<Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement, Scaleform::Render::VertexFormat, 32, 8>::ValueItem, W> ValueBufferType;
    // TODO MultiKeyCollection: DEPENDENT MultiKeyCollection()
    // TODO ~MultiKeyCollection: DEPENDENT ~MultiKeyCollection()
    // TODO Find: U * Find(T *, DEPENDENT)
    // TODO Add: U * Add(T **, T *, DEPENDENT)
    // TODO Add: U * Add(T *, DEPENDENT)
    // TODO Clear: DEPENDENT Clear()
private:
    Scaleform::Render::PagedItemBuffer<T, V> KeyBuffer;
    Scaleform::Render::PagedItemBuffer<Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement, Scaleform::Render::VertexFormat, 32, 8>::ValueItem, W> ValueBuffer;
};

}  // namespace Render

}  // namespace Scaleform
