#pragma once
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include <limits.h>

// An array that grows. Empty elements are those equal to T(0). GetSize counts up to the last element that was set, GetEffectiveSize
// those that are not empty.
template <class T, class TAlloc>
class NiTArray {
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1);
    virtual ~NiTArray();

    T *GetBase();
    T *QBase() { return m_pBase; }
    unsigned int GetSize() const;
    unsigned int GetEffectiveSize() const;
    unsigned int GetAllocatedSize() const;
    unsigned int GetGrowBy() const;

    void SetSize(unsigned int uiMaxSize);
    void SetGrowBy(unsigned int uiGrowBy);

    const T &GetAt(unsigned int uiIndex) const;
    void SetAt(unsigned int uiIndex, const T &element);
    unsigned int SetAtGrow(unsigned int uiIndex, const T &element);
    unsigned int Add(const T &element);
    unsigned int AddFirstEmpty(const T &element);
    unsigned int AddLastEmpty(const T &element);
    unsigned int InsertAt(unsigned int uiIndex, const T &element);

    T RemoveAt(unsigned int uiIndex);
    T RemoveAtAndFill(unsigned int uiIndex);
    T RemoveEnd();
    void RemoveAll();
    unsigned int Remove(const T &element);

    void Compact();
    void UpdateSize();

protected:
    T *m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

private:
    NiTArray(const NiTArray<T, TAlloc> &);
    NiTArray<T, TAlloc> &operator=(const NiTArray<T, TAlloc> &);
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
public:
    NiTObjectArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1);
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1);
};

template <class T>
class NiTScrapArray : public NiTArray<T, NiTScrapHeapInterface<T> > {
public:
    NiTScrapArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1);
};

#include "gamebryo/corelibs/nimain/nitarray.inl"
