#pragma once
#include "bscore/bscoretypes.h"

// A list of pointers or numbers. Its first node is the list itself, and an item that is null is no item.
// The functions that allocate or free nodes take a function for that, and an argument for it; without one they use new and delete.
template <class T>
class BSSimpleList {
    BSSimpleList(const BSSimpleList<T> &item);

public:
    BSSimpleList(const T &item) : m_item(item), m_pkNext(nullptr) {}
    BSSimpleList() : m_item(), m_pkNext(nullptr) {}
    ~BSSimpleList();

    void SetItem(const T &item);
    const T &GetItem() const;
    void SetNext(BSSimpleList<T> *apNewNext);
    BSSimpleList<T> *GetNext() const;
    bool IsEmpty() const;
    bool IsInList(const T &item) const;
    unsigned int ItemsInList() const;

    void AddHead(const T &item, BSSimpleList<T> *(*apAllocateFn)(T, void *) = nullptr, void *apArg = nullptr);
    void Remove(const T &item, void (*apDeallocateFn)(BSSimpleList<T> *, void *) = nullptr, void *apArg = nullptr);
    void RemoveHead(void (*apDeallocateFn)(BSSimpleList<T> *, void *) = nullptr, void *apArg = nullptr);
    void RemoveAll(void (*apDeallocateFn)(BSSimpleList<T> *, void *) = nullptr, void *apArg = nullptr);
    void AddTail(const T &item, BSSimpleList<T> *(*apAllocateFn)(T, void *) = nullptr, void *apArg = nullptr);
    void Sort(int (*apCompareFn)(T, T));
    void Insert(T apNewItem, int (*apCompareFn)(T, T), BSSimpleList<T> *(*apAllocateFn)(T, void *) = nullptr, void *apArg = nullptr);
    void Traverse(bool (*apFunction)(T, unsigned int), unsigned int auiArg);

private:
    BSSimpleList<T> &operator=(const BSSimpleList<T> &);

    void BubbleSort(int (*apCompareFn)(T, T));
    void ShellSort(T *apArray, int (*apCompareFn)(T, T), int aiCount);
    void QuickSort(T *apArray, int (*apCompareFn)(T, T), int aiLeft, int aiRight);
    int Partition(T *apArray, int (*apCompareFn)(T, T), int aiLeft, int aiRight);

protected:
    T m_item;
    BSSimpleList<T> *m_pkNext;
};

#include "bscore/bssimplelist.inl"
