#pragma once

class ScrapHeap;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <int T> struct BSTObjectArenaScrapAlignAlloc;

template <class T, class U, int V>
class BSTObjectArena : protected U {
public:
    struct Page {
    private:
        Page(const typename BSTObjectArena<T, U, V>::Page & appTail);
    public:
        Page(typename BSTObjectArena<T, U, V>::Page **& appTail);
    private:
        typename BSTObjectArena<T, U, V>::Page & operator=(const typename BSTObjectArena<T, U, V>::Page &);
        // TODO cBuffer: its type differs between instantiations, such as char[1024]
    public:
        typename BSTObjectArena<T, U, V>::Page * pNext;
    };
    struct Iterator {
    private:
        Iterator(T * apCurrPos, typename BSTObjectArena<T, U, V>::Page * apCurrPage);
    public:
        Iterator(const typename BSTObjectArena<T, U, V>::Iterator & aRhs);
        Iterator();
        const typename BSTObjectArena<T, U, V>::Iterator & operator=(const typename BSTObjectArena<T, U, V>::Iterator & aRhs);
        bool operator==(const typename BSTObjectArena<T, U, V>::Iterator & aRhs) const;
        bool operator!=(const typename BSTObjectArena<T, U, V>::Iterator & aRhs) const;
        typename BSTObjectArena<T, U, V>::Iterator & operator++();
        T * operator->();
        const T * operator->() const;
        T & operator*();
        const T & operator*() const;
    private:
        T * pCurrPos;
        typename BSTObjectArena<T, U, V>::Page * pCurrPage;
    };
    typedef typename BSTObjectArena<T, U, V>::Iterator ConstIterator;
private:
    static const char * PageEnd(const typename BSTObjectArena<T, U, V>::Page * apPage);
    static const T * PageEndT(const typename BSTObjectArena<T, U, V>::Page * apPage);
    void * Reserve();
    void RemoveHeadPage(bool abFreeMemory);
    // TODO BSTObjectArena: its parameters differ between instantiations
public:
    ~BSTObjectArena();
    unsigned int QSize() const;
    bool QEmpty() const;
    T * Allocate(const T &);
    T * Allocate();
    unsigned int Add(T && arElem);
    unsigned int Add(const T & arElem);
    void ClearFront(bool abFreeMemory);
    void Clear(bool abFreeMemory);
    typename BSTObjectArena<T, U, V>::Iterator End() const;
    typename BSTObjectArena<T, U, V>::Iterator end() const;
    typename BSTObjectArena<T, U, V>::Iterator Begin() const;
    typename BSTObjectArena<T, U, V>::Iterator begin() const;
    T & QFront();
    const T & QFront() const;
    void Swap(BSTObjectArena<T, U, V> &);
protected:
    static const unsigned __int64 BufferSizeC;
private:
    typename BSTObjectArena<T, U, V>::Page * pHead;
    typename BSTObjectArena<T, U, V>::Page ** ppTail;
    typename BSTObjectArena<T, U, V>::Page * pCurr;
    typename BSTObjectArena<T, U, V>::Page * pAvail;
    char * pCurrAddPos;
    char * pCurrHeadPos;
    unsigned int Size;
};

struct BSTObjectArenaHeapAlloc {
    BSTObjectArenaHeapAlloc();
    ~BSTObjectArenaHeapAlloc();
    void * Allocate(unsigned int auiSize) const;
    void Deallocate(void * apBlock) const;
};

template <int T>
struct BSTObjectArenaHeapAlignAlloc {
    // TODO BSTObjectArenaHeapAlignAlloc: DEPENDENT BSTObjectArenaHeapAlignAlloc()
    // TODO ~BSTObjectArenaHeapAlignAlloc: DEPENDENT ~BSTObjectArenaHeapAlignAlloc()
    // TODO Allocate: DEPENDENT * Allocate(DEPENDENT)
    // TODO Deallocate: DEPENDENT Deallocate(DEPENDENT *)
};

struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase(ScrapHeap * apScrapHeap);
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();
    ScrapHeap * pScrapHeap;  // 0x0
};

struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAlloc(const BSTObjectArenaScrapAlloc &);
    BSTObjectArenaScrapAlloc();
    ~BSTObjectArenaScrapAlloc();
    const BSTObjectArenaScrapAlloc & operator=(const BSTObjectArenaScrapAlloc &);
    void * Allocate(unsigned int auiSize) const;
    void Deallocate(void * apBlock) const;
};

template <int T>
struct BSTObjectArenaScrapAlignAlloc : private BSTObjectArenaScrapAllocBase {
    // TODO BSTObjectArenaScrapAlignAlloc: DEPENDENT BSTObjectArenaScrapAlignAlloc(const BSTObjectArenaScrapAlignAlloc<T> &)
    // TODO BSTObjectArenaScrapAlignAlloc: DEPENDENT BSTObjectArenaScrapAlignAlloc()
    // TODO ~BSTObjectArenaScrapAlignAlloc: DEPENDENT ~BSTObjectArenaScrapAlignAlloc()
    const BSTObjectArenaScrapAlignAlloc<T> & operator=(const BSTObjectArenaScrapAlignAlloc<T> &);
    // TODO Allocate: DEPENDENT * Allocate(DEPENDENT)
    // TODO Deallocate: DEPENDENT Deallocate(DEPENDENT *)
};
