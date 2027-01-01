#pragma once

class NiObjectGroup {
public:
    NiObjectGroup(unsigned int uiBytes);
    ~NiObjectGroup();
    void *Allocate(unsigned int uiBytes);
    void DecRefCount();
    void SetSize(unsigned int uiSize) { m_uiSize = uiSize; }
    unsigned int GetSize() const { return m_uiSize; }
private:
    unsigned int m_uiSize;
    void *m_pvBuffer;
    void *m_pvFree;
    unsigned int m_uiRefCount;
};
