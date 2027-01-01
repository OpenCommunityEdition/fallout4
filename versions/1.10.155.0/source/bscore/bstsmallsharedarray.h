#pragma once
#include <new>
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore/BSTSmallSharedArray.h"

// An array of the size of one item, which it holds itself. When there are more they are in memory that all copies of the array
// share: its owner frees them with Clear, the destructor does not.
template <class T>
class BSTSmallSharedArray {
public:
    BSTSmallSharedArray() : uiSize(0) {}

    ~BSTSmallSharedArray() {
        if (uiSize == 1)
            reinterpret_cast<T *>(InternalStorage)->~T();
    }

    BSTSmallSharedArray(const BSTSmallSharedArray<T> &arOther) : uiSize(arOther.uiSize) {
        if (uiSize == 1)
            new (InternalStorage) T(*reinterpret_cast<const T *>(arOther.InternalStorage));
        else
            pExternalStorage = arOther.pExternalStorage;
    }

    BSTSmallSharedArray<T> &operator=(const BSTSmallSharedArray<T> &arOther) {
        if (arOther.uiSize == 1) {
            if (uiSize == 1)
                *reinterpret_cast<T *>(InternalStorage) = *reinterpret_cast<const T *>(arOther.InternalStorage);
            else
                new (InternalStorage) T(*reinterpret_cast<const T *>(arOther.InternalStorage));
        } else {
            if (uiSize == 1)
                reinterpret_cast<T *>(InternalStorage)->~T();
            pExternalStorage = arOther.pExternalStorage;
        }
        uiSize = arOther.uiSize;
        return *this;
    }

    unsigned int QSize() const { return uiSize; }

    const T &operator[](unsigned int auiIndex) const {
        BSASSERT(168, auiIndex < uiSize, "Index out of range");
        return QPtr()[auiIndex];
    }

    T &operator[](unsigned int auiIndex) {
        BSASSERT(175, auiIndex < uiSize, "Index out of range");
        return QPtr()[auiIndex];
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor &arFunctor) const {
        const T *plist = QPtr();
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int uiindex = 0; uiindex < uiSize && eresult == BSContainer::Continue; ++uiindex)
            eresult = arFunctor(plist[uiindex]);
        return eresult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor &arFunctor) const {
        return ForEach(const_cast<Functor &>(arFunctor));
    }

    template <class Allocator>
    void CopyFrom(const BSTArray<T, Allocator> &arInArray) {
        unsigned int uinewSize = arInArray.QSize();
        if (uinewSize != uiSize) {
            Clear();
            uiSize = uinewSize;
            if (uinewSize == 1) {
                new (InternalStorage) T(arInArray[0]);
            } else if (uinewSize > 1) {
                pExternalStorage = static_cast<T *>(ourMalloc(uinewSize * sizeof(T)));
                for (unsigned int uiindex = 0; uiindex < uiSize; ++uiindex)
                    new (pExternalStorage + uiindex) T(arInArray[uiindex]);
            }
        } else {
            T *plist = QPtr();
            for (unsigned int uiindex = 0; uiindex < uiSize; ++uiindex)
                plist[uiindex] = arInArray[uiindex];
        }
    }

    template <class Allocator>
    void CopyTo(BSTArray<T, Allocator> &arOutArray) const {
        arOutArray.SetSize(uiSize);
        const T *plist = QPtr();
        for (unsigned int uiindex = 0; uiindex < uiSize; ++uiindex)
            arOutArray[uiindex] = plist[uiindex];
    }

    void Clear() {
        if (uiSize == 1) {
            reinterpret_cast<T *>(InternalStorage)->~T();
        } else if (uiSize > 1) {
            for (unsigned int uiindex = 0; uiindex < uiSize; ++uiindex)
                pExternalStorage[uiindex].~T();
            ourFree(pExternalStorage);
        }
        uiSize = 0;
    }

    template <class P0>
    void Add(const P0 &arItemInitializer) {
        if (uiSize == 0) {
            new (InternalStorage) T(arItemInitializer);
            uiSize = 1;
        } else {
            unsigned int uioldSize = uiSize;
            unsigned int uinewSize = ++uiSize;
            T *pnewArray = static_cast<T *>(ourMalloc(uinewSize * sizeof(T)));
            if (uioldSize == 1) {
                BSmemcpy(pnewArray, uinewSize * sizeof(T), InternalStorage, sizeof(T));
            } else {
                BSmemcpy(pnewArray, uinewSize * sizeof(T), pExternalStorage, uioldSize * sizeof(T));
                ourFree(pExternalStorage);
            }
            new (pnewArray + uioldSize) T(arItemInitializer);
            pExternalStorage = pnewArray;
        }
    }

    template <class P0, class P1>
    void Add(const P0 &arItemInitializer1, const P1 &arItemInitializer2) {
        if (uiSize == 0) {
            new (InternalStorage) T(arItemInitializer1, arItemInitializer2);
            uiSize = 1;
        } else {
            unsigned int uioldSize = uiSize;
            unsigned int uinewSize = ++uiSize;
            T *pnewArray = static_cast<T *>(ourMalloc(uinewSize * sizeof(T)));
            if (uioldSize == 1) {
                BSmemcpy(pnewArray, uinewSize * sizeof(T), InternalStorage, sizeof(T));
            } else {
                BSmemcpy(pnewArray, uinewSize * sizeof(T), pExternalStorage, uioldSize * sizeof(T));
                ourFree(pExternalStorage);
            }
            new (pnewArray + uioldSize) T(arItemInitializer1, arItemInitializer2);
            pExternalStorage = pnewArray;
        }
    }

    void RemoveFast(unsigned int auiIndex) {
        BSASSERT(418, auiIndex < uiSize, "Index out of range");
        if (uiSize == 1) {
            reinterpret_cast<T *>(InternalStorage)->~T();
            uiSize = 0;
        } else if (uiSize == 2) {
            T *poldArray = pExternalStorage;
            poldArray[auiIndex].~T();
            BSmemmove(InternalStorage, sizeof(T), poldArray + 1 - auiIndex, sizeof(T));
            ourFree(poldArray);
            uiSize = 1;
        } else {
            T *poldArray = pExternalStorage;
            --uiSize;
            poldArray[auiIndex].~T();
            BSmemmove(poldArray + auiIndex, sizeof(T), poldArray + uiSize, sizeof(T));
            T *pnewArray = static_cast<T *>(ourMalloc(uiSize * sizeof(T)));
            BSmemcpy(pnewArray, uiSize * sizeof(T), poldArray, uiSize * sizeof(T));
            ourFree(poldArray);
            pExternalStorage = pnewArray;
        }
    }

private:
    T *QPtr() { return uiSize > 1 ? pExternalStorage : reinterpret_cast<T *>(InternalStorage); }
    const T *QPtr() const { return const_cast<BSTSmallSharedArray<T> *>(this)->QPtr(); }

    unsigned int uiSize;
    union {
        T *pExternalStorage;
        unsigned char InternalStorage[sizeof(T)];
    };
};
