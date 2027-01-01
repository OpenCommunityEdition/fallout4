#pragma once
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include <string.h>

template <class TKEY, class TVAL>
class NiTMapItem {
public:
    NiTMapItem<TKEY, TVAL> *m_pkNext;
    TKEY m_key;
    TVAL m_val;
};

// A hash table with chains. Its size never changes.
template <class TAlloc, class TKEY, class TVAL>
class NiTMapBase {
public:
    struct AntiBloatAllocator : public TAlloc {
        unsigned int m_uiCount;
    };

    NiTMapBase(unsigned int uiHashSize = 37);
    virtual ~NiTMapBase();

    unsigned int GetCount() const;
    bool IsEmpty() const;

    void SetAt(TKEY key, TVAL val);
    bool RemoveAt(TKEY key);
    void RemoveAll();
    bool GetAt(TKEY key, TVAL &val) const;

    // for (void *pos = map.GetFirstPos(); pos;) map.GetNext(pos, key, val);
    void *GetFirstPos() const;
    void GetNext(void *&pos, TKEY &key, TVAL &val) const;

    NiTMapItem<TKEY, TVAL> *GetPtrToAssoc(TKEY key) const;

    virtual unsigned int KeyToHashIndex(TKEY key) const;
    virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;
    virtual void SetValue(NiTMapItem<TKEY, TVAL> *pkItem, TKEY key, TVAL val);
    virtual void ClearValue(NiTMapItem<TKEY, TVAL> *pkItem);
    virtual NiTMapItem<TKEY, TVAL> *NewItem() = 0;
    virtual void DeleteItem(NiTMapItem<TKEY, TVAL> *pkItem) = 0;

    unsigned int m_uiHashSize;
    NiTMapItem<TKEY, TVAL> **m_ppkHashTable;
    AntiBloatAllocator m_kAllocator;

private:
    NiTMapBase(const NiTMapBase<TAlloc, TKEY, TVAL> &);
    NiTMapBase<TAlloc, TKEY, TVAL> &operator=(const NiTMapBase<TAlloc, TKEY, TVAL> &);
};

#include "gamebryo/corelibs/nimain/nitmapbase.inl"
