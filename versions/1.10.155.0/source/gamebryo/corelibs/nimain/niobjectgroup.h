#pragma once

class NiObjectGroup {
public:
    NiObjectGroup(unsigned int uiBytes);
    ~NiObjectGroup();
    void * Allocate(unsigned int uiBytes);
    void DecRefCount();
    void SetSize(unsigned int uiSize);
    unsigned int GetSize() const;
private:
    unsigned int m_uiSize;  // 0x0
    void * m_pvBuffer;  // 0x8
    void * m_pvFree;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};
