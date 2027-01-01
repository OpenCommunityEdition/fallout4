#pragma once
#include "gamebryo/corelibs/nimain/nirefobject.h"

class BSHandleRefObject : public NiRefObject {
public:
    enum Constants {
        REFCOUNT_BITS = 10,
        REFCOUNT_MASK = 1023,
        VALIDITY_BIT = 1,
        HANDLE_INDEX_MASK = 0x1fffff,
    };
    BSHandleRefObject();
    virtual ~BSHandleRefObject();
    void IncRefCount();
    void DecRefCount();
    unsigned int QRefCount() const;
    bool IsHandleValid() const;
    unsigned int QHandleEntryIndex() const;
    void ClearHandleEntryIndex();
    void SetHandleEntryIndex(unsigned int aiIndex);
};
