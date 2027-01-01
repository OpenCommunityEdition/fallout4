#pragma once
#include "gamebryo/corelibs/nimain/nitcollection.h"

// An unordered array without empty elements.
template <class T, class TAlloc>
class NiTSet {
public:
    NiTSet(unsigned int uiInitialSize = 0);
    ~NiTSet();

    unsigned int GetSize() const;
    T *GetBase() const;

    const T &GetAt(unsigned int uiIndex) const;
    T &GetAt(unsigned int uiIndex);

    void Add(const T &element);
    void AddUnique(const T &element);
    int Find(const T &element) const;

    // RemoveAt puts the last element in the place of the removed one, OrderedRemoveAt keeps the order.
    void RemoveAt(unsigned int uiIndex);
    void OrderedRemoveAt(unsigned int uiIndex);
    bool Remove(const T &element);
    bool OrderedRemove(const T &element);
    void ReplaceAt(unsigned int uiIndex, const T &element);
    void RemoveAll();

    void Realloc();

protected:
    void Realloc(unsigned int uiNewSize);

    T *m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;

private:
    NiTSet(const NiTSet<T, TAlloc> &);
    NiTSet<T, TAlloc> &operator=(const NiTSet<T, TAlloc> &);
};

template <class T>
class NiTObjectSet : public NiTSet<T, NiTNewInterface<T> > {
public:
    NiTObjectSet(unsigned int uiInitialSize = 0);
};

template <class T>
class NiTPrimitiveSet : public NiTSet<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveSet(unsigned int uiInitialSize = 0);
};

#include "gamebryo/corelibs/nimain/nitset.inl"
