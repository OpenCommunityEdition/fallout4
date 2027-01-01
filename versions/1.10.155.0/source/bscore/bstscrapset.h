#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstbtree.h"
#include "bscore/bstobjectarena.h"

// A sorted set for the time of a function: its memory comes from the scrap heap of the thread.
template <class T>
class BSTScrapSet {
public:
    struct Entry {
        Entry() {}
        Entry(const T &arKey, const T &) : Elem(arKey) {}
        Entry(const Entry &arRhs) : Elem(arRhs.Elem) {}
        ~Entry() {}

        const Entry &operator=(const Entry &arRhs) {
            Elem = arRhs.Elem;
            return *this;
        }

        void Set(const T &arKey, const T &) { Elem = arKey; }
        void SetKey(const T &arKey) { Elem = arKey; }
        void SetValue(const T &) {}
        const T &QKey() const { return Elem; }
        const T &QValue() const { return Elem; }

        T Elem;
    };

    BSTScrapSet() {}
    BSTScrapSet(unsigned int aBaseSize) : Map(aBaseSize) {}
    ~BSTScrapSet() {}

    bool GetIsElement(const T &arElem) const { return Map.QContainsKey(arElem); }
    bool AddElement(const T &arElem) { return Map.SetAt(arElem, arElem); }
    bool AddElementUnique(const T &arElem) { return Map.SetAtIfNotPresent(arElem, arElem); }
    bool RemoveElement(const T &arElem) { return Map.Remove(arElem); }
    void Clear(bool abFreeMemory = true) { Map.Clear(abFreeMemory); }
    unsigned int QSize() const { return Map.QSize(); }

    template <class Functor>
    void ForEach(const Functor &arFunctor) const {
        Map.ForEach(SetForEachConstShimFunctor<Functor>(arFunctor));
    }

private:
    template <class Functor>
    class SetForEachConstShimFunctor {
    public:
        SetForEachConstShimFunctor(const Functor &arFunctor) : rFunctor(arFunctor) {}

        BSContainer::ForEachResult operator()(const T &arElem, const T &) const { return rFunctor(arElem); }

    private:
        SetForEachConstShimFunctor &operator=(const SetForEachConstShimFunctor &);

        const Functor &rFunctor;
    };

    BSTBTree<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Map;
};
