#pragma once
#include "bscore/bstbtree.h"

struct BSTObjectArenaScrapAlloc;

template <class T>
class BSTScrapSet {
public:
    struct Entry {
        Entry(const typename BSTScrapSet<T>::Entry & arRhs);
        Entry(const T &, const T &);
        Entry();
        ~Entry();
        const typename BSTScrapSet<T>::Entry & operator=(const typename BSTScrapSet<T>::Entry & arRhs);
        void Set(const T &, const T &);
        void SetKey(const T &);
        void SetValue(const T &);
        const T & QKey() const;
        const T & QValue() const;
        T Elem;
    };
    BSTScrapSet(unsigned int aBaseSize);
    BSTScrapSet();
    ~BSTScrapSet();
    bool GetIsElement(const T & arElem) const;
    bool AddElement(const T & arElem);
    bool AddElementUnique(const T & arElem);
    bool RemoveElement(const T & arElem);
    void Clear(bool abFreeMemory);
    unsigned int QSize() const;
private:
    BSTBTree<T, T, typename BSTScrapSet<T>::Entry, BSTObjectArenaScrapAlloc, 128, 0> Map;
};
