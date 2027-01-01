#pragma once

template <class T, class U> class NiTSet;
template <class T> class NiTMallocInterface;
template <class T> class NiTNewInterface;

template <class T, class U>
class NiTSet {
    NiTSet(const NiTSet<T, U> & uiInitialSize);
public:
    NiTSet(unsigned int uiInitialSize);
    ~NiTSet();
    unsigned int GetSize() const;
    T * GetBase() const;
    T & GetAt(unsigned int uiIndex);
    const T & GetAt(unsigned int uiIndex) const;
    void Add(const T & element);
    void AddUnique(const T & element);
    void RemoveAt(unsigned int uiIndex);
    void OrderedRemoveAt(unsigned int uiIndex);
    bool Remove(const T &);
    bool OrderedRemove(const T &);
    void ReplaceAt(unsigned int, const T &);
    void RemoveAll();
protected:
    void Realloc(unsigned int uiNewSize);
public:
    void Realloc();
    int Find(const T & element) const;
private:
    NiTSet<T, U> & operator=(const NiTSet<T, U> &);
protected:
    T * m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

template <class T>
class NiTObjectSet : public NiTSet<T, NiTNewInterface<T> > {
public:
    NiTObjectSet(unsigned int uiInitialSize);
};

template <class T>
class NiTPrimitiveSet : public NiTSet<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveSet(unsigned int uiInitialSize);
};
