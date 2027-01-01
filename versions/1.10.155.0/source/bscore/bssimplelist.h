#pragma once
#include "bscore/bscoretypes.h"

template <class T> class BSSimpleList;

template <class T>
class BSSimpleList {
    BSSimpleList(const BSSimpleList<T> & item);
public:
    BSSimpleList(const T & item);
    BSSimpleList();
    ~BSSimpleList();
    void SetItem(const T & item);
    const T & GetItem() const;
    void SetNext(BSSimpleList<T> * apNewNext);
    BSSimpleList<T> * GetNext() const;
    bool IsEmpty() const;
    bool IsInList(const T & item) const;
    unsigned int ItemsInList() const;
    void AddHead(const T & item, BSSimpleList<T> * (*apAllocateFn)(T, void *), void * apArg);
    void Remove(const T & item, void (*apDeallocateFn)(BSSimpleList<T> *, void *), void * apArg);
    void RemoveHead(void (*apDeallocateFn)(BSSimpleList<T> *, void *), void * apArg);
    void RemoveAll(void (*apDeallocateFn)(BSSimpleList<T> *, void *), void * apArg);
    void AddTail(const T & item, BSSimpleList<T> * (*apAllocateFn)(T, void *), void * apArg);
    void Sort(int (*apCompareFn)(T, T));
    void Insert(T apNewItem, int (*apCompareFn)(T, T), BSSimpleList<T> * (*apAllocateFn)(T, void *), void * apArg);
    void Traverse(bool (*)(T, unsigned int), unsigned int);
private:
    BSSimpleList<T> & operator=(const BSSimpleList<T> &);
    void BubbleSort(int (*apCompareFn)(T, T));
    void ShellSort(T * apArray, int (*apCompareFn)(T, T), int aiCount);
    void QuickSort(T *, int (*)(T, T), int, int);
    int Partition(T *, int (*)(T, T), int, int);
protected:
    T m_item;
    BSSimpleList<T> * m_pkNext;
};
