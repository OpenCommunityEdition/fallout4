#pragma once

template <class T, class U> class NiTLargeArray;
template <class T> class NiTMallocInterface;
template <class T> class NiTNewInterface;

template <class T, class U>
class NiTLargeArray {
public:
    virtual ~NiTLargeArray();
private:
    NiTLargeArray(const NiTLargeArray<T, U> &);
public:
    NiTLargeArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
    unsigned int GetSize() const;
    unsigned int GetEffectiveSize() const;
    unsigned int GetAllocatedSize() const;
    unsigned int GetGrowBy() const;
    void SetSize(unsigned int uiMaxSize);
    void SetGrowBy(unsigned int uiGrowBy);
    T * GetBase();
    const T & GetAt(unsigned int uiIndex) const;
    void SetAt(unsigned int uiIndex, const T & element);
    unsigned int SetAtGrow(unsigned int uiIndex, const T & element);
    unsigned int Add(const T & element);
    unsigned int AddFirstEmpty(const T & element);
    T RemoveAt(unsigned int uiIndex);
    T RemoveAtAndFill(unsigned int);
    T RemoveEnd();
    void RemoveAll();
    unsigned int Remove(const T &);
    void Compact();
    void UpdateSize();
private:
    NiTLargeArray<T, U> & operator=(const NiTLargeArray<T, U> &);
protected:
    T * m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> > {
public:
    NiTLargeObjectArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> > {
public:
    NiTLargePrimitiveArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
};
