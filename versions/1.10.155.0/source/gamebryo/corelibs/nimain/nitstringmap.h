#pragma once
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitpointermap.h"
#include <string.h>

// A map from strings, where case does not count. TParent is the map it is made from. With bCopy the map has its own copies of the keys.
template <class TParent, class TVAL>
class NiTStringTemplateMap : public TParent {
public:
    NiTStringTemplateMap(unsigned int uiHashSize = 37, bool bCopy = true);
    virtual ~NiTStringTemplateMap();

    // The map's own pointer for a key.
    const char *GetKeyPtrForKey(const char *pcKey);

    void SetAt(const char *pcKey, TVAL val);

protected:
    virtual unsigned int KeyToHashIndex(const char *pKey) const;
    unsigned int HashChar(const char cKey, unsigned int uiCurrentHash) const;
    virtual bool IsKeysEqual(const char *pcKey1, const char *pcKey2) const;
    virtual void SetValue(NiTMapItem<const char *, TVAL> *pkItem, const char *pcKey, TVAL val);
    virtual void ClearValue(NiTMapItem<const char *, TVAL> *pkItem);

    bool m_bCopy;
};

template <class TVAL>
class NiTStringMap : public NiTStringTemplateMap<NiTMap<const char *, TVAL>, TVAL> {
public:
    NiTStringMap(unsigned int uiHashSize = 37, bool bCopy = true);
};

template <class TVAL>
class NiTStringPointerMap : public NiTStringTemplateMap<NiTPointerMap<const char *, TVAL>, TVAL> {
public:
    NiTStringPointerMap(unsigned int uiHashSize = 37, bool bCopy = true);
};

#include "gamebryo/corelibs/nimain/nitstringmap.inl"
