#pragma once

template <class T, class U, class V> class NiTMapBase;
template <class T, class U> class NiTMapItem;

template <class T, class U>
class NiTMapItem {
public:
    NiTMapItem<T, U> * m_pkNext;
    T m_key;
    U m_val;
};

template <class T, class U, class V>
class NiTMapBase {
public:
    struct AntiBloatAllocator : public T {
        unsigned int m_uiCount;
    };
    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(U key) const;
    virtual bool IsKeysEqual(U key1, U key2) const;
    virtual void SetValue(NiTMapItem<U, V> * pkItem, U key, V val);
    virtual void ClearValue(NiTMapItem<U, V> *);
    virtual NiTMapItem<U, V> * NewItem() = 0;
    virtual void DeleteItem(NiTMapItem<U, V> *) = 0;
private:
    NiTMapBase(const NiTMapBase<T, U, V> & uiHashSize);
public:
    NiTMapBase(unsigned int uiHashSize);
    unsigned int GetCount() const;
    bool IsEmpty() const;
    void SetAt(U key, V val);
    bool RemoveAt(U key);
    void RemoveAll();
    bool GetAt(U key, V & val) const;
    void * GetFirstPos() const;
    void GetNext(void *& pos, U & key, V & val) const;
    NiTMapItem<U, V> * GetPtrToAssoc(U) const;
private:
    NiTMapBase<T, U, V> & operator=(const NiTMapBase<T, U, V> &);
public:
    unsigned int m_uiHashSize;
    NiTMapItem<U, V> ** m_ppkHashTable;
    typename NiTMapBase<T, U, V>::AntiBloatAllocator m_kAllocator;
};
