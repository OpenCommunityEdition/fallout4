#pragma once

template <class T, class U> class NiTArray;
template <class T> class NiTMallocInterface;
template <class T> class NiTNewInterface;
template <class T> class NiTScrapHeapInterface;

template <class T, class U>
class NiTArray {
public:
    virtual ~NiTArray();
private:
    NiTArray(const NiTArray<T, U> &);
public:
    NiTArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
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
    unsigned int AddLastEmpty(const T & element);
    unsigned int InsertAt(unsigned int uiIndex, const T & element);
    T * QBase();
    T RemoveAt(unsigned int uiIndex);
    T RemoveAtAndFill(unsigned int);
    T RemoveEnd();
    void RemoveAll();
    unsigned int Remove(const T & element);
    void Compact();
    void UpdateSize();
private:
    NiTArray<T, U> & operator=(const NiTArray<T, U> &);
protected:
    T * m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
public:
    NiTObjectArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
};

template <class T>
class NiTScrapArray : public NiTArray<T, NiTScrapHeapInterface<T> > {
    // TODO NiTScrapArray: DEPENDENT NiTScrapArray(DEPENDENT, DEPENDENT)
};
