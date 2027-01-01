#pragma once

template <class T, class U> class NiTMap;
template <class T, class U> class NiTMapItem;
template <class T, class U> class NiTPointerMap;

template <class T, class U>
class NiTStringTemplateMap : public T {
public:
    NiTStringTemplateMap(unsigned int uiHashSize, bool bCopy);
    virtual ~NiTStringTemplateMap();
    const char * GetKeyPtrForKey(const char *);
    void SetAt(const char * pcKey, U val);
protected:
    virtual unsigned int KeyToHashIndex(const char * pKey) const;
    unsigned int HashChar(const char cKey, unsigned int uiCurrentHash) const;
    virtual bool IsKeysEqual(const char * pcKey1, const char * pcKey2) const;
    virtual void SetValue(NiTMapItem<const char *, U> * pkItem, const char * pcKey, U val);
    virtual void ClearValue(NiTMapItem<const char *, U> * pkItem);
    bool m_bCopy;
};

template <class T>
class NiTStringMap : public NiTStringTemplateMap<NiTMap<const DEPENDENT *, T>, T> {
    // TODO NiTStringMap: DEPENDENT NiTStringMap(DEPENDENT, DEPENDENT)
};

template <class T>
class NiTStringPointerMap : public NiTStringTemplateMap<NiTPointerMap<const char *, T>, T> {
public:
    NiTStringPointerMap(unsigned int uiHashSize, bool bCopy);
};
