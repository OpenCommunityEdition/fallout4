#pragma once
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include <limits.h>

// An array that grows. Empty elements are those equal to T(0). GetSize counts up to the last element that was set, GetEffectiveSize
// those that are not empty.
template <class T, class TAlloc>
class NiTLargeArray {
public:
    NiTLargeArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1);
    virtual ~NiTLargeArray();

    T *GetBase();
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

    T RemoveAt(unsigned int uiIndex);
    T RemoveAtAndFill(unsigned int uiIndex);
    T RemoveEnd();
    void RemoveAll();
    unsigned int Remove(const T &element);

    void Compact();
    void UpdateSize();

protected:
    T *m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;

private:
    NiTLargeArray(const NiTLargeArray<T, TAlloc> &);
    NiTLargeArray<T, TAlloc> &operator=(const NiTLargeArray<T, TAlloc> &);
};

template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> > {
public:
    NiTLargeObjectArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1);
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> > {
public:
    NiTLargePrimitiveArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1);
};

#include "gamebryo/corelibs/nimain/nitlargearray.inl"
