#pragma once
#include "gamebryo/corelibs/nimain/nirefobject.h"

// An object that handles can name. Its count of references shares the word with the index of its entry in the handle manager.
class BSHandleRefObject : public NiRefObject {
public:
    enum Constants {
        REFCOUNT_BITS = 10,
        REFCOUNT_MASK = (1 << REFCOUNT_BITS) - 1,
        VALIDITY_BIT = 1,
        HANDLE_INDEX_MASK = (1 << 21) - 1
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

#include "bsmain/bshandlerefobject.inl"
