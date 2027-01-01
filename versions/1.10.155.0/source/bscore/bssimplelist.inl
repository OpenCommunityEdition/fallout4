#pragma once
#include "bscore/bssimplelist.h"

template <class T>
void BSSimpleList<T>::RemoveAll(void (*apDeallocateFn)(BSSimpleList<T> *, void *), void *apArg) {
    while (m_pkNext) {
        BSSimpleList<T> *pkNext = m_pkNext->m_pkNext;
        m_pkNext->m_pkNext = nullptr;
        if (apDeallocateFn)
            apDeallocateFn(m_pkNext, apArg);
        else
            delete m_pkNext;
        m_pkNext = pkNext;
    }
    m_item = T();
}

template <class T>
BSSimpleList<T>::~BSSimpleList() {
    RemoveAll(nullptr, nullptr);
}

template <class T>
bool BSSimpleList<T>::IsEmpty() const {
    return !m_pkNext && m_item == 0;
}

template <class T>
bool BSSimpleList<T>::IsInList(const T &item) const {
    const BSSimpleList<T> *pkNode = this;
    while (pkNode && pkNode->m_item != item)
        pkNode = pkNode->m_pkNext;
    return pkNode != nullptr;
}

template <class T>
void BSSimpleList<T>::SetItem(const T &item) {
    if (item != 0)
        m_item = item;
}

template <class T>
void BSSimpleList<T>::SetNext(BSSimpleList<T> *apNewNext) {
    m_pkNext = apNewNext;
}

template <class T>
const T &BSSimpleList<T>::GetItem() const {
    return m_item;
}

template <class T>
BSSimpleList<T> *BSSimpleList<T>::GetNext() const {
    return m_pkNext;
}

template <class T>
void BSSimpleList<T>::AddHead(const T &item, BSSimpleList<T> *(*apAllocateFn)(T, void *), void *apArg) {
    if (item != 0) {
        if (m_item != 0) {
            BSSimpleList<T> *pkNode = apAllocateFn ? apAllocateFn(m_item, apArg) : new BSSimpleList<T>(m_item);
            pkNode->m_pkNext = m_pkNext;
            m_pkNext = pkNode;
            m_item = item;
        } else {
            m_item = item;
        }
    }
}

template <class T>
void BSSimpleList<T>::Remove(const T &item, void (*apDeallocateFn)(BSSimpleList<T> *, void *), void *apArg) {
    if (item != 0 && !IsEmpty()) {
        BSSimpleList<T> *pkFirst = this;
        BSSimpleList<T> *pkSecond = this;
        while (pkFirst && pkFirst->m_item != item) {
            pkSecond = pkFirst;
            pkFirst = pkFirst->m_pkNext;
        }

        if (pkFirst) {
            if (pkFirst == this) {
                if (m_pkNext) {
                    pkSecond = m_pkNext;
                    m_pkNext = pkSecond->m_pkNext;
                    m_item = pkSecond->m_item;
                    pkSecond->m_pkNext = nullptr;
                    if (apDeallocateFn)
                        apDeallocateFn(pkSecond, apArg);
                    else
                        delete pkSecond;
                } else {
                    m_item = T();
                }
            } else {
                pkSecond->m_pkNext = pkFirst->m_pkNext;
                pkFirst->m_pkNext = nullptr;
                if (apDeallocateFn)
                    apDeallocateFn(pkFirst, apArg);
                else
                    delete pkFirst;
            }
        }
    }
}

template <class T>
void BSSimpleList<T>::RemoveHead(void (*apDeallocateFn)(BSSimpleList<T> *, void *), void *apArg) {
    BSSimpleList<T> *pkNode = m_pkNext;
    if (pkNode) {
        m_pkNext = pkNode->m_pkNext;
        m_item = pkNode->m_item;
        pkNode->m_pkNext = nullptr;
        if (apDeallocateFn)
            apDeallocateFn(pkNode, apArg);
        else
            delete pkNode;
    } else {
        m_item = T();
    }
}

template <class T>
unsigned int BSSimpleList<T>::ItemsInList() const {
    unsigned int uiCount = 0;
    const BSSimpleList<T> *pkNode = this;
    while (pkNode) {
        if (pkNode->m_item != 0)
            ++uiCount;
        pkNode = pkNode->m_pkNext;
    }
    return uiCount;
}

template <class T>
void BSSimpleList<T>::AddTail(const T &item, BSSimpleList<T> *(*apAllocateFn)(T, void *), void *apArg) {
    if (item != 0) {
        BSSimpleList<T> *pkNode = this;
        while (pkNode->m_pkNext)
            pkNode = pkNode->m_pkNext;
        if (pkNode->m_item != 0) {
            if (apAllocateFn)
                pkNode->m_pkNext = apAllocateFn(item, apArg);
            else
                pkNode->m_pkNext = new BSSimpleList<T>(item);
        } else {
            pkNode->m_item = item;
        }
    }
}

template <class T>
void BSSimpleList<T>::ShellSort(T *apArray, int (*apCompareFn)(T, T), int aiCount) {
    int iLast = aiCount - 1;
    int iStep = 1;
    while (iStep <= iLast / 9)
        iStep = iStep * 3 + 1;
    for (; iStep > 0; iStep /= 3) {
        for (int i = iStep; i <= iLast; ++i) {
            T item = apArray[i];
            int j = i;
            while (j >= iStep && apCompareFn(item, apArray[j - iStep]) < 0) {
                apArray[j] = apArray[j - iStep];
                j -= iStep;
            }
            apArray[j] = item;
        }
    }
}

// Only the first pass looks at the nodes, as in the original. It is used only when there is no memory for a ShellSort.
template <class T>
void BSSimpleList<T>::BubbleSort(int (*apCompareFn)(T, T)) {
    int iCount = ItemsInList();
    BSSimpleList<T> *pkPrevious = nullptr;
    BSSimpleList<T> *pkNode = this;
    bool bSwapped = true;
    for (; iCount; --iCount) {
        if (bSwapped) {
            bSwapped = false;
            while (pkNode) {
                if (pkPrevious) {
                    T item = pkNode->m_item;
                    T previousItem = pkPrevious->m_item;
                    if (apCompareFn(previousItem, item) > 0) {
                        pkNode->SetItem(previousItem);
                        pkPrevious->SetItem(item);
                        bSwapped = true;
                    }
                }
                pkPrevious = pkNode;
                pkNode = pkNode->m_pkNext;
            }
        }
    }
}

template <class T>
void BSSimpleList<T>::Sort(int (*apCompareFn)(T, T)) {
    int iCount = ItemsInList();
    MemoryManager::AutoScrapBuffer buffer((iCount + 1) * sizeof(T), __alignof(T));
    T *pArray = static_cast<T *>(buffer.QPtr());
    if (!pArray) {
        BubbleSort(apCompareFn);
    } else {
        BSSimpleList<T> *pkNode = this;
        for (int i = 0; i < iCount; ++i) {
            pArray[i] = pkNode->m_item;
            pkNode = pkNode->m_pkNext;
        }
        ShellSort(pArray, apCompareFn, iCount);

        RemoveAll(nullptr, nullptr);
        BSSimpleList<T> *pkPrevious = nullptr;
        pkNode = this;
        for (int i = 0; i < iCount; ++i) {
            if (i > 0) {
                pkNode = new BSSimpleList<T>(pArray[i]);
            } else {
                pkNode->m_pkNext = nullptr;
                pkNode->m_item = pArray[i];
            }
            if (pkPrevious)
                pkPrevious->m_pkNext = pkNode;
            pkPrevious = pkNode;
        }
    }
}

// Puts an item in a sorted list, before those that are greater or equal.
template <class T>
void BSSimpleList<T>::Insert(T apNewItem, int (*apCompareFn)(T, T), BSSimpleList<T> *(*apAllocateFn)(T, void *), void *apArg) {
    if (apNewItem != 0) {
        bool bInserted = false;
        BSSimpleList<T> *pkPrevious = nullptr;
        BSSimpleList<T> *pkNode = this;
        while (pkNode && !bInserted) {
            if (pkNode->m_item == 0) {
                pkNode->m_item = apNewItem;
                bInserted = true;
            } else if (apCompareFn(apNewItem, pkNode->m_item) <= 0) {
                if (!pkPrevious) {
                    AddHead(apNewItem, apAllocateFn, apArg);
                } else {
                    BSSimpleList<T> *pkNewNode = apAllocateFn ? apAllocateFn(apNewItem, apArg) : new BSSimpleList<T>(apNewItem);
                    pkPrevious->m_pkNext = pkNewNode;
                    pkNewNode->m_pkNext = pkNode;
                }
                bInserted = true;
            } else if (!pkNode->m_pkNext) {
                pkNode->m_pkNext = apAllocateFn ? apAllocateFn(apNewItem, apArg) : new BSSimpleList<T>(apNewItem);
                bInserted = true;
            }
            pkPrevious = pkNode;
            pkNode = pkNode->m_pkNext;
        }
    }
}
