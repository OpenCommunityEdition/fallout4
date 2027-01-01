#pragma once
#include "gamebryo/corelibs/nimain/nitstringmap.h"
#include <ctype.h>
#include <string.h>

// A string map whose hash also does not count case.
template <class T>
class BSTCaseInsensitiveStringMap : public NiTStringMap<T> {
public:
    BSTCaseInsensitiveStringMap(unsigned int uiHashSize = 37, bool bCopy = true) : NiTStringMap<T>(uiHashSize, bCopy) {}
    virtual ~BSTCaseInsensitiveStringMap() {}

protected:
    virtual unsigned int KeyToHashIndex(const char *pKey) const {
        unsigned int uiHash = 0;
        while (*pKey) {
            uiHash = uiHash * 33 + static_cast<char>(tolower(*pKey));
            ++pKey;
        }
        return uiHash % this->m_uiHashSize;
    }

    virtual bool IsKeysEqual(const char *pKey1, const char *pKey2) const { return _stricmp(pKey1, pKey2) == 0; }
};
