#pragma once

class NiRefObject {
public:
    virtual ~NiRefObject();
protected:
    virtual void DeleteThis();
public:
    NiRefObject();
    unsigned int IncRefCount();
    unsigned int DecRefCount();
    unsigned int GetRefCount() const;
    static unsigned int GetTotalObjectCount();
private:
    static unsigned int ms_uiObjects;
protected:
    unsigned int m_uiRefCount;  // 0x8
};
