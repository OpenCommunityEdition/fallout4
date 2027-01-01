#pragma once
#include <intrin.h>

// An object with a count of references, which NiPointer keeps. It deletes itself when the last one is gone.
class NiRefObject {
public:
    NiRefObject();
    virtual ~NiRefObject();

protected:
    virtual void DeleteThis();

public:
    unsigned int IncRefCount();
    unsigned int DecRefCount();
    unsigned int GetRefCount() const;

    static unsigned int GetTotalObjectCount();

private:
    static unsigned int ms_uiObjects;

protected:
    unsigned int m_uiRefCount;
};

#include "gamebryo/corelibs/nimain/nirefobject.inl"
