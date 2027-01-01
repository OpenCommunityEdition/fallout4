#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include <new>
#include <utility>

#undef BS_FILE
#ifdef BS_ALT_BSTOBJECTARENA   // some objects found this header by another path
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore/BSTObjectArena.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\bscore\\BSTObjectArena.h"
#endif

struct BSTObjectArenaScrapAlloc;

// A queue of objects that never move: it grows at the end and shrinks at the front, by pages of ObjectsPerPage.
template <class T, class Allocator = BSTObjectArenaScrapAlloc, int ObjectsPerPage = 32>
class BSTObjectArena : protected Allocator {
public:
    struct Page {
    private:
        Page(const Page &appTail);

    public:
        Page(Page **&appTail) : pNext(nullptr) {
            *appTail = this;
            appTail = &pNext;
        }

    private:
        Page &operator=(const Page &);

    public:
        char cBuffer[sizeof(T) * ObjectsPerPage];
        Page *pNext;
    };

private:
    static const char *PageEnd(const Page *apPage) { return apPage->cBuffer + sizeof(apPage->cBuffer); }
    static const T *PageEndT(const Page *apPage) { return reinterpret_cast<const T *>(PageEnd(apPage)); }

    // The place of a new object at the end, or nullptr.
    void *Reserve() {
        if (!pCurr || pCurrAddPos == PageEnd(pCurr)) {
            void *pMem;
            if (pAvail) {
                pMem = pAvail;
                pAvail = pAvail->pNext;
            } else {
                pMem = Allocator::Allocate(sizeof(Page));
            }
            pCurr = new (pMem) Page(ppTail);
            pCurrAddPos = pCurr->cBuffer;
            if (!pCurrHeadPos) {
                BSASSERT(92, pHead == pCurr, "Corruped arena, pCurrHeadPos == null should imply first page added.");
                pCurrHeadPos = pCurrAddPos;
            }
        }

        void *pReserved = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        ++Size;
        return pReserved;
    }

    void RemoveHeadPage(bool abFreeMemory) {
        Page *pNewHead = pHead->pNext;
        if (pHead == pCurr) {
            BSASSERT(109, !pNewHead, "Corrupted arena, pHead == pCurr should mean last page.");
            pCurrAddPos = nullptr;
            pCurrHeadPos = nullptr;
            ppTail = &pHead;
            pCurr = nullptr;
        } else {
            BSASSERT(118, pNewHead, "Corrupted arena, pHead != Curr should mean more pages.");
            pCurrHeadPos = pNewHead->cBuffer;
        }

        if (abFreeMemory) {
            Allocator::Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = pNewHead;
    }

    BSTObjectArena(const BSTObjectArena<T, Allocator, ObjectsPerPage> &);
    BSTObjectArena<T, Allocator, ObjectsPerPage> &operator=(const BSTObjectArena<T, Allocator, ObjectsPerPage> &);

public:
    BSTObjectArena()
        : pHead(nullptr), ppTail(&pHead), pCurr(nullptr), pAvail(nullptr), pCurrAddPos(nullptr), pCurrHeadPos(nullptr), Size(0) {}
    ~BSTObjectArena() { Clear(true); }

    unsigned int QSize() const { return Size; }
    bool QEmpty() const { return Size == 0; }

    T *Allocate() { return new (Reserve()) T; }

    template <class P0>
    T *Allocate(const P0 &arP0) {
        return new (Reserve()) T(arP0);
    }

    // The functions Add return the index of the new object.
    unsigned int Add(const T &arElem) {
        new (Reserve()) T(arElem);
        return Size - 1;
    }

    unsigned int Add(T &&arElem) {
        new (Reserve()) T(std::move(arElem));
        return Size - 1;
    }

    template <class P0>
    unsigned int Add(P0 aP0) {
        new (Reserve()) T(aP0);
        return Size - 1;
    }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1) {
        new (Reserve()) T(aP0, aP1);
        return Size - 1;
    }

    template <class P0, class P1, class P2>
    unsigned int Add(P0 aP0, P1 aP1, P2 aP2) {
        new (Reserve()) T(aP0, aP1, aP2);
        return Size - 1;
    }

    template <class P0, class P1, class P2, class P3>
    unsigned int Add(P0 aP0, P1 aP1, P2 aP2, P3 aP3) {
        new (Reserve()) T(aP0, aP1, aP2, aP3);
        return Size - 1;
    }

    template <class ArrayAllocator>
    bool CopyTo(BSTArray<T, ArrayAllocator> &arArray) const {
        if (arArray.QSize() >= Size) {
            unsigned int uiIndex = 0;
            for (Iterator i = Begin(), iEnd = End(); i != iEnd; ++i) {
                const T &Item = *i;
                arArray[uiIndex++] = Item;
            }
            arArray.SetSize(Size);
        } else {
            if (arArray.QAllocSize() < Size && !arArray.SetAllocSize(Size))
                return false;
            unsigned int uiOldSize = arArray.QSize();
            unsigned int uiIndex = 0;
            for (Iterator i = Begin(), iEnd = End(); i != iEnd; ++i) {
                const T &Item = *i;
                if (uiIndex < uiOldSize)
                    arArray[uiIndex++] = Item;
                else
                    arArray.Add(Item);
            }
        }
        return true;
    }

    template <class OtherAllocator, int OtherObjectsPerPage>
    void CopyTo(BSTObjectArena<T, OtherAllocator, OtherObjectsPerPage> &arArena) const {
        arArena.Clear(false);
        for (Iterator i = Begin(), iEnd = End(); i != iEnd; ++i)
            arArena.Add(*i);
    }

    template <class ArrayAllocator>
    bool AppendTo(BSTArray<T, ArrayAllocator> &arArray) const {
        unsigned int uiNewSize = arArray.QSize() + Size;
        if (arArray.QAllocSize() < uiNewSize && !arArray.SetAllocSize(uiNewSize))
            return false;
        for (Iterator i = Begin(), iEnd = End(); i != iEnd; ++i)
            arArray.Add(*i);
        return true;
    }

    void ClearFront(bool abFreeMemory = false) {
        BSASSERT(347, Size && pCurrHeadPos != pCurrAddPos, "Size && pCurrHeadPos != pCurrAddPos");
        reinterpret_cast<T *>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= PageEnd(pHead))
            RemoveHeadPage(abFreeMemory);
        --Size;
    }

    void Clear(bool abFreeMemory = false) {
        while (!QEmpty())
            ClearFront(abFreeMemory);
        while (pHead)
            RemoveHeadPage(abFreeMemory);
        ppTail = &pHead;
        pCurr = nullptr;
        pCurrAddPos = nullptr;
        pCurrHeadPos = nullptr;

        if (abFreeMemory) {
            while (pAvail) {
                Page *pNextAvail = pAvail->pNext;
                Allocator::Deallocate(pAvail);
                pAvail = pNextAvail;
            }
        }
    }

    // Calls the functor for every object, as long as it returns Continue.
    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor &arFunctor) const {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        const Page *pPage = pHead;
        unsigned int uiLeft = Size;
        T *pPos = reinterpret_cast<T *>(pCurrHeadPos);
        const T *pEnd = PageEndT(pPage);
        while (uiLeft && eResult == BSContainer::Continue) {
            --uiLeft;
            BSASSERT(411, pPage, "Object count is out of sync.");
            eResult = arFunctor(*pPos);
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = (T *)pPage->cBuffer;
                    pEnd = PageEndT(pPage);
                }
            }
        }
        return eResult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor &arFunctor) const {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        const Page *pPage = pHead;
        unsigned int uiLeft = Size;
        T *pPos = reinterpret_cast<T *>(pCurrHeadPos);
        const T *pEnd = PageEndT(pPage);
        while (uiLeft && eResult == BSContainer::Continue) {
            --uiLeft;
            BSASSERT(443, pPage, "Object count is out of sync.");
            eResult = arFunctor(*pPos);
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = (T *)pPage->cBuffer;
                    pEnd = PageEndT(pPage);
                }
            }
        }
        return eResult;
    }

    struct Iterator {
        friend class BSTObjectArena<T, Allocator, ObjectsPerPage>;

        Iterator() : pCurrPos(nullptr), pCurrPage(nullptr) {}
        Iterator(const Iterator &aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        const Iterator &operator=(const Iterator &aRhs) {
            pCurrPos = aRhs.pCurrPos;
            pCurrPage = aRhs.pCurrPage;
            return *this;
        }

        bool operator==(const Iterator &aRhs) const { return pCurrPos == aRhs.pCurrPos; }
        bool operator!=(const Iterator &aRhs) const { return pCurrPos != aRhs.pCurrPos; }

        Iterator &operator++() {
            BSASSERT(493, pCurrPage, "Invalid iterator increment");
            ++pCurrPos;
            if (pCurrPos >= PageEndT(pCurrPage)) {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = reinterpret_cast<T *>(pCurrPage->cBuffer);
            }
            return *this;
        }

        T *operator->() { return pCurrPos; }
        const T *operator->() const { return pCurrPos; }
        T &operator*() {
            BSASSERT(517, pCurrPos, "Invalid iterator derefernce.");
            return *pCurrPos;
        }
        const T &operator*() const { return *pCurrPos; }

    private:
        Iterator(T *apCurrPos, Page *apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T *pCurrPos;
        Page *pCurrPage;
    };
    typedef Iterator ConstIterator;

    Iterator End() const {
        T *pEnd = reinterpret_cast<T *>(pCurrAddPos);
        if (pCurr && pEnd >= PageEndT(pCurr) && pCurr->pNext)
            pEnd = reinterpret_cast<T *>(pCurr->pNext->cBuffer);
        return Iterator(pEnd, nullptr);
    }

    Iterator end() const { return End(); }

    Iterator Begin() const {
        return pCurrHeadPos == pCurrAddPos ? End() : Iterator(pHead ? reinterpret_cast<T *>(pCurrHeadPos) : nullptr, pHead);
    }

    Iterator begin() const { return Begin(); }

    T &QFront() {
        BSASSERT(562, pCurrHeadPos != pCurrAddPos, "pCurrHeadPos != pCurrAddPos");
        return *reinterpret_cast<T *>(pCurrHeadPos);
    }

    const T &QFront() const {
        BSASSERT(559, pCurrHeadPos != pCurrAddPos, "pCurrHeadPos != pCurrAddPos");
        return *reinterpret_cast<const T *>(pCurrHeadPos);
    }

    void Swap(BSTObjectArena<T, Allocator, ObjectsPerPage> &arOther);

protected:
    static const unsigned __int64 BufferSizeC;

private:
    Page *pHead;
    Page **ppTail;
    Page *pCurr;
    Page *pAvail;
    char *pCurrAddPos;
    char *pCurrHeadPos;
    unsigned int Size;
};

template <class T, class Allocator, int ObjectsPerPage>
const unsigned __int64 BSTObjectArena<T, Allocator, ObjectsPerPage>::BufferSizeC = sizeof(T) * ObjectsPerPage;

struct BSTObjectArenaHeapAlloc {
    BSTObjectArenaHeapAlloc() {}
    ~BSTObjectArenaHeapAlloc() {}

    void *Allocate(unsigned int auiSize) const;
    void Deallocate(void *apBlock) const;
};

template <int Alignment>
struct BSTObjectArenaHeapAlignAlloc {
    BSTObjectArenaHeapAlignAlloc() {}
    ~BSTObjectArenaHeapAlignAlloc() {}

    void *Allocate(unsigned int auiSize) const { return MemoryManager::Instance().AllocateAligned(auiSize, Alignment); }

    void Deallocate(void *apBlock) const {
        if (apBlock)
            MemoryManager::Instance().DeallocateAligned(apBlock);
    }
};

// Memory of the thread's scrap heap.
struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    BSTObjectArenaScrapAllocBase(ScrapHeap *apScrapHeap);
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap *pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAlloc() {}
    BSTObjectArenaScrapAlloc(const BSTObjectArenaScrapAlloc &arOther) : BSTObjectArenaScrapAllocBase(arOther.pScrapHeap) {}
    ~BSTObjectArenaScrapAlloc() {}
    const BSTObjectArenaScrapAlloc &operator=(const BSTObjectArenaScrapAlloc &) { return *this; }

    void *Allocate(unsigned int auiSize) const;
    void Deallocate(void *apBlock) const;
};

template <int Alignment>
struct BSTObjectArenaScrapAlignAlloc : private BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAlignAlloc() {}
    BSTObjectArenaScrapAlignAlloc(const BSTObjectArenaScrapAlignAlloc<Alignment> &arOther)
        : BSTObjectArenaScrapAllocBase(arOther.pScrapHeap) {}
    ~BSTObjectArenaScrapAlignAlloc() {}
    const BSTObjectArenaScrapAlignAlloc<Alignment> &operator=(const BSTObjectArenaScrapAlignAlloc<Alignment> &) { return *this; }

    void *Allocate(unsigned int auiSize) const { return pScrapHeap->Allocate(auiSize, Alignment); }
    void Deallocate(void *apBlock) const { pScrapHeap->Deallocate(apBlock); }
};
